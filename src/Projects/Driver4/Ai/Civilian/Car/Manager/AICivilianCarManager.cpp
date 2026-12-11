// STATUS: PORTED (0x1044c0 PASS, but the tester probably never reaches its per-car body: half the trials crash on a null iterator slot, the rest look like all-end slots; body reviewed by hand against asm)
// bucket: manual   PS2 file: Projects/Driver4/Ai/Civilian/Car/Manager/AICivilianCarManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Civilian/Car/Manager/AICivilianCarManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x1040c0 AICivilianCarManagerClass::AICivilianCarManagerClass
AICivilianCarManagerClass::AICivilianCarManagerClass() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ *AICivilianCarListIteratorArrayIterator;
  array_fuz__fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____1920_
  *paVar1;
  array_fuz__fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____1920_
  *paVar2;
  fixed_list_node_pointers *pfVar3;
  
  pfVar3 = &(this->m_AICivilianCarList).m_end;
  (this->m_AICivilianCarList).m_end.prev = pfVar3;
  paVar2 = &this->m_AICivilianCarListIteratorArray;
  (this->m_AICivilianCarList).m_allocator.m_num_freed = 0;
                    /* inlined from Z:/SDK/boost/boost/array.hpp */
  (this->m_AICivilianCarList).m_allocator.m_size = 0;
  (this->m_AICivilianCarList).m_allocator.m_next_free = (fixed_list_node_pointers *)this;
  (this->m_AICivilianCarList).m_end.next = pfVar3;
                    /* end of inlined section */
  this->m_AICivilianCarListIteratorArrayIndex = 0;
  if (paVar2 != (array_fuz__fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____1920_ *)&this->m_AICivilianCarListIteratorArrayIndex) {
    paVar1 = paVar2;
    do {
      paVar1->elems[0].debug.ptr = pfVar3;
      paVar2 = (array_fuz__fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____1920_ *)(paVar2->elems + 1);
      paVar1 = (array_fuz__fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____1920_ *)(paVar1->elems + 1);
    } while (paVar2 != (array_fuz__fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____1920_ *)&this->m_AICivilianCarListIteratorArrayIndex);
  }
}

typedef struct fixed_node_AICivilianCarClass_fuz__fixed_list_node_pointers_ AICivCarNode;

// Inlined in both AddAIVehicle overloads: after push_front, give the new front car to a free
// iterator slot (std::find of end() over the iterator array) and return its value
static AICivilianCarAutoPtrClass AICivCarManagerFinishAdd(AICivilianCarManagerClass *self, AIVehicleAutoPtrClass AIVehicleAutoPtr) {
	struct fixed_list_node_pointers *endNode = &self->m_AICivilianCarList.m_end;
	AICivCarNode *front = (AICivCarNode *)self->m_AICivilianCarList.m_end.next;
	front->value.setChangingLaneTime(3.5f);
	AIVehicleAutoPtr->GetVirtualVehiclePtr()->m_rNewJourneyParameter = ((AICivCarNode *)self->m_AICivilianCarList.m_end.next)->value.m_closestJourneyParameter;
	AIVehicleAutoPtr->GetVirtualVehiclePtr()->m_rOldJourneyParameter = ((AICivCarNode *)self->m_AICivilianCarList.m_end.next)->value.m_closestJourneyParameter;
	struct AIVirtualVehicleClass *vv = AIVehicleAutoPtr->GetVirtualVehiclePtr();
	vv->m_rLastCalculatedJourneyParameter = ((AICivCarNode *)self->m_AICivilianCarList.m_end.next)->value.m_closestJourneyParameter;
	auto &elems = self->m_AICivilianCarListIteratorArray.elems;
	const size_t n = sizeof(elems) / sizeof(elems[0]);
	size_t i = 0;
	while (i < n && elems[i].debug.ptr != endNode) {
		++i;
	}
	if (i == n) {
		return nullptr;
	}
	elems[i].debug.ptr = self->m_AICivilianCarList.m_end.next;
	return &((AICivCarNode *)self->m_AICivilianCarList.m_end.next)->value;
}

// 0x104130 AICivilianCarManagerClass::AICivilianCarManagerAddAIVehicle
AICivilianCarAutoPtrClass AICivilianCarManagerClass::AICivilianCarManagerAddAIVehicle(AIVehicleAutoPtrClass AIVehicleAutoPtr, struct AI__Road__NormalLane__Class *lanePtr, AIExtremityEnum AILaneExitAIExtremity, bool approximateWheelGroundHeight, bool useHorn) {
	if (!(this->m_AICivilianCarList.m_allocator.m_size < 0x20)) {
		return nullptr;
	}
	{
		AICivilianCarClass car(AIVehicleAutoPtr, lanePtr, AILaneExitAIExtremity, approximateWheelGroundHeight, useHorn, true);
		this->m_AICivilianCarList.push_front(car);
	}   // ~AICivilianCarClass: only its m_journey has a destructor (PS2: ~Class(&car.m_journey, 2))
	return AICivCarManagerFinishAdd(this, AIVehicleAutoPtr);
}

// 0x104238 AICivilianCarManagerClass::AICivilianCarManagerAddAIVehicle
AICivilianCarAutoPtrClass AICivilianCarManagerClass::AICivilianCarManagerAddAIVehicle(AIVehicleAutoPtrClass AIVehicleAutoPtr, struct AI__Civilian__Journey__Class &journey, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired) {
	if (!(this->m_AICivilianCarList.m_allocator.m_size < 0x20)) {
		return nullptr;
	}
	{
		AICivilianCarClass car(AIVehicleAutoPtr, journey, approximateWheelGroundHeight, useHorn, journeyUpdatesAreRequired);
		this->m_AICivilianCarList.push_front(car);
	}
	return AICivCarManagerFinishAdd(this, AIVehicleAutoPtr);
}

// 0x104340 AICivilianCarManagerClass::AICivilianCarManagerRemoveAIVehicle
void AICivilianCarManagerClass::AICivilianCarManagerRemoveAIVehicle(AIVehicleAutoPtrClass AIVehicleAutoPtr, AICivilianRoadMapAutoPtrClass AICivilianRoadMapAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// AIVehicleAutoPtrClass AIVehicleAutoPtr;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __last;
	// struct AICivilianCarIsAIVehicleFindIfClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ *AICivilianCarListIteratorArrayIterator;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &lhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	struct fixed_list_node_pointers *endNode = &this->m_AICivilianCarList.m_end;
	struct fixed_list_node_pointers *first = this->m_AICivilianCarList.m_end.next;
	while (first != endNode && !((AICivCarNode *)first)->value.isAIVehicle(AIVehicleAutoPtr)) {
		first = first->next;
	}
	if (first == endNode) {
		return;
	}
	AICivCarNode *node = (AICivCarNode *)first;
	struct CAutoPtr_IVehicle_int_ piVehicle = AIVehicleAutoPtr->vehicleAutoPtr();
	if (piVehicle.m_pPointer != nullptr) {
		struct CAutoPtr_IHandling_int_ handling = piVehicle.m_pPointer->GetHandling();   // vtable[26]
		// PS2: slot 2 of the IAIHandlingOverride base (+0xc) of IHandlingInternal
		static_cast<IAIHandlingOverride *>(static_cast<IHandlingInternal *>(handling.m_pPointer))->UseAIOverrideHandling((eCheatSettings)0);
	}
	struct AI__Road__NormalLane__Class *blockLane = node->value.blockageLanePtr();
	if (blockLane != nullptr) {
		// dpl.h types the parameter AI::Road::Class (STABS name collision); the mangled name is NormalLane::Class
		AICivilianRoadMapAutoPtr->removeBlockage(*reinterpret_cast<struct AI__Road__Class *>(blockLane));
	}
	auto &elems = this->m_AICivilianCarListIteratorArray.elems;
	for (size_t i = 0; i < sizeof(elems) / sizeof(elems[0]); ++i) {
		if (elems[i].debug.ptr == first) {
			elems[i].debug.ptr = endNode;
		}
	}
	struct fixed_list_node_pointers *prev = first->prev;
	struct fixed_list_node_pointers *next = first->next;
	prev->next = next;
	next->prev = prev;
	node->value.m_journey.~AI__Civilian__Journey__Class();
	first->prev = this->m_AICivilianCarList.m_allocator.m_next_free;   // free list threads through the first word
	this->m_AICivilianCarList.m_allocator.m_next_free = first;
	this->m_AICivilianCarList.m_allocator.m_num_freed = this->m_AICivilianCarList.m_allocator.m_num_freed + 1;
	this->m_AICivilianCarList.m_allocator.m_size = this->m_AICivilianCarList.m_allocator.m_size - 1;
}

typedef struct fixed_node_AI__Civilian__Journey__SegmentTypeEnum_fuz__fixed_list_node_pointers_ MCTypeNode;
typedef struct fixed_node_AI__Civilian__Journey__RoadNormalLaneSegmentClass_fuz__fixed_list_node_pointers_ MCLaneNode;
typedef struct fixed_node_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass_fuz__fixed_list_node_pointers_ MCJuncNode;
typedef struct fixed_node_AI__Civilian__Journey__SegmentClass___fuz__fixed_list_node_pointers_ MCSegPtrNode;

