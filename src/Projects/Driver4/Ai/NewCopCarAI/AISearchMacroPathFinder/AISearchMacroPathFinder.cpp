// STATUS: PORTED untested: 0x126248 0x1268c8(mocked GenerateState returns a class by value; reviewed twice by hand) fails: 0x124328 0x126728(m_HamsterRandom.m_state only: seeded from the EE COP0 Count timer, not reproducible)
// note (retest 2026-12-11, ticked per policy): random state seeded from the EE COP0 Count timer (not reproducible); remaining crashes/1-trial FAILs come from garbage inputs
// bucket: broken   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchMacroPathFinder/AISearchMacroPathFinder.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchMacroPathFinder/AISearchMacroPathFinder.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <cmath>

// 0x124328 AISearchMacroPathFinderClass::AISearchMacroPathFinderClass
AISearchMacroPathFinderClass::AISearchMacroPathFinderClass() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 t;
	// int seed;
	// int i;
	m_goalState.m_ui8PortalIndex = 0xff;
	m_startStateA.m_ui8PortalIndex = 0xff;
	m_startStateB.m_ui8PortalIndex = 0xff;
	m_pAISearchPathFinderCellMap = nullptr;
	theAISearchAStar.m_OpenList.m_size = 0;
	theAISearchAStar.m_ClosedList.m_size = 0;
	theAISearchAStar.m_Successors.m_size = 0;
	theAISearchAStar.m_Map = nullptr;
	theAISearchAStar.m_pStartA = nullptr;
	theAISearchAStar.m_pStartB = nullptr;
	theAISearchAStar.m_pGoalA = nullptr;
	theAISearchAStar.m_pGoalB = nullptr;
	theAISearchAStar.m_eStatus = (eSearchStatus)0;
	theAISearchAStar.m_pCurrentSolutionNode = nullptr;
	theAISearchAStar.m_iAllocatedNodeCount = 0;
	theAISearchAStar.m_iFreeNodeCount = 0;
	theAISearchAStar.m_pBestSoFar = nullptr;
	theAISearchAStar.m_bSearchClosedList = false;
	theAISearchAStar.m_ui8SolutionLength = 0;
	struct AISearchPathFinderStateClass *states[3] = {&m_startStateA, &m_startStateB, &m_goalState};
	for (int i = 0; i < 3; i++) {
		states[i]->m_PositionVector.m_s = 0.0f;
		states[i]->m_PositionVector.m_t = 0.0f;
		states[i]->m_CellMapCoords.m_s = 0;
		states[i]->m_CellMapCoords.m_t = 0;
	}
	m_bPathFound = false;
	m_bNewSearchStarted = false;
	searchResult = (eSearchStatus)0;
	m_uiStartStateArrayIndexHint = 0;
	m_uiGoalStateArrayIndexHint = 0;
	m_HamsterRandom.seed(0x1e22b);
	// Inlined HamsterRandomClass reseed from the EE COP0 Count register (a time-based seed: not reproducible).
	// The PS2 subtracts a start time from $s1/$v1 that this function never sets; 0 is used here.
	m_HamsterRandom.m_index = 0;
	uint32 t = AP_COP0_COUNT() - 0u;
	uint32 seed = (uint32)(int)((float)(int)t * 3.390842e-09f * 12345.0f) | 1; // 0x31690453, 0x4640e400
	for (int i = 0; i <= 16; i++) {
		m_HamsterRandom.m_state[i] = (int)seed;
		seed = seed * 0x1e0f3 + 0x23ec4e;
	}
	for (int i = 0x13; i >= 0; i--) {
		m_HamsterRandom.asInt32();
	}
}

// ---- UpdateStatus helpers (inlined fuz::fixed_list / AISearchRoutePathTemplate code in the PS2 build) ----
typedef struct fixed_node_AISearchPathFinderStateClass_fuz__fixed_list_node_pointers_ MPNode;
typedef struct fixed_node_AISearchRouteFinderStateClass_fuz__fixed_list_node_pointers_ RTNode;
typedef struct AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ MacroPath;
typedef struct AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_ RoutePath;

