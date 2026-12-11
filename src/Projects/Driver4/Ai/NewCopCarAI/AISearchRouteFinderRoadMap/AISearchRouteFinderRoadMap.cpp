// STATUS: PORTED fails: 0x12bf88(ctor: COP0 Count timer seed differs from the emulator) 0x12d698(GetNearestRoadToPosition: garbage subset size reads past a 1-pointer array, PS2/PC strides differ) 0x12d258(1/200: garbage exit count past a mocked 1-element array)
// bucket: manual   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchRouteFinderRoadMap/AISearchRouteFinderRoadMap.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchRouteFinderRoadMap/AISearchRouteFinderRoadMap.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x12bf88 AISearchRouteFinderRoadMapClass::AISearchRouteFinderRoadMapClass
AISearchRouteFinderRoadMapClass::AISearchRouteFinderRoadMapClass(struct AI__Atlas__Class &atlas) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 t;
	// int seed;
	// int i;
	m_atlasPtr = &atlas;
	m_HamsterRandom.seed(0x1e22b);
	m_chaseCarAntiTargetListPtr = nullptr;
	m_permittedRoadsSubSetArrayPtr = nullptr;
	m_ui32PermittedRoadsSubSetArraySize = 0;
	m_ui8PermittedRoadTypeFlags = 0;
	m_bIsTank = false;
	m_bIsHelicopter = false;
	// Inlined HamsterRandomClass reseed from the EE COP0 Count register (a time-based seed: not reproducible).
	// The PS2 subtracts a start time from $s0, which this function never sets; 0 is used here.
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

// ---- GetSuccessors helpers (code the PS2 repeats inline for each of the four successor loops) ----
// Can the route finder use `road`? Helicopters take helicopter roads; otherwise (or when the flag is clear on re-read)
// a vehicle road that GetRoadIsPermittable accepts.
static bool RmRoadUsable(struct AISearchRouteFinderRoadMapClass *self, struct AI__Road__Class *road, AIExtremityEnum extremity) {
	if (self->m_bIsHelicopter) {
		if (road->helicopterRouteFind()) {
			return true;
		}
		if (self->m_bIsHelicopter) {
			return false;
		}
	}
	if (road->vehicleRouteFind()) {
		return self->GetRoadIsPermittable(road, extremity);
	}
	return false;
}

// Adds `candidate` (copied bitwise into the successor state, as the PS2 does) unless it is the current state.
// false: AddSuccessor failed.
static bool RmAddCandidate(struct AISearchRouteFinderRoadMapClass *self,
                           struct AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass_ &astar,
                           struct AISearchRouteFinderStateClass &currentState, struct AISearchRouteFinderStateClass &successor,
                           struct AISearchRouteFinderStateClass &candidate, float costSoFar) {
	memcpy((void *)&successor, (const void *)&candidate, sizeof successor);
	if (currentState.IsSameState(successor)) {
		return true;
	}
	float cost = self->GetSuccessorCost(currentState, successor);
	return astar.AddSuccessor(successor, costSoFar + cost);
}

