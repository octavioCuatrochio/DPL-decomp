// STATUS: PORTED untested: 0x312460(PS2 crashes on null) 0x312488(PS2 crashes on null); 0x3124c0 import FAILs rarely: relocation adds the PS2 base offset to pointers (tester gap); dpl.h type losses worked around with reinterpret_casts (predicate fn ptr bool(*)(), import param types, lane-ptr return types) | untested asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Ai/Dev/Ai/Atlas/AIAtlas.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Atlas/AIAtlas.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x311da0 AI::Atlas::Class::closestRoadPtr
struct AI__Road__Class *AI__Atlas__Class::closestRoadPtr(struct MAv4 &position, int testMinimumSpatialUnitS, int testMinimumSpatialUnitT, unsigned int testSpatialUnitRangeS, unsigned int testSpatialUnitRangeT, bool (*predicateFunctionPtr)(struct AI__Road__Class &), float &returnClosestRoadParameter, float &returnClosestRoadDistanceSquared, struct MAv4 &returnClosestRoadPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// float &returnClosestRoadDistanceSquared;
	// struct AI__Road__Class *returnClosestRoadPtr;
	// int testEndSpatialUnitS;
	// int testEndSpatialUnitT;
	// uint128_t t1;
	// uint128_t t2;
	// int testSpatialUnitS;
	// int testSpatialUnitT;
	// int s;
	// int t;
	// unsigned int spatialUnitRoadPtrIndex;
	// unsigned int index;
	// float thisRoadDistanceSquared;
	// struct MAv4 thisRoadClosestPosition;
	// float thisRoadClosestParameter;
	// AIDirectionEnum thisClosestLaneDirection;
	// float thisClosestRoadLaneParameter;
	// float thisClosestRoadLaneDistanceSquared;
	// struct MAv4 thisClosestRoadLanePosition;
	// struct AI__Road__Class *thisClosestRoadNormalLanePtr;
	// struct AI__Road__Class *thisClosestRoadPavementLanePtr;
	// struct AI__Road__Class *thisClosestRoadParkingLanePtr;
	// struct AI__Road__Lane__Class *thisClosestRoadLanePtr;
	// Hand-written from the asm (0x311da0).
	// dpl.h lost the predicate's parameter: original type is bool (*)(AI::Road::Class const &).
	typedef bool (*RoadPredicate)(struct AI__Road__Class &);
	RoadPredicate predicate = reinterpret_cast<RoadPredicate>(predicateFunctionPtr);
	const float farDistanceSquared = BITCAST(float, 0x7f7fffffu);   // .rodata 0x44d5b8 (FLT_MAX)
	int testEndSpatialUnitS = testMinimumSpatialUnitS + (int)testSpatialUnitRangeS;
	int testEndSpatialUnitT = testMinimumSpatialUnitT + (int)testSpatialUnitRangeT;
	returnClosestRoadParameter = 0.0f;
	returnClosestRoadDistanceSquared = farDistanceSquared;
	AP_SET4(returnClosestRoadPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	struct AI__Road__Class *returnClosestRoadPtr = 0;
	for (int s = testMinimumSpatialUnitS; s < testEndSpatialUnitS; s++) {
		for (int t = testMinimumSpatialUnitT; t < testEndSpatialUnitT; t++) {
			// inlined validIndex2D (t is compared against the S maximum, as in the original)
			int minimumSpatialUnitS = this->m_minimumSpatialUnitS;
			int spatialUnitRangeS = this->m_spatialUnitRangeS;
			int maximumSpatialUnitS = minimumSpatialUnitS + spatialUnitRangeS - 1;
			int minimumSpatialUnitT = this->m_minimumSpatialUnitT;
			if (s < minimumSpatialUnitS || t < minimumSpatialUnitT || maximumSpatialUnitS < s || maximumSpatialUnitS < t)
				continue;
			struct AI__Atlas__SpatialUnit__Class *spatialUnit =
				dpl_ptr32<struct AI__Atlas__SpatialUnit__Class>(this->m_spatialUnitArray) + ((t - minimumSpatialUnitT) * spatialUnitRangeS + (s - minimumSpatialUnitS));
			unsigned int roadCount = spatialUnit->m_roadIndexArraySize;
			for (unsigned int index = 0; index < roadCount; index++) {
				struct AI__Road__Class *road = _Q32AI5Atlas11SpatialUnit_theRoadArray +
					_Q32AI5Atlas11SpatialUnit_theRoadIndexArray[(unsigned int)spatialUnit->m_roadIndexIndex + index];
				if (!predicate(*road))
					continue;
				float thisRoadDistanceSquared = farDistanceSquared;
				struct MAv4 thisRoadClosestPosition;
				AP_SET4(thisRoadClosestPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
				float thisRoadClosestParameter = road->closestParameter(position, thisRoadDistanceSquared, thisRoadClosestPosition);
				if (thisRoadDistanceSquared < returnClosestRoadDistanceSquared || returnClosestRoadPtr == 0) {
					returnClosestRoadPtr = road;
					returnClosestRoadParameter = thisRoadClosestParameter;
					returnClosestRoadDistanceSquared = thisRoadDistanceSquared;
					returnClosestRoadPosition.m_Vector = thisRoadClosestPosition.m_Vector;
				}
			}
			if (returnClosestRoadPtr == 0 || !returnClosestRoadPtr->duplicate())
				continue;
			returnClosestRoadParameter = 0.0f;
			returnClosestRoadDistanceSquared = farDistanceSquared;
			returnClosestRoadPtr = 0;
			AP_SET4(returnClosestRoadPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
			for (unsigned int index = 0; index < roadCount; index++) {
				struct AI__Road__Class *road = _Q32AI5Atlas11SpatialUnit_theRoadArray +
					_Q32AI5Atlas11SpatialUnit_theRoadIndexArray[(unsigned int)spatialUnit->m_roadIndexIndex + index];
				if (!predicate(*road))
					continue;
				if (!road->duplicate())
					continue;
				struct MAv4 thisClosestRoadLanePosition;
				AP_SET4(thisClosestRoadLanePosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
				AIDirectionEnum thisClosestLaneDirection = AIDirectionNumberOf;
				float thisClosestRoadLaneParameter = 0.0f;
				float thisClosestRoadLaneDistanceSquared = farDistanceSquared;
				struct AI__Road__NormalLane__Class *thisClosestRoadNormalLanePtr = 0;
				struct AI__Road__PavementLane__Class *thisClosestRoadPavementLanePtr = 0;
				struct AI__Road__ParkingLane__Class *thisClosestRoadParkingLanePtr = 0;
				struct AI__Road__Lane__Class *thisClosestRoadLanePtr = road->closestLanePtr(position, thisClosestLaneDirection,
					thisClosestRoadLaneParameter, thisClosestRoadLaneDistanceSquared, thisClosestRoadLanePosition,
					thisClosestRoadNormalLanePtr, thisClosestRoadPavementLanePtr, thisClosestRoadParkingLanePtr);
				if (thisClosestRoadLanePtr == 0)
					continue;
				if (thisClosestRoadLaneDistanceSquared < returnClosestRoadDistanceSquared || returnClosestRoadPtr == 0) {
					returnClosestRoadPtr = thisClosestRoadLanePtr->roadPtr();
					returnClosestRoadParameter = thisClosestRoadLaneParameter;
					returnClosestRoadDistanceSquared = thisClosestRoadLaneDistanceSquared;
					returnClosestRoadPosition.m_Vector = thisClosestRoadLanePosition.m_Vector;
				}
			}
		}
	}
	return returnClosestRoadPtr;
}

// 0x3121a0 AI::Atlas::Class::closestRoadPtr
struct AI__Road__Class *AI__Atlas__Class::closestRoadPtr(struct MAv4 &position, bool (*predicateFunctionPtr)(struct AI__Road__Class &), float &returnClosestRoadParameter, float &returnClosestRoadDistanceSquared, struct MAv4 &returnClosestRoadPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__Class *returnClosestRoadPtr;
	// int positionIndex2DS;
	// int positionIndex2DT;
	// int testMinimumSpatialUnitS;
	// int testMinimumSpatialUnitT;
	// int testMaximumSpatialUnitS;
	// int testMaximumSpatialUnitT;
	// bool floodFilled;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// struct MAv2 result;
	// Hand-written from the asm (0x3121a0).
	returnClosestRoadParameter = 0.0f;
	returnClosestRoadDistanceSquared = BITCAST(float, 0x7f7fffffu);   // .rodata 0x44d5bc (FLT_MAX)
	AP_SET4(returnClosestRoadPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	int maximumSpatialUnitS = this->m_minimumSpatialUnitS + this->m_spatialUnitRangeS - 1;
	int maximumSpatialUnitT = this->m_minimumSpatialUnitT + this->m_spatialUnitRangeT - 1;
	// inlined SpatialUnit::index2D on (x, z)
	int positionIndex2DS = (int)floorf(AP_F4(position.m_Vector)[0] * 0.004166667f);
	int positionIndex2DT = (int)floorf(AP_F4(position.m_Vector)[2] * 0.004166667f);
	int testMinimumSpatialUnitS;
	if (positionIndex2DS < this->m_minimumSpatialUnitS)
		testMinimumSpatialUnitS = this->m_minimumSpatialUnitS;
	else
		testMinimumSpatialUnitS = (maximumSpatialUnitS < positionIndex2DS) ? maximumSpatialUnitS : positionIndex2DS;
	int testMinimumSpatialUnitT;
	if (positionIndex2DT < this->m_minimumSpatialUnitT)
		testMinimumSpatialUnitT = this->m_minimumSpatialUnitT;
	else
		testMinimumSpatialUnitT = (maximumSpatialUnitT < positionIndex2DT) ? maximumSpatialUnitT : positionIndex2DT;
	int testMaximumSpatialUnitS = testMinimumSpatialUnitS;
	int testMaximumSpatialUnitT = testMinimumSpatialUnitT;
	bool floodFilled;
	do {
		struct AI__Road__Class *returnClosestRoadPtr = closestRoadPtr(position, testMinimumSpatialUnitS, testMinimumSpatialUnitT,
			(unsigned int)(testMaximumSpatialUnitS - testMinimumSpatialUnitS + 1),
			(unsigned int)(testMaximumSpatialUnitT - testMinimumSpatialUnitT + 1),
			predicateFunctionPtr, returnClosestRoadParameter, returnClosestRoadDistanceSquared, returnClosestRoadPosition);
		if (returnClosestRoadPtr != 0)
			return returnClosestRoadPtr;
		floodFilled = true;
		if (this->m_minimumSpatialUnitS < testMinimumSpatialUnitS) {
			floodFilled = false;
			testMinimumSpatialUnitS--;
		}
		if (this->m_minimumSpatialUnitT < testMinimumSpatialUnitT) {
			floodFilled = false;
			testMinimumSpatialUnitT--;
		}
		if (testMaximumSpatialUnitS < maximumSpatialUnitS) {
			floodFilled = false;
			testMaximumSpatialUnitS++;
		}
		if (testMaximumSpatialUnitT < maximumSpatialUnitT) {
			floodFilled = false;
			testMaximumSpatialUnitT++;
		}
	} while (!floodFilled);
	return 0;
}

// 0x3123d8 AI::Atlas::SpatialUnit::index2D
void AI__Atlas__SpatialUnit__index2D(struct MAv2 &position, int &returnS, int &returnT) {
  float fVar1;
  
  fVar1 = floorf((position.m_Vector).v[0] * 0.004166667f);
  returnS = (int)(fVar1);
  fVar1 = floorf((position.m_Vector).v[1] * 0.004166667f);
  returnT = (int)(fVar1);
  return;
}

// 0x312460 AI::Atlas::SpatialUnit::RoadIteratorClass::operator*
struct AI__Road__Class &AI__Atlas__SpatialUnit__RoadIteratorClass::operator*() {
  AI__Road__Class *pCVar1;
  
  pCVar1 = ((AI__Atlas__SpatialUnit__Class *)(this->m_ptr))->AI__Atlas__SpatialUnit__Class::roadPtr((uint)(ushort)this->m_index);
  return *(pCVar1);
}

// 0x312488 AI::Atlas::SpatialUnit::Class::roadPtr
struct AI__Road__Class *AI__Atlas__SpatialUnit__Class::roadPtr(unsigned int index) {
  return _Q32AI5Atlas11SpatialUnit_theRoadArray + (ushort)_Q32AI5Atlas11SpatialUnit_theRoadIndexArray[(ushort)this->m_roadIndexIndex + index];
}

// 0x3124c0 AI::Atlas::Class::import
void AI__Atlas__Class::import(unsigned int base, struct AI__Spline__Class *splineArray, struct AI__Spline__LineClass *splineLineArray, struct AI__Road__ConnectorClass *roadConnectorArray, struct AI__Road__Junction__Exit__Class *roadJunctionExitArray, struct Class__8_15720 *trafficLightArray, struct AI__TrafficLight__Junction__Class *trafficLightJunctionArray, struct OffsetClass *roadLaneOffsetArray, struct AI__Road__Class *roadArray, struct AI__Road__NormalLane__Junction__Exit__Class *roadNormalLaneJunctionExitArray, unsigned short *roadNormalLaneJunctionExitIndexArray, struct AI__Road__NormalLane__Class *roadNormalLaneArray, struct AI__Road__ConnectorClass *roadNormalLaneConnectorArray, struct AI__Road__PavementLane__Class *roadPavementLaneArray, struct AI__Road__ConnectorClass *roadPavementLaneConnectorArray, struct AI__Road__PavementLane__Junction__Exit__Class *roadPavementLaneJunctionExitArray, struct AI__Road__ParkingLane__Class *roadParkingLaneArray, unsigned short *roadIndexArray) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__Class *roadArray;
	// unsigned int index;
	// unsigned int spatialUnitIndex;
	// Hand-written from the asm (0x3124c0). Offsets in the file become pointers: base is added.
	this->m_roadArray = this->m_roadArray + base;   // PS2 in-place 32-bit pointer
	for (unsigned int index = 0; index < this->m_roadArraySize; index++) {
		// dpl.h lost these parameter types (same-named "Class" types): the casts restore the original ones.
		dpl_ptr32<struct AI__Road__Class>(this->m_roadArray)[index].import(base, roadArray,
			reinterpret_cast<struct AI__Spline__Class *>(splineArray), splineLineArray, roadConnectorArray,
			roadJunctionExitArray, trafficLightArray,
			reinterpret_cast<struct AI__TrafficLight__Junction__Class *>(trafficLightJunctionArray),
			roadLaneOffsetArray, roadArray,
			reinterpret_cast<struct AI__Road__NormalLane__Junction__Exit__Class *>(roadNormalLaneJunctionExitArray),
			roadNormalLaneJunctionExitIndexArray,
			reinterpret_cast<struct AI__Road__NormalLane__Class *>(roadNormalLaneArray), roadNormalLaneConnectorArray,
			reinterpret_cast<struct AI__Road__PavementLane__Class *>(roadPavementLaneArray), roadPavementLaneConnectorArray,
			reinterpret_cast<struct AI__Road__PavementLane__Junction__Exit__Class *>(roadPavementLaneJunctionExitArray),
			reinterpret_cast<struct AI__Road__ParkingLane__Class *>(roadParkingLaneArray));
	}
	this->m_spatialUnitArray = this->m_spatialUnitArray + base;
	if (this->m_spatialUnitArraySize != 0) {
		// the per-spatial-unit loop body is empty in the original (only the statics are set)
		_Q32AI5Atlas11SpatialUnit_theRoadIndexArray = roadIndexArray;
		_Q32AI5Atlas11SpatialUnit_theRoadArray = roadArray;
	}
}

// 0x312640 AI::Atlas::Class::index
unsigned int AI__Atlas__Class::index(int s, int t) {
	// locals in the PS2 build (incl. inlined callees):
	// int minimumSpatialUnitS;
	// int minimumSpatialUnitT;
	// int spatialUnitRangeS;
  return (t - this->m_minimumSpatialUnitT) * this->m_spatialUnitRangeS +
         (s - this->m_minimumSpatialUnitS);
}

// 0x312660 AI::Atlas::Class::validIndex2D
bool AI__Atlas__Class::validIndex2D(int s, int t) {
	// locals in the PS2 build (incl. inlined callees):
	// int s;
	// int t;
	// int minimumSpatialUnitT;
  int minimumSpatialUnitT;
  
  minimumSpatialUnitT = this->m_minimumSpatialUnitS + this->m_spatialUnitRangeS + -1;
  if ((((s < this->m_minimumSpatialUnitS) || (t < this->m_minimumSpatialUnitT)) || (minimumSpatialUnitT < s)) || (minimumSpatialUnitT < t)) {
    return false;
  }
  return true;
}

// 0x3126a8 AI::Atlas::allRoads
bool AI__Atlas__allRoads(struct AI__Road__Class &unused0) {
	auto *param_1 = &unused0;
  return true;
}

// 0x3126b0 AI::Atlas::helicopterRouteFindRoads
bool AI__Atlas__helicopterRouteFindRoads(struct AI__Road__Class &road) {
  bool helicopterRouteFind2;
  
  helicopterRouteFind2 = ((AI__Road__Class *)((&road)))->helicopterRouteFind();
  return helicopterRouteFind2;
}

// 0x3126d0 AI::Atlas::vehicleRouteFindRoads
bool AI__Atlas__vehicleRouteFindRoads(struct AI__Road__Class &road) {
  bool vehicleRouteFind2;
  
  vehicleRouteFind2 = ((AI__Road__Class *)((&road)))->vehicleRouteFind();
  return vehicleRouteFind2;
}

// 0x3126f0 AI::Atlas::Class::closestRoadPtr
struct AI__Road__Class *AI__Atlas__Class::closestRoadPtr(struct MAv4 &position, float &returnClosestRoadParameter, float &returnClosestRoadDistanceSquared, struct MAv4 &returnClosestRoadPosition, bool considerHelicopterRouteFindRoads, bool considerVehicleRouteFindRoads) {
	// Hand-written from the asm (0x3126f0).
	typedef bool (*RoadPredicate)(struct AI__Road__Class &);
	RoadPredicate predicate;
	if (considerHelicopterRouteFindRoads) {
		if (considerVehicleRouteFindRoads)
			predicate = AI__Atlas__allRoads;
		else
			predicate = AI__Atlas__helicopterRouteFindRoads;
	} else {
		if (!considerVehicleRouteFindRoads)
			return 0;
		predicate = AI__Atlas__vehicleRouteFindRoads;
	}
	// dpl.h lost the predicate's parameter type: cast back to bool (*)().
	return closestRoadPtr(position, (predicate), returnClosestRoadParameter,
		returnClosestRoadDistanceSquared, returnClosestRoadPosition);
}

// 0x312758 AI::Atlas::roadWithRoadNormalLane
bool AI__Atlas__roadWithRoadNormalLane(struct AI__Road__Class &road) {
  bool bVar1;
  
  bVar1 = false;
  if ((road.m_normalLaneArraySizeArray[0] != '\0') || (road.m_normalLaneArraySizeArray[1] != '\0') ) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x312780 AI::Atlas::roadWithRoadPavementLane
bool AI__Atlas__roadWithRoadPavementLane(struct AI__Road__Class &road) {
  return road.m_pavementLaneArraySize != '\0';
}

// 0x312790 AI::Atlas::roadWithRoadParkingLane
bool AI__Atlas__roadWithRoadParkingLane(struct AI__Road__Class &road) {
  return road.m_parkingLaneArraySize != '\0';
}

// 0x3127a0 AI::Atlas::roadWithRoadNormalLaneAndRoadParkingLane
bool AI__Atlas__roadWithRoadNormalLaneAndRoadParkingLane(struct AI__Road__Class &road) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__Class &road;
  bool bVar1;
  bool bVar2;
  
  bVar2 = false;
  if ((road.m_normalLaneArraySizeArray[0] != '\0') || (bVar1 = false, road.m_normalLaneArraySizeArray[1] != '\0')) {
    bVar1 = true;
  }
  if (bVar1) {
    bVar2 = true;
  }
  else if (road.m_parkingLaneArraySize != '\0') {
    bVar2 = true;
  }
  return bVar2;
}

// 0x3127e8 AI::Atlas::Class::closestRoadNormalLanePtr
struct AI__Road__Class *AI__Atlas__Class::closestRoadNormalLanePtr(struct MAv4 &position, AIDirectionEnum &returnClosestRoadNormalLaneDirection, float &returnClosestRoadNormalLaneParameter, float &returnClosestRoadNormalLaneDistanceSquared, struct MAv4 &returnClosestRoadNormalLanePosition) {
	// locals in the PS2 build (incl. inlined callees):
	// float closestRoadWithRoadNormalLaneParameter;
	// float closestRoadWithRoadNormalLaneDistanceSquared;
	// struct MAv4 closestRoadWithRoadNormalLanePosition;
	// struct AI__Road__Class *closestRoadWithRoadNormalLanePtr;
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm.
	const float farDistanceSquared = BITCAST(float, 0x7f7fffffu);   // .rodata 0x44d5c4 (FLT_MAX)
	returnClosestRoadNormalLaneDirection = AIDirectionNumberOf;
	returnClosestRoadNormalLaneParameter = 0.0f;
	returnClosestRoadNormalLaneDistanceSquared = farDistanceSquared;
	float closestRoadWithRoadNormalLaneParameter = 0.0f;
	float closestRoadWithRoadNormalLaneDistanceSquared = farDistanceSquared;
	struct MAv4 closestRoadWithRoadNormalLanePosition;
	AP_SET4(closestRoadWithRoadNormalLanePosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(returnClosestRoadNormalLanePosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	struct AI__Road__Class *closestRoadWithRoadNormalLanePtr = closestRoadPtr(position,
		(AI__Atlas__roadWithRoadNormalLane), closestRoadWithRoadNormalLaneParameter,
		closestRoadWithRoadNormalLaneDistanceSquared, closestRoadWithRoadNormalLanePosition);
	if (closestRoadWithRoadNormalLanePtr == 0)
		return 0;
	// dpl.h: the original returns AI::Road::NormalLane::Class const *
	return reinterpret_cast<struct AI__Road__Class *>(closestRoadWithRoadNormalLanePtr->closestNormalLanePtr(position, returnClosestRoadNormalLaneDirection, returnClosestRoadNormalLaneParameter,
		returnClosestRoadNormalLaneDistanceSquared, returnClosestRoadNormalLanePosition));
}

// 0x3128c0 AI::Atlas::Class::closestRoadPavementLanePtr
struct AI__Road__Class *AI__Atlas__Class::closestRoadPavementLanePtr(struct MAv4 &position, float &returnClosestRoadPavementLaneParameter, float &returnClosestRoadPavementLaneDistanceSquared, struct MAv4 &returnClosestRoadPavementLanePosition) {
	// locals in the PS2 build (incl. inlined callees):
	// float closestRoadWithRoadPavementLaneParameter;
	// float closestRoadWithRoadPavementLaneDistanceSquared;
	// struct MAv4 closestRoadWithRoadPavementLanePosition;
	// struct AI__Road__Class *closestRoadWithRoadPavementLanePtr;
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm.
	const float farDistanceSquared = BITCAST(float, 0x7f7fffffu);   // .rodata 0x44d5c8 (FLT_MAX)
	returnClosestRoadPavementLaneParameter = 0.0f;
	returnClosestRoadPavementLaneDistanceSquared = farDistanceSquared;
	float closestRoadWithRoadPavementLaneParameter = 0.0f;
	float closestRoadWithRoadPavementLaneDistanceSquared = farDistanceSquared;
	struct MAv4 closestRoadWithRoadPavementLanePosition;
	AP_SET4(closestRoadWithRoadPavementLanePosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(returnClosestRoadPavementLanePosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	struct AI__Road__Class *closestRoadWithRoadPavementLanePtr = closestRoadPtr(position,
		(AI__Atlas__roadWithRoadPavementLane), closestRoadWithRoadPavementLaneParameter,
		closestRoadWithRoadPavementLaneDistanceSquared, closestRoadWithRoadPavementLanePosition);
	if (closestRoadWithRoadPavementLanePtr == 0)
		return 0;
	// dpl.h: the original returns AI::Road::PavementLane::Class const *
	return reinterpret_cast<struct AI__Road__Class *>(closestRoadWithRoadPavementLanePtr->closestPavementLanePtr(position, returnClosestRoadPavementLaneParameter,
		returnClosestRoadPavementLaneDistanceSquared, returnClosestRoadPavementLanePosition));
}

// 0x312980 AI::Atlas::Class::closestRoadParkingLanePtr
struct AI__Road__Class *AI__Atlas__Class::closestRoadParkingLanePtr(struct MAv4 &position, float &returnClosestRoadParkingLaneParameter, float &returnClosestRoadParkingLaneDistanceSquared, struct MAv4 &returnClosestRoadParkingLanePosition) {
	// locals in the PS2 build (incl. inlined callees):
	// float closestRoadWithRoadParkingLaneParameter;
	// float closestRoadWithRoadParkingLaneDistanceSquared;
	// struct MAv4 closestRoadWithRoadParkingLanePosition;
	// struct AI__Road__Class *closestRoadWithRoadParkingLanePtr;
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm.
	const float farDistanceSquared = BITCAST(float, 0x7f7fffffu);   // .rodata 0x44d5cc (FLT_MAX)
	returnClosestRoadParkingLaneParameter = 0.0f;
	returnClosestRoadParkingLaneDistanceSquared = farDistanceSquared;
	float closestRoadWithRoadParkingLaneParameter = 0.0f;
	float closestRoadWithRoadParkingLaneDistanceSquared = farDistanceSquared;
	struct MAv4 closestRoadWithRoadParkingLanePosition;
	AP_SET4(closestRoadWithRoadParkingLanePosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(returnClosestRoadParkingLanePosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	struct AI__Road__Class *closestRoadWithRoadParkingLanePtr = closestRoadPtr(position,
		(AI__Atlas__roadWithRoadParkingLane), closestRoadWithRoadParkingLaneParameter,
		closestRoadWithRoadParkingLaneDistanceSquared, closestRoadWithRoadParkingLanePosition);
	if (closestRoadWithRoadParkingLanePtr == 0)
		return 0;
	// dpl.h: the original returns AI::Road::ParkingLane::Class const *
	return reinterpret_cast<struct AI__Road__Class *>(closestRoadWithRoadParkingLanePtr->closestParkingLanePtr(position, returnClosestRoadParkingLaneParameter,
		returnClosestRoadParkingLaneDistanceSquared, returnClosestRoadParkingLanePosition));
}