static void UsGetV4(const struct MAv4 &v, float out[4]) { memcpy(out, &v.m_Vector, sizeof(float) * 4); }
static struct MAv4 UsMakeV4(float x, float y, float z, float w) {
	struct MAv4 v;
	float f[4] = {x, y, z, w};
	memcpy(&v.m_Vector, f, sizeof f);
	return v;
}
// cvt.w.s: truncates, saturates out of range
static int UsCvtWS(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000u;
	return (int)f;
}
static uint32 UsSize(const RoutePath &r) { return (uint32)r.m_theRoute.m_allocator.m_size; }
static uint32 UsSize(const MacroPath &p) { return (uint32)p.m_theRoute.m_allocator.m_size; }
// current state of the route (size checked)
static struct AISearchRouteFinderStateClass *UsRouteCurrent(RoutePath &r) {
	if (UsSize(r) == 0) return nullptr;
	struct fixed_list_node_pointers *cur = r.m_pRouteCurrentState.debug.ptr;
	if (cur == &r.m_theRoute.m_end) return nullptr;
	return &static_cast<RTNode *>(cur)->value;
}
static struct AISearchRouteFinderStateClass *UsRouteBack(RoutePath &r) {
	if (UsSize(r) == 0) return nullptr;
	return &static_cast<RTNode *>(r.m_theRoute.m_end.prev)->value;
}
// step the current state towards the goal end (not past the last state)
static bool UsRouteAdvance(RoutePath &r) {
	if (UsSize(r) == 0) return false;
	struct fixed_list_node_pointers *cur = r.m_pRouteCurrentState.debug.ptr;
	if (cur == &r.m_theRoute.m_end) return false;
	if (cur == r.m_theRoute.m_end.prev) return false;
	r.m_pRouteCurrentState.debug.ptr = cur->next;
	return true;
}
// step the current state back towards the start (not before the first state)
static void UsRouteRetreat(RoutePath &r) {
	if (UsSize(r) == 0) return;
	struct fixed_list_node_pointers *cur = r.m_pRouteCurrentState.debug.ptr;
	if (cur == r.m_theRoute.m_end.next) return;
	r.m_pRouteCurrentState.debug.ptr = cur->prev;
}
static struct AISearchPathFinderStateClass *UsPathFront(MacroPath &p) {
	if (UsSize(p) == 0) return nullptr;
	return &static_cast<MPNode *>(p.m_theRoute.m_end.next)->value;
}
static struct AISearchPathFinderStateClass *UsPathBack(MacroPath &p) {
	if (UsSize(p) == 0) return nullptr;
	return &static_cast<MPNode *>(p.m_theRoute.m_end.prev)->value;
}
static struct AISearchPathFinderStateClass *UsPathCurrent(MacroPath &p) {
	if (UsSize(p) == 0) return nullptr;
	struct fixed_list_node_pointers *cur = p.m_pRouteCurrentState.debug.ptr;
	if (cur == &p.m_theRoute.m_end) return nullptr;
	return &static_cast<MPNode *>(cur)->value;
}
// fixed_list::push_back (dropped when full), plus "first state becomes the current one"
static void UsPathPushBack(MacroPath &p, struct AISearchPathFinderStateClass &val) {
	if (!(UsSize(p) < 200)) return;
	struct fixed_list_node_pointers *node = p.m_theRoute.m_allocator.allocate(val);
	struct fixed_list_node_pointers *oldBack = p.m_theRoute.m_end.prev;
	node->next = &p.m_theRoute.m_end;
	node->prev = oldBack;
	p.m_theRoute.m_end.prev->next = node;
	p.m_theRoute.m_end.prev = node;
	if (UsSize(p) == 1) {
		p.m_pRouteCurrentState.debug.ptr = p.m_theRoute.m_end.next;
	}
}
// fixed_list::clear (pop_back size times)
static void UsPathClear(MacroPath &p) {
	uint32 count = UsSize(p);
	for (uint32 i = 0; i != count; i++) {
		struct fixed_list_node_pointers *node = p.m_theRoute.m_end.prev;
		struct fixed_list_node_pointers *newBack = node->prev;
		node->prev = p.m_theRoute.m_allocator.m_next_free;
		p.m_theRoute.m_allocator.m_next_free = node;
		p.m_theRoute.m_allocator.m_num_freed = (uint32)(p.m_theRoute.m_allocator.m_num_freed + 1);
		p.m_theRoute.m_allocator.m_size = (uint32)(p.m_theRoute.m_allocator.m_size - 1);
		newBack->next = &p.m_theRoute.m_end;
		p.m_theRoute.m_end.prev = newBack;
	}
}
// same cell, height level (7 = any) and heading (6 = any)
static bool UsSameState(struct AISearchPathFinderStateClass &a, struct AISearchPathFinderStateClass &goal) {
	if (a.m_uiRegionIndex != goal.m_uiRegionIndex) return false;
	if (!(a.m_CellMapCoords.m_s == goal.m_CellMapCoords.m_s && a.m_CellMapCoords.m_t == goal.m_CellMapCoords.m_t)) return false;
	if (!(a.m_uiHeightLevel == goal.m_uiHeightLevel || a.m_uiHeightLevel == 7 || goal.m_uiHeightLevel == 7)) return false;
	if (!(a.m_uiHeadingDirection == goal.m_uiHeadingDirection || a.m_uiHeadingDirection == 6 || goal.m_uiHeadingDirection == 6)) return false;
	return true;
}
// the last normal lane in the direction of travel (the other direction if there is none)
static struct AI__Road__NormalLane__Class *UsLastLane(struct AISearchRouteFinderStateClass *state, struct AI__Road__Class *road, bool dir, bool reGetRoad) {
	unsigned int count = road->m_normalLaneArraySizeArray[dir ? 1 : 0];
	AIDirectionEnum laneDir = (AIDirectionEnum)(dir ? 1 : 0);
	if (count == 0) {
		struct AI__Road__Class *other = reGetRoad ? state->GetRoad() : road;
		laneDir = (AIDirectionEnum)(dir ? 0 : 1);
		count = other->m_normalLaneArraySizeArray[dir ? 0 : 1];
		if (count == 0) return nullptr;
	}
	return road->normalLaneArray(laneDir) + (count - 1);
}
static void UsTangent(struct AI__Road__NormalLane__Class *lane, struct AI__Road__Class *road, float t, float sign, float out[4]) {
	struct MAv4 tangent = lane ? static_cast<struct AI__Road__Lane__Class *>(lane)->tangentDirectionUnit(t) : road->tangentDirectionUnit(t);
	UsGetV4(tangent, out);
	for (int i = 0; i < 4; i++) out[i] = out[i] * sign;
}
static void UsPosition(struct AI__Road__NormalLane__Class *lane, struct AI__Road__Class *road, float t, float out[4]) {
	struct MAv4 pos = lane ? static_cast<struct AI__Road__Lane__Class *>(lane)->position(t) : road->position(t);
	UsGetV4(pos, out);
}
static struct AIVector3FloatClass UsVec3(float x, float y, float z) {
	struct AIVector3FloatClass v;
	v.m_x = x;
	v.m_y = y;
	v.m_z = z;
	return v;
}
// Crossing the junction at the current route state: waypoints a third of the way out of the end of the
// previous road and into the start of the next one. Returns the new current route state.
static struct AISearchRouteFinderStateClass *UsCrossJunction(AISearchMacroPathFinderClass *self, RoutePath &route, MacroPath &path) {
	UsRouteRetreat(route);
	struct AISearchRouteFinderStateClass *state = UsRouteCurrent(route);
	bool dir = state->GetRoadExtremity() != AIExtremityStart;
	struct AI__Road__Class *road = state->GetRoad();
	struct AI__Road__NormalLane__Class *lane = state->GetLane();
	if (lane == nullptr) lane = UsLastLane(state, road, dir, false);
	float t = state->m_rEndTime;
	float endHeadingVector[4];
	UsTangent(lane, road, t, dir ? -1.0f : 1.0f, endHeadingVector);
	float endHeading = maATan2(endHeadingVector[0], endHeadingVector[2]);
	float endPosition[4];
	UsPosition(lane, road, t, endPosition);

