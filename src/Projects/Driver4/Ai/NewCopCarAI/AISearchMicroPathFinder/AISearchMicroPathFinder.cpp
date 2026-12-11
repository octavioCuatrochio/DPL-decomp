// STATUS: PORTED fails: 0x127bc8(GenerateGoalState 2/200: garbage region index outside the cell map, PS2/PC layouts differ)
// bucket: manual   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchMicroPathFinder/AISearchMicroPathFinder.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchMicroPathFinder/AISearchMicroPathFinder.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x126ad0 AISearchMicroPathFinderClass::AISearchMicroPathFinderClass
AISearchMicroPathFinderClass::AISearchMicroPathFinderClass() {
  this->m_pAISearchPathFinderCellMap = nullptr;
  (this->m_goalState).m_ui8PortalIndex = 0xff;
  (this->theAISearchAStar).m_OpenList.m_size = 0;
  (this->theAISearchAStar).m_ClosedList.m_size = 0;
  (this->theAISearchAStar).m_Successors.m_size = 0;
  (this->theAISearchAStar).m_Map = nullptr;
  (this->theAISearchAStar).m_pStartA = nullptr;
  (this->theAISearchAStar).m_pStartB = nullptr;
  (this->theAISearchAStar).m_pGoalA = nullptr;
  (this->theAISearchAStar).m_pGoalB = nullptr;
  (this->theAISearchAStar).m_eStatus = SEARCH_STATUS_UNINITIALISED;
  (this->theAISearchAStar).m_pCurrentSolutionNode = nullptr;
  (this->theAISearchAStar).m_iAllocatedNodeCount = 0;
  (this->theAISearchAStar).m_iFreeNodeCount = 0;
  (this->theAISearchAStar).m_pBestSoFar = nullptr;
  (this->theAISearchAStar).m_bSearchClosedList = false;
  (this->theAISearchAStar).m_ui8SolutionLength = '\0';
  (this->m_startStateA).m_PositionVector.m_s = 0.0f;
  (this->m_startStateA).m_PositionVector.m_t = 0.0f;
  (this->m_startStateA).m_CellMapCoords.m_s = 0;
  (this->m_startStateA).m_CellMapCoords.m_t = 0;
  (this->m_startStateA).m_ui8PortalIndex = 0xff;
  (this->m_startStateB).m_PositionVector.m_s = 0.0f;
  (this->m_startStateB).m_PositionVector.m_t = 0.0f;
  (this->m_startStateB).m_CellMapCoords.m_s = 0;
  (this->m_startStateB).m_CellMapCoords.m_t = 0;
  (this->m_startStateB).m_ui8PortalIndex = 0xff;
  (this->m_goalState).m_PositionVector.m_s = 0.0f;
  (this->m_goalState).m_PositionVector.m_t = 0.0f;
  (this->m_goalState).m_CellMapCoords.m_s = 0;
  (this->m_goalState).m_CellMapCoords.m_t = 0;
  this->m_bNewSearchStarted = false;
  this->searchStatus = SEARCH_STATUS_UNINITIALISED;
  this->m_uiStartStateArrayIndexHint = '\0';
  this->m_uiGoalStateArrayIndexHint = '\0';
  (this->m_NearestCivTemporaryBlockages).m_size = 0;
  this->reverseOnly = false;
  this->forwardOnly = false;
}

// ---- UpdatePath helpers (inlined fuz::fixed_list code in the PS2 build) ----
typedef struct fixed_node_AISearchPathFinderStateClass_fuz__fixed_list_node_pointers_ MicroNode;
typedef struct AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ MicroPath;

static uint32 MicroSize(const MicroPath &p) { return (uint32)p.m_theRoute.m_allocator.m_size; }
// the current state, then step the iterator to the next one (nullptr at the end)
static struct AISearchPathFinderStateClass *MicroNextCurrent(MicroPath &p) {
	if (MicroSize(p) == 0) return nullptr;
	struct fixed_list_node_pointers *cur = p.m_pRouteCurrentState.debug.ptr;
	if (cur == &p.m_theRoute.m_end) return nullptr;
	p.m_pRouteCurrentState.debug.ptr = cur->next;
	return &static_cast<MicroNode *>(cur)->value;
}

static void UsGetV4(const struct MAv4 &v, float out[4]) { memcpy(out, &v.m_Vector, sizeof(float) * 4); }
// cvt.w.s: truncates, saturates out of range
static int UsCvtWS(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000u;
	return (int)f;
}
// value of the current state (nullptr when the list is empty or the iterator is at the end)
static struct AISearchPathFinderStateClass *MicroValue(MicroPath &p) {
	if (MicroSize(p) == 0) return nullptr;
	struct fixed_list_node_pointers *cur = p.m_pRouteCurrentState.debug.ptr;
	if (cur == &p.m_theRoute.m_end) return nullptr;
	return &static_cast<MicroNode *>(cur)->value;
}
// step the current state towards the goal end (not past the last state)
static bool MicroAdvance(MicroPath &p) {
	if (MicroSize(p) == 0) return false;
	struct fixed_list_node_pointers *cur = p.m_pRouteCurrentState.debug.ptr;
	if (cur == &p.m_theRoute.m_end) return false;
	if (cur == p.m_theRoute.m_end.prev) return false;
	p.m_pRouteCurrentState.debug.ptr = cur->next;
	return true;
}
// UpdateStatus: pixie heading test of a waypoint (inside the cone the chase car is driving into)
static bool MicroInCone(float headingS, float headingT, float ds, float dt, float scale) {
	float along = headingS * ds + headingT * dt;
	if (!(along < scale * 30.0f)) return false;
	if (!(scale * -20.0f < along)) return false;
	return (ds * ds + dt * dt) - along * along < scale * (scale * 400.0f);
}

