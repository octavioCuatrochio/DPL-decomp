// STATUS: PORTED (tester gap: GenerateStartStates/UpdateStatus fail only when the mocked closestNormalLanePtr returns a small non-object pointer (PS2 0xc4 / 0xe7e) that the port side gets as an unmapped value; m_pLane is stored straight from that return)
// bucket: manual   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchRouteFinder/AISearchRouteFinder.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchRouteFinder/AISearchRouteFinder.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include <math.h>
#include <string.h>

// fixed_list::clear() as the PS2 inlines it: pop_back size times (node to the free list, m_end.prev relinked).
template <class List> static inline void splitRoutePopAll(List &list) {
	uint32 n = (uint32)list.m_allocator.m_size - 1;
	while (n != 0xffffffffu) {
		struct fixed_list_node_pointers *p = list.m_end.prev;
		n--;
		struct fixed_list_node_pointers *prev = p->prev;
		p->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = p;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = (uint32)list.m_allocator.m_size - 1;
		prev->next = &list.m_end;
		list.m_end.prev = prev;
	}
}

// 0x12abe8 AISearchRouteFinderClass::GenerateStartStates
void AISearchRouteFinderClass::GenerateStartStates(struct AIVector3FloatClass &vehiclePositionVector, struct AIVector2FloatClass &vehicleHeadingVector, MAreal vehicleSpeed, bool driveAsCiv, bool isHelicopter) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal nearestRoadToVehicleDistSquared;
	// struct AIVector3FloatClass positionOnNearestRoadToVehicle;
	// MAreal parameterOnNearestRoadToVehicle;
	// struct MAv4 v4VehiclePositionVector;
	// struct AI__Road__Class *newStartRoadPointer;
	// struct AI__Road__NormalLane__Class *newStartLanePointer;
	// AIDirectionEnum direction;
	// MAreal reciprocalRoadLength;
	// MAreal parameterOffset;
	// MAreal lowerStartParameter;
	// MAreal upperStartParameter;
	// bool withOnly;
	// bool againstOnly;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// struct MAv4 v4PositionOnNearestRoadToVehicle;
	// MAreal x;
	// MAreal testValue;
	// Hand-written from the asm (0x12abe8).
	MAv4 v4VehiclePositionVector;
	{
		float v[4] = {vehiclePositionVector.m_x, vehiclePositionVector.m_y, vehiclePositionVector.m_z, 1.0f};
		memcpy((void *)&v4VehiclePositionVector, v, 16);
	}
	// The PS2 passes a temporary AIVector3FloatClass rebuilt from v4VehiclePositionVector.
	AIVector3FloatClass positionToCheck;
	positionToCheck.m_x = vehiclePositionVector.m_x;
	positionToCheck.m_y = vehiclePositionVector.m_y;
	positionToCheck.m_z = vehiclePositionVector.m_z;
	MAreal nearestRoadToVehicleDistSquared = 0.0f;
	AIVector3FloatClass positionOnNearestRoadToVehicle;
	positionOnNearestRoadToVehicle.m_x = 0.0f;
	positionOnNearestRoadToVehicle.m_y = 0.0f;
	positionOnNearestRoadToVehicle.m_z = 0.0f;
	MAreal parameterOnNearestRoadToVehicle = 0.0f;
	AI__Road__Class *newStartRoadPointer = this->m_pAISearchRouteFinderRoadMap->GetNearestRoadToPosition(positionToCheck, nearestRoadToVehicleDistSquared, positionOnNearestRoadToVehicle, parameterOnNearestRoadToVehicle, isHelicopter, !isHelicopter);
	AIDirectionEnum direction = AIDirectionNumberOf;
	AI__Road__NormalLane__Class *newStartLanePointer = nullptr;
	if (driveAsCiv) {
		MAv4 v4PositionOnNearestRoadToVehicle;
		const float zeroPoint[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		memcpy((void *)&v4PositionOnNearestRoadToVehicle, zeroPoint, 16);
		newStartLanePointer = newStartRoadPointer->closestNormalLanePtr(v4VehiclePositionVector, direction, parameterOnNearestRoadToVehicle, nearestRoadToVehicleDistSquared, v4PositionOnNearestRoadToVehicle);
		float p[4];
		memcpy(p, &v4PositionOnNearestRoadToVehicle, 16);
		positionOnNearestRoadToVehicle.m_x = p[0];
		positionOnNearestRoadToVehicle.m_y = p[1];
		positionOnNearestRoadToVehicle.m_z = p[2];
	}
	MAreal lowerStartParameter = 0.0f;
	MAreal upperStartParameter = 1.0f;
	MAreal reciprocalRoadLength = newStartRoadPointer->reciprocalLength();
	// PS2 FPU: sqrt.s of a negative value gives sqrt(|x|)
	MAreal parameterOffset = (sqrtf(fabsf(nearestRoadToVehicleDistSquared)) + 2.5f) * reciprocalRoadLength;
	MAreal margin = reciprocalRoadLength * 20.0f;
	MAreal lower = parameterOnNearestRoadToVehicle - parameterOffset;
	MAreal upper = parameterOnNearestRoadToVehicle + parameterOffset;
	if (margin <= lower) lowerStartParameter = lower;
	if (upper <= 1.0f - margin) upperStartParameter = upper;
	bool withOnly = false;
	bool againstOnly = false;
	if (newStartLanePointer != nullptr) {
		if (direction == AIDirectionWith) withOnly = true;
		else againstOnly = true;
	} else if (15.0f < vehicleSpeed) {
		MAv4 tangent = newStartRoadPointer->tangentDirectionUnit(parameterOnNearestRoadToVehicle);
		float t[4];
		memcpy(t, &tangent, 16);
		MAreal testValue = (t[0] * vehicleHeadingVector.m_s + t[1] * 0.0f) + t[2] * vehicleHeadingVector.m_t;
		if (testValue < -0.70710677f) againstOnly = true;
		else if (0.70710677f < testValue) withOnly = true;
	}
	if (withOnly) {
		this->m_startStateA = AISearchRouteFinderStateClass(newStartRoadPointer, newStartLanePointer, nullptr, nullptr, lowerStartParameter, upperStartParameter);
	} else {
		this->m_startStateA = AISearchRouteFinderStateClass(newStartRoadPointer, newStartLanePointer, nullptr, nullptr, upperStartParameter, lowerStartParameter);
	}
	if (againstOnly) {
		this->m_startStateB = AISearchRouteFinderStateClass(newStartRoadPointer, newStartLanePointer, nullptr, nullptr, upperStartParameter, lowerStartParameter);
	} else {
		this->m_startStateB = AISearchRouteFinderStateClass(newStartRoadPointer, newStartLanePointer, nullptr, nullptr, lowerStartParameter, upperStartParameter);
	}
}