// 0x12c088 AISearchRouteFinderRoadMapClass::GetSuccessors
bool AISearchRouteFinderRoadMapClass::GetSuccessors(struct AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass_ &theAISearchAStar, struct AISearchRouteFinderStateClass &currentState, MAreal costSoFar) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AISearchRouteFinderStateClass currentSuccessorState;
	// struct AI__Road__Class *currentRoad;
	// struct AI__Road__NormalLane__Class *currentLane;
	// unsigned char junctionExitIndex;
	// struct AI__Road__NormalLane__Junction__Exit__Class &AILaneJunctionExit;
	// struct AI__Road__NormalLane__Class *offspringLanePtr;
	// AIExtremityEnum offspringExtremity;
	// struct AI__Road__Class *offspringRoadPtr;
	// bool permittableSuccessor;
	// unsigned char connectorExitIndex;
	// struct AI__Road__ConnectorClass &AILaneConnectorExit;
	struct AISearchRouteFinderStateClass successor;
	float endTime = currentState.m_rEndTime;
	if (!(endTime == 1.0f) && !(endTime == 0.0f)) {
		// part way along the road: the only successor is the rest of this road
		struct AI__Road__Class *road = currentState.GetRoad();
		struct AI__Road__NormalLane__Class *lane = currentState.GetLane();
		float startTimeIn = currentState.m_rEndTime;
		float endTimeIn = currentState.GetRoadExtremity() == (AIExtremityEnum)0 ? 1.0f : 0.0f;
		struct AISearchRouteFinderStateClass rest(road, lane, nullptr, nullptr, startTimeIn, endTimeIn);
		memcpy((void *)&successor, (const void *)&rest, sizeof successor);
		float cost = GetSuccessorCost(currentState, successor);
		return theAISearchAStar.AddSuccessor(successor, costSoFar + cost);
	}
	if (currentState.GetLane() != nullptr) {
		struct AI__Road__NormalLane__Class *currentLane = currentState.GetLane();
		unsigned char numJunctionExits = currentLane->m_junctionExitArraySize;
		uint32 numConnectors = currentLane->connectorArraySize();
		for (unsigned char i = 0; i < numJunctionExits; i++) {
			struct AI__Road__NormalLane__Junction__Exit__Class *exit = &currentLane->junctionExitArray()[i];
			struct AI__Road__NormalLane__Class *toLane = exit->toNormalLanePtr();
			AIExtremityEnum toExtremity = exit->toExtremity();
			struct AI__Road__Class *toRoad = toLane->roadPtr();
			if (RmRoadUsable(this, toRoad, toExtremity)) {
				struct AISearchRouteFinderStateClass candidate(toRoad, toLane, exit, nullptr, toExtremity);
				if (!RmAddCandidate(this, theAISearchAStar, currentState, successor, candidate, costSoFar)) {
					return false;
				}
			}
		}
		for (unsigned char i = 0; i < numConnectors; i++) {
			struct AI__Road__ConnectorClass *connector = &currentLane->connectorArray()[i];
			struct AI__Road__NormalLane__Class *toLane = connector->ptr__c();
			// AI::Road::NormalLane::ConnectorClass::extremity (0x30f1b8) has no dpl.h declaration: its body, `lhu; srl 15`
			AIExtremityEnum toExtremity = (AIExtremityEnum)(connector->m_indexAndExtremity >> 15);
			struct AI__Road__Class *toRoad = toLane->roadPtr();
			if (RmRoadUsable(this, toRoad, toExtremity)) {
				struct AISearchRouteFinderStateClass candidate(toRoad, toLane, nullptr, connector, toExtremity);
				if (!RmAddCandidate(this, theAISearchAStar, currentState, successor, candidate, costSoFar)) {
					return false;
				}
			}
		}
		return true;
	}
	struct AI__Road__Class *road = currentState.GetRoad();
	unsigned char numJunctionExits = road->m_junctionExitArraySizeArray[currentState.GetRoadExtremity() == (AIExtremityEnum)0];
	unsigned char numConnectors = road->m_connectorArraySizeArray[currentState.GetRoadExtremity() == (AIExtremityEnum)0];
	for (unsigned char i = 0; i < numJunctionExits; i++) {
		struct AI__Road__Junction__Exit__Class *exit =
		    &road->junctionExitArray((AIExtremityEnum)(currentState.GetRoadExtremity() == (AIExtremityEnum)0))[i];
		struct AI__Road__Class *toRoad = exit->roadPtr();
		AIExtremityEnum toExtremity = exit->extremity();
		if (RmRoadUsable(this, toRoad, toExtremity)) {
			struct AISearchRouteFinderStateClass candidate(toRoad, nullptr, nullptr, nullptr, toExtremity);
			if (!RmAddCandidate(this, theAISearchAStar, currentState, successor, candidate, costSoFar)) {
				return false;
			}
		}
	}
	for (unsigned char i = 0; i < numConnectors; i++) {
		struct AI__Road__ConnectorClass *connector =
		    &road->connectorArray((AIExtremityEnum)(currentState.GetRoadExtremity() == (AIExtremityEnum)0))[i];
		struct AI__Road__Class *toRoad = connector->ptr();
		AIExtremityEnum toExtremity = connector->extremity();
		if (RmRoadUsable(this, toRoad, toExtremity)) {
			struct AISearchRouteFinderStateClass candidate(toRoad, nullptr, nullptr, nullptr, toExtremity);
			if (!RmAddCandidate(this, theAISearchAStar, currentState, successor, candidate, costSoFar)) {
				return false;
			}
		}
	}
	return true;
}