// 0x126b78 UpdateStatus__28AISearchMicroPathFinderClassRC28AISearchPathFinderStateClassGQ27hamstert8CAutoPtr2ZC8IVehicleZiT2RC19AIVector2FloatClassffT4UcfRt30AISearchRoutePathTemplateClass1Z28AISearchPathFinderStateClassT10_bN212_
bool AISearchMicroPathFinderClass::UpdateStatus(struct AISearchPathFinderStateClass &theCurrentCopCellMapState, struct CAutoPtr_const_IVehicle_int_ chaseCarVehiclePtr, struct CAutoPtr_const_IVehicle_int_ targetCarVehiclePtr, struct AIVector2FloatClass &pixiePositionVector, MAreal pixieHeading, MAreal pixieSpeed, struct AIVector2FloatClass &targetPositionVector, uint8 targetHeight, MAreal targetHeading, struct AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &theCurrentMacroWaypointPath, struct AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &theCurrentMicroPath, bool targetSet, bool isTank, bool isRaceAI) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &theCurrentMicroPath;
	// bool targetSet;
	// bool isTank;
	// bool isRaceAI;
	// struct AIVector2FloatClass temp;
	// struct AIVector3FloatClass vehiclePosition3D;
	// bool grabbedNewWaypointThisTime;
	// bool test;
	// struct AIVector2FloatClass pixieToWaypointVector;
	// struct AIVector2FloatClass chaseVehicleHeadingVector;
	// MAreal chaseVehicleHeadingVectorDotPixieToWaypointVector;
	// MAreal testMultiplier;
	// struct AIVector2FloatClass &rhs;
	// int32 predictedPixieTargetIncrements;
	// int32 incrementCounter;
	// float y;
	// float s;
	// float t;
	// struct fixed_list_node_pointers *new_node;
	// struct fixed_list_node_pointers *p;
	MicroPath &macroPath = theCurrentMacroWaypointPath;
	MicroPath &microPath = theCurrentMicroPath;
	if (MicroSize(macroPath) == 0) return true;
	struct IVehicle *chaseCar = chaseCarVehiclePtr.m_pPointer;
	struct IMovingObject *chaseMovingObject = chaseCar;
	if (MicroSize(microPath) == 0) {
		struct AIVector2FloatClass pixiePosition;
		pixiePosition.m_s = pixiePositionVector.m_s;
		pixiePosition.m_t = pixiePositionVector.m_t;
		GenerateTwinStartStates(pixiePosition, theCurrentCopCellMapState.m_uiHeightLevel, pixieHeading, pixieSpeed);
	} else {
		// step back one state, then drop the states before it
		struct fixed_list_node_pointers *cur = microPath.m_pRouteCurrentState.debug.ptr;
		if (cur != microPath.m_theRoute.m_end.next) {
			microPath.m_pRouteCurrentState.debug.ptr = cur->prev;
			for (;;) {
				struct AISearchPathFinderStateClass *front = MicroSize(microPath) == 0 ? nullptr
				    : &static_cast<MicroNode *>(microPath.m_theRoute.m_end.next)->value;
				if (front == MicroValue(microPath)) break;
				microPath.DeleteStartState();
			}
			MicroAdvance(microPath);
		}
		// start a little ahead along the current path (more when fast), then go back as many states
		float speed = chaseMovingObject->GetSpeed();
		int lookAhead = UsCvtWS(fabsf(speed) * BITCAST(float, 0x3d088889u)) + 1;
		int index = 0;
		if (lookAhead > 0) {
			do {
				if (!MicroAdvance(microPath)) break;
				index++;
			} while (index < lookAhead);
		}
		m_startStateB.operator=(*MicroValue(microPath));
		m_startStateA.operator=(m_startStateB);
		bool sizeZero = MicroSize(microPath) == 0;
		for (int n = index - 1; n != -1; n--) {
			if (!sizeZero) {
				struct fixed_list_node_pointers *c = microPath.m_pRouteCurrentState.debug.ptr;
				if (c != microPath.m_theRoute.m_end.next) microPath.m_pRouteCurrentState.debug.ptr = c->prev;
			}
		}
	}
	bool result = false;
	float startS = m_startStateA.m_PositionVector.m_s;
	float startT = m_startStateA.m_PositionVector.m_t;
	float chasePos[4];
	UsGetV4(chaseMovingObject->GetPosition(), chasePos);
	struct AIVector3FloatClass startPosition;
	startPosition.m_x = startS;
	startPosition.m_y = chasePos[1];
	startPosition.m_z = startT;
	GetNearestCivCarsToStartPosition(startPosition, m_startStateA.m_uiHeightLevel, chaseCarVehiclePtr, targetCarVehiclePtr, isRaceAI);

	struct AISearchPathFinderStateClass *waypoint = MicroValue(macroPath);
	float ds = waypoint->m_PositionVector.m_s - pixiePositionVector.m_s;
	float dt = waypoint->m_PositionVector.m_t - pixiePositionVector.m_t;
	float scale = 1.0f;
	float headingX[4], headingZ[4];
	UsGetV4(chaseMovingObject->GetHeadingVector(), headingX);
	UsGetV4(chaseMovingObject->GetHeadingVector(), headingZ);
	if (isTank) {
		scale = 0.5f;
	} else if (static_cast<struct IVehicleInteractions *>(chaseCar)->GetPhysicsPriority() == (eVehicleControl)3) {
		scale = chaseMovingObject->GetSpeed() * BITCAST(float, 0x3ccccccdu);   // 0.025
		if (scale < 0.25f) scale = 0.25f;
	}
	if (MicroInCone(headingX[0], headingZ[2], ds, dt, scale)) {
		// the waypoint is right ahead: move the goal along the macro path while the next waypoint is too
		result = true;
		for (;;) {
			if (!MicroAdvance(macroPath)) {
				if (!targetSet) break;
				struct AISearchPathFinderStateClass *last = MicroValue(macroPath);
				float ts = targetPositionVector.m_s - last->m_PositionVector.m_s;
				float tt = targetPositionVector.m_t - last->m_PositionVector.m_t;
				if (!(ts * ts + tt * tt < 500.0f)) break;
				struct AIVector2FloatClass target;
				target.m_s = targetPositionVector.m_s;
				target.m_t = targetPositionVector.m_t;
				GenerateGoalState(target, targetHeight, targetHeading);
				if (MicroSize(macroPath) < 200) {
					struct fixed_list_node_pointers *node = macroPath.m_theRoute.m_allocator.allocate(m_goalState);
					node->next = &macroPath.m_theRoute.m_end;
					node->prev = macroPath.m_theRoute.m_end.prev;
					macroPath.m_theRoute.m_end.prev->next = node;
					macroPath.m_theRoute.m_end.prev = node;
					if (MicroSize(macroPath) == 1) {
						macroPath.m_pRouteCurrentState.debug.ptr = macroPath.m_theRoute.m_end.next;
					}
				}
				MicroAdvance(macroPath);
				break;
			}
			waypoint = MicroValue(macroPath);
			ds = waypoint->m_PositionVector.m_s - pixiePositionVector.m_s;
			dt = waypoint->m_PositionVector.m_t - pixiePositionVector.m_t;
			UsGetV4(chaseMovingObject->GetHeadingVector(), headingX);
			UsGetV4(chaseMovingObject->GetHeadingVector(), headingZ);
			if (!MicroInCone(headingX[0], headingZ[2], ds, dt, scale)) break;
		}
	}
	m_goalState.operator=(*MicroValue(macroPath));
	theAISearchAStar.SetTwinStartAndGoalStates(m_startStateA, m_startStateB, m_goalState, m_goalState);
	m_bNewSearchStarted = true;
	return result;
}