// 0x12b060 AISearchRouteFinderClass::UpdateStatus
void AISearchRouteFinderClass::UpdateStatus(struct AIVector3FloatClass &vehiclePositionVector, struct AIVector2FloatClass &vehicleHeadingVector, MAreal vehicleSpeed, struct AIVector3FloatClass &targetPositionVector, struct AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_ &theCurrentRoute, bool targetSet, bool driveAsCiv, bool inCommitToDirection, bool requireJoinPoint, bool isTank, bool isHelicopter, bool createNominalRoute) {
	// locals in the PS2 build (incl. inlined callees):
	// bool requireJoinPoint;
	// bool isTank;
	// bool isHelicopter;
	// bool createNominalRoute;
	// MAreal nearestRoadToTargetDistSquared;
	// struct AIVector3FloatClass positionOnNearestRoadToTarget;
	// MAreal parameterOnNearestRoadToTarget;
	// struct AI__Road__Class *newGoalRoadPointer;
	// MAreal nearestRoadToVehicleDistSquared;
	// struct AIVector3FloatClass positionOnNearestRoadToVehicle;
	// MAreal parameterOnNearestRoadToVehicle;
	// struct AI__Road__Class *newStartRoadPointer;
	// MAreal safetyParameterDistance;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct AI__Road__NormalLane__Class *newStartLanePointer;
	// AIDirectionEnum direction;
	// MAreal lowerStartParameter;
	// MAreal upperStartParameter;
	// bool updateDone;
	// struct MAv4 v4VehiclePositionVector;
	// struct MAv4 v4PositionOnNearestRoadToVehicle;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// MAreal reciprocalRoadLength;
	// MAreal parameterOffset;
	// MAreal x;
	// bool withOnly;
	// bool againstOnly;
	// MAreal testValue;
	// Hand-written from the asm (0x12b060).
	auto &route = theCurrentRoute.m_theRoute;
	typedef fuz_inline::node_t<decltype(route)> RouteNode;
	if (!targetSet) {
		if (route.m_allocator.m_size == 0) {
			this->GenerateStartStates(vehiclePositionVector, vehicleHeadingVector, vehicleSpeed, driveAsCiv, isHelicopter);
		} else {
			fixed_list_node_pointers *&current = theCurrentRoute.m_pRouteCurrentState.debug.ptr;
			if (current != route.m_end.next) {
				current = current->prev;
				size_t s = route.m_allocator.m_size;
				for (;;) {
					AISearchRouteFinderStateClass *front = s != 0 ? &fuz_inline::value<RouteNode>(route.m_end.next) : nullptr;
					AISearchRouteFinderStateClass *cur = nullptr;
					if (s != 0 && current != &route.m_end) cur = &fuz_inline::value<RouteNode>(current);
					if (front == cur) break;
					theCurrentRoute.DeleteStartState();
					s = route.m_allocator.m_size;
				}
				if (s != 0) {
					fixed_list_node_pointers *p = current;
					if (p != &route.m_end && &fuz_inline::value<RouteNode>(p) != &fuz_inline::value<RouteNode>(route.m_end.prev))
						current = p->next;
				}
			}
		}
		this->m_bRouteUpdateRequired = true;
		return;
	}
	MAreal nearestRoadToTargetDistSquared = 1e+06f;
	AIVector3FloatClass positionOnNearestRoadToTarget;
	positionOnNearestRoadToTarget.m_x = 0.0f;
	positionOnNearestRoadToTarget.m_y = 0.0f;
	positionOnNearestRoadToTarget.m_z = 0.0f;
	MAreal parameterOnNearestRoadToTarget = 0.0f;
	AI__Road__Class *newGoalRoadPointer = this->m_pAISearchRouteFinderRoadMap->GetNearestRoadToPosition(targetPositionVector, nearestRoadToTargetDistSquared, positionOnNearestRoadToTarget, parameterOnNearestRoadToTarget, isHelicopter, !isHelicopter);
	if (newGoalRoadPointer == nullptr && route.m_allocator.m_size != 0)
		newGoalRoadPointer = fuz_inline::value<RouteNode>(route.m_end.prev).GetRoad();
	MAreal parameterOnNearestRoadToVehicle = 0.0f;
	MAreal nearestRoadToVehicleDistSquared = 0.0f;
	AIVector3FloatClass positionOnNearestRoadToVehicle;
	positionOnNearestRoadToVehicle.m_x = 0.0f;
	positionOnNearestRoadToVehicle.m_y = 0.0f;
	positionOnNearestRoadToVehicle.m_z = 0.0f;
	AI__Road__Class *newStartRoadPointer = this->m_pAISearchRouteFinderRoadMap->GetNearestRoadToPosition(vehiclePositionVector, nearestRoadToVehicleDistSquared, positionOnNearestRoadToVehicle, parameterOnNearestRoadToVehicle, isHelicopter, !isHelicopter);
	if (createNominalRoute) {
		AI__Road__Class *road = newGoalRoadPointer != nullptr ? newGoalRoadPointer : newStartRoadPointer;
		splitRoutePopAll(route);
		AISearchRouteFinderStateClass state(road, nullptr, nullptr, nullptr, AIExtremityStart);
		theCurrentRoute.AppendGoalState(state);
		return;
	}
	{
		MAreal reciprocalRoadLength = newStartRoadPointer->reciprocalLength();
		MAreal safetyParameterDistance = reciprocalRoadLength * 20.0f;
		bool nearEnd = !(safetyParameterDistance < parameterOnNearestRoadToVehicle) ||
			!(parameterOnNearestRoadToVehicle < 1.0f - safetyParameterDistance);
		if (nearEnd) {
			if (!((int)route.m_allocator.m_size < 2) && !(vehicleSpeed < 5.0f)) return;
		}
	}
	if (route.m_allocator.m_size != 0) splitRoutePopAll(route);
	AIDirectionEnum direction = AIDirectionNumberOf;
	AI__Road__NormalLane__Class *newStartLanePointer = nullptr;
	if (driveAsCiv) {
		MAv4 v4VehiclePositionVector, v4PositionOnNearestRoadToVehicle;
		float v[4] = {vehiclePositionVector.m_x, vehiclePositionVector.m_y, vehiclePositionVector.m_z, 1.0f};
		const float zeroPoint[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		memcpy((void *)&v4VehiclePositionVector, v, 16);
		memcpy((void *)&v4PositionOnNearestRoadToVehicle, zeroPoint, 16);
		newStartLanePointer = newStartRoadPointer->closestNormalLanePtr(v4VehiclePositionVector, direction, parameterOnNearestRoadToVehicle, nearestRoadToVehicleDistSquared, v4PositionOnNearestRoadToVehicle);
		float p[4];
		memcpy(p, &v4PositionOnNearestRoadToVehicle, 16);
		positionOnNearestRoadToVehicle.m_x = p[0];
		positionOnNearestRoadToVehicle.m_y = p[1];
		positionOnNearestRoadToVehicle.m_z = p[2];
	}
	MAreal lowerStartParameter = 0.0f;
	MAreal upperStartParameter = 1.0f;
	if (requireJoinPoint) {
		MAreal reciprocalRoadLength = newStartRoadPointer->reciprocalLength();
		// PS2 FPU: sqrt.s of a negative value gives sqrt(|x|)
		MAreal parameterOffset = (sqrtf(fabsf(nearestRoadToVehicleDistSquared)) + 2.5f) * reciprocalRoadLength;
		MAreal margin = reciprocalRoadLength * 20.0f;
		MAreal lower = parameterOnNearestRoadToVehicle - parameterOffset;
		MAreal upper = parameterOnNearestRoadToVehicle + parameterOffset;
		lowerStartParameter = (margin <= lower) ? lower : 0.0f;
		upperStartParameter = (upper <= 1.0f - margin) ? upper : 1.0f;
	}
	bool updateDone = false;
	if (newGoalRoadPointer == nullptr || newStartRoadPointer == nullptr) {
		AI__Road__Class *road = newGoalRoadPointer != nullptr ? newGoalRoadPointer : newStartRoadPointer;
		AISearchRouteFinderStateClass state(road, nullptr, nullptr, nullptr, AIExtremityStart);
		theCurrentRoute.AppendGoalState(state);
		updateDone = true;
	} else if (newGoalRoadPointer == newStartRoadPointer) {
		bool laneRoute = false;
		if (newStartLanePointer != nullptr) {
			if (direction == AIDirectionWith) laneRoute = upperStartParameter < parameterOnNearestRoadToTarget;
			else if (direction == AIDirectionAgainst) laneRoute = parameterOnNearestRoadToTarget < lowerStartParameter;
		} else if (lowerStartParameter < parameterOnNearestRoadToTarget && parameterOnNearestRoadToTarget < upperStartParameter) {
			AIExtremityEnum extremity = (parameterOnNearestRoadToTarget <= parameterOnNearestRoadToVehicle) ? AIExtremityEnd : AIExtremityStart;
			AISearchRouteFinderStateClass state(newGoalRoadPointer, nullptr, nullptr, nullptr, extremity);
			theCurrentRoute.AppendGoalState(state);
			updateDone = true;
		} else {
			laneRoute = true;
		}
		if (laneRoute) {
			bool forward = parameterOnNearestRoadToVehicle < parameterOnNearestRoadToTarget;
			AISearchRouteFinderStateClass state(newStartRoadPointer, newStartLanePointer, nullptr, nullptr,
				forward ? lowerStartParameter : upperStartParameter, forward ? upperStartParameter : lowerStartParameter);
			theCurrentRoute.AppendGoalState(state);
			if (requireJoinPoint) {
				forward = parameterOnNearestRoadToVehicle < parameterOnNearestRoadToTarget;
				AISearchRouteFinderStateClass joinState(newGoalRoadPointer, newStartLanePointer, nullptr, nullptr,
					forward ? upperStartParameter : lowerStartParameter, forward ? 1.0f : 0.0f);
				theCurrentRoute.AppendGoalState(joinState);
			}
			updateDone = true;
		}
	}
	if (updateDone) return;
	bool withOnly = false;
	bool againstOnly = false;
	if (driveAsCiv) {
		if (direction == AIDirectionWith) withOnly = true;
		else againstOnly = true;
	} else if (isTank || (15.0f < vehicleSpeed && inCommitToDirection)) {
		MAv4 tangent = newStartRoadPointer->tangentDirectionUnit(parameterOnNearestRoadToVehicle);
		float t[4];
		memcpy(t, &tangent, 16);
		MAreal testValue = (t[0] * vehicleHeadingVector.m_s + t[1] * 0.0f) + t[2] * vehicleHeadingVector.m_t;
		if (testValue < -0.70710677f) againstOnly = true;
		else if (0.70710677f < testValue) withOnly = true;
	}
	if (withOnly) this->m_startStateA = AISearchRouteFinderStateClass(newStartRoadPointer, newStartLanePointer, nullptr, nullptr, lowerStartParameter, upperStartParameter);
	else this->m_startStateA = AISearchRouteFinderStateClass(newStartRoadPointer, newStartLanePointer, nullptr, nullptr, upperStartParameter, lowerStartParameter);
	if (againstOnly) this->m_startStateB = AISearchRouteFinderStateClass(newStartRoadPointer, newStartLanePointer, nullptr, nullptr, upperStartParameter, lowerStartParameter);
	else this->m_startStateB = AISearchRouteFinderStateClass(newStartRoadPointer, newStartLanePointer, nullptr, nullptr, lowerStartParameter, upperStartParameter);
	this->m_goalStateA = AISearchRouteFinderStateClass(newGoalRoadPointer, nullptr, nullptr, nullptr, AIExtremityStart);
	this->m_goalStateB = AISearchRouteFinderStateClass(newGoalRoadPointer, nullptr, nullptr, nullptr, AIExtremityEnd);
	this->m_bRouteUpdateRequired = true;
}

// 0x12b9e0 AISearchRouteFinderClass::UpdateRoute
bool AISearchRouteFinderClass::UpdateRoute(struct AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_ &theCurrentRoute, bool targetSet) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AISearchRouteFinderStateClass newState;
	// struct AISearchRouteFinderStateClass testState;
	// uint8 failureCount;
	// Hand-written from the asm (0x12b9e0). back() of the route list is inlined (node of m_end.prev).
	auto &route = theCurrentRoute.m_theRoute;
	typedef fuz_inline::node_t<decltype(route)> RouteNode;
	if (!this->m_bRouteUpdateRequired) return false;
	this->m_bRouteUpdateRequired = false;
	if (!targetSet) {
		if (route.m_allocator.m_size == 0) theCurrentRoute.AppendGoalState(this->m_startStateB);
		AISearchRouteFinderStateClass newState;
		AISearchRouteFinderStateClass testState;
		uint8 failureCount = 5;
		if (!((int)route.m_allocator.m_size < 3)) return true;
		for (;;) {
			if (route.m_allocator.m_size == 0) return false;
			AISearchRouteFinderStateClass &back = fuz_inline::value<RouteNode>(route.m_end.prev);
			if (this->m_pAISearchRouteFinderRoadMap->GetRandomSuccessor(back, newState, true, true) &&
				this->m_pAISearchRouteFinderRoadMap->GetRandomSuccessor(newState, testState, true, true)) {
				theCurrentRoute.AppendGoalState(newState);
			} else {
				theCurrentRoute.DeleteGoalState();
				failureCount = (uint8)(failureCount - 1);
			}
			if (!((int)route.m_allocator.m_size < 3)) return true;
			if (failureCount == 0) return true;
		}
	}
	AISearchRouteFinderStateClass *targetState = &this->m_goalStateA;
	if (route.m_allocator.m_size != 0) {
		MAreal cost = this->m_pAISearchRouteFinderRoadMap->GetStateTransitionCost(fuz_inline::value<RouteNode>(route.m_end.prev), *targetState);
		if (cost < 999998.0f) {                                                 // 0x497423e0
			theCurrentRoute.AppendGoalState(*targetState);
			return true;
		}
		AISearchRouteFinderStateClass *currentState = route.m_allocator.m_size != 0 ? &fuz_inline::value<RouteNode>(route.m_end.prev) : nullptr;
		cost = this->m_pAISearchRouteFinderRoadMap->GetStateTransitionCost(*currentState, this->m_goalStateB);
		if (cost < 999998.0f) {
			theCurrentRoute.AppendGoalState(this->m_goalStateB);
			return true;
		}
	}
	this->theAISearchAStar.SetTwinStartAndGoalStates(this->m_startStateA, this->m_startStateB, *targetState, this->m_goalStateB);
	if (this->PerformNStepSearch(100) != SEARCH_STATUS_SUCCEEDED) {
		this->m_pAISearchRouteFinderRoadMap->m_ui8PermittedRoadTypeFlags = 0;
		this->PerformNStepSearch(100);
	}
	this->CopySolutionRouteFullToRouteClass(theCurrentRoute);
	this->theAISearchAStar.FreeAllNodes();
	return true;
}