	UsRouteAdvance(route);
	state = UsRouteCurrent(route);
	dir = state->GetRoadExtremity() != AIExtremityStart;
	road = state->GetRoad();
	lane = state->GetLane();
	if (lane == nullptr) lane = UsLastLane(state, road, dir, false);
	t = state->m_rStartTime;
	float startHeadingVector[4];
	UsTangent(lane, road, t, dir ? -1.0f : 1.0f, startHeadingVector);
	float startHeading = maATan2(startHeadingVector[0], startHeadingVector[2]);
	float startPosition[4];
	UsPosition(lane, road, t, startPosition);

	float dx = startPosition[0] - endPosition[0];
	float dy = startPosition[1] - endPosition[1];
	float dz = startPosition[2] - endPosition[2];
	float distSquared = dx * dx + dy * dy + dz * dz;
	if (400.0f < distSquared) {
		float third = sqrtf(distSquared) * 0.33333334f; // 0x3eaaaaab
		self->GenerateGoalState(UsVec3(endPosition[0] + endHeadingVector[0] * third, endPosition[1] + endHeadingVector[1] * third,
		    endPosition[2] + endHeadingVector[2] * third), 7, endHeading);
		UsPathPushBack(path, self->m_goalState);
		self->GenerateGoalState(UsVec3(startPosition[0] - startHeadingVector[0] * third, startPosition[1] - startHeadingVector[1] * third,
		    startPosition[2] - startHeadingVector[2] * third), 7, startHeading);
		UsPathPushBack(path, self->m_goalState);
	}
	return state;
}
// one goal waypoint per step along the lane, count + 1 of them
static void UsWalkLane(AISearchMacroPathFinderClass *self, MacroPath &path, struct AI__Road__NormalLane__Class *lane, struct AI__Road__Class *road,
    float t, float step, float sign, uint32 count) {
	uint32 i = 0;
	do {
		float headingVector[4];
		UsTangent(lane, road, t, sign, headingVector);
		float heading = maATan2(headingVector[0], headingVector[2]);
		float position[4];
		UsPosition(lane, road, t, position);
		self->GenerateGoalState(UsVec3(position[0], position[1], position[2]), 7, heading);
		UsPathPushBack(path, self->m_goalState);
		i++;
		t = t + step;
	} while (!(count < i));
}