// 0x127340 AISearchMicroPathFinderClass::UpdatePath
bool AISearchMicroPathFinderClass::UpdatePath(struct AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &theCurrentMicroPath, struct AIVector2FloatClass &targetPositionVector, uint8 targetHeight, MAreal targetHeading, bool targetSet) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector2FloatClass startPosition;
	// struct AIVector2FloatClass endPosition;
	// MAreal A;
	// MAreal B;
	// MAreal C;
	// MAreal startToEndDistSquared;
	// MAreal recipStartToEndDistSquared;
	// MAreal maxBend;
	// MAreal minBend;
	// struct AISearchPathFinderStateClass temp;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_node_pointers *new_node;
	// struct AISearchPathFinderStateClass *currentSolutionStatePtr;
	// MAreal totalBendyness;
	// MAreal alpha;
	// MAreal distanceSquaredFromLine;
	// MAreal newBendValue;
	// MAreal inRouteBendyness;
	// struct AIVector2FloatClass &rhs;
	// struct AISearchPathFinderStateClass &stateToAppend;
	// struct AISearchPathFinderStateClass &val;
	MicroPath &path = theCurrentMicroPath;
	if (m_bNewSearchStarted) {
		eSearchStatus status = PerformNStepSearch(0x15);
		searchStatus = status;
		bool accept;
		if (status == 3) {
			accept = false;
		} else if (status != 2) {
			accept = true;
		} else {
			accept = !(theAISearchAStar.m_iSteps < 200);
		}
		if (accept) {
			searchStatus = AcceptBestSoFar(reverseOnly || forwardOnly);
		}
		if (searchStatus == 3) {
			CopySolutionPathFullToExternalPathClass(path);
			if ((int32)MicroSize(path) < 6) {
				path.m_bRouteIsStraight = false;
				path.m_rRouteBendyness = 0.0f;
			} else {
				struct AISearchPathFinderStateClass &startState = static_cast<MicroNode *>(path.m_theRoute.m_end.next)->value;
				struct AISearchPathFinderStateClass &endState = static_cast<MicroNode *>(path.m_theRoute.m_end.prev)->value;
				struct AIVector2FloatClass startPosition = startState.m_PositionVector;
				struct AIVector2FloatClass endPosition = endState.m_PositionVector;
				// line through start and end: A*s + B*t + C = 0
				float B = startPosition.m_s - endPosition.m_s;
				float A = endPosition.m_t - startPosition.m_t;
				float C = endPosition.m_s * startPosition.m_t - endPosition.m_t * startPosition.m_s;
				float startToEndDistSquared = A * A + B * B;
				float recipStartToEndDistSquared = 1.0f / startToEndDistSquared;
				if (startToEndDistSquared < BITCAST(float, 0x425c0000u)) {   // 55
					// short path: keep only the end state
					struct AISearchPathFinderStateClass endCopy;
					struct AIVector2FloatClass &endPos = endState.GetPositionVector();
					endCopy.m_PositionVector.m_s = endPos.m_s;
					endCopy.m_PositionVector.m_t = endPos.m_t;
					endCopy.m_CellMapCoords = endState.GetCellMapCoords();
					endCopy.m_uiRegionIndex = endState.GetRegionIndex();
					endCopy.m_uiHeightLevel = endState.GetHeightLevel();
					endCopy.m_uiHeadingDirection = endState.GetHeadingDirection();
					endCopy.m_iParentTurning = endState.GetParentTurning();
					endCopy.m_ui8PortalIndex = endState.GetPortalIndex();
					// clear(): pop_back size times
					uint32 count = MicroSize(path);
					for (uint32 n = count - 1; n != 0xffffffffu; n--) {
						struct fixed_list_node_pointers *node = path.m_theRoute.m_end.prev;
						struct fixed_list_node_pointers *newBack = node->prev;
						node->prev = path.m_theRoute.m_allocator.m_next_free;
						path.m_theRoute.m_allocator.m_next_free = node;
						path.m_theRoute.m_allocator.m_num_freed = (uint32)(path.m_theRoute.m_allocator.m_num_freed + 1);
						path.m_theRoute.m_allocator.m_size = (uint32)(path.m_theRoute.m_allocator.m_size - 1);
						newBack->next = &path.m_theRoute.m_end;
						path.m_theRoute.m_end.prev = newBack;
					}
					// push_front(endCopy)
					struct fixed_list_node_pointers *node = path.m_theRoute.m_allocator.allocate(endCopy);
					node->prev = &path.m_theRoute.m_end;
					node->next = path.m_theRoute.m_end.next;
					path.m_theRoute.m_end.next->prev = node;
					path.m_theRoute.m_end.next = node;
					if (MicroSize(path) == 1) {
						path.m_pRouteCurrentState.debug.ptr = node;
					}
					path.m_bRouteIsStraight = false;
					path.m_rRouteBendyness = 0.0f;
				} else {
					// signed squared distance of every state from the line: the spread is the bendyness
					if (MicroSize(path) != 0) {
						path.m_pRouteCurrentState.debug.ptr = path.m_theRoute.m_end.next;
					}
					MAreal maxBend = 0.0f;
					MAreal minBend = 0.0f;
					struct AISearchPathFinderStateClass *state = MicroNextCurrent(path);
					path.m_bRouteIsStraight = true;
					while (state != nullptr) {
						float d = A * state->m_PositionVector.m_s + B * state->m_PositionVector.m_t;
						d = d + C;
						float bend = d * d / startToEndDistSquared;
						if (d < 0.0f) bend = -bend;
						bend = bend * recipStartToEndDistSquared;
						if (maxBend < bend) maxBend = bend;
						if (bend < minBend) minBend = bend;
						state = MicroNextCurrent(path);
					}
					float spread = maxBend - minBend;
					if (BITCAST(float, 0x3d23d70au) < spread) {   // 0.04
						path.m_bRouteIsStraight = false;
					}
					path.m_rRouteBendyness = spread;
				}
			}
			if (MicroSize(path) != 0) {
				path.m_pRouteCurrentState.debug.ptr = path.m_theRoute.m_end.next;
			}
			theAISearchAStar.FreeAllNodes();
			m_bNewSearchStarted = false;
			return true;
		}
	}
	// no finished search: extend the path towards a target that moved a little
	if (!targetSet) return false;
	if (MicroSize(path) == 0) return false;
	struct AISearchPathFinderStateClass &lastState = static_cast<MicroNode *>(path.m_theRoute.m_end.prev)->value;
	float dt = lastState.m_PositionVector.m_t - targetPositionVector.m_t;
	float ds = lastState.m_PositionVector.m_s - targetPositionVector.m_s;
	float distSquared = ds * ds + dt * dt;
	if (!(BITCAST(float, 0x403851ecu) < distSquared)) return false;   // 2.88
	if (!(distSquared < BITCAST(float, 0x4195c28fu))) return false;   // 18.72
	struct AIVector2FloatClass target;
	target.m_s = targetPositionVector.m_s;
	target.m_t = targetPositionVector.m_t;
	GenerateGoalState(target, targetHeight, targetHeading);
	if (MicroSize(path) < 200) {
		struct fixed_list_node_pointers *node = path.m_theRoute.m_allocator.allocate(m_goalState);
		struct fixed_list_node_pointers *oldBack = path.m_theRoute.m_end.prev;
		node->next = &path.m_theRoute.m_end;
		node->prev = oldBack;
		path.m_theRoute.m_end.prev->next = node;
		path.m_theRoute.m_end.prev = node;
		if (MicroSize(path) == 1) {
			path.m_pRouteCurrentState.debug.ptr = path.m_theRoute.m_end.next;
		}
	}
	return false;
}