// ---- GetRandomSuccessor helpers ----
// Candidate test of GetRandomSuccessor: like RmRoadUsable, but on the second pass (`tryAgain`) a vehicle road that
// GetRoadIsPermittable refuses is accepted too.
static bool RmRandomRoadUsable(struct AISearchRouteFinderRoadMapClass *self, struct AI__Road__Class *road, AIExtremityEnum extremity,
                               bool tryAgain) {
	if (self->m_bIsHelicopter) {
		if (road->helicopterRouteFind()) {
			return true;
		}
		if (self->m_bIsHelicopter) {
			return false;
		}
	}
	if (!road->vehicleRouteFind()) {
		return false;
	}
	if (self->GetRoadIsPermittable(road, extremity)) {
		return true;
	}
	return tryAgain;
}

// 0x12c768 AISearchRouteFinderRoadMapClass::GetRandomSuccessor
bool AISearchRouteFinderRoadMapClass::GetRandomSuccessor(struct AISearchRouteFinderStateClass &currentState, struct AISearchRouteFinderStateClass &outSuccessorState, bool avoidAntiTargets, bool favourTurns) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal totalScore;
	// MAreal minimumCost;
	// unsigned int numberOf;
	// struct AISearchRouteFinderStateClass successorStateArray[10];
	// float successorCostScoreArray[10];
	// MAreal selector;
	// struct AI__Road__NormalLane__Class *currentLane;
	// bool tryAgain;
	// unsigned char junctionExitIndex;
	// struct AI__Road__NormalLane__Junction__Exit__Class &AILaneJunctionExit;
	// struct AI__Road__NormalLane__Class *offspringLanePtr;
	// AIExtremityEnum offspringExtremity;
	// struct AI__Road__Class *offspringRoadPtr;
	// bool permittableSuccessor;
	// unsigned char connectorExitIndex;
	// struct AI__Road__ConnectorClass &AILaneConnectorExit;
	// struct AI__Road__Class *currentRoad;
	// uint32 index;
	// MAreal tempCost;
	// unsigned int index;
	// MAreal tempScore;
	float endTime = currentState.m_rEndTime;
	if (!(endTime == 1.0f) && !(endTime == 0.0f)) {
		// part way along the road: the successor is the rest of this road
		struct AI__Road__Class *road = currentState.GetRoad();
		struct AI__Road__NormalLane__Class *lane = currentState.GetLane();
		float startTimeIn = currentState.m_rEndTime;
		float endTimeIn = currentState.GetRoadExtremity() == (AIExtremityEnum)0 ? 1.0f : 0.0f;
		struct AISearchRouteFinderStateClass rest(road, lane, nullptr, nullptr, startTimeIn, endTimeIn);
		memcpy((void *)&outSuccessorState, (const void *)&rest, sizeof outSuccessorState);
		return true;
	}
	float totalScore = 0.0f;
	float lowestAntiTargetCost = 999999.0f;   // 0x497423f0
	uint32 numSuccessors = 0;
	struct AISearchRouteFinderStateClass successorStateArray[10];
	float successorCostScoreArray[10];
	// adds a candidate built in a temporary (the PS2 copies it bitwise into the array)
	auto addCandidate = [&](struct AISearchRouteFinderStateClass &candidate) {
		totalScore = totalScore + 1.0f;
		memcpy((void *)&successorStateArray[numSuccessors], (const void *)&candidate, sizeof candidate);
		successorCostScoreArray[numSuccessors] = 1.0f;
		numSuccessors++;
	};
	if (currentState.GetLane() != nullptr) {
		struct AI__Road__NormalLane__Class *currentLane = currentState.GetLane();
		uint32 numJunctionExits = currentLane->m_junctionExitArraySize;
		uint32 numConnectors = currentLane->connectorArraySize();
		if (numJunctionExits == 0 && numConnectors == 0) {
			return false;
		}
		bool tryAgain = false;
		for (;;) {
			for (unsigned char i = 0; i < numJunctionExits && numSuccessors < 10; i++) {
				struct AI__Road__NormalLane__Junction__Exit__Class *exit = &currentLane->junctionExitArray()[i];
				struct AI__Road__NormalLane__Class *toLane = exit->toNormalLanePtr();
				AIExtremityEnum toExtremity = exit->toExtremity();
				struct AI__Road__Class *toRoad = toLane->roadPtr();
				if (RmRandomRoadUsable(this, toRoad, toExtremity, tryAgain)) {
					struct AISearchRouteFinderStateClass candidate(toRoad, toLane, exit, nullptr, toExtremity);
					addCandidate(candidate);
				}
			}
			for (unsigned char i = 0; i < numConnectors && numSuccessors < 10; i++) {
				struct AI__Road__ConnectorClass *connector = &currentLane->connectorArray()[i];
				struct AI__Road__NormalLane__Class *toLane = connector->ptr__c();
				// AI::Road::NormalLane::ConnectorClass::extremity (0x30f1b8) has no dpl.h declaration: its body, `lhu; srl 15`
				AIExtremityEnum toExtremity = (AIExtremityEnum)(connector->m_indexAndExtremity >> 15);
				struct AI__Road__Class *toRoad = toLane->roadPtr();
				if (RmRandomRoadUsable(this, toRoad, toExtremity, tryAgain)) {
					struct AISearchRouteFinderStateClass candidate(toRoad, toLane, nullptr, connector, toExtremity);
					addCandidate(candidate);
				}
			}
			if (numSuccessors != 0 || tryAgain) {
				break;
			}
			tryAgain = true;   // nothing permitted: take any road the vehicle can drive
		}
	} else {
		struct AI__Road__Class *road = currentState.GetRoad();
		uint32 numJunctionExits = road->m_junctionExitArraySizeArray[currentState.GetRoadExtremity() == (AIExtremityEnum)0];
		uint32 numConnectors = road->m_connectorArraySizeArray[currentState.GetRoadExtremity() == (AIExtremityEnum)0];
		if (numJunctionExits == 0 && numConnectors == 0) {
			// dead end: the only successor is this road again
			struct AI__Road__Class *sameRoad = currentState.GetRoad();
			struct AISearchRouteFinderStateClass candidate(sameRoad, nullptr, nullptr, nullptr, currentState.GetRoadExtremity());
			addCandidate(candidate);
		}
		bool tryAgain = false;
		for (;;) {
			for (unsigned char i = 0; i < numJunctionExits && numSuccessors < 10; i++) {
				struct AI__Road__Junction__Exit__Class *exit =
				    &road->junctionExitArray((AIExtremityEnum)(currentState.GetRoadExtremity() == (AIExtremityEnum)0))[i];
				struct AI__Road__Class *toRoad = exit->roadPtr();
				AIExtremityEnum toExtremity = exit->extremity();
				if (RmRandomRoadUsable(this, toRoad, toExtremity, tryAgain)) {
					struct AISearchRouteFinderStateClass candidate(toRoad, nullptr, nullptr, nullptr, toExtremity);
					addCandidate(candidate);
				}
			}
			for (unsigned char i = 0; i < numConnectors && numSuccessors < 10; i++) {
				struct AI__Road__ConnectorClass *connector =
				    &road->connectorArray((AIExtremityEnum)(currentState.GetRoadExtremity() == (AIExtremityEnum)0))[i];
				struct AI__Road__Class *toRoad = connector->ptr();
				AIExtremityEnum toExtremity = connector->extremity();
				if (RmRandomRoadUsable(this, toRoad, toExtremity, tryAgain)) {
					struct AISearchRouteFinderStateClass candidate(toRoad, nullptr, nullptr, nullptr, toExtremity);
					addCandidate(candidate);
				}
			}
			if (numSuccessors != 0 || tryAgain) {
				break;
			}
			tryAgain = true;
		}
	}
	if (avoidAntiTargets) {
		for (uint32 i = 0; i < numSuccessors; i++) {
			float cost = GetTotalAntiTargetCost(successorStateArray[i]);
			successorCostScoreArray[i] = cost;
			if (cost < lowestAntiTargetCost) {
				lowestAntiTargetCost = cost;
			}
		}
	}
	if (m_bIsTank) {
		// a tank never takes a successor that turns it back
		for (uint32 i = 0; i < numSuccessors; i++) {
			if (GetJunctionTraversalCost(currentState, successorStateArray[i]) == 999999.0f) {
				successorCostScoreArray[i] = 999999.0f;
			}
		}
	}
	if (avoidAntiTargets || favourTurns || m_bIsTank) {
		totalScore = 0.0f;
		float threshold = lowestAntiTargetCost * 1.1f;   // 0x3f8ccccd
		for (uint32 i = 0; i < numSuccessors; i++) {
			if (threshold < successorCostScoreArray[i]) {
				successorCostScoreArray[i] = 0.0f;
			} else {
				float score;
				if (favourTurns) {
					score = GetJunctionTraversalCost(currentState, successorStateArray[i]);
				} else {
					score = 1.0f;
				}
				totalScore = totalScore + score;
				successorCostScoreArray[i] = score;
			}
		}
	}
	// inlined HamsterRandomClass::asInt32
	int index = m_HamsterRandom.m_index != 0 ? m_HamsterRandom.m_index - 1 : 0x10;
	m_HamsterRandom.m_index = index;
	m_HamsterRandom.m_state[index] = (int)((uint32)m_HamsterRandom.m_state[index] + (uint32)m_HamsterRandom.m_state[(index + 5) % 0x11]);
	uint32 random = (uint32)m_HamsterRandom.m_state[m_HamsterRandom.m_index];
	float pick = (float)random * 2.3283064e-10f * totalScore;   // 0x2f800000 = 2^-32
	for (uint32 i = 0; i < numSuccessors; i++) {
		pick = pick - successorCostScoreArray[i];
		if (pick <= 0.0f) {
			memcpy((void *)&outSuccessorState, (const void *)&successorStateArray[i], sizeof outSuccessorState);
			return true;
		}
	}
	return false;
}