// 0x1244a0 AISearchMacroPathFinderClass::UpdateStatus
void AISearchMacroPathFinderClass::UpdateStatus(struct AISearchPathFinderStateClass &theCurrentCopCellMapState, struct AIVector3FloatClass &v3VehiclePositionVector, MAreal vehicleHeading, MAreal vehicleSpeed, struct AIVector3FloatClass &v3TargetPositionVector, uint8 targetHeight, MAreal targetHeading, struct AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_ &theCurrentRoute, struct AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &theCurrentMacroWaypointPath, bool targetSet, bool isRaceAI) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector2FloatClass v2VehiclePositionVector;
	// struct AIVector2FloatClass v2TargetPositionVector;
	// struct AISearchRouteFinderStateClass *currentRouteState;
	// AIDirectionEnum directionOfTravel;
	// struct AI__Road__Class *roadToUse;
	// struct AI__Road__NormalLane__Class *laneToUse;
	// unsigned char numberOfNormalLanesInDirectionOfTravel;
	// MAreal currentRoadEndTime;
	// MAreal currentRoadStartTime;
	// bool moveSuccess;
	// MAreal vehiclePositionToNearestRoadDistanceSquared;
	// struct MAv4 vehiclePositionSnappedToNearestRoad;
	// MAreal parameterOfVehiclePositionSnappedToNearestRoad;
	// bool junctionCrossing;
	// struct AIVector3FloatClass &rhs;
	// struct MAv4 pixiesPositionSnappedToNearestRoad;
	// MAreal dontCareAboutDistSquared;
	// struct MAv4 temp3DPosVect;
	// struct AIVector3FloatClass targetPositionVector;
	// uint128_t t1;
	// uint128_t t2;
	// AIDirectionEnum direction;
	// MAreal result;
	// struct AISearchPathFinderStateClass &rhs;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_node_pointers *new_node;
	// struct AISearchPathFinderStateClass start;
	// MAreal inStartTime;
	// MAreal multiplier;
	// MAreal nearestRoadToTargetDistSquared;
	// struct MAv4 positionOnNearestRoadToTarget;
	// MAreal parameterOnNearestRoadToTarget;
	// MAreal parameterOffset;
	// MAreal endParameter;
	// MAreal newRoadParameterLength;
	// MAreal newRoadLength;
	// struct MAv4 tempDirVect;
	// struct AIVector3FloatClass endOfCurrentRoadHeadingVector;
	// MAreal endOfCurrentRoadHeadingAngle;
	// struct AIVector3FloatClass endOfCurrentRoadPosition;
	// struct AIVector3FloatClass startOfNextRoadHeadingVector;
	// MAreal startOfNextRoadHeadingAngle;
	// struct AIVector3FloatClass startOfNextRoadPosition;
	// struct AIVector3FloatClass crossJunctionVector;
	// MAreal dummy;
	// struct MAv4 &rhs;
	// MAreal x;
	// MAreal step;
	// MAreal currentWaypointTime;
	// uint32 stepCount;
	// MAreal waypointHeading;
	// struct AIVector3FloatClass waypointPositionVector;
	// MAreal s;
	// struct AIVector3FloatClass startOfNexRoadPosition;
	// bool continueRollBack;
	// uint8 goalStateHeadingDirection;
	// struct AIVector2FloatClass waypointHeadingVector;
	// struct AIVector2FloatClass waypointToTargetHeadingVector;
	MacroPath &path = theCurrentMacroWaypointPath;
	RoutePath &route = theCurrentRoute;
	float vehicleX = v3VehiclePositionVector.m_x;
	float vehicleZ = v3VehiclePositionVector.m_z;
	float targetX = v3TargetPositionVector.m_x;
	float targetZ = v3TargetPositionVector.m_z;
	if (UsSize(route) == 0) return;

	// the current route state (no size check here in the original)
	struct AISearchRouteFinderStateClass *currentRouteState = nullptr;
	if (route.m_pRouteCurrentState.debug.ptr != &route.m_theRoute.m_end) {
		currentRouteState = &static_cast<RTNode *>(route.m_pRouteCurrentState.debug.ptr)->value;
	}

	// goal: the target when on its road, otherwise the end of the current road
	if (targetSet && currentRouteState->IsSameState(*UsRouteBack(route))) {
		GenerateGoalState(UsVec3(v3TargetPositionVector.m_x, v3TargetPositionVector.m_y, v3TargetPositionVector.m_z), targetHeight, targetHeading);
	} else {
		struct AI__Road__Class *road = currentRouteState->GetRoad();
		struct MAv4 vehiclePosition = UsMakeV4(v3VehiclePositionVector.m_x, v3VehiclePositionVector.m_y, v3VehiclePositionVector.m_z, 1.0f);
		float dontCareAboutDistSquared = 0.0f;
		struct MAv4 pixiesPositionSnappedToNearestRoad = UsMakeV4(0.0f, 0.0f, 0.0f, 0.0f);
		road->closestParameter(vehiclePosition, dontCareAboutDistSquared, pixiesPositionSnappedToNearestRoad);
		bool dir = currentRouteState->GetRoadExtremity() != AIExtremityStart;
		struct AI__Road__Class *roadToUse = currentRouteState->GetRoad();
		struct AI__Road__NormalLane__Class *laneToUse = currentRouteState->GetLane();
		if (laneToUse == nullptr) laneToUse = UsLastLane(currentRouteState, roadToUse, dir, true);
		float position[4];
		UsPosition(laneToUse, roadToUse, currentRouteState->m_rEndTime, position);
		MAreal heading = currentRouteState->GetEndTimeLaneOutboundHeadingAngle();
		GenerateGoalState(UsVec3(position[0], position[1], position[2]), 7, heading);
	}

	// roll the waypoint path back by one state: drop everything before it
	bool rolledBack = false;
	if (UsSize(path) != 0 && path.m_pRouteCurrentState.debug.ptr != path.m_theRoute.m_end.next) {
		path.m_pRouteCurrentState.debug.ptr = path.m_pRouteCurrentState.debug.ptr->prev;
		rolledBack = true;
	}
	if (rolledBack) {
		while (UsPathFront(path) != UsPathCurrent(path)) {
			path.DeleteStartState();
		}
		if (UsSize(path) != 0) {
			struct fixed_list_node_pointers *cur = path.m_pRouteCurrentState.debug.ptr;
			if (cur != &path.m_theRoute.m_end && cur != path.m_theRoute.m_end.prev) {
				path.m_pRouteCurrentState.debug.ptr = cur->next;
			}
		}
	}

	// a short path that does not end at the goal is thrown away
	if (UsSize(path) != 0 && (int)UsSize(path) < 3) {
		if (!UsSameState(*UsPathBack(path), m_goalState)) {
			UsPathClear(path);
		}
	}

	if (UsSize(path) == 0) {
		float dx = m_goalState.m_PositionVector.m_s - vehicleX;
		float dz = m_goalState.m_PositionVector.m_t - vehicleZ;
		if (!(dx * dx + dz * dz < 1475.0f)) { // 0x44b86000
			GenerateTwinStartStates(UsVec3(v3VehiclePositionVector.m_x, v3VehiclePositionVector.m_y, v3VehiclePositionVector.m_z),
			    theCurrentCopCellMapState.m_uiHeightLevel, vehicleHeading, vehicleSpeed);
			if (m_bNewSearchStarted) return;
			theAISearchAStar.SetTwinStartAndGoalStates(m_startStateA, m_startStateB, m_goalState, m_goalState);
			m_bNewSearchStarted = true;
			return;
		}
		UsPathPushBack(path, m_goalState);
	}

	bool moveSuccess = false;
	if ((int)UsSize(path) < 3) {
		moveSuccess = UsRouteAdvance(route);
		currentRouteState = UsRouteCurrent(route);
	}

	float vehiclePositionToNearestRoadDistanceSquared = 0.0f;
	struct MAv4 vehiclePositionSnappedToNearestRoad = UsMakeV4(0.0f, 0.0f, 0.0f, 1.0f);
	bool notOnTargetRoad = true;
	{
		struct AI__Road__Class *road = currentRouteState->GetRoad();
		struct MAv4 vehiclePosition = UsMakeV4(v3VehiclePositionVector.m_x, v3VehiclePositionVector.m_y, v3VehiclePositionVector.m_z, 1.0f);
		MAreal parameterOfVehiclePositionSnappedToNearestRoad =
		    road->closestParameter(vehiclePosition, vehiclePositionToNearestRoadDistanceSquared, vehiclePositionSnappedToNearestRoad);
		if (targetSet && currentRouteState->IsSameState(*UsRouteBack(route)) && vehiclePositionToNearestRoadDistanceSquared < 400.0f) {
			// on the target's road: restart the path from its first state
			notOnTargetRoad = false;
			struct AISearchPathFinderStateClass *front = UsPathFront(path);
			struct AISearchPathFinderStateClass start;
			struct AIVector2FloatClass &frontPosition = front->GetPositionVector();
			start.m_PositionVector.m_s = frontPosition.m_s;
			start.m_PositionVector.m_t = frontPosition.m_t;
			start.m_CellMapCoords = front->GetCellMapCoords();
			start.m_uiRegionIndex = front->GetRegionIndex();
			start.m_uiHeightLevel = front->GetHeightLevel();
			start.m_uiHeadingDirection = front->GetHeadingDirection();
			start.m_iParentTurning = front->GetParentTurning();
			start.m_ui8PortalIndex = front->GetPortalIndex();
			UsPathClear(path);
			UsPathPushBack(path, start);
			currentRouteState->m_rStartTime = parameterOfVehiclePositionSnappedToNearestRoad;
			moveSuccess = true;
		}
	}

	if (moveSuccess) {
		currentRouteState = UsRouteCurrent(route);
		if (targetSet && currentRouteState->IsSameState(*UsRouteBack(route))) {
			float dx = targetX - vehicleX;
			float dz = targetZ - vehicleZ;
			if (1475.0f < dx * dx + dz * dz) {
				if (notOnTargetRoad) {
					if (UsRouteCurrent(route)->m_rStartTime < 0.05f || 0.95f < UsRouteCurrent(route)->m_rStartTime) { // 0x3d4ccccd, 0x3f733333
						currentRouteState = UsCrossJunction(this, route, path);
					}
				}
				// waypoints along the target's road, up to the target
				float sign = -1.0f;
				bool dir = currentRouteState->GetRoadExtremity() != AIExtremityStart;
				if (!dir) sign = 1.0f;
				struct AI__Road__Class *roadToUse = currentRouteState->GetRoad();
				struct AI__Road__NormalLane__Class *laneToUse = currentRouteState->GetLane();
				if (laneToUse == nullptr) laneToUse = UsLastLane(currentRouteState, roadToUse, dir, true);
				float nearestRoadToTargetDistSquared = 0.0f;
				struct MAv4 positionOnNearestRoadToTarget = UsMakeV4(0.0f, 0.0f, 0.0f, 1.0f);
				struct MAv4 targetPosition = UsMakeV4(v3TargetPositionVector.m_x, v3TargetPositionVector.m_y, v3TargetPositionVector.m_z, 1.0f);
				MAreal parameterOnNearestRoadToTarget;
				if (laneToUse != nullptr) {
					parameterOnNearestRoadToTarget = static_cast<struct AI__Road__Lane__Class *>(laneToUse)->closestParameter(
					    targetPosition, nearestRoadToTargetDistSquared, positionOnNearestRoadToTarget);
				} else {
					parameterOnNearestRoadToTarget = roadToUse->closestParameter(targetPosition, nearestRoadToTargetDistSquared, positionOnNearestRoadToTarget);
				}
				float reciprocalLength = currentRouteState->GetRoad()->reciprocalLength();
				// PS2 FPU: sqrt.s of a negative gives sqrt(|x|)
				MAreal parameterOffset = sqrtf(fabsf(nearestRoadToTargetDistSquared)) * reciprocalLength;
				MAreal endParameter;
				MAreal inStartTime;
				if (currentRouteState->GetRoadExtremity() != AIExtremityStart) {
					endParameter = parameterOnNearestRoadToTarget + parameterOffset;
					inStartTime = currentRouteState->m_rStartTime;
					if (inStartTime < endParameter) endParameter = inStartTime;
				} else {
					endParameter = parameterOnNearestRoadToTarget - parameterOffset;
					inStartTime = currentRouteState->m_rStartTime;
					if (endParameter < inStartTime) endParameter = inStartTime;
				}
				endParameter = fmaxf(endParameter, 0.0f);
				endParameter = fminf(endParameter, 1.0f);
				MAreal newRoadParameterLength = fabsf(endParameter - inStartTime);
				uint32 stepCount = (uint32)UsCvtWS(currentRouteState->GetRoad()->m_length * newRoadParameterLength) / 15u;
				if (stepCount != 0) {
					MAreal step = newRoadParameterLength / (float)stepCount * sign;
					UsWalkLane(this, path, laneToUse, roadToUse, currentRouteState->m_rStartTime, step, sign, stepCount);
				}
			}
			GenerateGoalState(UsVec3(v3TargetPositionVector.m_x, v3TargetPositionVector.m_y, v3TargetPositionVector.m_z), targetHeight, targetHeading);
		} else {
			// not the target's road: waypoints along the whole of the current road
			if (UsRouteCurrent(route)->m_rStartTime < 0.05f || 0.95f < UsRouteCurrent(route)->m_rStartTime) {
				currentRouteState = UsCrossJunction(this, route, path);
			}
			MAreal newRoadParameterLength = fabsf(currentRouteState->m_rEndTime - currentRouteState->m_rStartTime);
			uint32 stepCount = (uint32)UsCvtWS(currentRouteState->GetRoad()->m_length * newRoadParameterLength) / 15u;
			float sign = -1.0f;
			bool dir = currentRouteState->GetRoadExtremity() != AIExtremityStart;
			if (!dir) sign = 1.0f;
			struct AI__Road__Class *roadToUse = currentRouteState->GetRoad();
			struct AI__Road__NormalLane__Class *laneToUse = UsLastLane(currentRouteState, roadToUse, dir, false);
			// PS2 FPU: stepCount 0 divides by zero; the step is never used then
			MAreal step = newRoadParameterLength / (float)stepCount * sign;
			UsWalkLane(this, path, laneToUse, roadToUse, currentRouteState->m_rStartTime, step, sign, stepCount);
			return;
		}
	} else {
		if (UsSameState(*UsPathBack(path), m_goalState)) return;
		float dx = m_goalState.m_PositionVector.m_s - vehicleX;
		float dz = m_goalState.m_PositionVector.m_t - vehicleZ;
		if (dx * dx + dz * dz < 1475.0f) {
			UsPathClear(path);
			UsPathPushBack(path, m_goalState);
			return;
		}
		// drop waypoints at the end that are near the goal or point away from it
		bool continueRollBack = true;
		if (!((int)UsSize(path) < 2)) {
			do {
				uint8 goalStateHeadingDirection = UsPathBack(path)->m_uiHeadingDirection;
				struct AIVector2FloatClass waypointHeadingVector;
				waypointHeadingVector.m_s = 0.0f;
				waypointHeadingVector.m_t = 0.0f;
				if (goalStateHeadingDirection < 6) {
					waypointHeadingVector = UsPathBack(path)->GetHeadingDirectionUnitVector();
				}
				struct AISearchPathFinderStateClass *back = UsPathBack(path);
				float toTargetS = m_goalState.m_PositionVector.m_s - back->m_PositionVector.m_s;
				float toTargetT = m_goalState.m_PositionVector.m_t - back->m_PositionVector.m_t;
				if (toTargetS * toTargetS + toTargetT * toTargetT < 400.0f) {
					path.DeleteGoalState();
				} else if (goalStateHeadingDirection < 6 && waypointHeadingVector.m_s * toTargetS + waypointHeadingVector.m_t * toTargetT < 0.0f) {
					path.DeleteGoalState();
				} else {
					continueRollBack = false;
				}
				if (!continueRollBack) break;
			} while (!((int)UsSize(path) < 2));
		}
	}

	// restart the search from the end of the path
	m_startStateA.operator=(m_startStateB.operator=(*UsPathBack(path)));
	if (searchResult != (eSearchStatus)2 || 1000 < theAISearchAStar.m_iSteps) {
		theAISearchAStar.SetTwinStartAndGoalStates(m_startStateA, m_startStateB, m_goalState, m_goalState);
		m_bNewSearchStarted = true;
	}
}