// Inlined region search of GenerateTwinStartStates/GenerateGoalState: try the hint region, then every region
// from 9 down to 0. Returns the region the position fell in (writes its aligned position / coords), or -1.
static int MicroFindRegion(struct AISearchPathFinderCellMapClass *cellMap, uint32 hint, struct AIVector2FloatClass &position,
                           AIVector2U32Class &coords, bool &searched) {
	searched = false;
	if (cellMap->GetCellMapRegionArray()[hint].GetCellMapCoordsFromPositionVector(position, coords)) return (int)hint;
	searched = true;
	for (int regionIndex = 9; regionIndex != -1; regionIndex--) {
		if (cellMap->GetCellMapRegionArray()[regionIndex].GetCellMapCoordsFromPositionVector(position, coords)) return regionIndex;
	}
	return -1;
}

// The state built on the stack from a region hit (the inlined AISearchPathFinderStateClass constructor).
static void MicroStoreState(struct AISearchPathFinderCellMapClass *cellMap, int regionIndex, AIVector2U32Class &coords,
                            struct AIVector2FloatClass &aligned, uint8 height, uint8 heading, struct AISearchPathFinderStateClass &target) {
	cellMap->GetCellMapRegionArray()[regionIndex].GetPositionVectorFromCellMapCoords(coords, aligned);
	int region = cellMap->GetCellMapRegionArray()[regionIndex].GetRegionIndex();
	struct AISearchPathFinderStateClass state;
	state.m_PositionVector.m_s = aligned.m_s;
	state.m_PositionVector.m_t = aligned.m_t;
	state.m_CellMapCoords.m_s = coords.m_s;
	state.m_CellMapCoords.m_t = coords.m_t;
	state.m_uiRegionIndex = region;
	state.m_uiHeightLevel = height;
	state.m_uiHeadingDirection = heading;
	state.m_iParentTurning = 0;
	state.m_ui8PortalIndex = 0xff;
	target.operator=(state);
}