// 0x12d258 AISearchRouteFinderRoadMapClass::GetStateTransitionCost
MAreal AISearchRouteFinderRoadMapClass::GetStateTransitionCost(struct AISearchRouteFinderStateClass &currentState, struct AISearchRouteFinderStateClass &targetState) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__NormalLane__Class *currentLane;
	// unsigned char junctionExitIndex;
	// unsigned char connectorExitIndex;
	// struct AI__Road__Class *currentRoad;
	bool found = false;
	if (targetState.GetLane() != nullptr) {
		if (currentState.GetLane() != nullptr) {
			struct AI__Road__NormalLane__Class *lane = currentState.GetLane();
			unsigned char numJunctionExits = lane->m_junctionExitArraySize;
			uint32 numConnectors = lane->connectorArraySize();
			for (unsigned char i = 0; !found && i < numJunctionExits; i++) {
				struct AI__Road__NormalLane__Junction__Exit__Class *exit = &lane->junctionExitArray()[i];
				struct AI__Road__NormalLane__Class *toLane = exit->toNormalLanePtr();
				AIExtremityEnum toExtremity = exit->toExtremity();
				struct AISearchRouteFinderStateClass candidate(toLane->roadPtr(), toLane, exit, nullptr, toExtremity);
				found = targetState.IsSameState(candidate);
			}
			for (unsigned char i = 0; !found && i < numConnectors; i++) {
				struct AI__Road__ConnectorClass *connector = &lane->connectorArray()[i];
				struct AI__Road__NormalLane__Class *toLane = connector->ptr__c();
				// AI::Road::NormalLane::ConnectorClass::extremity (0x30f1b8) has no dpl.h declaration (same signature as
				// AI::Road::ConnectorClass::extremity): its body, `lhu; srl 15`, written out
				AIExtremityEnum extremity = (AIExtremityEnum)(connector->m_indexAndExtremity >> 15);
				struct AISearchRouteFinderStateClass candidate(toLane->roadPtr(), toLane, nullptr, connector, extremity);
				found = targetState.IsSameState(candidate);
			}
		}
	} else if (currentState.GetLane() == nullptr) {
		struct AI__Road__Class *road = currentState.GetRoad();
		unsigned char numJunctionExits = road->m_junctionExitArraySizeArray[currentState.GetRoadExtremity() == (AIExtremityEnum)0];
		unsigned char numConnectors = road->m_connectorArraySizeArray[currentState.GetRoadExtremity() == (AIExtremityEnum)0];
		for (unsigned char i = 0; !found && i < numJunctionExits; i++) {
			struct AI__Road__Junction__Exit__Class *exit =
			    &road->junctionExitArray((AIExtremityEnum)(currentState.GetRoadExtremity() == (AIExtremityEnum)0))[i];
			struct AI__Road__Class *toRoad = exit->roadPtr();
			AIExtremityEnum toExtremity = exit->extremity();
			struct AISearchRouteFinderStateClass candidate(toRoad, nullptr, nullptr, nullptr, toExtremity);
			found = targetState.IsSameState(candidate);
		}
		for (unsigned char i = 0; !found && i < numConnectors; i++) {
			struct AI__Road__ConnectorClass *connector =
			    &road->connectorArray((AIExtremityEnum)(currentState.GetRoadExtremity() == (AIExtremityEnum)0))[i];
			struct AI__Road__Class *toRoad = connector->ptr();
			AIExtremityEnum toExtremity = connector->extremity();
			struct AISearchRouteFinderStateClass candidate(toRoad, nullptr, nullptr, nullptr, toExtremity);
			found = targetState.IsSameState(candidate);
		}
	}
	if (!found) {
		return 999999.9f;   // 0x497423fe: not a successor
	}
	float traversal = GetTraversalCost(targetState);
	float antiTarget = GetTotalAntiTargetCost(targetState);
	float junction = GetJunctionTraversalCost(currentState, targetState);
	return traversal + antiTarget + junction;
}