// 0x126248 AISearchMacroPathFinderClass::GenerateTwinStartStates
void AISearchMacroPathFinderClass::GenerateTwinStartStates(struct AIVector3FloatClass startPositionVector, uint8 startHeight, MAreal startHeading, MAreal startSpeed) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector3FloatClass startFacingUnitVect;
	// struct AIVector3FloatClass startAPositionVector;
	// struct AIVector3FloatClass startBPositionVector;
	// uint8 startHeadingIndexA;
	// MAreal x;
	// float result;
	// int128_t vec1;
	float headingSin = vu0_sin(startHeading);
	float headingCos = vu0_cos(startHeading);
	float offsetDistance = startSpeed * 0.06125f + 2.55f; // 0x3d7ae148, 0x40233333
	float offsetZ = headingCos * offsetDistance;
	float offsetX = headingSin * offsetDistance;
	struct AIVector3FloatClass startPositionA;
	startPositionA.m_x = startPositionVector.m_x + offsetX;
	startPositionA.m_y = startPositionVector.m_y;
	startPositionA.m_z = startPositionVector.m_z + offsetZ;
	struct AIVector3FloatClass startPositionB;
	startPositionB.m_x = startPositionVector.m_x - offsetX;
	startPositionB.m_y = startPositionVector.m_y;
	startPositionB.m_z = startPositionVector.m_z - offsetZ;
	uint8 headingIndex = m_pAISearchPathFinderCellMap->GetHeadingIndexFromHeadingAngle(startHeading);
	uint8 headingIndexB = headingIndex;
	if (fabsf(startSpeed) < 5.0f) {
		headingIndexB = (uint8)(((int)headingIndex + 3) % 6);
	}
	struct AISearchPathFinderStateClass stateA = m_pAISearchPathFinderCellMap->GenerateState(startPositionA, startHeight,
	    (float)(int)headingIndex, m_uiStartStateArrayIndexHint, 0);
	m_startStateA.operator=(stateA);
	struct AISearchPathFinderStateClass stateB = m_pAISearchPathFinderCellMap->GenerateState(startPositionB, startHeight,
	    (float)(int)headingIndexB, m_uiStartStateArrayIndexHint, 0);
	m_startStateB.operator=(stateB);
	if (10.0f < fabsf(startSpeed)) {
		m_startStateB.operator=(m_startStateA);
	}
}