// 0x1277c8 AISearchMicroPathFinderClass::GenerateTwinStartStates
void AISearchMicroPathFinderClass::GenerateTwinStartStates(struct AIVector2FloatClass startPositionVector, uint8 startHeight, MAreal startHeading, MAreal startSpeed) {
	// locals in the PS2 build (incl. inlined callees):
	// AIVector2U32Class startCellMapCoords;
	// struct AIVector2FloatClass startAlignedPositionVector;
	// struct AIVector2FloatClass startFacingUnitVect;
	// MAreal startOffset;
	// struct AIVector2FloatClass startAPositionVector;
	// struct AIVector2FloatClass startBPositionVector;
	// uint8 startHeadingIndexA;
	// uint8 startHeadingIndexB;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// uint8 inHeightLevel;
	// uint8 inHeadingDirection;
	// uint8 i;
	// int i;
	AIVector2U32Class coords;
	coords.m_s = 0;
	coords.m_t = 0;
	struct AIVector2FloatClass aligned;
	aligned.m_s = 0.0f;
	aligned.m_t = 0.0f;
	float headingSin = vu0_sin(startHeading);
	float headingCos = vu0_cos(startHeading);
	// 4.8 - |speed| * 0.33, not below 0 (the asm compares with the zeroed aligned.m_s)
	float offsetDistance = BITCAST(float, 0x4099999au) - fabsf(startSpeed) * BITCAST(float, 0x3ea8f5c3u);
	if (offsetDistance < aligned.m_s) offsetDistance = aligned.m_s;
	float offsetT = headingCos * offsetDistance;
	float offsetS = headingSin * offsetDistance;
	struct AIVector2FloatClass startPositionA;
	startPositionA.m_s = startPositionVector.m_s + offsetS;
	startPositionA.m_t = startPositionVector.m_t + offsetT;
	struct AIVector2FloatClass startPositionB;
	startPositionB.m_s = startPositionVector.m_s - offsetS;
	startPositionB.m_t = startPositionVector.m_t - offsetT;
	uint8 headingIndexA = m_pAISearchPathFinderCellMap->GetHeadingIndexFromHeadingAngle(startHeading);
	uint8 headingIndexB = (uint8)(((int)headingIndexA + 3) % 6);
	bool searched;
	int regionA = MicroFindRegion(m_pAISearchPathFinderCellMap, m_uiStartStateArrayIndexHint, startPositionA, coords, searched);
	if (regionA >= 0) {
		MicroStoreState(m_pAISearchPathFinderCellMap, regionA, coords, aligned, startHeight, headingIndexA, m_startStateA);
		if (searched) m_uiStartStateArrayIndexHint = (uint8)regionA;
	}
	// state B: same search from the (possibly updated) hint, but it never stores a new hint
	int regionB = MicroFindRegion(m_pAISearchPathFinderCellMap, m_uiStartStateArrayIndexHint, startPositionB, coords, searched);
	if (regionB >= 0) {
		MicroStoreState(m_pAISearchPathFinderCellMap, regionB, coords, aligned, startHeight, headingIndexB, m_startStateB);
	}
	if (BITCAST(float, 0x41200000u) < startSpeed || forwardOnly) {
		m_startStateB.operator=(m_startStateA);
	} else if (reverseOnly) {
		m_startStateA.operator=(m_startStateB);
	}
}

// 0x127bc8 AISearchMicroPathFinderClass::GenerateGoalState
void AISearchMicroPathFinderClass::GenerateGoalState(struct AIVector2FloatClass goalPositionVector, uint8 goalHeight, MAreal goalHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// AIVector2U32Class goalCellMapCoords;
	// struct AIVector2FloatClass goalAlignedPositionVector;
	// uint8 goalHeadingIndex;
	// uint8 inHeightLevel;
	// uint8 inHeadingDirection;
	// uint8 i;
	AIVector2U32Class goalCellMapCoords;
	goalCellMapCoords.m_s = 0;
	goalCellMapCoords.m_t = 0;
	struct AIVector2FloatClass goalAlignedPositionVector;
	goalAlignedPositionVector.m_s = 0.0f;
	goalAlignedPositionVector.m_t = 0.0f;
	uint8 headingIndex = m_pAISearchPathFinderCellMap->GetHeadingIndexFromHeadingAngle(goalHeading);
	uint32 regionIndex = m_uiGoalStateArrayIndexHint;
	bool searched = false;
	if (!m_pAISearchPathFinderCellMap->GetCellMapRegionArray()[m_uiGoalStateArrayIndexHint].GetCellMapCoordsFromPositionVector(goalPositionVector, goalCellMapCoords)) {
		// the hint region misses: try every region from 9 down to 0
		searched = true;
		regionIndex = 9;
		for (;;) {
			if (m_pAISearchPathFinderCellMap->GetCellMapRegionArray()[regionIndex].GetCellMapCoordsFromPositionVector(goalPositionVector, goalCellMapCoords)) break;
			regionIndex = (regionIndex - 1) & 0xff;
			if (regionIndex == 0xff) return;
		}
	}
	m_pAISearchPathFinderCellMap->GetCellMapRegionArray()[regionIndex].GetPositionVectorFromCellMapCoords(goalCellMapCoords, goalAlignedPositionVector);
	int region = m_pAISearchPathFinderCellMap->GetCellMapRegionArray()[regionIndex].GetRegionIndex();
	struct AISearchPathFinderStateClass goalState;
	goalState.m_PositionVector.m_s = goalAlignedPositionVector.m_s;
	goalState.m_PositionVector.m_t = goalAlignedPositionVector.m_t;
	goalState.m_CellMapCoords.m_s = goalCellMapCoords.m_s;
	goalState.m_CellMapCoords.m_t = goalCellMapCoords.m_t;
	goalState.m_uiRegionIndex = region;
	goalState.m_uiHeightLevel = goalHeight;
	goalState.m_uiHeadingDirection = headingIndex;
	goalState.m_ui8PortalIndex = 0xff;
	goalState.m_iParentTurning = 0;
	m_goalState.operator=(goalState);
	if (searched) {
		m_uiGoalStateArrayIndexHint = (uint8)regionIndex;   // only the search path stores the new hint
	}
}