// 0x12d590 AISearchRouteFinderRoadMapClass::GetTotalAntiTargetCost
MAreal AISearchRouteFinderRoadMapClass::GetTotalAntiTargetCost(struct AISearchRouteFinderStateClass &pState) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal totalcost;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIChaseAntiTargetClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct MAv4 antiTargetPosition;
	// MAreal nearestDistanceSquared;
	// struct MAv4 nearestPosition;
	// MAreal cost;
	// uint128_t t1;
	// uint128_t t2;
	float total = 0.0f;
	if (m_chaseCarAntiTargetListPtr == nullptr) {
		return total;
	}
	struct fixed_list_node_pointers *node = m_chaseCarAntiTargetListPtr->m_end.next;
	if (node == &m_chaseCarAntiTargetListPtr->m_end) {
		return total;
	}
	do {
		struct AIChaseAntiTargetClass *antiTarget =
		    static_cast<struct fixed_node_hamster__CAutoPtr_AIChaseAntiTargetClass_int__fuz__fixed_list_node_pointers_ *>(node)->value.m_pPointer;
		struct MAv4 antiTargetPosition = antiTarget->GetAntiTargetPosition();
		float nearestDistanceSquared = 0.0f;
		struct MAv4 nearestPosition;
		{
			float v[4] = {0.0f, 0.0f, 0.0f, 1.0f};
			memcpy(&nearestPosition.m_Vector, v, 16);
		}
		pState.GetRoad()->AI__Road__Class::closestParameter(antiTargetPosition, nearestDistanceSquared, nearestPosition);
		struct AIChaseAntiTargetClass *a = static_cast<struct fixed_node_hamster__CAutoPtr_AIChaseAntiTargetClass_int__fuz__fixed_list_node_pointers_ *>(node)->value.m_pPointer;
		float cost = a->m_rRepulsionStrength * (1.0f - nearestDistanceSquared / a->m_rRepulsionRangeSquared);
		if (cost < 0.0f) {
			cost = 0.0f;
		}
		node = node->next;
		total = total + cost;
	} while (node != &m_chaseCarAntiTargetListPtr->m_end);
	return total;
}