// 0x126438 AISearchMacroPathFinderClass::ExtractAndAppendWaypointsFromCurrentPath
void AISearchMacroPathFinderClass::ExtractAndAppendWaypointsFromCurrentPath(struct AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &theCurrentMacroWaypointPath) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 solutionLength;
	// int numberOfWaypoints;
	// int wayPointStep;
	// int initialStepOverCount;
	// struct AISearchPathFinderStateClass *temp;
	// int stepOverStates;
	// int waypointCounter;
	// struct AISearchPathFinderStateClass &stateToAppend;
	// struct AISearchPathFinderStateClass &val;
	// struct fixed_list_node_pointers *new_node;
	// struct fixed_list_node_pointers *p;
	auto *theCurrentMacroWaypointPath__p = &theCurrentMacroWaypointPath;
  byte bVar1;
  Node *pNVar2;
  fixed_list_node_pointers *pfVar3;
  uint uVar4;
  int iVar5;
  fixed_list_node_pointers *pfVar6;
  int iVar7;
  AISearchPathFinderStateClass *val;
  uint uVar8;
  int iVar9;
  float fVar10;
  
  bVar1 = (this->theAISearchAStar).m_ui8SolutionLength;
  if (bVar1 != 0) {
    uVar4 = (uint)(bVar1 >> 3);
    fVar10 = floorf((float)bVar1 / (float)(uVar4 + 1) + 0.5f);
    iVar9 = (int)(fVar10);
    iVar5 = (uint)bVar1 - uVar4 * iVar9;
    iVar7 = iVar5 + -1;
    uVar8 = uVar4 + 1;
    if (iVar5 == 0) {
      iVar7 = 7;
      uVar8 = uVar4;
    }
    pNVar2 = (this->theAISearchAStar).m_pStartA;
                    /* inlined from AI/NewCopCarAI/AISearchAStar/AISearchAStar.h */
    (this->theAISearchAStar).m_pCurrentSolutionNode = pNVar2;
                    /* end of inlined section */
    val = (AISearchPathFinderStateClass *)0x0;
    if (pNVar2 != (Node *)0x0) {
      val = &pNVar2->m_StateRep;
    }
    if (0 < iVar7) {
      do {
        val = (AISearchPathFinderStateClass *)0x0;
        if ((this->theAISearchAStar).m_pCurrentSolutionNode != (Node *)0x0) {
          pNVar2 = ((this->theAISearchAStar).m_pCurrentSolutionNode)->m_pChild;
          val = &pNVar2->m_StateRep;
          if (pNVar2 == (Node *)0x0) {
            val = (AISearchPathFinderStateClass *)0x0;
          }
          else {
            (this->theAISearchAStar).m_pCurrentSolutionNode = pNVar2;
          }
        }
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
    iVar5 = 0;
    if (uVar8 != 0) {
      uVar4 = (theCurrentMacroWaypointPath__p->m_theRoute).m_allocator.m_size;
      while( true ) {
        if (uVar4 < 200) {
          pfVar6 = ((fuz__fixed_node_allocator_AISearchPathFinderStateClass__200__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_ *)((fuz__fixed_node_allocator_AISearchPathFinderStateClass__200__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_ *)theCurrentMacroWaypointPath__p))->fuz__fixed_node_allocator_AISearchPathFinderStateClass__200__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(*(val));
          pfVar3 = (theCurrentMacroWaypointPath__p->m_theRoute).m_end.prev;
          pfVar6->next = &(theCurrentMacroWaypointPath__p->m_theRoute).m_end;
          pfVar6->prev = pfVar3;
          ((theCurrentMacroWaypointPath__p->m_theRoute).m_end.prev)->next = pfVar6;
          (theCurrentMacroWaypointPath__p->m_theRoute).m_end.prev = pfVar6;
          if ((theCurrentMacroWaypointPath__p->m_theRoute).m_allocator.m_size == 1) {
            (theCurrentMacroWaypointPath__p->m_pRouteCurrentState).debug.ptr =
                 (theCurrentMacroWaypointPath__p->m_theRoute).m_end.next;
          }
        }
        iVar5 = iVar5 + 1;
        if (0 < iVar9) {
          iVar7 = iVar9;
          do {
            val = (AISearchPathFinderStateClass *)0x0;
            if ((this->theAISearchAStar).m_pCurrentSolutionNode != (Node *)0x0) {
              pNVar2 = ((this->theAISearchAStar).m_pCurrentSolutionNode)->m_pChild;
              val = &pNVar2->m_StateRep;
              if (pNVar2 == (Node *)0x0) {
                val = (AISearchPathFinderStateClass *)0x0;
              }
              else {
                (this->theAISearchAStar).m_pCurrentSolutionNode = pNVar2;
              }
            }
            iVar7 = iVar7 + -1;
          } while (iVar7 != 0);
        }
        if ((int)uVar8 <= iVar5) break;
        uVar4 = (theCurrentMacroWaypointPath__p->m_theRoute).m_allocator.m_size;
      }
    }
  }
  return;
}

// 0x126728 AISearchMacroPathFinderClass::Initialise
void AISearchMacroPathFinderClass::Initialise(struct AISearchPathFinderCellMapClass &theCellMapIn, struct FixedSizeAllocator_AISearchAStarClass_AISearchPathFinderCellMapClass_AISearchPathFinderStateClass___Node_ &PathFinderMemIn) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AISearchPathFinderCellMapClass &theMapIn;
	// uint32 t;
	// int seed;
	// int i;
	theAISearchAStar.m_Map = &theCellMapIn;
	theAISearchAStar.m_pFixedSizeAllocator = &PathFinderMemIn;
	theAISearchAStar.m_eStatus = (eSearchStatus)1;
	m_pAISearchPathFinderCellMap = &theCellMapIn;
	// Inlined HamsterRandomClass reseed from the EE COP0 Count register (a time-based seed: not reproducible).
	// The PS2 subtracts a start time from $s1/$v1 that this function never sets; 0 is used here.
	m_HamsterRandom.m_index = 0;
	uint32 t = AP_COP0_COUNT() - 0u;
	uint32 seed = (uint32)(int)((float)(int)t * 3.390842e-09f * 12345.0f) | 1; // 0x31690453, 0x4640e400
	for (int i = 0; i <= 16; i++) {
		m_HamsterRandom.m_state[i] = (int)seed;
		seed = seed * 0x1e0f3 + 0x23ec4e;
	}
	for (int i = 0x13; i >= 0; i--) {
		m_HamsterRandom.asInt32();
	}
}