// 0x12bc00 AISearchRouteFinderClass::CopySolutionRouteFullToRouteClass
void AISearchRouteFinderClass::CopySolutionRouteFullToRouteClass(struct AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_ &theRouteToPutThemIn) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AISearchRouteFinderStateClass *temp;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	auto *theRouteToPutThemIn__p = &theRouteToPutThemIn;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  size_t sVar3;
  int iVar5;
  AISearchRouteFinderStateClass *stateToAppend;
  
  iVar5 = (theRouteToPutThemIn__p->m_theRoute).m_allocator.m_size - 1;
  if (iVar5 != -1) {
    do {
      pfVar1 = (theRouteToPutThemIn__p->m_theRoute).m_end.prev;
      iVar5 = iVar5 + -1;
      pfVar2 = pfVar1->prev;
      pfVar1->prev = (theRouteToPutThemIn__p->m_theRoute).m_allocator.m_next_free;
      (theRouteToPutThemIn__p->m_theRoute).m_allocator.m_next_free = pfVar1;
      sVar3 = (theRouteToPutThemIn__p->m_theRoute).m_allocator.m_size;
      (theRouteToPutThemIn__p->m_theRoute).m_allocator.m_num_freed =
           (theRouteToPutThemIn__p->m_theRoute).m_allocator.m_num_freed + 1;
      (theRouteToPutThemIn__p->m_theRoute).m_allocator.m_size = sVar3 - 1;
      pfVar2->next = &(theRouteToPutThemIn__p->m_theRoute).m_end;
      (theRouteToPutThemIn__p->m_theRoute).m_end.prev = pfVar2;
    } while (iVar5 != -1);
  }
  // GetSolutionStart / GetSolutionNext (inlined): walk the solution from the start through m_pChild
  struct Node__14_29955 *solution = (this->theAISearchAStar).m_pStartA;
  stateToAppend = (AISearchRouteFinderStateClass *)0x0;
  if (solution != nullptr) {
    stateToAppend = &solution->m_StateRep;
  }
  (this->theAISearchAStar).m_pCurrentSolutionNode = solution;
  while (stateToAppend != (AISearchRouteFinderStateClass *)0x0) {
    ((AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_ *)(theRouteToPutThemIn__p))->AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_::AppendGoalState(*(stateToAppend));
    solution = (this->theAISearchAStar).m_pCurrentSolutionNode;
    stateToAppend = (AISearchRouteFinderStateClass *)0x0;
    if (solution != nullptr) {
      solution = solution->m_pChild;
      if (solution != nullptr) {
        stateToAppend = &solution->m_StateRep;
        (this->theAISearchAStar).m_pCurrentSolutionNode = solution;
      }
    }
  }
  return;
}