// 0x12d698 AISearchRouteFinderRoadMapClass::GetNearestRoadToPosition
struct AI__Road__Class *AISearchRouteFinderRoadMapClass::GetNearestRoadToPosition(struct AIVector3FloatClass &positionToCheck, MAreal &outDistanceSquared, struct AIVector3FloatClass &outPositionOnRoad, MAreal &outParameterOnRoad, bool considerHelicopterRouteFindRoads, bool considerVehicleRouteFindRoads) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 positionToCheckMAv4;
	// struct MAv4 outPositionOnRoadMAv4;
	// struct AI__Road__Class *currentRoad;
	// uint128_t t1;
	// uint128_t t2;
	// uint32 currentPermittedRoadsSubSetArrayIndex;
	// MAreal thisRoadDistanceSquared;
	// struct MAv4 thisRoadClosestPosition;
	// MAreal thisRoadClosestParameter;
	// MAreal result;
	struct AI__Road__Class *nearestRoad = nullptr;
	struct MAv4 positionToCheckMAv4;
	{
		float v[4] = {positionToCheck.m_x, positionToCheck.m_y, positionToCheck.m_z, 1.0f};
		memcpy(&positionToCheckMAv4.m_Vector, v, 16);
	}
	struct MAv4 outPositionOnRoadMAv4;
	{
		float v[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		memcpy(&outPositionOnRoadMAv4.m_Vector, v, 16);
	}
	if (m_permittedRoadsSubSetArrayPtr == nullptr) {
		nearestRoad = m_atlasPtr->closestRoadPtr(positionToCheckMAv4, outParameterOnRoad, outDistanceSquared, outPositionOnRoadMAv4,
		                                         considerHelicopterRouteFindRoads, considerVehicleRouteFindRoads);
	} else {
		for (uint32 i = 0; i < m_ui32PermittedRoadsSubSetArraySize; i++) {
			float thisRoadDistanceSquared = 3.4028235e+38f;   // 0x7f7fffff (FLT_MAX, DAT_0042bfb8)
			struct MAv4 thisRoadClosestPosition;
			{
				float v[4] = {0.0f, 0.0f, 0.0f, 1.0f};
				memcpy(&thisRoadClosestPosition.m_Vector, v, 16);
			}
			float parameter = m_permittedRoadsSubSetArrayPtr[i]->AI__Road__Class::closestParameter(
			    positionToCheckMAv4, thisRoadDistanceSquared, thisRoadClosestPosition);
			// keep the closer road (the first one is taken even if it is not closer, e.g. NaN distance)
			if (thisRoadDistanceSquared < outDistanceSquared || nearestRoad == nullptr) {
				nearestRoad = m_permittedRoadsSubSetArrayPtr[i];
				outParameterOnRoad = parameter;
				outDistanceSquared = thisRoadDistanceSquared;
				outPositionOnRoadMAv4 = thisRoadClosestPosition;
			}
		}
	}
	float p[4];
	memcpy(p, &outPositionOnRoadMAv4.m_Vector, 16);
	outPositionOnRoad.m_z = p[2];
	outPositionOnRoad.m_x = p[0];
	outPositionOnRoad.m_y = p[1];
	return nearestRoad;
}