// 0x126808 AISearchMacroPathFinderClass::UpdatePath
bool AISearchMacroPathFinderClass::UpdatePath(struct AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_ &theCurrentMacroWaypointPath) {
	auto *theCurrentMacroWaypointPath__p = &theCurrentMacroWaypointPath;
  bool bVar1;
  eSearchStatus eVar2;
  
                    /* end of inlined section */
  if (this->m_bNewSearchStarted == false) {
    bVar1 = false;
  }
  else {
    eVar2 = this->PerformNStepSearch(0x33);
    bVar1 = false;
    this->searchResult = eVar2;
    if (eVar2 != SEARCH_STATUS_SUCCEEDED) {
      if (eVar2 == SEARCH_STATUS_SEARCHING) {
        bVar1 = false;
        if (199 < (this->theAISearchAStar).m_iSteps) {
          bVar1 = true;
        }
      }
      else {
        bVar1 = true;
      }
    }
    if (bVar1) {
      eVar2 = this->AcceptBestSoFar();
      this->searchResult = eVar2;
      eVar2 = this->searchResult;
    }
    else {
      eVar2 = this->searchResult;
    }
    bVar1 = false;
    if (eVar2 == SEARCH_STATUS_SUCCEEDED) {
      this->ExtractAndAppendWaypointsFromCurrentPath(*(theCurrentMacroWaypointPath__p));
      ((AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass_ *)(&this->theAISearchAStar))->AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass_::FreeAllNodes();
      this->m_bNewSearchStarted = false;
      bVar1 = true;
    }
  }
  return bVar1;
}