// 0x127d98 AISearchMicroPathFinderClass::CopySolutionPathFullToExternalPathClass
void AISearchMicroPathFinderClass::CopySolutionPathFullToExternalPathClass(struct AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &theCurrentMicroPath) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AISearchPathFinderStateClass *temp;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct AISearchPathFinderStateClass &stateToAppend;
	// struct AISearchPathFinderStateClass &val;
	// struct fixed_list_node_pointers *new_node;
	auto *theCurrentMicroPath__p = &theCurrentMicroPath;
  fixed_list_node_pointers *pfVar1;
  size_t sVar2;
  uint uVar3;
  fixed_list_node_pointers *pfVar4;
  Node *pNVar5;
  int iVar6;
  AISearchPathFinderStateClass *val;
  
  iVar6 = (theCurrentMicroPath__p->m_theRoute).m_allocator.m_size - 1;
  if (iVar6 != -1) {
    do {
      pfVar1 = (theCurrentMicroPath__p->m_theRoute).m_end.prev;
      iVar6 = iVar6 + -1;
      pfVar4 = pfVar1->prev;
      pfVar1->prev = (theCurrentMicroPath__p->m_theRoute).m_allocator.m_next_free;
      (theCurrentMicroPath__p->m_theRoute).m_allocator.m_next_free = pfVar1;
      sVar2 = (theCurrentMicroPath__p->m_theRoute).m_allocator.m_size;
      (theCurrentMicroPath__p->m_theRoute).m_allocator.m_num_freed =
           (theCurrentMicroPath__p->m_theRoute).m_allocator.m_num_freed + 1;
      (theCurrentMicroPath__p->m_theRoute).m_allocator.m_size = sVar2 - 1;
      pfVar4->next = &(theCurrentMicroPath__p->m_theRoute).m_end;
      (theCurrentMicroPath__p->m_theRoute).m_end.prev = pfVar4;
    } while (iVar6 != -1);
  }
  pNVar5 = (this->theAISearchAStar).m_pStartA;
                    /* inlined from AI/NewCopCarAI/AISearchAStar/AISearchAStar.h */
  val = (AISearchPathFinderStateClass *)0x0;
  if (pNVar5 != (Node *)0x0) {
    val = &pNVar5->m_StateRep;
  }
                    /* end of inlined section */
  (this->theAISearchAStar).m_pCurrentSolutionNode = pNVar5;
  if (val == (AISearchPathFinderStateClass *)0x0) {
    return;
  }
  uVar3 = (theCurrentMicroPath__p->m_theRoute).m_allocator.m_size;
  do {
    if (uVar3 < 200) {
      pfVar4 = ((fuz__fixed_node_allocator_AISearchPathFinderStateClass__200__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_ *)((fuz__fixed_node_allocator_AISearchPathFinderStateClass__200__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_ *)theCurrentMicroPath__p))->fuz__fixed_node_allocator_AISearchPathFinderStateClass__200__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(*(val));
      pfVar1 = (theCurrentMicroPath__p->m_theRoute).m_end.prev;
      pfVar4->next = &(theCurrentMicroPath__p->m_theRoute).m_end;
      pfVar4->prev = pfVar1;
      ((theCurrentMicroPath__p->m_theRoute).m_end.prev)->next = pfVar4;
      (theCurrentMicroPath__p->m_theRoute).m_end.prev = pfVar4;
      if ((theCurrentMicroPath__p->m_theRoute).m_allocator.m_size == 1) {
        (theCurrentMicroPath__p->m_pRouteCurrentState).debug.ptr =
             (theCurrentMicroPath__p->m_theRoute).m_end.next;
        pNVar5 = (this->theAISearchAStar).m_pCurrentSolutionNode;
      }
      else {
        pNVar5 = (this->theAISearchAStar).m_pCurrentSolutionNode;
      }
    }
    else {
      pNVar5 = (this->theAISearchAStar).m_pCurrentSolutionNode;
    }
    if (pNVar5 == (Node *)0x0) {
LAB_00127e9c:
      val = (AISearchPathFinderStateClass *)0x0;
    }
    else {
      pNVar5 = ((this->theAISearchAStar).m_pCurrentSolutionNode)->m_pChild;
      val = &pNVar5->m_StateRep;
      if (pNVar5 == (Node *)0x0) goto LAB_00127e9c;
      (this->theAISearchAStar).m_pCurrentSolutionNode = pNVar5;
    }
    if (val == (AISearchPathFinderStateClass *)0x0) {
      return;
    }
    uVar3 = (theCurrentMicroPath__p->m_theRoute).m_allocator.m_size;
  } while( true );
}

// ---- GetNearestCivCarsToStartPosition helpers ----
static void NcGetV4(const struct MAv4 &v, float out[4]) { memcpy(out, &v.m_Vector, sizeof(float) * 4); }
// VU0 dot product: lane products summed ((x + y) + z) + w
static float NcDot4(const float a[4], const float b[4]) {
	float p[4] = {a[0] * b[0], a[1] * b[1], a[2] * b[2], a[3] * b[3]};
	return ((p[0] + p[1]) + p[2]) + p[3];
}
// dot((chasePos - pos), chaseVel): positive = the object is behind the chase car
static float NcBehind(const float chasePos[4], const float chaseVel[4], const float pos[4]) {
	float d[4] = {chasePos[0] - pos[0], chasePos[1] - pos[1], chasePos[2] - pos[2], chasePos[3] - pos[3]};
	return NcDot4(d, chaseVel);
}
static void NcPushBlockage(AISearchMicroPathFinderClass *self, const struct sTemporaryBlockage &blockage) {
	uint32 size = (uint32)self->m_NearestCivTemporaryBlockages.m_size;
	memcpy(&self->m_NearestCivTemporaryBlockages.m_array[size], &blockage, sizeof blockage);
	self->m_NearestCivTemporaryBlockages.m_size = size + 1;
}
// a moving object's position / velocity / heading (x, z lanes) and size into a blockage
static void NcFillBlockage(struct sTemporaryBlockage &blockage, const struct IMovingObject *object, const float pos[4],
                           const float vel[4], const float hdg[4], uint8 height) {
	struct IMovingObject *mo = const_cast<struct IMovingObject *>(object);
	blockage.v2Position.m_s = pos[0];
	blockage.v2Position.m_t = pos[2];
	blockage.v2Velocity.m_s = vel[0];
	blockage.v2Velocity.m_t = vel[2];
	blockage.v2Heading.m_s = hdg[0];
	blockage.v2Heading.m_t = hdg[2];
	blockage.rSpeed = mo->GetSpeed();
	blockage.uiHeightLevel = height;
	blockage.rWidth = mo->movingObjectWidth();
	blockage.rLength = mo->movingObjectLength();
}