// 0x12d868 AISearchRouteFinderRoadMapClass::GetRoadIsPermittable
bool AISearchRouteFinderRoadMapClass::GetRoadIsPermittable(struct AI__Road__Class *roadPtr, AIExtremityEnum roadJoiningExtremity) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 pavementLaneCount;
	// uint8 ui8OffspringRoadFlags;
	// bool found;
	// uint32 currentPermittedRoadsSubSetArrayIndex;
  unsigned char uVar1;
  bool found;
  byte bVar3;
  byte bVar4;
  uint currentPermittedRoadsSubSetArrayIndex;
  
  if (this->m_permittedRoadsSubSetArrayPtr == nullptr) {
    uVar1 = roadPtr->m_normalLaneArraySizeArray[0];
  }
  else {
    found = false;
    if (this->m_ui32PermittedRoadsSubSetArraySize != 0) {
      if (*this->m_permittedRoadsSubSetArrayPtr == roadPtr) {
        found = true;
      }
      else {
        for (currentPermittedRoadsSubSetArrayIndex = 1; currentPermittedRoadsSubSetArrayIndex < this->m_ui32PermittedRoadsSubSetArraySize; currentPermittedRoadsSubSetArrayIndex = currentPermittedRoadsSubSetArrayIndex + 1) {
          if (this->m_permittedRoadsSubSetArrayPtr[currentPermittedRoadsSubSetArrayIndex] == roadPtr) {
            found = true;
            break;
          }
        }
      }
    }
    if (!found) {
      return false;
    }
    uVar1 = roadPtr->m_normalLaneArraySizeArray[0];
  }
  bVar3 = uVar1 + roadPtr->m_normalLaneArraySizeArray[1];
  if (bVar3 == 0) {
    bVar4 = 8;
    if (roadPtr->m_pavementLaneArraySize == '\0') {
      bVar4 = 0x10;
    }
  }
  else {
    bVar4 = 2;
    if (3 < bVar3) {
      bVar4 = 1;
    }
    if (roadJoiningExtremity == AIExtremityStart) {
      if (uVar1 != '\0') {
        bVar3 = this->m_ui8PermittedRoadTypeFlags;
        goto LAB_0012d93c;
      }
      bVar4 = bVar4 | 4;
    }
    else {
      if (roadJoiningExtremity != AIExtremityEnd) {
        bVar3 = this->m_ui8PermittedRoadTypeFlags;
        goto LAB_0012d93c;
      }
      if (roadPtr->m_normalLaneArraySizeArray[1] != '\0') {
        bVar3 = this->m_ui8PermittedRoadTypeFlags;
        goto LAB_0012d93c;
      }
      bVar4 = bVar4 | 4;
    }
  }
  bVar3 = this->m_ui8PermittedRoadTypeFlags;