// 0x1268c8 AISearchMacroPathFinderClass::GenerateGoalState
void AISearchMacroPathFinderClass::GenerateGoalState(struct AIVector3FloatClass goalPositionVector, uint8 goalHeight, MAreal goalHeading) {
	struct AISearchPathFinderStateClass goalState = m_pAISearchPathFinderCellMap->GenerateState(goalPositionVector, goalHeight, goalHeading,
	    m_uiGoalStateArrayIndexHint, 0);
	m_goalState.operator=(goalState);
}

// 0x126918 AISearchMacroPathFinderClass::SetTwinStartStates
void AISearchMacroPathFinderClass::SetTwinStartStates(struct AISearchPathFinderStateClass &startStateA, struct AISearchPathFinderStateClass &startStateB) {
	m_startStateA.operator=(startStateA);
	m_startStateB.operator=(startStateB);
}

// 0x126958 AISearchMacroPathFinderClass::SetGoalState
void AISearchMacroPathFinderClass::SetGoalState(struct AISearchPathFinderStateClass &goalState) {
	m_goalState.operator=(goalState);
}

// 0x126978 AISearchMacroPathFinderClass::InitialiseTwinSearch
void AISearchMacroPathFinderClass::InitialiseTwinSearch() {
	theAISearchAStar.SetTwinStartAndGoalStates(m_startStateA, m_startStateB, m_goalState, m_goalState);
}

// 0x1269b0 AISearchMacroPathFinderClass::PerformNStepSearch
eSearchStatus AISearchMacroPathFinderClass::PerformNStepSearch(unsigned short steps) {
	m_pAISearchPathFinderCellMap->SetTemporaryBlockagesListPointer(nullptr);
	do {
		if (theAISearchAStar.SearchStep() != 2) {
			break;
		}
		steps = (unsigned short)(steps - 1);
	} while (steps != 0);
	return theAISearchAStar.m_eStatus;
}

// 0x126a20 AISearchMacroPathFinderClass::AcceptBestSoFar
eSearchStatus AISearchMacroPathFinderClass::AcceptBestSoFar() {
	return theAISearchAStar.AcceptBestSoFar(false);
}

// 0x126a58 AISearchMacroPathFinderClass::GetSolutionPathGoalAsStatePointer
struct AISearchPathFinderStateClass *AISearchMacroPathFinderClass::GetSolutionPathGoalAsStatePointer() {
  Node *pNVar1;
  AISearchPathFinderStateClass *pAVar2;
  
  pNVar1 = (this->theAISearchAStar).m_pGoalA;
                    /* inlined from AI/NewCopCarAI/AISearchAStar/AISearchAStar.h */
  pAVar2 = &pNVar1->m_StateRep;
  (this->theAISearchAStar).m_pCurrentSolutionNode = pNVar1;
                    /* end of inlined section */
  if (pNVar1 == nullptr) {
    pAVar2 = nullptr;
  }
  return pAVar2;
}

// 0x126a78 AISearchMacroPathFinderClass::Cleanup
void AISearchMacroPathFinderClass::Cleanup() {
  if (this->m_bNewSearchStarted != false) {
    ((AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass_ *)(&this->theAISearchAStar))->FreeAllNodes();
    this->m_bNewSearchStarted = false;
  }
  return;
}