// fixed_list const_iterator advanced n times (inlined std::advance)
static struct fixed_list_node_pointers *MCAdvance(struct fixed_list_node_pointers *p, uint32_t n) {
	while (n != 0) {
		p = p->next;
		--n;
	}
	return p;
}
static int MCSegType(struct AICivilianCarClass &car, uint32_t index) {
	return (int)((MCTypeNode *)MCAdvance(car.m_journey.m_segmentTypeList.m_end.next, index))->value;
}
static MCLaneNode *MCLaneSeg(struct AICivilianCarClass &car, uint32_t index) {
	return (MCLaneNode *)MCAdvance(car.m_journey.m_roadNormalLaneSegmentList.m_end.next, index);
}
static MCJuncNode *MCJuncSeg(struct AICivilianCarClass &car, uint32_t index) {
	return (MCJuncNode *)MCAdvance(car.m_journey.m_roadNormalLaneJunctionExitSegmentList.m_end.next, index);
}
static unsigned int MCNumSegs(struct AICivilianCarClass &car) {
	return (unsigned int)car.m_journey.m_segmentTypeList.m_allocator.m_size;
}
// inlined HamsterRandomClass::asInt32
static int32_t MCRandom(struct HamsterRandomClass &r) {
	int idx = (r.m_index != 0) ? r.m_index - 1 : 16;
	r.m_index = idx;
	r.m_state[idx] = (int32_t)((uint32_t)r.m_state[idx] + (uint32_t)r.m_state[(idx + 5) % 17]);
	return r.m_state[r.m_index];
}
// boundary speed of a junction exit spline curvature (unchanged for an unknown curvature)
static float MCCurvatureSpeed(Enum__6_12975 curvature, float speed) {
	switch ((int)curvature) {
	case 1: return 20.0f;   // Wobble
	case 0: return 27.0f;   // Straight
	case 2: return 5.0f;    // Corner
	case 3: return 27.0f;   // NumberOf
	default: return speed;
	}
}
static float MCClamp3To27(float x) {
	if (27.0f < x) {
		return 27.0f;
	}
	if (x < 3.0f) {
		return 3.0f;
	}
	return x;
}
static void MCGet(const struct MAv4 &v, float out[4]) { memcpy(out, &v.m_Vector, 16); }
static struct MAv4 MCMake(const float in[4]) {
	struct MAv4 v;
	memcpy(&v.m_Vector, in, 16);
	return v;
}
static struct MAv4 MCZeroV4() {
	float z[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	return MCMake(z);
}
// heading difference wrapped into [-pi, pi]
static float MCWrapPi(float a) {
	const float pi = BITCAST(float, 0x40490fdbu);
	const float twoPi = BITCAST(float, 0x40c90fdbu);
	if (pi < a) {
		do {
			a = a - twoPi;
		} while (pi < a);
	}
	if (a < -pi) {
		do {
			a = a + twoPi;
		} while (a < -pi);
	}
	return a;
}
// length of the first line (direction 0) or last line (direction != 0) of a road
static float MCRoadEndLineLength(struct AI__Road__Class *road, AIDirectionEnum direction) {
	if (direction == 0) {
		return road->splineArray()->lineArray()[0].m_length;
	}
	unsigned char splineArraySize = road->splineArraySize();
	unsigned char lineArraySize = road->splineArray()[splineArraySize - 1].m_lineArraySize;
	struct AI__Spline__LineClass *lines = road->splineArray()[splineArraySize - 1].lineArray();
	return lines[lineArraySize - 1].m_length;
}
// inlined lane-change decision of AICivilianCarManagerManipulateCars (asm 0x104ad4..0x105028)
static void MCTryChangeLane(AICivilianCarManagerClass *self, AICivCarNode *node, AICivilianRoadMapAutoPtrClass AICivilianRoadMapAutoPtr, AICivilianCarIndicateEnum suggested) {
	struct AICivilianCarClass &car = node->value;
	float closestParameter = car.m_closestJourneyParameter;
	unsigned int segmentIndex = car.m_journey.segmentIndex(closestParameter);
	// lane segments up to and including segmentIndex
	unsigned int AILaneSegmentIndex = 0;
	unsigned int index = 0;
	do {
		int type = MCSegType(car, index);
		if (type != 1 && type < 2 && type == 0) {
			AILaneSegmentIndex = AILaneSegmentIndex + 1;
		}
		index = index + 1;
	} while (!(segmentIndex < index));
	if (AILaneSegmentIndex != 0) {
		AILaneSegmentIndex = AILaneSegmentIndex - 1;
	}
	if (MCSegType(car, segmentIndex) != 0) {
		return;
	}
	struct AI__Road__NormalLane__Class *lanePtr = MCLaneSeg(car, AILaneSegmentIndex)->value.m_roadNormalLanePtr;
	AIDirectionEnum direction = MCLaneSeg(car, AILaneSegmentIndex)->value.m_direction;
	struct AI__Road__Class *roadPtr = lanePtr->roadPtr();
	if (roadPtr->splineCurvature() != 0) {
		return;
	}
	if (roadPtr->seperatedLanes()) {
		return;
	}
	float segmentParameter = car.m_journey.segmentParameter(closestParameter);
	float distanceToEndOfAIRoad = (1.0f - segmentParameter) * roadPtr->m_length;
	if (suggested == 0) {
		if (!(100.0f < distanceToEndOfAIRoad)) {
			return;
		}
	} else if (!(50.0f < distanceToEndOfAIRoad)) {
		return;
	}
	unsigned char roadNormalLaneIndex = roadPtr->normalLaneIndex(*lanePtr, direction);
	if (roadNormalLaneIndex == 0xff) {
		return;
	}
	unsigned char laneCount = roadPtr->m_normalLaneArraySizeArray[direction];
	if (laneCount < 2) {
		return;
	}
	bool foundNonParallelLane = false;
	unsigned char laneIndex = 0;
	do {
		struct AI__Road__NormalLane__Class &lane = roadPtr->normalLane(direction, laneIndex);
		if (lane.offsetArraySize() != 0) {
			foundNonParallelLane = true;
		}
		laneIndex = (unsigned char)(laneIndex + 1);
	} while (laneIndex < laneCount && !foundNonParallelLane);
	if (foundNonParallelLane) {
		return;
	}
	unsigned char changeAILaneIndex;
	AICivilianCarIndicateEnum changeLaneDirection;
	if (roadNormalLaneIndex == 0) {
		changeAILaneIndex = 1;
		changeLaneDirection = AICivilianCarIndicateRight;
	} else if (laneCount - 1 == roadNormalLaneIndex) {
		changeAILaneIndex = (unsigned char)(laneCount - 2);
		changeLaneDirection = AICivilianCarIndicateLeft;
	} else if (suggested != 0) {
		changeAILaneIndex = (unsigned char)((suggested == 1) ? roadNormalLaneIndex - 1 : roadNormalLaneIndex + 1);
		changeLaneDirection = suggested;
	} else if (MCRandom(car.m_AIVehicleAutoPtr->m_hamsterRandom) >= 0) {
		changeAILaneIndex = (unsigned char)(roadNormalLaneIndex - 1);
		changeLaneDirection = AICivilianCarIndicateLeft;
	} else {
		changeAILaneIndex = (unsigned char)(roadNormalLaneIndex + 1);
		changeLaneDirection = AICivilianCarIndicateRight;
	}
	struct AI__Road__NormalLane__Class *changeLanePtr = roadPtr->normalLaneArray(direction) + changeAILaneIndex;
	// dpl.h types the parameter AI::Road::Class (STABS name collision); the mangled name is NormalLane::Class
	if (AICivilianRoadMapAutoPtr->blocked(*reinterpret_cast<struct AI__Road__Class *>(changeLanePtr))) {
		return;
	}
	if (changeLanePtr->culDeSac()) {
		return;
	}
	bool blockedByInnerAICivilianCar = false;
	struct fixed_list_node_pointers *endNode = &self->m_AICivilianCarList.m_end;
	struct fixed_list_node_pointers *inner = self->m_AICivilianCarList.m_end.next;
	while (inner != endNode && !blockedByInnerAICivilianCar) {
		struct AICivilianCarClass &innerCar = ((AICivCarNode *)inner)->value;
		if (((MCTypeNode *)innerCar.m_journey.m_segmentTypeList.m_end.next)->value == 0 &&
				((MCLaneNode *)innerCar.m_journey.m_roadNormalLaneSegmentList.m_end.next)->value.m_roadNormalLanePtr == changeLanePtr) {
			float innerSegmentParameter = innerCar.m_journey.segmentParameter(innerCar.m_closestJourneyParameter);
			float tolerance;
			if (suggested == 0) {
				tolerance = roadPtr->reciprocalLength() * 30.0f;
			} else {
				tolerance = roadPtr->reciprocalLength() * 10.0f;
			}
			if (fabsf(innerSegmentParameter - segmentParameter) < tolerance) {
				blockedByInnerAICivilianCar = true;
			}
		}
		inner = inner->next;
	}
	if (blockedByInnerAICivilianCar) {
		return;
	}
	car.m_eSuggestedLaneChange = AICivilianCarIndicateOff;
	car.journeyChangeLane(changeLanePtr, direction == 1);
	car.setChangingLaneTime(3.5f);
	uint32_t r = (uint32_t)MCRandom(car.m_AIVehicleAutoPtr->m_hamsterRandom);
	car.setChangeLaneTime((float)r * BITCAST(float, 0x2f800000u) * 30.0f + 6.0f);
	car.setChangeLaneIndicate(changeLaneDirection);
}
static float MCDot3(const float a[4], const float b[4]) {
	float p[4];
	for (int k = 0; k < 4; ++k) {
		p[k] = a[k] * b[k];
	}
	return (p[0] + p[1]) + p[2];
}
// inlined moving-object obstacle test of AICivilianCarManagerManipulateCars (asm 0x1068f4..0x106e44)
static void MCConsiderMovingObject(AICivilianCarManagerClass *self, AICivCarNode *node, AICivilianRoadMapAutoPtrClass AICivilianRoadMapAutoPtr,
		struct MovingObjectManagerElementClass &element, const float carPos[4], const float headingDirection[4], const float headingBinormal[4],
		float AICivilianCarRadius, float AICivilianCarHeight, float AICivilianCarRearAIJourneyParameter, float AICivilianCarFrontAIJourneyParameter,
		float closestJourneyParameter, float journeyLength, struct AI__Road__NormalLane__Class *AICivilianCarClosestLanePtr,
		bool obstructed, float stopDistance, float &obstacleDistance, float &obstacleSpeed, bool &keepDistanceFromObstacle,
		bool &hornObstacle, bool &closeToPlayer) {
	struct AICivilianCarClass &car = node->value;
	struct IMovingObject *movingObject = element.m_ptr.m_pPointer;
	struct MAv4 movingObjectPosition = movingObject->GetPosition();
	float mp[4], d[4];
	MCGet(movingObjectPosition, mp);
	for (int k = 0; k < 4; ++k) {
		d[k] = mp[k] - carPos[k];
	}
	float movingObjectRadius = movingObject->GetBoundingRadius();
	if (element.m_type != MovingObjectManagerTypePlayer) {
		float p[4];
		for (int k = 0; k < 4; ++k) {
			p[k] = headingDirection[k] * d[k];
		}
		if (((p[0] + p[1]) + p[2]) + p[3] < 0.0f) {
			return;   // behind
		}
	}
	float distanceSquared = MCDot3(d, d);
	float range = AICivilianCarRadius + 30.0f + movingObjectRadius;
	if (!(distanceSquared < range * range)) {
		return;
	}
	if (element.m_type == MovingObjectManagerTypePlayer) {
		VehicleAcquisitionAutoPtrClass vehicleAcquisition = vehicleAcquisitionGetSingleton();
		float maximumDistance = vehicleAcquisition->acquirableVehicleManagerMaximumDistance();
		if (distanceSquared < maximumDistance * maximumDistance) {
			closeToPlayer = true;
		}
	}
	float movingObjectAICivilianCarAIJourneyAICurveClosestPositionDistanceSquared = 0.0f;
	struct MAv4 movingObjectAICivilianCarAIJourneyAICurveClosestPosition = MCZeroV4();
	float movingObjectParameter = car.m_journey.closestParameter(movingObjectPosition, movingObjectAICivilianCarAIJourneyAICurveClosestPositionDistanceSquared, movingObjectAICivilianCarAIJourneyAICurveClosestPosition);
	float cp[4], e[4];
	MCGet(movingObjectAICivilianCarAIJourneyAICurveClosestPosition, cp);
	for (int k = 0; k < 4; ++k) {
		e[k] = cp[k] - mp[k];
	}
	float horizontalSquared = e[0] * e[0] + e[2] * e[2];
	float lateralRange = movingObjectRadius + 4.5f;
	float movingObjectHeight = movingObject->movingObjectHeight();
	if (!(horizontalSquared < lateralRange * lateralRange)) {
		return;
	}
	if (!(fabsf(e[1]) < movingObjectHeight + AICivilianCarHeight)) {
		return;
	}
	if (!(0.0f < (movingObjectParameter - AICivilianCarRearAIJourneyParameter) * journeyLength + movingObjectRadius)) {
		return;
	}
	// is the moving object one of the other civilian cars?
	bool foundInnerAICivilianCar = false;
	struct fixed_list_node_pointers *endNode = &self->m_AICivilianCarList.m_end;
	struct fixed_list_node_pointers *inner = self->m_AICivilianCarList.m_end.next;
	while (inner != endNode && !foundInnerAICivilianCar) {
		if ((struct fixed_list_node_pointers *)node != inner && ((AICivCarNode *)inner)->value.AIVehicleVehicleIsMovingObject(element.m_ptr)) {
			foundInnerAICivilianCar = true;
		} else {
			inner = inner->next;
		}
	}
	float movingHeading = movingObject->GetHeading();
	float movingSin = vu0_sin(movingHeading);
	float movingCos = vu0_cos(movingHeading);
	float movingDirection[4] = {movingSin, 0.0f, movingCos, 0.0f};
	float movingBinormal[4] = {-movingCos, 0.0f, movingSin, 0.0f};
	struct MAv4 movingObjectVelocity = movingObject->GetVelocity();
	float binormalDistance = fabsf(MCDot3(e, movingBinormal));
	float tangentDistance = fabsf(MCDot3(e, movingDirection));
	float halfWidth = movingObject->movingObjectWidth() * BITCAST(float, 0x3f4ccccdu);
	float halfLength = movingObject->movingObjectLength();
	if (!(tangentDistance < halfLength + 0.75f)) {
		return;
	}
	if (!(binormalDistance < halfWidth + 0.75f)) {
		return;
	}
	if (!(0.0f < (movingObjectParameter - closestJourneyParameter) * journeyLength + movingObjectRadius)) {
		return;
	}
	float distance = (movingObjectParameter - AICivilianCarFrontAIJourneyParameter) * journeyLength - movingObjectRadius;
	if (!(distance < obstacleDistance)) {
		return;
	}
	obstacleDistance = distance;
	ObstacleLocationEnum obstacleLocation = (ObstacleLocationEnum)0;
	float mv[4];
	MCGet(movingObjectVelocity, mv);
	float side = MCDot3(headingBinormal, d);
	obstacleSpeed = MCDot3(mv, headingDirection);
	if (side <= 0.0f) {
		obstacleLocation = (ObstacleLocationEnum)2;
	}
	keepDistanceFromObstacle = true;
	bool blockage = false;
	if (foundInnerAICivilianCar) {
		struct AICivilianCarClass &innerCar = ((AICivCarNode *)inner)->value;
		hornObstacle = false;
		if (innerCar.m_AIVehicleAutoPtr->AIVehicleDriverIsDead()) {
			blockage = true;
		} else if (innerCar.AIVehicleAwayFromJourney()) {
			blockage = true;
		}
	} else {
		if (element.m_type != MovingObjectManagerTypePlayer) {
			hornObstacle = true;
		} else if (!obstructed) {
			hornObstacle = true;
		} else if (30.0f < stopDistance) {
			hornObstacle = true;
		} else {
			float playerHeading = movingObject->GetHeading();
			float playerDirection[4] = {vu0_sin(playerHeading), 0.0f, vu0_cos(playerHeading), 0.0f};
			if (MCDot3(headingDirection, playerDirection) < 0.0f) {
				hornObstacle = true;
			}
		}
		blockage = true;
	}
	if (!blockage) {
		return;
	}
	if (car.speed() * 4.0f < distance) {
		car.m_eSuggestedLaneChange = (obstacleLocation == 0) ? AICivilianCarIndicateRight : AICivilianCarIndicateLeft;
	} else {
		car.m_eSuggestedLaneChange = AICivilianCarIndicateOff;
	}
	// dpl.h types the parameter AI::Road::Class (STABS name collision); the mangled name is NormalLane::Class
	AICivilianRoadMapAutoPtr->addBlockage(*reinterpret_cast<struct AI__Road__Class *>(AICivilianCarClosestLanePtr));
	car.setBlockageLanePtr(AICivilianCarClosestLanePtr);
}
static float MCDot4(const float a[4], const float b[4]) {
	float p[4];
	for (int k = 0; k < 4; ++k) {
		p[k] = a[k] * b[k];
	}
	return ((p[0] + p[1]) + p[2]) + p[3];
}
static void MCGetM(const struct MAm4 &m, float out[4][4]) { memcpy(out, &m.m_Matrix, 64); }
static struct MAm4 MCMakeM(const float in[4][4]) {
	struct MAm4 m;
	memcpy(&m.m_Matrix, in, 64);
	return m;
}
static struct MAq MCMakeQ(const float in[4]) {
	struct MAq q;
	memcpy(&q.m_Quaternion, in, 16);
	return q;
}
static void MCGetQ(const struct MAq &q, float out[4]) { memcpy(out, &q.m_Quaternion, 16); }
static struct MAv3 MCMakeV3(const float in[4]) {
	struct MAv3 v;
	memcpy(&v.m_Vector, in, 16);
	return v;
}
// quaternion of a spline line orientation (VU0: x moved, y/z added to vf0, w multiplied by vf0.w)
static struct MAq MCLineQuat(const struct AI__Spline__LineClass &line) {
	float q[4] = {line.m_orientationX, 0.0f + line.m_orientationY, 0.0f + line.m_orientationZ, 1.0f * line.m_orientationW};
	return MCMakeQ(q);
}
// inlined virtual vehicle (no IVehicle) movement of AICivilianCarManagerManipulateCars (asm 0x107498..0x108264)
static void MCStepVirtualVehicle(AICivCarNode *node, AIVehicleAutoPtrClass AIVehiclePtr, struct SVehicleManipulationPacket &vehicleManipulationPacket,
		float previousNumberOfStepsBetweenAICivilianCarStepReciprocal) {
	struct AICivilianCarClass &car = node->value;
	const float pi = BITCAST(float, 0x40490fdbu);
	const float twoPi = BITCAST(float, 0x40c90fdbu);
	struct AIVirtualVehicleClass *AIVirtualVehicle = AIVehiclePtr->GetVirtualVehiclePtr();
	struct MAv4 velocity = AIVirtualVehicle->GetVelocity();
	float vel[4];
	MCGet(velocity, vel);
	float currentSpeed = sqrtf(MCDot4(vel, vel));
	float topSpeed = (currentSpeed < 0.0f) ? TopSpeedReverse : TopSpeedForward;
	float normalisedSpeed = currentSpeed * (1.0f / topSpeed);
	float gainGradient = GainGrad * car.m_AIVehicleAutoPtr->m_rNumberOfStepsBetweenAICivilianCarStep * BITCAST(float, 0x3d088889u);
	bool handbrake = vehicleManipulationPacket.bHandbrake;
	float actualThrust = 0.0f;
	if (handbrake) {
		gainGradient = gainGradient * 10.0f;
	} else {
		actualThrust = vehicleManipulationPacket.fThrust;
		if (actualThrust < 0.0f) {
			gainGradient = gainGradient * 8.0f;
		}
	}
	float newSpeed = currentSpeed + gainGradient * (actualThrust - normalisedSpeed);
	if (newSpeed < 0.0f) {
		newSpeed = 0.0f;
	} else if (handbrake && newSpeed < 1.0f) {
		newSpeed = 0.0f;
	}
	struct CGameTime *gameTime = (struct CGameTime *)_7hamster_g_aSingletons[0x25];
	uint32_t frames = (uint32_t)gameTime->m_nGameFrame - AIVirtualVehicle->m_ui32StepGameFrame;
	float stepFraction = ((float)frames + gameTime->m_fStepFraction) * previousNumberOfStepsBetweenAICivilianCarStepReciprocal;
	AIVirtualVehicle->m_ui32StepGameFrame = (uint32_t)((struct CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	struct MAm4 currentTransformationMatrix = AIVirtualVehicle->m_mam4NewTransformationMatrix;
	if (stepFraction < BITCAST(float, 0x3f7fff58u)) {
		struct MAm4 oldTransformationMatrix = AIVirtualVehicle->m_mam4OldTransformationMatrix;
		struct MAm4 newTransformationMatrix = AIVirtualVehicle->m_mam4NewTransformationMatrix;
		struct MAq oldTransformationQuat = MCMakeQ((const float[4]){0.0f, 0.0f, 0.0f, 0.0f});
		struct MAq oldQuat = (oldTransformationQuat = MAm3::construct(oldTransformationMatrix));
		struct MAq newTransformationQuat = MCMakeQ((const float[4]){0.0f, 0.0f, 0.0f, 0.0f});
		struct MAq newQuat = (newTransformationQuat = MAm3::construct(newTransformationMatrix));
		struct MAq lerpedTransformationQuat = oldQuat.slerp(newQuat, stepFraction);
		float o[4][4], n[4][4], t[4];
		MCGetM(oldTransformationMatrix, o);
		MCGetM(newTransformationMatrix, n);
		float oneMinus = 1.0f - stepFraction;
		for (int k = 0; k < 4; ++k) {
			t[k] = o[3][k] * oneMinus + n[3][k] * stepFraction;
		}
		float translation[4] = {0.0f + t[0], 0.0f + t[1], 0.0f + t[2], 0.0f};
		float zero[4][4] = {};
		struct MAm4 lerpedTransformationMatrix = MCMakeM(zero);
		lerpedTransformationMatrix.initFromQandV3(lerpedTransformationQuat, MCMakeV3(translation));
		currentTransformationMatrix = lerpedTransformationMatrix;
	}
	AIVirtualVehicle->m_mam4OldTransformationMatrix = currentTransformationMatrix;
	float cm[4][4];
	MCGetM(currentTransformationMatrix, cm);
	struct MAv4 closestPosition = MCMake((const float[4]){0.0f, 0.0f, 0.0f, 1.0f});
	float distSquared = 0.0f;
	float DistanceTravelled = newSpeed * AIVehiclePtr->m_rNumberOfStepsBetweenAICivilianCarStep * BITCAST(float, 0x3c088889u);
	float journeyParameterToAdd = car.m_journey.m_reciprocalLength * DistanceTravelled;
	float newJourneyParameter = car.m_journey.closestParameter(MCMake(cm[3]), distSquared, closestPosition);
	if (0.0f < journeyParameterToAdd && newJourneyParameter < AIVirtualVehicle->m_rLastCalculatedJourneyParameter) {
		newJourneyParameter = AIVirtualVehicle->m_rLastCalculatedJourneyParameter;
	}
	newJourneyParameter = newJourneyParameter + journeyParameterToAdd;
	if (1.0f < newJourneyParameter) {
		newJourneyParameter = 1.0f;
	}
	AIVirtualVehicle->m_rLastCalculatedJourneyParameter = newJourneyParameter;
	float distanceActuallyMovedSquared = DistanceTravelled * DistanceTravelled;
	struct MAv4 journeyPosition = car.m_journey.position(newJourneyParameter);
	struct MAv4 tangent = MCZeroV4();
	struct MAv4 normal = MCZeroV4();
	struct MAv4 binormal = MCZeroV4();
	car.m_journey.coordinateFrame(newJourneyParameter, tangent, normal, binormal);
	float jp[4], tg[4], nm[4], bn[4];
	MCGet(journeyPosition, jp);
	MCGet(tangent, tg);
	MCGet(normal, nm);
	MCGet(binormal, bn);
	float withinLaneOffset = car.m_rWithinLaneOffset;
	for (int k = 0; k < 4; ++k) {
		jp[k] = jp[k] + nm[k] * withinLaneOffset;
	}
	float restHeight = AIVirtualVehicle->m_piVehicleSpecification.m_pPointer->GetRestHeight(true);
	float position[4];
	for (int k = 0; k < 4; ++k) {
		position[k] = jp[k] + bn[k] * restHeight;
	}
	unsigned int tempSegmentIndex = car.m_journey.segmentIndex(newJourneyParameter);
	if (MCSegType(car, tempSegmentIndex) == 0) {
		// keep the heading change plausible: limit the sideways move
		float oldHeading = maATan2(cm[2][0], cm[2][2]);
		float diffHeading = maATan2(tg[0], tg[2]) - oldHeading;
		if (pi < diffHeading) {
			diffHeading = diffHeading - twoPi;
		} else if (diffHeading < -pi) {
			diffHeading = diffHeading + twoPi;
		}
		float d[4];
		for (int k = 0; k < 4; ++k) {
			d[k] = position[k] - cm[3][k];
		}
		float x = MCDot4(d, cm[0]);
		float z = MCDot4(d, cm[2]);
		float y = MCDot4(d, cm[1]);
		float zProjection[4], yProjection[4], xProjection[4];
		for (int k = 0; k < 4; ++k) {
			zProjection[k] = cm[2][k] * z;
			yProjection[k] = cm[1][k] * y;
			xProjection[k] = cm[0][k] * x;
		}
		if (x * diffHeading < 0.0f) {
			diffHeading = 0.0f;
		}
		diffHeading = fabsf(diffHeading);
		float s = maSin(diffHeading);
		float threshold = s / maCos(diffHeading);
		float zLengthSquared = MCDot4(zProjection, zProjection);
		float xLengthSquared = MCDot4(xProjection, xProjection);
		threshold = (threshold + BITCAST(float, 0x3d4ccccdu)) * 0.5f;
		if (zLengthSquared * threshold * threshold < xLengthSquared) {
			float zLength = sqrtf(zLengthSquared);
			float side = MCDot4(d, cm[0]);
			float offset[4];
			for (int k = 0; k < 4; ++k) {
				offset[k] = (cm[0][k] * zLength) * threshold;
			}
			if (side < 0.0f) {
				for (int k = 0; k < 4; ++k) {
					offset[k] = offset[k] * -1.0f;
				}
			}
			for (int k = 0; k < 4; ++k) {
				position[k] = ((cm[3][k] + offset[k]) + zProjection[k]) + yProjection[k];
			}
		}
	}
	{
		float d[4];
		for (int k = 0; k < 4; ++k) {
			d[k] = position[k] - cm[3][k];
		}
		float moved = MCDot4(d, d);
		if (distanceActuallyMovedSquared * BITCAST(float, 0x3f9ae148u) < moved) {
			float scale = DistanceTravelled / sqrtf(moved);
			for (int k = 0; k < 4; ++k) {
				position[k] = cm[3][k] + d[k] * scale;
			}
		}
	}
	float newM[4][4];
	unsigned int segmentIndex = car.m_journey.segmentIndex(newJourneyParameter);
	if (MCSegType(car, segmentIndex) == 0) {
		unsigned int laneSegmentIndex = 0;
		for (unsigned int index = 0; index < segmentIndex; ++index) {
			if (MCSegType(car, index) == 0) {
				laneSegmentIndex = laneSegmentIndex + 1;
			}
		}
		struct AI__Road__NormalLane__Class *lanePtr = MCLaneSeg(car, laneSegmentIndex)->value.m_roadNormalLanePtr;
		struct AI__Road__Class *road = lanePtr->roadPtr();
		float roadParameter = car.m_journey.segmentParameter(newJourneyParameter);
		AIDirectionEnum direction = MCLaneSeg(car, laneSegmentIndex)->value.m_direction;
		if (direction == 1) {
			roadParameter = 1.0f - roadParameter;
		}
		struct AI__Spline__Class *spline = nullptr;
		float splineParameter = 0.0f;
		road->spline(roadParameter, spline, splineParameter);
		unsigned char lineArraySize = spline->m_lineArraySize;
		float lineParameter = 0.0f;
		struct MAv4 lineStartPosition = MCZeroV4();
		unsigned char lineIndex = spline->lineIndex(splineParameter, lineParameter, lineStartPosition);
		struct AI__Spline__LineClass *thisLine = &spline->line(lineIndex);
		unsigned char previousIndex = (unsigned char)((lineIndex != 0) ? lineIndex - 1 : lineIndex);
		unsigned char nextIndex = (unsigned char)(((int)lineIndex + 1 < (int)lineArraySize) ? lineIndex + 1 : lineIndex);
		struct AI__Spline__LineClass *previousLine = &spline->line(previousIndex);
		struct AI__Spline__LineClass *possibleNextLine = &spline->line(nextIndex);
		if (previousLine->m_length <= BITCAST(float, 0x3727c5acu)) {
			previousLine = thisLine;
		}
		if (possibleNextLine->m_length <= BITCAST(float, 0x3727c5acu)) {
			possibleNextLine = thisLine;
		}
		struct MAq newOrientationSlerp = MCLineQuat(*thisLine);
		float pPrime = fabsf(lineParameter - 0.5f);
		float threshold = 0.5f - 10.0f / thisLine->m_length;
		if (threshold < 0.0f) {
			threshold = 0.0f;
		}
		float blendQuantity = (pPrime - threshold) / (1.0f - (threshold + threshold));
		if (0.0f < blendQuantity) {
			if (lineParameter < 0.5f) {
				struct MAq previousQuat = MCLineQuat(*previousLine);
				newOrientationSlerp = newOrientationSlerp.slerp(previousQuat, blendQuantity);
			} else {
				struct MAq nextQuat = MCLineQuat(*possibleNextLine);
				newOrientationSlerp = newOrientationSlerp.slerp(nextQuat, blendQuantity);
			}
		}
		unsigned char lineArrayCount = road->m_normalLaneArraySizeArray[direction];
		bool foundOffsetLane = false;
		if (lineArrayCount != 0) {
			unsigned char laneIndex = 0;
			do {
				if (road->normalLane(direction, laneIndex).offsetArraySize() != 0) {
					foundOffsetLane = true;
				}
				laneIndex = (unsigned char)(laneIndex + 1);
			} while (laneIndex < lineArrayCount && !foundOffsetLane);
		}
		if (foundOffsetLane) {
			// PS2 writes the frame into a stack MAm4 (rows: normal, binormal, tangent)
			float zeroRow[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			struct MAv4 frameTangent = MCMake(zeroRow);
			struct MAv4 frameNormal = MCMake(zeroRow);
			struct MAv4 frameBinormal = MCMake(zeroRow);
			lanePtr->coordinateFrame(roadParameter, frameTangent, frameNormal, frameBinormal);
			float frame[4][4] = {};
			MCGet(frameNormal, frame[0]);
			MCGet(frameBinormal, frame[1]);
			MCGet(frameTangent, frame[2]);
			struct MAm4 frameMatrix = MCMakeM(frame);
			newOrientationSlerp = MAq::construct(frameMatrix);
		}
		if (direction == 1) {
			float yAxisV[4] = {0.0f, 1.0f, 0.0f, 0.0f};
			struct MAv3 yAxis = MCMakeV3(yAxisV);
			struct MAv3 axisV = yAxis.rotate(newOrientationSlerp);
			float axis[4];
			memcpy(axis, &axisV.m_Vector, 16);
			float sq[4];
			for (int k = 0; k < 4; ++k) {
				sq[k] = axis[k] * axis[k];
			}
			float inverseLength = 1.0f / sqrtf((sq[0] + sq[1]) + sq[2]);
			for (int k = 0; k < 4; ++k) {
				axis[k] = axis[k] * inverseLength;
			}
			const float halfPi = BITCAST(float, 0x3fc90fdbu);
			float s = vu0_sin(halfPi);
			float c = vu0_cos(halfPi);
			float a[4] = {axis[0] * s, axis[1] * s, axis[2] * s, c};
			float b[4];
			MCGetQ(newOrientationSlerp, b);
			float dot = (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2];
			float cross[3] = {a[1] * b[2] - b[1] * a[2], a[2] * b[0] - b[2] * a[0], a[0] * b[1] - b[0] * a[1]};
			float r[4];
			for (int k = 0; k < 3; ++k) {
				r[k] = (b[k] * a[3] + a[k] * b[3]) + cross[k];
			}
			r[3] = a[3] * b[3] - dot;
			newOrientationSlerp = MCMakeQ(r);
		}
		float translation[4] = {0.0f + position[0], 0.0f + position[1], 0.0f + position[2], 0.0f};
		float zero[4][4] = {};
		struct MAm4 newNewTransformationMatrix = MCMakeM(zero);
		newNewTransformationMatrix.initFromQandV3(newOrientationSlerp, MCMakeV3(translation));
		MCGetM(newNewTransformationMatrix, newM);
	} else {
		memcpy(newM[0], nm, 16);
		memcpy(newM[1], bn, 16);
		memcpy(newM[2], tg, 16);
		memcpy(newM[3], position, 16);
	}
	AIVirtualVehicle->m_mam4NewTransformationMatrix = MCMakeM(newM);
	float reciprocal = AIVehiclePtr->m_rNumberOfStepsBetweenAICivilianCarStepReciprocal;
	float v[4];
	for (int k = 0; k < 4; ++k) {
		v[k] = ((newM[3][k] - cm[3][k]) * 120.0f) * reciprocal;
	}
	AIVirtualVehicle->m_v4Velocity = MCMake(v);
}
// 0x1044c0 AICivilianCarManagerClass::AICivilianCarManagerManipulateCars
void AICivilianCarManagerClass::AICivilianCarManagerManipulateCars(float timeSinceLastAICivilianCarManagerManipulateCars, AICivilianRoadMapAutoPtrClass AICivilianRoadMapAutoPtr, bool malarkey, MAv4ref malarkeyPosition, MAreal clusterFactor) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal nightTimeLighting;
	// int32 currentIndexOffset;
	// size_t i;
	// int32 desiredStepsUntilNextUpdate;
	// int32 desiredStepsUntilNextUpdateFromProximityToLODSpike;
	// int32 desiredNextUpdateIndex;
	// int32 diff;
	// int32 actualStepsUntilNextUpdate;
	// MAreal previousNumberOfStepsBetweenAICivilianCarStepReciprocal;
	// float timeSinceLastAICivilianCarStep;
	// struct AI__Road__NormalLane__Class *AICivilianCarClosestLanePtr;
	// struct SVehicleManipulationPacket vehicleManipulationPacket;
	// bool hornObstacle;
	// bool hornBrake;
	// bool closeToPlayer;
	// bool brakeLight;
	// MAreal obstacleDistance;
	// MAreal currentSpeed;
	// MAreal equilibriumThrust;
	// MAreal actualThrust;
	// MAreal gainGradient;
	// MAreal expectedSpeed;
	// MAreal expectedDistance;
	// AIVehicleAutoPtrClass AIVehiclePtr;
	// MAreal nightlightOffsetMultiplier;
	// float desiredSpeed;
	// bool onAILane;
	// struct MAv4 AICivilianCarAIVehiclePosition;
	// float AICivilianCarSpeed;
	// float AICivilianCarHeading;
	// float AICivilianCarChangeLaneTime;
	// float AICivilianCarRadius;
	// float AICivilianCarHeight;
	// float AICivilianCarFrontAIJourneyParameter;
	// float AICivilianCarRearAIJourneyParameter;
	// float obstacleSpeed;
	// bool keepDistanceFromObstacle;
	// ObstacleLocationEnum obstacleLocation;
	// bool giveWay;
	// float giveWayDistance;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// unsigned int AILaneSegmentIndex;
	// unsigned int segmentIndex;
	// struct fixed_list_node_pointers *ptrs;
	// unsigned int index;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentTypeEnum_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentTypeListIterator;
	// unsigned int __n;
	// struct AI__Road__Class *roadPtr;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ roadNormalLaneSegmentListIterator;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// float distanceToEndOfAIRoad;
	// bool foundNonParallelLane;
	// unsigned char roadNormalLaneIndex;
	// unsigned char changeAILaneIndex;
	// AICivilianCarIndicateEnum changeLaneDirection;
	// struct AI__Road__NormalLane__Class *changeLanePtr;
	// bool blockedByInnerAICivilianCar;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ innerAICivilianCarListIterator;
	// float previousBoundarySpeed;
	// float nextBoundarySpeed;
	// float boundaryLength;
	// float boundaryPosition;
	// unsigned int AIJunctionLaneSegmentIndex;
	// struct AI__Spline__Class *AIRoadAIRoadSplinePtr;
	// float AIRoadAIRoadSplineParameter;
	// float AISplineLineParameter;
	// struct MAv4 AISplineLineStartPosition;
	// unsigned char AISplineLineIndex;
	// float boundarySpeed;
	// unsigned char nextAISplineLineIndex;
	// unsigned int nextAIRoadAIRoadSplineIndex;
	// unsigned int nextAICivilianCarJourneyAIJourneySegmentIndex;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentTypeEnum_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// unsigned int nextAILaneSegmentIndex;
	// struct AI__Road__Class *nextRoadPtr;
	// Enum__6_12975 AISplineCurvature;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ roadNormalLaneJunctionExitJourneySegmentListIterator;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// Enum__7_15079 AIRoadSpeedLimit;
	// struct MAv3 *vehicleAngularVelocityPtr;
	// float headingPositionDistance;
	// MAreal y;
	// MAreal z;
	// float angle;
	// float returnValue;
	// float steerCorrection;
	// struct MAv4 tangentDirectionUnit;
	// struct MAv4 normalDirectionUnit;
	// struct MAv4 binormalDirectionUnit;
	// bool needSteerCorrection;
	// struct MAv4 AICivilianCarClosestAIJourneyAICurvePositionToAICivilianCarPosition;
	// MAreal dummy;
	// unsigned int AICivilianCarJourneySegmentIndex;
	// unsigned int AICivilianCarLaneJourneySegmentIndex;
	// unsigned int AICivilianCarJunctionLaneJourneySegmentIndex;
	// struct Class__8_15720 *roadTrafficLightPtr;
	// float AICivilianCarJourneySegmentStartPosition;
	// float AICivilianCarJourneySegmentEndPosition;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentPtrListIterator;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// float AICivilianCarJunctionLaneJourneySegmentStartParameter;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ roadNormalLaneJunctionExitSegmentListIterator;
	// float distanceToAITrafficLight;
	// float amberIgnoreDistance;
	// Enum__6_13008 AIJunctionLaneRightOfWay;
	// bool innerAICivilianCarPriority;
	// unsigned int innerAICivilianCarJourneySegmentIndex;
	// unsigned int innerAICivilianCarLaneJourneySegmentIndex;
	// unsigned int innerAICivilianCarJunctionLaneJourneySegmentIndex;
	// struct Class__8_15720 *innerRoadTrafficLightPtr;
	// unsigned char innerAICivilianCarJunctionLaneJourneySegmentAIJunctionLaneIntersectionIndex;
	// struct AI__Road__NormalLane__Junction__Exit__Class *intersectedInnerAICivilianCarJunctionLaneJourneySegmentJunctionLanePtr;
	// bool obstructedByAITrafficLight;
	// Enum__6_13008 innerAIJunctionLaneRightOfWay;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_MovingObjectManagerElementClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ movingObjectManagerElementListIterator;
	// bool deadCharacter;
	// bool isOwnDriver;
	// struct CAutoPtr_IVehicle_int_ civVehicle;
	// struct MAv4 movingObjectPosition;
	// float movingObjectRadius;
	// float movingObjectAICivilianCarAIJourneyAICurveClosestPositionDistanceSquared;
	// struct MAv4 movingObjectAICivilianCarAIJourneyAICurveClosestPosition;
	// bool foundInnerAICivilianCar;
	// struct MAv4 movingObjectVelocity;
	// bool blockage;
	// float accelerate;
	// float actualDesiredSpeed;
	// MAreal desiredSpeedDueToObstacle;
	// float maximumDesiredSpeed;
	// float AICivilianCarSpeedToMinimumDesiredSpeed;
	// float AICivilianCarSpeedToMaximumDesiredSpeed;
	// MAreal maximumSpeed;
	// struct AIVirtualVehicleClass *AIVirtualVehicle;
	// MAreal newSpeed;
	// MAreal stepFraction;
	// struct MAm4 currentTransformationMatrix;
	// MAreal DistanceTravelled;
	// MAreal journeyParameterToAdd;
	// MAreal distanceActuallyMovedSquared;
	// MAreal newJourneyParameter;
	// struct MAv4 position;
	// struct MAv4 tangent;
	// struct MAv4 normal;
	// struct MAv4 binormal;
	// struct MAm4 newNewTransformationMatrix;
	// struct MAm4 oldTransformationMatrix;
	// struct MAm4 newTransformationMatrix;
	// struct MAq oldTransformationQuat;
	// struct MAq newTransformationQuat;
	// struct MAq lerpedTransformationQuat;
	// struct MAm4 lerpedTransformationMatrix;
	// struct MAq result;
	// MAreal s;
	// struct MAm4 result;
	// struct MAv4 closestPosition;
	// MAreal distSquared;
	// MAreal journeyParameter;
	// MAreal inLastCalculatedJourneyParameter;
	// float parameter;
	// MAreal oldHeading;
	// MAreal diffHeading;
	// struct MAv4 normalProjection;
	// MAreal threshold;
	// struct MAv4 result;
	// unsigned int laneSegmentIndex;
	// struct AI__Road__Class *road;
	// MAreal roadParameter;
	// struct AI__Spline__Class *spline;
	// MAreal splineParameter;
	// unsigned char lineArraySize;
	// MAreal lineParameter;
	// struct MAv4 lineStartPosition;
	// struct AI__Spline__LineClass &thisLine;
	// struct AI__Spline__LineClass &possibleNextLine;
	// struct MAq newOrientationSlerp;
	// MAreal pPrime;
	// MAreal blendQuantity;
	// unsigned int tempSegmentIndex;
	// MAreal w;
	// long long dummy;
	// struct MAm4 testMatrix;
	// struct MAv3 yAxis;
	// struct MAv3 binormal;
	MAreal nightTimeLighting = ((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->GetNightTimeLighting();
	struct fixed_list_node_pointers *endNode = &this->m_AICivilianCarList.m_end;
	for (int currentIndexOffset = 0; currentIndexOffset < 16; ++currentIndexOffset) {
		struct fixed_list_node_pointers *carNodePtrs = this->m_AICivilianCarListIteratorArray.elems[this->m_AICivilianCarListIteratorArrayIndex + currentIndexOffset].debug.ptr;
		if (carNodePtrs == endNode) {
			continue;
		}
		AICivCarNode *node = (AICivCarNode *)carNodePtrs;
		struct AICivilianCarClass &car = node->value;
		// ---- reschedule this car in the iterator array ----
		int desiredStepsUntilNextUpdate = (int)(car.m_AIVehicleAutoPtr->m_rNearestLODSpikeDistanceSquared * BITCAST(float, 0x3abcbe62u)) + 0x1e;
		if (!(desiredStepsUntilNextUpdate < 0x78)) {
			desiredStepsUntilNextUpdate = 0x78;
		}
		if (car.m_AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer != nullptr && !(desiredStepsUntilNextUpdate < 0x24)) {
			desiredStepsUntilNextUpdate = 0x23;
		}
		int desiredNextUpdateIndex = this->m_AICivilianCarListIteratorArrayIndex + desiredStepsUntilNextUpdate * 0x10;
		while (!(desiredNextUpdateIndex < 0x780)) {
			desiredNextUpdateIndex = desiredNextUpdateIndex - 0x780;
		}
		this->m_AICivilianCarListIteratorArray.elems[this->m_AICivilianCarListIteratorArrayIndex + currentIndexOffset].debug.ptr = endNode;
		while (this->m_AICivilianCarListIteratorArray.elems[desiredNextUpdateIndex].debug.ptr != endNode) {
			desiredNextUpdateIndex = desiredNextUpdateIndex + 1;
			if (!(desiredNextUpdateIndex < 0x780)) {
				desiredNextUpdateIndex = 0;
			}
		}
		this->m_AICivilianCarListIteratorArray.elems[desiredNextUpdateIndex].debug.ptr = carNodePtrs;
		int diff = desiredNextUpdateIndex - this->m_AICivilianCarListIteratorArrayIndex;
		MAreal previousNumberOfStepsBetweenAICivilianCarStepReciprocal = car.m_AIVehicleAutoPtr->m_rNumberOfStepsBetweenAICivilianCarStepReciprocal;
		if (!(0xf < diff)) {
			diff = diff + 0x780;
		}
		int actualStepsUntilNextUpdate = (int)((float)diff * 0.0625f);
		float stepsF = (float)actualStepsUntilNextUpdate;
		float timeSinceLastAICivilianCarStep = stepsF * BITCAST(float, 0x3c088889u);
		car.m_AIVehicleAutoPtr->m_rNumberOfStepsBetweenAICivilianCarStep = stepsF;
		car.m_AIVehicleAutoPtr->m_rNumberOfStepsBetweenAICivilianCarStepReciprocal = 1.0f / stepsF;
		car.m_approximateWheelGroundHeight = !car.AIVehicleAwayFromJourney();
		struct AI__Road__NormalLane__Class *blockLane = car.blockageLanePtr();
		if (blockLane != nullptr) {
			// dpl.h types the parameter AI::Road::Class (STABS name collision); the mangled name is NormalLane::Class
			AICivilianRoadMapAutoPtr->removeBlockage(*reinterpret_cast<struct AI__Road__Class *>(blockLane));
		}
		bool hornObstacle = false;
		struct AI__Road__NormalLane__Class *AICivilianCarClosestLanePtr = car.closestLanePtr();
		bool hornBrake = false;
		struct SVehicleManipulationPacket vehicleManipulationPacket;
		vehicleManipulationPacket.fThrust = 0.0f;
		vehicleManipulationPacket.fSteerValue = 0.0f;
		vehicleManipulationPacket.bHandbrake = false;
		vehicleManipulationPacket.fBurnout = 0.0f;
		bool closeToPlayer = false;
		vehicleManipulationPacket.fHornVolume = 0.0f;
		bool brakeLight = false;
		vehicleManipulationPacket.fLeanFB = 0.0f;
		vehicleManipulationPacket.bNitro = false;
		vehicleManipulationPacket.bAction1 = false;
		vehicleManipulationPacket.bBrakeIsPressed = false;
		car.journeySegmentStep(timeSinceLastAICivilianCarStep);
		float obstacleDistance = 0.0f;   // PS2 $f24, cleared after journeySegmentStep
		bool deadCharacter = false;
		if (car.m_AIVehicleAutoPtr->AIVehicleDriverIsDead()) {
			deadCharacter = true;
		} else if (car.AIVehicleClimbingCharacter().m_pPointer != nullptr) {
			deadCharacter = true;
		} else if (!car.m_AIVehicleAutoPtr->GetDriver()) {
			deadCharacter = true;
		}
		if (deadCharacter) {
			vehicleManipulationPacket.fThrust = 0.0f;
			vehicleManipulationPacket.fSteerValue = 0.0f;
			vehicleManipulationPacket.bHandbrake = false;
			vehicleManipulationPacket.fBurnout = 0.0f;
			vehicleManipulationPacket.fHornVolume = 0.0f;
			vehicleManipulationPacket.fLeanFB = 0.0f;
			vehicleManipulationPacket.bNitro = false;
			vehicleManipulationPacket.bAction1 = false;
			vehicleManipulationPacket.bBrakeIsPressed = false;
			AICivilianRoadMapAutoPtr->addBlockage(*reinterpret_cast<struct AI__Road__Class *>(AICivilianCarClosestLanePtr));
			car.setBlockageLanePtr(AICivilianCarClosestLanePtr);
			car.indicateStep(timeSinceLastAICivilianCarStep);
		} else if (car.AIVehicleAwayFromJourney() || 2.5e7f < car.AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared()) {
			vehicleManipulationPacket.fThrust = 0.0f;
			vehicleManipulationPacket.fSteerValue = 0.0f;
			vehicleManipulationPacket.bHandbrake = true;
			vehicleManipulationPacket.fBurnout = 0.0f;
			vehicleManipulationPacket.fHornVolume = 0.0f;
			vehicleManipulationPacket.fLeanFB = 0.0f;
			vehicleManipulationPacket.bNitro = false;
			vehicleManipulationPacket.bAction1 = false;
			vehicleManipulationPacket.bBrakeIsPressed = false;
			AICivilianRoadMapAutoPtr->addBlockage(*reinterpret_cast<struct AI__Road__Class *>(AICivilianCarClosestLanePtr));
			car.setBlockageLanePtr(AICivilianCarClosestLanePtr);
			car.indicateStep(timeSinceLastAICivilianCarStep);
		} else {
			// ---- alive, on its journey ----
			struct MAv4 AICivilianCarAIVehiclePosition = car.position();
			float AICivilianCarSpeed = car.speed();
			float AICivilianCarHeading = car.heading();
			float headingSin = vu0_sin(AICivilianCarHeading);
			float headingCos = vu0_cos(AICivilianCarHeading);
			// PS2 keeps (sin, 0, cos, 0) and (-cos, 0, sin, 0) on the stack
			float headingDirection[4] = {headingSin, 0.0f, headingCos, 0.0f};
			float headingBinormal[4] = {-headingCos, 0.0f, headingSin, 0.0f};
			float AICivilianCarChangeLaneTime = car.changeLaneTime();
			if (0.0f < AICivilianCarChangeLaneTime) {
				car.setChangeLaneTime(AICivilianCarChangeLaneTime - timeSinceLastAICivilianCarStep);
			}
			float AICivilianCarChangingLaneTime = car.changingLaneTime();
			if (0.0f < AICivilianCarChangingLaneTime) {
				car.setChangingLaneTime(AICivilianCarChangingLaneTime - timeSinceLastAICivilianCarStep);
			}
			float absSpeed = fabsf(AICivilianCarSpeed);
			if (car.m_bJourneyUpdatesAreRequired) {
				AICivilianCarIndicateEnum suggested = car.m_eSuggestedLaneChange;
				bool tryChangeLane;
				if (!(AICivilianCarChangeLaneTime <= 0.0f) && suggested == 0) {
					tryChangeLane = false;
				} else if (suggested == 0 && 12.0f < AICivilianCarSpeed && AICivilianCarSpeed < 25.0f) {
					tryChangeLane = true;
				} else {
					tryChangeLane = suggested != 0 && 6.0f < AICivilianCarSpeed && AICivilianCarSpeed < 50.0f;
				}
				if (tryChangeLane) {
					MCTryChangeLane(this, node, AICivilianRoadMapAutoPtr, suggested);
				}
				car.manageJourney(AICivilianRoadMapAutoPtr);
			}
			// ---- boundary speeds of the current and next journey segment ----
			float closestJourneyParameter = car.m_closestJourneyParameter;
			unsigned int numberOfSegments = MCNumSegs(car);
			unsigned int AICivilianCarJourneySegmentIndex = car.m_journey.segmentIndex(closestJourneyParameter);
			float segmentParameter = car.m_journey.segmentParameter(closestJourneyParameter);
			float journeyReciprocalLength = car.m_journey.m_reciprocalLength;
			float journeyLength = car.m_journey.m_length;
			float AICivilianCarRadius = car.radius();
			float nextBoundarySpeed = 0.0f;
			float AICivilianCarHeight = car.height();
			float previousBoundarySpeed = nextBoundarySpeed;
			float AICivilianCarRearAIJourneyParameter = closestJourneyParameter - AICivilianCarRadius * journeyReciprocalLength;
			float AICivilianCarFrontAIJourneyParameter = closestJourneyParameter + AICivilianCarRadius * journeyReciprocalLength;
			unsigned int AILaneSegmentIndex = 0;
			unsigned int AIJunctionLaneSegmentIndex = 0;
			{
				unsigned int index = 0;
				do {
					int type = MCSegType(car, index);
					if (type == 1) {
						AIJunctionLaneSegmentIndex = AIJunctionLaneSegmentIndex + 1;
					} else if (type < 2 && type == 0) {
						AILaneSegmentIndex = AILaneSegmentIndex + 1;
					}
					index = index + 1;
				} while (!(AICivilianCarJourneySegmentIndex < index));
			}
			if (AIJunctionLaneSegmentIndex != 0) {
				AIJunctionLaneSegmentIndex = AIJunctionLaneSegmentIndex - 1;
			}
			if (AILaneSegmentIndex != 0) {
				AILaneSegmentIndex = AILaneSegmentIndex - 1;
			}
			float boundaryLength;
			float boundaryPosition = segmentParameter;
			{
				// what follows the current segment: 0 same as previous, 1 line length, 2 junction exit, 3 lane
				int nextKind = 0;
				float nextLineLength = 0.0f;
				struct AI__Road__NormalLane__Junction__Exit__Class *nextExitPtr = nullptr;
				MCLaneNode *nextLaneNode = nullptr;
				bool checkNextSegment = false;
				unsigned int nextJunctionIndex = AIJunctionLaneSegmentIndex;
				unsigned int nextLaneIndex = AILaneSegmentIndex + 1;
				int type = MCSegType(car, AICivilianCarJourneySegmentIndex);
				if (type == 1) {
					struct AI__Road__NormalLane__Junction__Exit__Class *exitPtr = MCJuncSeg(car, AIJunctionLaneSegmentIndex)->value.m_roadNormalLaneJunctionExitPtr;
					previousBoundarySpeed = MCCurvatureSpeed(exitPtr->splineCurvature(), previousBoundarySpeed);
					boundaryLength = exitPtr->length();
					boundaryPosition = segmentParameter * boundaryLength;
					checkNextSegment = true;
					nextJunctionIndex = AIJunctionLaneSegmentIndex + 1;
					nextLaneIndex = AILaneSegmentIndex;
				} else if (type != 0) {
					nextKind = -1;
				} else {
					MCLaneNode *laneNode = MCLaneSeg(car, AILaneSegmentIndex);
					struct AI__Road__NormalLane__Class *lanePtr = laneNode->value.m_roadNormalLanePtr;
					AIDirectionEnum direction = MCLaneSeg(car, AILaneSegmentIndex)->value.m_direction;
					float roadParameter = segmentParameter;
					if (direction != 0) {
						roadParameter = 1.0f - segmentParameter;
					}
					struct AI__Road__Class *roadPtr = lanePtr->roadPtr();
					struct AI__Spline__Class *AIRoadAIRoadSplinePtr = nullptr;
					float AIRoadAIRoadSplineParameter = 0.0f;
					roadPtr->spline(roadParameter, AIRoadAIRoadSplinePtr, AIRoadAIRoadSplineParameter);
					int splineIndex = (int)(AIRoadAIRoadSplinePtr - roadPtr->splineArray());
					float startPosition[4] = {0.0f, 0.0f, 0.0f, 1.0f};
					struct MAv4 AISplineLineStartPosition = MCMake(startPosition);
					float AISplineLineParameter = 0.0f;
					unsigned char AISplineLineIndex = AIRoadAIRoadSplinePtr->lineIndex(AIRoadAIRoadSplineParameter, AISplineLineParameter, AISplineLineStartPosition);
					float splineLength = AIRoadAIRoadSplinePtr->m_length;
					previousBoundarySpeed = MCClamp3To27(splineLength * BITCAST(float, 0x3f4ccccdu));
					boundaryLength = splineLength;
					if (direction == 0) {
						unsigned char nextAISplineLineIndex = (unsigned char)(AISplineLineIndex + 1);
						boundaryPosition = boundaryLength * AISplineLineParameter;
						if (nextAISplineLineIndex < roadPtr->splineArray()[splineIndex].m_lineArraySize) {
							nextKind = 1;
							nextLineLength = roadPtr->splineArray()[splineIndex].lineArray()[nextAISplineLineIndex].m_length;
						} else {
							splineIndex = splineIndex + 1;
							if ((unsigned int)splineIndex < roadPtr->splineArraySize()) {
								nextKind = 1;
								nextLineLength = roadPtr->splineArray()[splineIndex].lineArray()[0].m_length;
							} else {
								checkNextSegment = true;
							}
						}
					} else {
						boundaryPosition = boundaryLength * (1.0f - AISplineLineParameter);
						if (AISplineLineIndex != 0) {
							nextKind = 1;
							nextLineLength = roadPtr->splineArray()[splineIndex].lineArray()[AISplineLineIndex - 1].m_length;
						} else if (splineIndex != 0) {
							unsigned char lineArraySize = roadPtr->splineArray()[splineIndex - 1].m_lineArraySize;
							nextKind = 1;
							nextLineLength = roadPtr->splineArray()[splineIndex - 1].lineArray()[lineArraySize - 1].m_length;
						} else {
							checkNextSegment = true;
						}
					}
				}
				if (checkNextSegment && AICivilianCarJourneySegmentIndex + 1 < numberOfSegments) {
					int nextType = MCSegType(car, AICivilianCarJourneySegmentIndex + 1);
					if (nextType == 1) {
						nextKind = 2;
						nextExitPtr = MCJuncSeg(car, nextJunctionIndex)->value.m_roadNormalLaneJunctionExitPtr;
					} else if (nextType == 0) {
						nextKind = 3;
						nextLaneNode = MCLaneSeg(car, nextLaneIndex);
					}
				}
				if (nextKind == 3) {
					struct AI__Road__NormalLane__Class *nextLanePtr = nextLaneNode->value.m_roadNormalLanePtr;
					AIDirectionEnum nextDirection = MCLaneSeg(car, nextLaneIndex)->value.m_direction;
					struct AI__Road__Class *nextRoadPtr = nextLanePtr->roadPtr();
					nextKind = 1;
					nextLineLength = MCRoadEndLineLength(nextRoadPtr, nextDirection);
				}
				if (nextKind == 1) {
					nextBoundarySpeed = MCClamp3To27(nextLineLength * BITCAST(float, 0x3f4ccccdu));
				} else if (nextKind == 2) {
					nextBoundarySpeed = MCCurvatureSpeed(nextExitPtr->splineCurvature(), nextBoundarySpeed);
				} else if (nextKind == 0) {
					nextBoundarySpeed = previousBoundarySpeed;
				} else {
					nextBoundarySpeed = 0.0f;
					boundaryLength = 1.0f;
					previousBoundarySpeed = nextBoundarySpeed;
					boundaryPosition = nextBoundarySpeed;
				}
			}
			float boundarySpeed;
			if (nextBoundarySpeed < previousBoundarySpeed) {
				boundarySpeed = nextBoundarySpeed + (boundaryLength - boundaryPosition) * 0.25f;
				if (previousBoundarySpeed < boundarySpeed) {
					boundarySpeed = previousBoundarySpeed;
				}
			} else {
				boundarySpeed = previousBoundarySpeed + boundaryPosition * BITCAST(float, 0x3d4ccccdu);
				if (nextBoundarySpeed < boundarySpeed) {
					boundarySpeed = nextBoundarySpeed;
				}
			}
			float desiredSpeed = boundarySpeed;
			{
				int AIRoadSpeedLimit = 1;
				if (numberOfSegments != 0) {
					int firstType = ((MCTypeNode *)car.m_journey.m_segmentTypeList.m_end.next)->value;
					if (firstType == 1) {
						struct AI__Road__NormalLane__Class *toLane = ((MCJuncNode *)car.m_journey.m_roadNormalLaneJunctionExitSegmentList.m_end.next)->value.m_roadNormalLaneJunctionExitPtr->toNormalLanePtr();
						AIRoadSpeedLimit = (int)toLane->roadPtr()->speedLimit();
					} else if (firstType < 2 && firstType == 0) {
						struct AI__Road__NormalLane__Class *firstLane = ((MCLaneNode *)car.m_journey.m_roadNormalLaneSegmentList.m_end.next)->value.m_roadNormalLanePtr;
						AIRoadSpeedLimit = (int)firstLane->roadPtr()->speedLimit();
					}
				}
				if (AIRoadSpeedLimit == 0) {
					if (18.0f < boundarySpeed) {
						desiredSpeed = 18.0f;
					}
				} else if (27.0f < boundarySpeed) {
					desiredSpeed = 27.0f;
				}
			}
			desiredSpeed = desiredSpeed * 30.0f * car.m_AIVehicleAutoPtr->m_rNumberOfStepsBetweenAICivilianCarStepReciprocal;
			if (car.m_AIVehicleAutoPtr->m_bReactToChaseAIBehind) {
				desiredSpeed = desiredSpeed * 0.5f;
			}
			// ---- steering ----
			bool isBike = false;
			if (car.m_AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer != nullptr) {
				isBike = car.AIVehicleBike();
			}
			float carPos[4];
			MCGet(AICivilianCarAIVehiclePosition, carPos);
			float steer;
			if (isBike) {
				float *vehicleAngularVelocityPtr = phObjectAngularVelocity(car.AIVehiclePhysicsObjectPtr());
				float angularVelocity[4] = {vehicleAngularVelocityPtr[0], vehicleAngularVelocityPtr[1], vehicleAngularVelocityPtr[2], 0.0f};
				const float yAxis[4] = {0.0f, 1.0f, 0.0f, 0.0f};
				float prod[4];
				for (int k = 0; k < 4; ++k) {
					prod[k] = angularVelocity[k] * yAxis[k];
				}
				float yawRate = (prod[0] + prod[1]) + prod[2];
				float headingPositionDistance = AICivilianCarSpeed * 0.5f;
				if (headingPositionDistance < 2.0f) {
					headingPositionDistance = 2.0f;
				}
				if (50.0f < headingPositionDistance) {
					headingPositionDistance = 50.0f;
				}
				struct MAv4 headingPosition = car.m_journey.position(AICivilianCarFrontAIJourneyParameter + headingPositionDistance * journeyReciprocalLength);
				float hp[4], d[4];
				MCGet(headingPosition, hp);
				for (int k = 0; k < 4; ++k) {
					d[k] = hp[k] - carPos[k];
				}
				float angle = MCWrapPi(AICivilianCarHeading - maATan2(d[0], d[2]));
				angle = -angle;
				steer = (yawRate - angle * 3.0f) * BITCAST(float, 0x3fa66666u);
			} else {
				float steerCorrection = 0.0f;
				float headingPositionDistance;
				if (0.0f < car.changingLaneTime()) {
					headingPositionDistance = 40.0f * journeyReciprocalLength;
				} else {
					headingPositionDistance = AICivilianCarSpeed * 0.5f;
					if (headingPositionDistance < 5.0f) {
						headingPositionDistance = 5.0f;
					}
					if (50.0f < headingPositionDistance) {
						headingPositionDistance = 50.0f;
					}
					if (AICivilianCarSpeed < 0.0f) {
						struct MAv4 closestPos = car.m_journey.position(closestJourneyParameter);
						struct MAv4 tangentDirectionUnit = MCZeroV4();
						struct MAv4 normalDirectionUnit = MCZeroV4();
						struct MAv4 binormalDirectionUnit = MCZeroV4();
						car.m_journey.coordinateFrame(closestJourneyParameter, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit);
						float w = car.m_rWithinLaneOffset;
						float cp[4], nd[4], d[4];
						MCGet(closestPos, cp);
						MCGet(normalDirectionUnit, nd);
						for (int k = 0; k < 4; ++k) {
							d[k] = carPos[k] - (cp[k] + nd[k] * w);
						}
						d[1] = 0.0f;
						float sq[4];
						for (int k = 0; k < 4; ++k) {
							sq[k] = d[k] * d[k];
						}
						float distanceSquared = (sq[0] + sq[1]) + sq[2];
						if (!(distanceSquared < BITCAST(float, 0x3d23d70bu))) {
							float cn[4], pr[4];
							MCGet(car.m_closestJourneyNormalDirectionUnit, cn);
							for (int k = 0; k < 4; ++k) {
								pr[k] = cn[k] * d[k];
							}
							float side = (pr[0] + pr[1]) + pr[2];
							steerCorrection = distanceSquared * BITCAST(float, 0x3f266666u);
							if (side < 0.0f) {
								steerCorrection = -steerCorrection;
							}
						}
					}
					headingPositionDistance = headingPositionDistance * journeyReciprocalLength;
				}
				float headingParameter = AICivilianCarFrontAIJourneyParameter + headingPositionDistance;
				struct MAv4 headingPosition = car.m_journey.position(headingParameter);
				struct MAv4 tangentDirectionUnit = MCZeroV4();
				struct MAv4 normalDirectionUnit = MCZeroV4();
				struct MAv4 binormalDirectionUnit = MCZeroV4();
				car.m_journey.coordinateFrame(headingParameter, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit);
				float w = car.m_rWithinLaneOffset;
				float hp[4], nd[4], d[4];
				MCGet(headingPosition, hp);
				MCGet(normalDirectionUnit, nd);
				for (int k = 0; k < 4; ++k) {
					d[k] = (hp[k] + nd[k] * w) - carPos[k];
				}
				float angle = MCWrapPi(AICivilianCarHeading - maATan2(d[0], d[2]));
				steer = angle * BITCAST(float, 0x3fa2f983u) + steerCorrection;
			}
			vehicleManipulationPacket.fSteerValue = steer;
			// ---- traffic lights and junction right of way along the journey ----
			float AICivilianCarJourneySegmentStartPosition = 0.0f;
			float obstacleSpeed = 0.0f;
			unsigned int junctionSegmentIndex = 0;
			unsigned int laneSegmentIndex = 0;
			struct Class__8_15720 *roadTrafficLightPtr = nullptr;
			bool obstructed = false;
			obstacleDistance = (1.0f - AICivilianCarFrontAIJourneyParameter) * journeyLength;
			float stopDistance = BITCAST(float, 0x7f7fffffu);   // PS2 .rodata 0x42b028 (FLT_MAX)
			if (numberOfSegments != 0) {
				unsigned int segIndex = 0;
				do {
					struct SegmentClass *segmentPtr = ((MCSegPtrNode *)MCAdvance(car.m_journey.m_segmentPtrList.m_end.next, segIndex))->value;
					float AICivilianCarJourneySegmentEndPosition = AICivilianCarJourneySegmentStartPosition + segmentPtr->length();
					int type = MCSegType(car, segIndex);
					if (type == 0) {
						struct AI__Road__NormalLane__Class *lanePtr = MCLaneSeg(car, laneSegmentIndex)->value.m_roadNormalLanePtr;
						AIDirectionEnum direction = MCLaneSeg(car, laneSegmentIndex)->value.m_direction;
						laneSegmentIndex = laneSegmentIndex + 1;
						roadTrafficLightPtr = lanePtr->roadPtr()->roadTrafficLightPtr((AIExtremityEnum)(direction == 0));
					} else if (segIndex == 0) {
						junctionSegmentIndex = junctionSegmentIndex + 1;
					} else {
						struct AI__Road__NormalLane__Junction__Exit__Class *junctionLanePtr = MCJuncSeg(car, junctionSegmentIndex)->value.m_roadNormalLaneJunctionExitPtr;
						float atTime = MCJuncSeg(car, junctionSegmentIndex)->value.m_atTime;
						float AICivilianCarJunctionLaneJourneySegmentStartParameter = AICivilianCarJourneySegmentStartPosition * car.m_journey.m_reciprocalLength;
						if (roadTrafficLightPtr != nullptr) {
							int state = (int)roadTrafficLightPtr->m_state;
							if (state == 0) {
								obstructed = true;
								obstacleSpeed = 0.0f;
								obstacleDistance = (AICivilianCarJunctionLaneJourneySegmentStartParameter - AICivilianCarFrontAIJourneyParameter) * journeyLength;
								stopDistance = obstacleDistance;
							} else if (state == 2) {
								float amberIgnoreDistance = AICivilianCarSpeed * 0.5f;
								float distanceToAITrafficLight = (AICivilianCarJunctionLaneJourneySegmentStartParameter - AICivilianCarFrontAIJourneyParameter) * journeyLength;
								if (amberIgnoreDistance < 2.0f) {
									amberIgnoreDistance = 2.0f;
								} else if (18.0f < amberIgnoreDistance) {
									amberIgnoreDistance = 18.0f;
								}
								if (amberIgnoreDistance < distanceToAITrafficLight) {
									obstacleDistance = distanceToAITrafficLight;
									obstacleSpeed = 0.0f;
									stopDistance = obstacleDistance;
									obstructed = true;
								}
							}
						}
						if (!obstructed) {
							bool passedSelf = false;
							Enum__6_13008 AIJunctionLaneRightOfWay = junctionLanePtr->rightOfWay();
							struct fixed_list_node_pointers *inner = this->m_AICivilianCarList.m_end.next;
							while (inner != endNode && !obstructed) {
								if (inner == carNodePtrs) {
									passedSelf = true;
									inner = inner->next;
									continue;
								}
								struct AICivilianCarClass &innerCar = ((AICivCarNode *)inner)->value;
								unsigned int innerNumberOfSegments = MCNumSegs(innerCar);
								if (innerNumberOfSegments != 0) {
									unsigned int innerLaneSegmentIndex = 0;
									unsigned int innerJunctionSegmentIndex = 0;
									struct Class__8_15720 *innerRoadTrafficLightPtr = nullptr;
									unsigned int innerSegIndex = 0;
									do {
										int innerType = MCSegType(innerCar, innerSegIndex);
										if (innerType == 0) {
											struct AI__Road__NormalLane__Class *innerLanePtr = MCLaneSeg(innerCar, innerLaneSegmentIndex)->value.m_roadNormalLanePtr;
											AIDirectionEnum innerDirection = MCLaneSeg(innerCar, innerLaneSegmentIndex)->value.m_direction;
											innerLaneSegmentIndex = innerLaneSegmentIndex + 1;
											innerRoadTrafficLightPtr = innerLanePtr->roadPtr()->roadTrafficLightPtr((AIExtremityEnum)(innerDirection == 0));
										} else {
											unsigned int innerJunction = innerJunctionSegmentIndex;
											innerJunctionSegmentIndex = innerJunctionSegmentIndex + 1;
											struct AI__Road__NormalLane__Junction__Exit__Class *innerJunctionLanePtr = MCJuncSeg(innerCar, innerJunction)->value.m_roadNormalLaneJunctionExitPtr;
											struct AI__Road__NormalLane__Junction__Exit__Class *intersectedInnerJunctionLanePtr = nullptr;
											unsigned char intersectedByIndexArraySize = innerJunctionLanePtr->intersectedByIndexArraySize();
											if (intersectedByIndexArraySize != 0) {
												unsigned char intersectionIndex = 0;
												do {
													if (junctionLanePtr == &innerJunctionLanePtr->intersectedBy(intersectionIndex)) {
														intersectedInnerJunctionLanePtr = innerJunctionLanePtr;
													} else {
														intersectionIndex = (unsigned char)(intersectionIndex + 1);
													}
												} while (intersectionIndex < intersectedByIndexArraySize && intersectedInnerJunctionLanePtr == nullptr);
											}
											if (intersectedInnerJunctionLanePtr != nullptr) {
												bool yield = false;
												if (innerSegIndex == 0 && ((MCTypeNode *)innerCar.m_journey.m_segmentTypeList.m_end.next)->value == 1) {
													yield = true;   // the inner car is already on the intersecting junction lane
												} else if (!(innerRoadTrafficLightPtr != nullptr && innerRoadTrafficLightPtr->m_state == 0)) {
													float innerAtTime = MCJuncSeg(innerCar, innerJunction)->value.m_atTime;
													int innerAIJunctionLaneRightOfWay = (int)intersectedInnerJunctionLanePtr->rightOfWay();
													bool compareTimes = false;
													if (AIJunctionLaneRightOfWay == 1) {
														if (innerAIJunctionLaneRightOfWay == 1) {
															compareTimes = true;
														} else if (innerAIJunctionLaneRightOfWay == 2) {
															yield = true;
														}
													} else if (AIJunctionLaneRightOfWay == 2) {
														if (innerAIJunctionLaneRightOfWay == 2) {
															compareTimes = true;
														}
													} else if (innerAIJunctionLaneRightOfWay == 1 || innerAIJunctionLaneRightOfWay == 2) {
														yield = true;
													} else {
														compareTimes = true;
													}
													if (compareTimes) {
														if (atTime < innerAtTime) {
															yield = true;
														} else if (innerAtTime == atTime && passedSelf) {
															yield = true;
														}
													}
												}
												if (yield) {
													obstructed = true;
													obstacleSpeed = 0.0f;
													obstacleDistance = (AICivilianCarJunctionLaneJourneySegmentStartParameter - AICivilianCarFrontAIJourneyParameter) * journeyLength;
													stopDistance = obstacleDistance;
												}
											}
										}
										innerSegIndex = innerSegIndex + 1;
									} while (innerSegIndex < innerNumberOfSegments && !obstructed);
								}
								inner = inner->next;
							}
						}
						junctionSegmentIndex = junctionSegmentIndex + 1;
					}
					AICivilianCarJourneySegmentStartPosition = AICivilianCarJourneySegmentEndPosition;
					segIndex = segIndex + 1;
				} while (segIndex < numberOfSegments && !obstructed);
			}
			// ---- moving objects in front of the car ----
			bool keepDistanceFromObstacle = false;
			{
				struct MovingObjectManagerClass *movingObjectManager = (struct MovingObjectManagerClass *)(_7hamster_g_aSingletons[0x6f]);
				struct fixed_list_node_pointers *movingEnd = &movingObjectManager->m_elementList.m_end;
				struct fixed_list_node_pointers *movingNode = movingObjectManager->m_elementList.m_end.next;
				while (movingNode != movingEnd) {
					struct MovingObjectManagerElementClass &element = ((struct fixed_node_MovingObjectManagerElementClass_fuz__fixed_list_node_pointers_ *)movingNode)->value;
					struct IMovingObject *movingObject = element.m_ptr.m_pPointer;
					bool deadCharacterObject = false;
					bool isOwnDriver = false;
					if (element.m_type == MovingObjectManagerTypeCharacter) {
						// PS2: IMovingObject is the primary base of ICharacter (same address)
						deadCharacterObject = static_cast<struct ICharacter *>(movingObject)->IsDead();
						struct CAutoPtr_IVehicle_int_ civVehicle = car.m_AIVehicleAutoPtr->vehicleAutoPtr();
						if (civVehicle.m_pPointer != nullptr) {
							isOwnDriver = (const void *)civVehicle.m_pPointer->GetDriver().m_pPointer == (const void *)movingObject;
						}
					}
					if (!deadCharacterObject && !isOwnDriver && !car.AIVehicleVehicleIsMovingObject(element.m_ptr)) {
						MCConsiderMovingObject(this, node, AICivilianRoadMapAutoPtr, element, carPos, headingDirection, headingBinormal,
							AICivilianCarRadius, AICivilianCarHeight, AICivilianCarRearAIJourneyParameter, AICivilianCarFrontAIJourneyParameter,
							closestJourneyParameter, journeyLength, AICivilianCarClosestLanePtr, obstructed, stopDistance,
							obstacleDistance, obstacleSpeed, keepDistanceFromObstacle, hornObstacle, closeToPlayer);
					}
					movingNode = movingNode->next;
				}
			}
			// ---- thrust ----
			if (obstacleDistance < 45.0f) {
				hornBrake = true;
			}
			if (keepDistanceFromObstacle) {
				obstacleDistance = obstacleDistance - (obstacleSpeed * obstacleSpeed * BITCAST(float, 0x3bcccccdu) + 2.5f);
			}
			if (obstacleDistance <= 0.0f) {
				if (car.AIVehicleBike()) {
					vehicleManipulationPacket.bHandbrake = false;
					vehicleManipulationPacket.fThrust = -1.0f;
					vehicleManipulationPacket.fSteerValue = 0.0f;
					vehicleManipulationPacket.bBrakeIsPressed = true;
				} else {
					vehicleManipulationPacket.bHandbrake = true;
					vehicleManipulationPacket.fThrust = -1.0f;
					vehicleManipulationPacket.fSteerValue = 0.0f;
				}
			} else {
				float actualDesiredSpeed = desiredSpeed * car.personalityDesiredSpeedMultiplier();
				if (actualDesiredSpeed < 5.0f) {
					actualDesiredSpeed = 5.0f;
				}
				float desiredSpeedDueToObstacle = obstacleSpeed + obstacleDistance * 0.25f;
				if (desiredSpeedDueToObstacle < actualDesiredSpeed) {
					actualDesiredSpeed = desiredSpeedDueToObstacle;
				}
				float minimumDesiredSpeed = actualDesiredSpeed * BITCAST(float, 0x3f666666u);
				float maximumDesiredSpeed = actualDesiredSpeed * BITCAST(float, 0x3f8ccccdu);
				float AICivilianCarSpeedToMinimumDesiredSpeed = minimumDesiredSpeed - AICivilianCarSpeed;
				float AICivilianCarSpeedToMaximumDesiredSpeed = maximumDesiredSpeed - AICivilianCarSpeed;
				float equilibriumThrust = actualDesiredSpeed * BITCAST(float, 0x3cda7445u);
				float accelerate;
				if (AICivilianCarSpeed < minimumDesiredSpeed) {
					if (5.0f < AICivilianCarSpeedToMinimumDesiredSpeed) {
						accelerate = equilibriumThrust + equilibriumThrust;
					} else {
						accelerate = equilibriumThrust * (AICivilianCarSpeedToMinimumDesiredSpeed * BITCAST(float, 0x3e4ccccdu) + 1.0f);
					}
				} else if (maximumDesiredSpeed < AICivilianCarSpeed) {
					accelerate = equilibriumThrust + AICivilianCarSpeedToMaximumDesiredSpeed * BITCAST(float, 0x3e4ccccdu);
				} else {
					accelerate = equilibriumThrust;
				}
				if (1.0f < accelerate) {
					accelerate = 1.0f;
				} else if (accelerate < -1.0f) {
					accelerate = -1.0f;
				}
				vehicleManipulationPacket.fThrust = accelerate;
				if (car.AIVehicleBike()) {
					vehicleManipulationPacket.bBrakeIsPressed = vehicleManipulationPacket.fThrust < 0.0f;
				}
				float thrust = vehicleManipulationPacket.fThrust;
				if (1.0f < thrust) {
					vehicleManipulationPacket.fThrust = 1.0f;
				} else if (thrust < -1.0f) {
					vehicleManipulationPacket.fThrust = -1.0f;
					vehicleManipulationPacket.bHandbrake = true;
				}
			}
			if (absSpeed < 0.5f) {
				if (vehicleManipulationPacket.fThrust < 0.0f) {
					vehicleManipulationPacket.fThrust = 0.0f;
				}
				brakeLight = true;
			}
			if (vehicleManipulationPacket.fThrust < 0.0f) {
				brakeLight = true;
			}
		}
		// ---- common tail (asm 0x107138) ----
		car.indicateStep(timeSinceLastAICivilianCarStep);
		car.stepHorn(timeSinceLastAICivilianCarStep, hornObstacle, hornBrake);
		float hornVolume;
		if (car.m_AIVehicleAutoPtr->AIVehicleDriverIsDead()) {
			hornVolume = 0.0f;
		} else {
			hornVolume = car.hornVolume();
		}
		float steerValue = vehicleManipulationPacket.fSteerValue;
		vehicleManipulationPacket.fHornVolume = hornVolume;
		if (1.0f < steerValue) {
			vehicleManipulationPacket.fSteerValue = 1.0f;
		} else if (steerValue < -1.0f) {
			vehicleManipulationPacket.fSteerValue = -1.0f;
		}
		{
			float thrust = vehicleManipulationPacket.fThrust;
			if (thrust < -1.0f) {
				vehicleManipulationPacket.fThrust = -1.0f;
			} else if (1.0f < thrust) {
				vehicleManipulationPacket.fThrust = 1.0f;
			}
		}
		{
			float currentSpeed = car.speed();
			float topSpeed = (currentSpeed < 0.0f) ? TopSpeedReverse : TopSpeedForward;
			float normalisedSpeed = currentSpeed * (1.0f / topSpeed);
			float gainGradient = GainGrad * car.m_AIVehicleAutoPtr->m_rNumberOfStepsBetweenAICivilianCarStep * BITCAST(float, 0x3d088889u);
			bool handbrake = vehicleManipulationPacket.bHandbrake;
			float actualThrust = 0.0f;
			if (handbrake) {
				gainGradient = gainGradient * 10.0f;
			} else {
				actualThrust = vehicleManipulationPacket.fThrust;
				if (actualThrust < 0.0f) {
					gainGradient = gainGradient * 8.0f;
				}
			}
			float expectedSpeed = currentSpeed + gainGradient * (actualThrust - normalisedSpeed);
			if (handbrake && fabsf(expectedSpeed) < 1.0f) {
				expectedSpeed = 0.0f;
			}
			float expectedDistance = expectedSpeed * (car.m_AIVehicleAutoPtr->m_rNumberOfStepsBetweenAICivilianCarStep * BITCAST(float, 0x3c088889u));
			if (obstacleDistance < expectedDistance) {
				float reciprocalGain = 1.0f / gainGradient;
				vehicleManipulationPacket.fThrust = (obstacleDistance * (car.m_AIVehicleAutoPtr->m_rNumberOfStepsBetweenAICivilianCarStepReciprocal * 120.0f) - currentSpeed) * reciprocalGain + normalisedSpeed;
			}
			if (expectedSpeed < 0.0f) {
				vehicleManipulationPacket.fThrust = normalisedSpeed - currentSpeed * (1.0f / gainGradient);
			}
			float thrust = vehicleManipulationPacket.fThrust;
			if (thrust < -1.0f) {
				vehicleManipulationPacket.fThrust = -1.0f;
			} else if (1.0f < thrust) {
				vehicleManipulationPacket.fThrust = 1.0f;
			}
		}
		{
			bool stop = false;
			if (car.speed() < BITCAST(float, 0x3d4ccccdu) && vehicleManipulationPacket.fThrust < 0.0f) {
				stop = true;
			} else if (closeToPlayer && car.speed() < 1.0f && !car.AIVehicleWeaponDischargedTowards() && !car.AIVehicleFailedHijack()) {
				stop = true;
			}
			if (stop) {
				vehicleManipulationPacket.fThrust = 0.0f;
				vehicleManipulationPacket.bHandbrake = true;
				vehicleManipulationPacket.fBurnout = 0.0f;
			}
		}
		car.AIVehicleSendManipulationPacket(vehicleManipulationPacket);
		AIVehicleAutoPtrClass AIVehiclePtr = car.m_AIVehicleAutoPtr;
		if (AIVehiclePtr->vehicleAutoPtr().m_pPointer == nullptr) {
			MCStepVirtualVehicle(node, AIVehiclePtr, vehicleManipulationPacket, previousNumberOfStepsBetweenAICivilianCarStepReciprocal);
		}
		// ---- lamps ----
		car.AIVehicleActivateLamp((ePartSubType)0x2e, brakeLight, true);
		car.AIVehicleActivateLamp((ePartSubType)0x2f, brakeLight, true);
		float nightlightOffsetMultiplier = (car.personalityDesiredSpeedMultiplier() - BITCAST(float, 0x3f266666u)) * BITCAST(float, 0x400e38e4u);
		bool nightlights = nightlightOffsetMultiplier < nightTimeLighting;
		car.AIVehicleActivateLamp((ePartSubType)0x32, nightlights, true);
		car.AIVehicleActivateLamp((ePartSubType)0x33, nightlights, true);
		car.AIVehicleActivateLamp((ePartSubType)0x4e, nightlights, true);
		car.AIVehicleActivateLamp((ePartSubType)0x4f, nightlights, true);
		if (car.m_AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer != nullptr) {
			if (car.speed() < 2.5f) {
				struct CAutoPtr_IHandling_int_ handling = car.m_AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer->GetHandling();
				// PS2: slot 2 of the IAIHandlingOverride base (+0xc) of IHandlingInternal
				static_cast<IAIHandlingOverride *>(static_cast<IHandlingInternal *>(handling.m_pPointer))->UseAIOverrideHandling((eCheatSettings)0);
			} else if (car.AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared() < 2.5e7f) {
				struct CAutoPtr_IHandling_int_ handling = car.m_AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer->GetHandling();
				static_cast<IAIHandlingOverride *>(static_cast<IHandlingInternal *>(handling.m_pPointer))->UseAIOverrideHandling((eCheatSettings)1);
			}
		}
	}
	unsigned int nextIndex = (unsigned int)(this->m_AICivilianCarListIteratorArrayIndex + 0x10);
	this->m_AICivilianCarListIteratorArrayIndex = (int)nextIndex;
	if (!(nextIndex < 0x780)) {
		this->m_AICivilianCarListIteratorArrayIndex = 0;
	}
	(void)timeSinceLastAICivilianCarManagerManipulateCars;
	(void)malarkey;
	(void)malarkeyPosition;
	(void)clusterFactor;
}

// 0x108668 AICivilianCarManagerNew
AICivilianCarManagerAutoPtrClass AICivilianCarManagerNew() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  _7hamster_g_aSingletons[0x2c] = hamster__CreateObject(ESingletonType_AICivilianCarManager);
  return (AICivilianCarManagerAutoPtrClass)(_7hamster_g_aSingletons[0x2c]);
}

// 0x108690 AICivilianCarManagerDelete
void AICivilianCarManagerDelete(AICivilianCarManagerAutoPtrClass &autoPtr) {
  autoPtr = (AICivilianCarManagerAutoPtrClass)0x0;
  void_hamster__DeleteSingletonObjectVar_AICivilianCarManagerClass_(ESingletonType_AICivilianCarManager);
  return;
}

// 0x1086b8 AICivilianCarManagerClass::AICivilianCarManagerNumberOfAICivilianCars
unsigned int AICivilianCarManagerClass::AICivilianCarManagerNumberOfAICivilianCars() {
                    /* end of inlined section */
  return (this->m_AICivilianCarList).m_allocator.m_size;
}

// 0x1086c8 AICivilianCarManagerClass::AICivilianCarManagerAICivilianCar
AICivilianCarAutoPtrClass AICivilianCarManagerClass::AICivilianCarManagerAICivilianCar(unsigned int index) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AICivilianCarListIterator;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// unsigned int __n;
	// struct fixed_list_node_pointers *ptrs;
	struct fixed_list_node_pointers *p = this->m_AICivilianCarList.m_end.next;
	for (unsigned int n = index; n != 0; --n) {
		p = p->next;
	}
	return &((AICivCarNode *)p)->value;
}

// 0x108718 AICivilianCarManagerClass::AICivilianCarManagerAICivilianCarUpdateClosestAIJourneyParameterInSyncWithHandling
void AICivilianCarManagerClass::AICivilianCarManagerAICivilianCarUpdateClosestAIJourneyParameterInSyncWithHandling(bool approximateWheelGroundHeight) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AICivilianCarListIterator;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
                    /* inlined from Z:/SDK/fuz/fuz/container/fixed_list.hpp */
                    /* end of inlined section */
  pfVar2 = &(this->m_AICivilianCarList).m_end;
  for (pfVar1 = (this->m_AICivilianCarList).m_end.next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    ((fixed_node_AICivilianCarClass_fuz__fixed_list_node_pointers_ *)(pfVar1))->value.AICivilianCarClass::updateClosestJourneyParameterInSyncWithHandling(approximateWheelGroundHeight);
  }
  return;
}

// 0x108780 AICivilianCarManagerClass::IsSuitablePingLocation
bool AICivilianCarManagerClass::IsSuitablePingLocation(struct AI__Road__NormalLane__Class *roadNormalLanePtr, float unused1, float unused2, MAreal parameter, MAreal minimumDistanceBetweenVehicles) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal minimumDistanceBetweenVehiclesSquared;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AICivilianCarClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ civCarListIterator;
	// MAreal result;
	// PS2: the lane parameter comes in $f12 (dpl.h's unused1) and the distance in $f15
	(void)unused2;
	(void)parameter;
	float minDistSq = minimumDistanceBetweenVehicles * minimumDistanceBetweenVehicles;
	struct fixed_list_node_pointers *endNode = &this->m_AICivilianCarList.m_end;
	for (struct fixed_list_node_pointers *p = this->m_AICivilianCarList.m_end.next; p != endNode; p = p->next) {
		struct MAv4 carPos = ((AICivCarNode *)p)->value.position();
		struct MAv4 lanePos = roadNormalLanePtr->AI__Road__Lane__Class::position(unused1);
		float a[4], b[4], d[4];
		memcpy(a, &carPos.m_Vector, sizeof(a));
		memcpy(b, &lanePos.m_Vector, sizeof(b));
		for (int k = 0; k < 4; ++k) {
			d[k] = a[k] - b[k];
			d[k] = d[k] * d[k];
		}
		float distSq = ((d[0] + d[1]) + d[2]) + d[3];
		if (distSq < minDistSq) {
			return false;
		}
	}
	return true;
}