// 0x127ed0 AISearchMicroPathFinderClass::GetNearestCivCarsToStartPosition
void AISearchMicroPathFinderClass::GetNearestCivCarsToStartPosition(struct AIVector3FloatClass &positionToCheck, uint8 HeightLevelToCheck, struct CAutoPtr_const_IVehicle_int_ chaseCarVehiclePtr, struct CAutoPtr_const_IVehicle_int_ targetCarVehiclePtr, bool isRaceAI) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_IMovingObject_int_ movingObjectAutoPtrArray[64];
	// struct CAutoPtr_const_IMovingObject_int_ characterMovingObjectAutoPtrArray[64];
	// bool typesToConsiderArray[4];
	// uint32 numberOfVehicleMovingObjectsInCylinder;
	// uint32 numberOfCharacterMovingObjectsInCylinder;
	// struct sTemporaryBlockage tempTemporaryBlockage;
	// struct MAv4 chaseCarPos3D;
	// struct MAv4 chaseCarVel3D;
	// struct MAv4 chaseCarHeading3D;
	// size_t size;
	// uint128_t t1;
	// uint128_t t2;
	// float s;
	// float t;
	// size_t index;
	// unsigned int vehicleMovingObjectInCylinderIndex;
	// struct MAv4 tempPos3D;
	// struct MAv4 tempVel3D;
	// struct MAv4 tempHdg3D;
	// MAreal result;
	// unsigned int characterMovingObjectInCylinderIndex;
	// struct IMovingObject *p;
	// fixed_vector::clear (trivial destructors)
	m_NearestCivTemporaryBlockages.m_size = 0;
	if (!AISearchMicroPathFinderClass__GetNearestCivCarsToStartPosition__movingObjectAutoPtrArray__guard) {
		AISearchMicroPathFinderClass__GetNearestCivCarsToStartPosition__movingObjectAutoPtrArray__guard = 1;   // trivial CAutoPtr constructors
	}
	if (!AISearchMicroPathFinderClass__GetNearestCivCarsToStartPosition__characterMovingObjectAutoPtrArray__guard) {
		AISearchMicroPathFinderClass__GetNearestCivCarsToStartPosition__characterMovingObjectAutoPtrArray__guard = 1;
	}
	struct CAutoPtr_const_IMovingObject_int_ *movingObjectAutoPtrArray = AISearchMicroPathFinderClass__GetNearestCivCarsToStartPosition__movingObjectAutoPtrArray;
	struct CAutoPtr_const_IMovingObject_int_ *characterMovingObjectAutoPtrArray = AISearchMicroPathFinderClass__GetNearestCivCarsToStartPosition__characterMovingObjectAutoPtrArray;
	struct MAv4 position;
	float positionLanes[4] = {positionToCheck.m_x, positionToCheck.m_y, positionToCheck.m_z, 1.0f};
	memcpy(&position.m_Vector, positionLanes, sizeof positionLanes);
	bool typesToConsiderArray[4];
	memset(typesToConsiderArray, 0, 4);
	struct MovingObjectManagerClass *movingObjectManager = (struct MovingObjectManagerClass *)_7hamster_g_aSingletons[ESingletonType_movingObjectManager];
	typesToConsiderArray[2] = true;
	uint32 numberOfVehicleMovingObjectsInCylinder = movingObjectManager->inCylinder(position, 900.0f, 8.0f, typesToConsiderArray, movingObjectAutoPtrArray, 0x40);
	movingObjectManager = (struct MovingObjectManagerClass *)_7hamster_g_aSingletons[ESingletonType_movingObjectManager];
	typesToConsiderArray[1] = true;
	typesToConsiderArray[2] = false;
	uint32 numberOfCharacterMovingObjectsInCylinder = movingObjectManager->inCylinder(position, 900.0f, 8.0f, typesToConsiderArray, characterMovingObjectAutoPtrArray, 0x40);

	// the chase car itself is the first blockage
	struct sTemporaryBlockage tempTemporaryBlockage;
	memset(&tempTemporaryBlockage, 0, sizeof tempTemporaryBlockage);   // PS2: rRadiusSquared is never written (stack contents)
	struct IVehicle *chaseCar = chaseCarVehiclePtr.m_pPointer;
	struct IMovingObject *chaseMovingObject = chaseCar;
	float chaseCarPos3D[4], chaseCarVel3D[4], chaseCarHeading3D[4];
	NcGetV4(chaseMovingObject->GetPosition(), chaseCarPos3D);
	NcGetV4(chaseMovingObject->GetVelocity(), chaseCarVel3D);
	NcGetV4(chaseMovingObject->GetHeadingVector(), chaseCarHeading3D);
	NcFillBlockage(tempTemporaryBlockage, chaseMovingObject, chaseCarPos3D, chaseCarVel3D, chaseCarHeading3D, HeightLevelToCheck);
	NcPushBlockage(this, tempTemporaryBlockage);

	const struct IMovingObject *chaseObject = chaseCar;                          // null stays null
	const struct IMovingObject *targetObject = targetCarVehiclePtr.m_pPointer;
	if (numberOfVehicleMovingObjectsInCylinder != 0 && (uint32)m_NearestCivTemporaryBlockages.m_size < 32) {
		uint32 vehicleMovingObjectInCylinderIndex = 0;
		for (;;) {
			const struct IMovingObject *object = movingObjectAutoPtrArray[vehicleMovingObjectInCylinderIndex].m_pPointer;
			if (object != chaseObject && object != targetObject) {
				struct IMovingObject *p = const_cast<struct IMovingObject *>(object);
				float tempPos3D[4], tempVel3D[4], tempHdg3D[4];
				NcGetV4(p->GetPosition(), tempPos3D);
				NcGetV4(p->GetVelocity(), tempVel3D);
				NcGetV4(p->GetHeadingVector(), tempHdg3D);
				bool skip = false;
				if (10.0f < chaseMovingObject->GetSpeed()) {
					if (0.0f < NcBehind(chaseCarPos3D, chaseCarVel3D, tempPos3D)) skip = true;
				}
				if (!skip && isRaceAI) {
					float result = NcDot4(chaseCarVel3D, tempVel3D) / NcDot4(chaseCarVel3D, chaseCarVel3D);
					if (0.5f <= result) skip = true;   // going the same way as the chase car
				}
				if (!skip) {
					NcFillBlockage(tempTemporaryBlockage, p, tempPos3D, tempVel3D, tempHdg3D, HeightLevelToCheck);
					NcPushBlockage(this, tempTemporaryBlockage);
				}
			}
			vehicleMovingObjectInCylinderIndex++;
			if (!(vehicleMovingObjectInCylinderIndex < numberOfVehicleMovingObjectsInCylinder)) break;
			if (!((uint32)m_NearestCivTemporaryBlockages.m_size < 32)) break;
		}
	}
	if (numberOfCharacterMovingObjectsInCylinder != 0 && (uint32)m_NearestCivTemporaryBlockages.m_size < 32) {
		uint32 characterMovingObjectInCylinderIndex = 0;
		for (;;) {
			struct IMovingObject *p = const_cast<struct IMovingObject *>(characterMovingObjectAutoPtrArray[characterMovingObjectInCylinderIndex].m_pPointer);
			struct ICharacter *character = static_cast<struct ICharacter *>(p);   // IMovingObject is ICharacter's first base
			if (character->GetRole() == (ECharacterRoles)1 && character->GetVehicle__c().m_pPointer != chaseCar) {
				float tempPos3D[4], tempVel3D[4], tempHdg3D[4];
				NcGetV4(p->GetPosition(), tempPos3D);
				NcGetV4(p->GetVelocity(), tempVel3D);
				NcGetV4(p->GetHeadingVector(), tempHdg3D);
				bool skip = false;
				if (10.0f < chaseMovingObject->GetSpeed()) {
					if (0.0f < NcBehind(chaseCarPos3D, chaseCarVel3D, tempPos3D)) skip = true;
				}
				if (!skip) {
					NcFillBlockage(tempTemporaryBlockage, p, tempPos3D, tempVel3D, tempHdg3D, HeightLevelToCheck);
					NcPushBlockage(this, tempTemporaryBlockage);
				}
			}
			characterMovingObjectInCylinderIndex++;
			if (!(characterMovingObjectInCylinderIndex < numberOfCharacterMovingObjectsInCylinder)) break;
			if (!((uint32)m_NearestCivTemporaryBlockages.m_size < 32)) break;
		}
	}
}