// 0x12bde8 AISearchRouteFinderClass::AISearchRouteFinderClass
AISearchRouteFinderClass::AISearchRouteFinderClass() {
                    /* end of inlined section */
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
  this->m_pAISearchRouteFinderRoadMap = nullptr;

  this->m_bRouteFound = false;
  this->m_bRouteUpdateRequired = false;
}

// 0x12be78 AISearchRouteFinderClass::Initialise
void AISearchRouteFinderClass::Initialise(struct AISearchRouteFinderRoadMapClass &theRoadMapIn, struct FixedSizeAllocator_AISearchAStarClass_AISearchRouteFinderRoadMapClass_AISearchRouteFinderStateClass___Node_ &RouteFinderMemIn) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AISearchRouteFinderRoadMapClass &theMapIn;
  (this->theAISearchAStar).m_Map = (&theRoadMapIn);
  (this->theAISearchAStar).m_eStatus = SEARCH_STATUS_INITIALISED;
  (this->theAISearchAStar).m_pFixedSizeAllocator = (&RouteFinderMemIn);
  this->m_pAISearchRouteFinderRoadMap = (&theRoadMapIn);
  return;
}

// 0x12bea8 AISearchRouteFinderClass::PerformNStepSearch
eSearchStatus AISearchRouteFinderClass::PerformNStepSearch(unsigned short steps) {
	// locals in the PS2 build (incl. inlined callees):
	// eSearchStatus currentStatus;
	eSearchStatus currentStatus = this->theAISearchAStar.m_eStatus;
	while (steps != 0 && currentStatus == SEARCH_STATUS_SEARCHING) {
		currentStatus = this->theAISearchAStar.SearchStep();
		steps = (unsigned short)(steps - 1);
	}
	return currentStatus;
}

// 0x12bf30 AISearchRouteFinderClass::Cleanup
void AISearchRouteFinderClass::Cleanup() {
  if (this->m_bRouteUpdateRequired != false) {
    ((AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass_ *)(&this->theAISearchAStar))->FreeAllNodes();
    this->m_bRouteUpdateRequired = false;
  }
  return;
}