LAB_0012d93c:
  return (bVar3 & bVar4) == 0;
}

// 0x12da68 AISearchRouteFinderRoadMapClass::GetSuccessorCost
MAreal AISearchRouteFinderRoadMapClass::GetSuccessorCost(struct AISearchRouteFinderStateClass &parentState, struct AISearchRouteFinderStateClass &childState) {
	auto *parentState__p = &parentState;
	auto *childState__p = &childState;
  MAreal MVar1;
  MAreal MVar2;
  MAreal MVar3;
  
                    /* end of inlined section */
  MVar1 = this->GetTraversalCost(*(childState__p));
  MVar2 = this->GetTotalAntiTargetCost(*(childState__p));
  MVar3 = this->GetJunctionTraversalCost(*(parentState__p), *(childState__p));
  return MVar1 + MVar2 + MVar3;
}

// 0x12dae8 AISearchRouteFinderRoadMapClass::GetTraversalCost
MAreal AISearchRouteFinderRoadMapClass::GetTraversalCost(struct AISearchRouteFinderStateClass &pState) {
  AI__Road__Class *road;
  
  road = ((AISearchRouteFinderStateClass *)((&pState)))->GetRoad();
  return road->m_length * ABS(pState.m_rStartTime - pState.m_rEndTime);
}

// 0x12db28 AISearchRouteFinderRoadMapClass::GetJunctionTraversalCost
MAreal AISearchRouteFinderRoadMapClass::GetJunctionTraversalCost(struct AISearchRouteFinderStateClass &parentState, struct AISearchRouteFinderStateClass &childState) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dotProduct;
	struct AIVector2FloatClass outbound = parentState.GetEndTimeLaneOutboundHeadingVector();
	struct AIVector2FloatClass inbound = childState.GetStartTimeLaneInboundHeadingVector();
	float dotProduct = outbound.m_s * inbound.m_s + outbound.m_t * inbound.m_t;
	if (m_bIsTank && dotProduct < 0.0f) {
		return 999999.0f;   // 0x497423f0: a tank never turns back
	}
	return (2.0f - dotProduct) * 30.0f;
}

// 0x12dbc8 AISearchRouteFinderRoadMapClass::StateDistanceEstimate
MAreal AISearchRouteFinderRoadMapClass::StateDistanceEstimate(struct AISearchRouteFinderStateClass &currentState, struct AISearchRouteFinderStateClass &targetState) {
	struct AI__Road__Class *road = targetState.GetRoad();
	AIExtremityEnum extremity = targetState.GetRoadExtremity();
	// the far end of the target road: position(AIExtremityEnum), not the position(float) overload
	struct MAv4 targetPosition = road->position((AIExtremityEnum)(extremity == AIExtremityStart));
	return PositionDistanceEstimate(currentState, targetPosition);
}

// 0x12dc38 AISearchRouteFinderRoadMapClass::PositionDistanceEstimate
MAreal AISearchRouteFinderRoadMapClass::PositionDistanceEstimate(struct AISearchRouteFinderStateClass &currentState, MAv4ref targetCoord) {
	struct AI__Road__Class *road = currentState.GetRoad();
	AIExtremityEnum extremity = currentState.GetRoadExtremity();
	struct MAv4 roadEnd = road->position((AIExtremityEnum)(extremity == AIExtremityStart));
	float a[4], b[4];
	memcpy(a, &targetCoord.m_Vector, 16);
	memcpy(b, &roadEnd.m_Vector, 16);
	float dx = a[0] - b[0];
	float dy = a[1] - b[1];
	float dz = a[2] - b[2];
	// VU0: vmul then x + y, then + z
	return (dx * dx + dy * dy) + dz * dz;
}