// 0x1287f8 AISearchMicroPathFinderClass::UpdateTemporaryBlockagesPositions
void AISearchMicroPathFinderClass::UpdateTemporaryBlockagesPositions() {
	// locals in the PS2 build (incl. inlined callees):
	// struct sTemporaryBlockage *iter;
	// size_t index;
	// advance every blockage but the first one by 1/120 s of its velocity
	uint32 size = (uint32)m_NearestCivTemporaryBlockages.m_size;
	if (size == 0) return;
	const float dt = BITCAST(float, 0x3c088889u);   // 0.008333334f
	for (uint32 index = 1; index != (uint32)m_NearestCivTemporaryBlockages.m_size; index++) {
		struct sTemporaryBlockage &iter = m_NearestCivTemporaryBlockages.m_array[index];
		float dx = iter.v2Velocity.m_s * dt;
		float dy = iter.v2Velocity.m_t * dt;
		iter.v2Position.m_s = iter.v2Position.m_s + dx;
		iter.v2Position.m_t = iter.v2Position.m_t + dy;
	}
}

// 0x1289a0 AISearchMicroPathFinderClass::Initialise
void AISearchMicroPathFinderClass::Initialise(struct AISearchPathFinderCellMapClass &theCellMapIn, struct FixedSizeAllocator_AISearchAStarClass_AISearchPathFinderCellMapClass_AISearchPathFinderStateClass___Node_ &PathFinderMemIn) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AISearchPathFinderCellMapClass &theMapIn;
  (this->theAISearchAStar).m_Map = (&theCellMapIn);
  (this->theAISearchAStar).m_eStatus = SEARCH_STATUS_INITIALISED;
  (this->theAISearchAStar).m_pFixedSizeAllocator = (&PathFinderMemIn);
                    /* end of inlined section */
  this->m_pAISearchPathFinderCellMap = (&theCellMapIn);
  return;
}

// 0x1289c0 AISearchMicroPathFinderClass::PerformNStepSearch
eSearchStatus AISearchMicroPathFinderClass::PerformNStepSearch(unsigned short steps) {
	m_pAISearchPathFinderCellMap->SetTemporaryBlockagesListPointer(&m_NearestCivTemporaryBlockages);
	do {
		if (theAISearchAStar.SearchStep() != 2) {
			break;
		}
		steps = (unsigned short)(steps - 1);
	} while (steps != 0);
	return theAISearchAStar.m_eStatus;
}

// 0x128a30 AISearchMicroPathFinderClass::AcceptBestSoFar
eSearchStatus AISearchMicroPathFinderClass::AcceptBestSoFar(bool inFavourStart) {
	return theAISearchAStar.AcceptBestSoFar(inFavourStart);
}

// 0x128a78 AISearchMicroPathFinderClass::Cleanup
void AISearchMicroPathFinderClass::Cleanup() {
  if (this->m_bNewSearchStarted != false) {
    ((AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass_ *)(&this->theAISearchAStar))->FreeAllNodes();
    this->m_bNewSearchStarted = false;
  }
  return;
}

