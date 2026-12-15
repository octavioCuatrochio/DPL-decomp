// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/Ping/AIPing.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Ping/AIPing.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1410e0 AIPingAIRoadIntersectHorizontalCircleActuallyIntersect
unsigned int AIPingAIRoadIntersectHorizontalCircleActuallyIntersect(struct AI__Road__Class &road, MAv2ref position, float radiusSquared, AIPingAIRoadIntersectStateEnum &AIPingAIRoadIntersectState) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numberOfIntersections;
	// struct MAv4 startPosition;
	// struct MAv2 startPositionToPosition;
	// MAreal result;
	// struct MAv2 result;
	auto *road__p = &road;
	auto *AIPingAIRoadIntersectState__p = &AIPingAIRoadIntersectState;
  unsigned int numberOfIntersections;
  MAv4 MVar2;
  float fVar3;
  float fVar4;
  
  numberOfIntersections = ((AI__Road__Class *)(road__p))->AI__Road__Class::intersectHorizontalCircle(position, radiusSquared, AIPingAIRoadIntersectHorizontalCircleIntersectionParameterArray, AIPingAIRoadIntersectHorizontalCircleIntersectionPositionArray, 0x10);
  MVar2 = ((AI__Road__Class *)(road__p))->AI__Road__Class::position(AIExtremityStart);
  fVar3 = (position.m_Vector).v[0] - AP_F4(MVar2.m_Vector)[0];
  fVar4 = (position.m_Vector).v[1] - AP_F4(MVar2.m_Vector)[2];
  *AIPingAIRoadIntersectState__p = (AIPingAIRoadIntersectStateEnum)((uint)(fVar3 * fVar3 + fVar4 * fVar4 < radiusSquared));
  return numberOfIntersections;
}

// 0x1411e0 AIPingAIRoadIntersectHorizontalCircleCollectDoughnuts
unsigned int AIPingAIRoadIntersectHorizontalCircleCollectDoughnuts(struct AI__Road__Class &road, MAv2ref position, float reciprocalRadius, AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState, unsigned int numberOfIntersections, struct AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numberOfAIPingAIRoadDoughnutIntersections;
	// float *intersectionParameterPtr;
	// float *endIntersectionParameterPtr;
	// struct MAv2 doughnutIntersectionPingSpacePosition;
	// MAreal result;
	// struct MAv2 result;
	// struct MAv2 &rhs;
	// MAreal rhs;
	// struct AI__Road__Class &road;
	// float parameter;
	// MAv2ref pingSpacePosition;
	// MAv2ref pingSpaceDirectionUnit;
	unsigned int numberOfAIPingAIRoadDoughnutIntersections = 0;
	if ((int)AIPingAIRoadIntersectState != 1 && numberOfIntersections == 0) {
		return 0;
	}
	float *intersectionParameterPtr = AIPingAIRoadIntersectHorizontalCircleIntersectionParameterArray;
	float *endIntersectionParameterPtr = intersectionParameterPtr + numberOfIntersections;
	struct MAv4 *intersectionPositionPtr = AIPingAIRoadIntersectHorizontalCircleIntersectionPositionArray;
	struct AIPingRoadDoughnutIntersectionClass *out = roadDoughnutIntersectionArray;
	for (; intersectionParameterPtr != endIntersectionParameterPtr; intersectionParameterPtr++, intersectionPositionPtr++) {
		float p[4];
		memcpy(p, &intersectionPositionPtr->m_Vector, 16);
		// doughnutIntersectionPingSpacePosition = MAv2(p.x, p.z) - position
		float dx = p[0] - position.m_Vector.v[0];
		float dy = p[2] - position.m_Vector.v[1];
		if (numberOfAIPingAIRoadDoughnutIntersections < roadDoughnutIntersectionArraySize) {
			out->m_roadPtr = &road;
			out->m_pingSpacePosition.m_Vector.v[0] = dx;
			out->m_pingSpacePosition.m_Vector.v[1] = dy;
			out->m_pingSpaceDirectionUnit.m_Vector.v[0] = dx * reciprocalRadius;
			out->m_pingSpaceDirectionUnit.m_Vector.v[1] = dy * reciprocalRadius;
			out->m_parameter = *intersectionParameterPtr;
			numberOfAIPingAIRoadDoughnutIntersections++;
			out++;
		}
		// the PS2 toggles the in/out state here; nothing reads it
	}
	return numberOfAIPingAIRoadDoughnutIntersections;
}

// 0x141330 AIPingAtlasRoadDoughnutIntersectHorizontalCircle
unsigned int AIPingAtlasRoadDoughnutIntersectHorizontalCircle(struct AI__Atlas__Class &atlas, MAv2ref position, float radiusSquared, float reciprocalRadius, struct AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numberOfAIPingAIRoadDoughnutIntersections;
	// int indexS;
	// int indexT;
	// unsigned int numberOfRoadPtrs;
	// int beginIndexS;
	// int endIndexS;
	// int endIndexT;
	// int y;
	// int x;
	// struct AI__Atlas__SpatialUnit__RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
	// struct AI__Atlas__SpatialUnit__RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
	// struct AI__Road__Class *roadPtr;
	// bool alreadyInRoadPtrArray;
	// unsigned int AIPingAIRoadAutoPtrIndex;
	// struct AI__Road__Class &road;
	// MAv2ref position;
	// float radiusSquared;
	// float reciprocalRadius;
	// struct AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray;
	// AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
	unsigned int numberOfAIPingAIRoadDoughnutIntersections = 0;
	int x = 0;
	int y = 0;
	AI__Atlas__SpatialUnit__index2D(position, x, y);
	if (!atlas.validIndex2D(x, y)) {
		return 0;
	}
	if (57600.0f < radiusSquared) {   // 57600 = 240^2: search the 3x3 cells around, each road once
		unsigned int numberOfRoadPtrs = 0;
		int beginIndexS = x - 1;
		int endIndexS = x + 2;
		int endIndexT = y + 2;
		for (int indexT = y - 1; indexT < endIndexT; indexT++) {
			for (int indexS = beginIndexS; indexS < endIndexS; indexS++) {
				if (!atlas.validIndex2D(indexS, indexT)) {
					continue;
				}
				struct AI__Atlas__SpatialUnit__Class *unit = &dpl_ptr32<struct AI__Atlas__SpatialUnit__Class>(atlas.m_spatialUnitArray)[atlas.index(indexS, indexT)];
				struct AI__Atlas__SpatialUnit__RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
				AIAtlasSpatialUnitEndRoadIterator.m_ptr = unit;
				AIAtlasSpatialUnitEndRoadIterator.m_index = unit->m_roadIndexArraySize;
				struct AI__Atlas__SpatialUnit__RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
				AIAtlasSpatialUnitRoadIterator.m_ptr = unit;
				AIAtlasSpatialUnitRoadIterator.m_index = 0;
				while (AIAtlasSpatialUnitRoadIterator.m_ptr != AIAtlasSpatialUnitEndRoadIterator.m_ptr ||
				       AIAtlasSpatialUnitRoadIterator.m_index != AIAtlasSpatialUnitEndRoadIterator.m_index) {
					if (numberOfRoadPtrs < 0x40) {
						struct AI__Road__Class *roadPtr = &*AIAtlasSpatialUnitRoadIterator;
						bool alreadyInRoadPtrArray = false;
						for (unsigned int i = 0; i < numberOfRoadPtrs && !alreadyInRoadPtrArray; i++) {
							if (AIPingRoadPtrArray[i] == roadPtr) {
								alreadyInRoadPtrArray = true;
							}
						}
						if (!alreadyInRoadPtrArray) {
							AIPingRoadPtrArray[numberOfRoadPtrs] = roadPtr;
							numberOfRoadPtrs++;
							struct AIPingRoadDoughnutIntersectionClass *out = roadDoughnutIntersectionArray + numberOfAIPingAIRoadDoughnutIntersections;
							unsigned int room = roadDoughnutIntersectionArraySize - numberOfAIPingAIRoadDoughnutIntersections;
							AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState = (AIPingAIRoadIntersectStateEnum)2;
							unsigned int numberOfIntersections = AIPingAIRoadIntersectHorizontalCircleActuallyIntersect(*roadPtr, position, radiusSquared, AIPingAIRoadIntersectState);
							numberOfAIPingAIRoadDoughnutIntersections += AIPingAIRoadIntersectHorizontalCircleCollectDoughnuts(
								*roadPtr, position, reciprocalRadius, AIPingAIRoadIntersectState, numberOfIntersections, out, room);
						}
					}
					AIAtlasSpatialUnitRoadIterator.m_index = (unsigned short)(AIAtlasSpatialUnitRoadIterator.m_index + 1);
				}
			}
		}
		return numberOfAIPingAIRoadDoughnutIntersections;
	}
	// small circle: only the roads of the cell containing the position
	struct AI__Atlas__SpatialUnit__Class *unit = &dpl_ptr32<struct AI__Atlas__SpatialUnit__Class>(atlas.m_spatialUnitArray)[atlas.index(x, y)];
	struct AI__Atlas__SpatialUnit__RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
	AIAtlasSpatialUnitEndRoadIterator.m_ptr = unit;
	AIAtlasSpatialUnitEndRoadIterator.m_index = unit->m_roadIndexArraySize;
	struct AI__Atlas__SpatialUnit__RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
	AIAtlasSpatialUnitRoadIterator.m_ptr = unit;
	AIAtlasSpatialUnitRoadIterator.m_index = 0;
	while (AIAtlasSpatialUnitRoadIterator.m_ptr != AIAtlasSpatialUnitEndRoadIterator.m_ptr ||
	       AIAtlasSpatialUnitRoadIterator.m_index != AIAtlasSpatialUnitEndRoadIterator.m_index) {
		unsigned int room = roadDoughnutIntersectionArraySize - numberOfAIPingAIRoadDoughnutIntersections;
		struct AI__Road__Class &road = *AIAtlasSpatialUnitRoadIterator;
		struct AIPingRoadDoughnutIntersectionClass *out = roadDoughnutIntersectionArray + numberOfAIPingAIRoadDoughnutIntersections;
		AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState = (AIPingAIRoadIntersectStateEnum)2;
		unsigned int numberOfIntersections = AIPingAIRoadIntersectHorizontalCircleActuallyIntersect(road, position, radiusSquared, AIPingAIRoadIntersectState);
		numberOfAIPingAIRoadDoughnutIntersections += AIPingAIRoadIntersectHorizontalCircleCollectDoughnuts(
			road, position, reciprocalRadius, AIPingAIRoadIntersectState, numberOfIntersections, out, room);
		AIAtlasSpatialUnitRoadIterator.m_index = (unsigned short)(AIAtlasSpatialUnitRoadIterator.m_index + 1);
	}
	return numberOfAIPingAIRoadDoughnutIntersections;
}

// inlined HamsterRandomClass::asUint32
static uint32 PingRandom(struct HamsterRandomClass *random) {
	int index = random->m_index;
	index = (index != 0) ? index - 1 : 16;
	random->m_index = index;
	random->m_state[index] = random->m_state[index] + random->m_state[(index + 5) % 17];
	return (uint32)random->m_state[random->m_index];
}

// number of lanes of the road usable by this civilian road-map lane type
static uint32 PingRoadLaneCount(struct AI__Road__Class *road, AICivilianRoadMapLaneEnum civilianRoadMapLane) {
	if ((int)civilianRoadMapLane == 1) {
		return road->m_pavementLaneArraySize;
	}
	if ((int)civilianRoadMapLane == 2) {
		return road->m_parkingLaneArraySize;
	}
	return (uint32)road->m_normalLaneArraySizeArray[0] + (uint32)road->m_normalLaneArraySizeArray[1];
}

// pick a lane of returnRoadPtr (the same tail as the disc version): returns false when the road has none
static bool PingPickLane(AICivilianRoadMapLaneEnum civilianRoadMapLane, struct AI__Road__Class *&returnRoadPtr,
                         struct AI__Road__Lane__Class *&returnRoadLanePtr, struct AI__Road__NormalLane__Class *&returnRoadNormalLanePtr,
                         struct AI__Road__PavementLane__Class *&returnRoadPavementLanePtr, struct AI__Road__ParkingLane__Class *&returnRoadParkingLanePtr,
                         AIDirectionEnum &returnLaneDirection, struct HamsterRandomClass *hamsterRandomAutoPtr) {
	struct AI__Road__Class *road = returnRoadPtr;
	if ((int)civilianRoadMapLane == 1) {
		unsigned char numberOfPavementLanes = road->m_pavementLaneArraySize;
		if (numberOfPavementLanes == 0) {
			return false;
		}
		struct AI__Road__PavementLane__Class *lanes = road->pavementLaneArray();
		struct AI__Road__PavementLane__Class *lane = &lanes[PingRandom(hamsterRandomAutoPtr) % numberOfPavementLanes];
		returnRoadPavementLanePtr = lane;
		returnRoadLanePtr = lane;
		returnLaneDirection = (AIDirectionEnum)((int)PingRandom(hamsterRandomAutoPtr) < 0 ? 0 : 1);
		return true;
	}
	if ((int)civilianRoadMapLane == 2) {
		unsigned char numberOfParkingLanes = road->m_parkingLaneArraySize;
		if (numberOfParkingLanes == 0) {
			return false;
		}
		struct AI__Road__ParkingLane__Class *lanes = road->parkingLaneArray();
		struct AI__Road__ParkingLane__Class *lane = &lanes[PingRandom(hamsterRandomAutoPtr) % numberOfParkingLanes];
		returnRoadParkingLanePtr = lane;
		returnRoadLanePtr = lane;
		returnLaneDirection = (AIDirectionEnum)((int)PingRandom(hamsterRandomAutoPtr) < 0 ? 0 : 1);
		return true;
	}
	unsigned char numberWith = road->m_normalLaneArraySizeArray[0];
	unsigned char numberAgainst = road->m_normalLaneArraySizeArray[1];
	if (numberWith == 0 && numberAgainst == 0) {
		return false;
	}
	returnLaneDirection = (AIDirectionEnum)2;
	if (numberWith == 0) {
		returnLaneDirection = AIDirectionAgainst;
	} else if (numberAgainst != 0) {
		returnLaneDirection = (AIDirectionEnum)((int)PingRandom(hamsterRandomAutoPtr) < 0 ? 0 : 1);
	} else {
		returnLaneDirection = AIDirectionWith;
	}
	AIDirectionEnum direction = returnLaneDirection;
	uint32 numberOfLanes = (direction != 0) ? numberAgainst : numberWith;
	struct AI__Road__NormalLane__Class *lanes = returnRoadPtr->normalLaneArray(direction);
	struct AI__Road__NormalLane__Class *lane = &lanes[(PingRandom(hamsterRandomAutoPtr) >> 5) % numberOfLanes];
	returnRoadNormalLanePtr = lane;
	returnRoadLanePtr = lane;
	return true;
}

// 0x1416e0 AIPingGenerateDoughnutPingLocation
bool AIPingGenerateDoughnutPingLocation(struct AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize, float speed, MAv2ref directionUnit, AICivilianRoadMapLaneEnum civilianRoadMapLane, struct AI__Road__Class *&returnRoadPtr, struct AI__Road__Lane__Class *&returnRoadLanePtr, struct AI__Road__NormalLane__Class *&returnRoadNormalLanePtr, struct AI__Road__PavementLane__Class *&returnRoadPavementLanePtr, struct AI__Road__ParkingLane__Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, struct HamsterRandomClass *hamsterRandomAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// AIDirectionEnum &returnLaneDirection;
	// struct HamsterRandomClass *hamsterRandomAutoPtr;
	// float totalWeight;
	// unsigned int AIPingAIRoadDoughnutIntersectionIndex;
	// float value;
	// unsigned int selectedAIPingAIRoadDoughnutIntersectionIndex;
	// float AIRoadNumberOfLanesFloat;
	// unsigned char numberOfPavementLanes;
	// unsigned char numberOfParkingLanes;
	returnRoadPtr = nullptr;
	returnRoadLanePtr = nullptr;
	returnRoadNormalLanePtr = nullptr;
	returnRoadPavementLanePtr = nullptr;
	returnRoadParkingLanePtr = nullptr;
	returnLaneDirection = AIDirectionWith;
	returnLaneParameter = 0.5f;
	float totalWeight = 0.0f;
	for (unsigned int index = 0; index < roadDoughnutIntersectionArraySize; index++) {
		if (!(index < 0x80)) {
			continue;
		}
		struct AIPingRoadDoughnutIntersectionClass &intersection = roadDoughnutIntersectionArray[index];
		float AIRoadNumberOfLanesFloat = (float)(int)PingRoadLaneCount(intersection.m_roadPtr, civilianRoadMapLane);
		AIPingGenerateDoughnutPingLocationWeightArray[index] = AIRoadNumberOfLanesFloat;
		if (1.0f < speed) {
			float value = directionUnit.m_Vector.v[0] * intersection.m_pingSpaceDirectionUnit.m_Vector.v[0] +
			              directionUnit.m_Vector.v[1] * intersection.m_pingSpaceDirectionUnit.m_Vector.v[1];
			if (1e-05f < value) {
				AIPingGenerateDoughnutPingLocationWeightArray[index] = AIRoadNumberOfLanesFloat * (((value * value) * value) * value);
			} else {
				AIPingGenerateDoughnutPingLocationWeightArray[index] = 0.0f;
			}
		}
		totalWeight = totalWeight + AIPingGenerateDoughnutPingLocationWeightArray[index];
	}
	if (totalWeight <= 0.0f) {
		return false;
	}
	float value = (float)PingRandom(hamsterRandomAutoPtr) * 2.3283064e-10f * totalWeight;   // 0x2f800000 = 2^-32
	unsigned int selectedAIPingAIRoadDoughnutIntersectionIndex = roadDoughnutIntersectionArraySize;
	for (unsigned int index = 0; index < roadDoughnutIntersectionArraySize; index++) {
		value = value - AIPingGenerateDoughnutPingLocationWeightArray[index];
		if (value <= 0.0f) {
			selectedAIPingAIRoadDoughnutIntersectionIndex = index;
		}
		if (selectedAIPingAIRoadDoughnutIntersectionIndex != roadDoughnutIntersectionArraySize) {
			break;
		}
	}
	struct AIPingRoadDoughnutIntersectionClass &selected = roadDoughnutIntersectionArray[selectedAIPingAIRoadDoughnutIntersectionIndex];
	returnRoadPtr = selected.m_roadPtr;
	if (!PingPickLane(civilianRoadMapLane, returnRoadPtr, returnRoadLanePtr, returnRoadNormalLanePtr, returnRoadPavementLanePtr,
	                  returnRoadParkingLanePtr, returnLaneDirection, hamsterRandomAutoPtr)) {
		return false;
	}
	returnLaneParameter = selected.m_parameter;
	return true;
}

// 0x141ce0 AIPingGenerateDiscPingLocation
bool AIPingGenerateDiscPingLocation(struct AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize, AICivilianRoadMapLaneEnum civilianRoadMapLane, struct AI__Road__Class *&returnRoadPtr, struct AI__Road__Lane__Class *&returnRoadLanePtr, struct AI__Road__NormalLane__Class *&returnRoadNormalLanePtr, struct AI__Road__PavementLane__Class *&returnRoadPavementLanePtr, struct AI__Road__ParkingLane__Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, struct HamsterRandomClass *hamsterRandomAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// AIDirectionEnum &returnLaneDirection;
	// struct HamsterRandomClass *hamsterRandomAutoPtr;
	// unsigned int AIPingAIRoadDiscIntersectionRangeIndex;
	// unsigned char numberOfPavementLanes;
	// unsigned char numberOfParkingLanes;
	returnRoadPtr = nullptr;
	returnRoadLanePtr = nullptr;
	returnRoadNormalLanePtr = nullptr;
	returnRoadPavementLanePtr = nullptr;
	returnRoadParkingLanePtr = nullptr;
	returnLaneDirection = AIDirectionWith;
	returnLaneParameter = 0.5f;
	if (roadDiscIntersectionRangeArraySize == 0) {
		return false;
	}
	unsigned int AIPingAIRoadDiscIntersectionRangeIndex = PingRandom(hamsterRandomAutoPtr) % roadDiscIntersectionRangeArraySize;
	struct AIPingRoadDiscIntersectionRangeClass &range = roadDiscIntersectionRangeArray[AIPingAIRoadDiscIntersectionRangeIndex];
	returnRoadPtr = range.m_roadPtr;
	if (!PingPickLane(civilianRoadMapLane, returnRoadPtr, returnRoadLanePtr, returnRoadNormalLanePtr, returnRoadPavementLanePtr,
	                  returnRoadParkingLanePtr, returnLaneDirection, hamsterRandomAutoPtr)) {
		return false;
	}
	float parameterRange = range.m_parameterRange;
	float minimumParameter = range.m_minimumParameter;
	returnLaneParameter = minimumParameter + parameterRange * ((float)PingRandom(hamsterRandomAutoPtr) * 2.3283064e-10f);
	return true;
}

// 0x142200 GenerateInitialPingRangesAndSubsequentPingLocations
void GenerateInitialPingRangesAndSubsequentPingLocations(struct AI__Atlas__Class &atlas, bool (*roadPredicateFunctionPtr)(struct AI__Road__Class &), MAv2ref positionNew, MAreal radiusNew, MAv2ref positionOld, MAreal radiusOld, struct AIPingRoadDiscIntersectionRangeClass *InitialPingRangeArray, uint32 InitialPingRangeArraySize, uint32 &numberOfInitialPingRanges, MAreal &totalLengthOfPingRanges, struct AIPingRoadDoughnutIntersectionClass *PingLocationArray, uint32 PingLocationArraySize, uint32 &numberOfSubsequentPingLocations) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 pingRadiusMin;
	// struct MAv2 pingRadiusMax;
	// int minIndexS;
	// int minIndexT;
	// int maxIndexS;
	// int maxIndexT;
	// uint32 numberOfRoadPtrs;
	// struct MAv2 result;
	// int currentIndexT;
	// int currentIndexS;
	// struct AI__Atlas__SpatialUnit__RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
	// struct AI__Atlas__SpatialUnit__RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
	// struct AI__Road__Class *roadPtr;
	// bool alreadyInRoadPtrArray;
	// unsigned int AIPingAIRoadAutoPtrIndex;
	// struct MAv4 roadStartPosition;
	// struct MAv2 startPositionToPositionNew;
	// bool currentlyInNewCircle;
	// float NewIntersectionLocationParameterArray[17];
	// struct MAv4 NewIntersectionLocationPositionArray[17];
	// uint32 numberOfNewIntersections;
	// struct MAv2 startPositionToPositionOld;
	// bool currentlyInOldCircle;
	// float OldIntersectionLocationParameterArray[17];
	// struct MAv4 OldIntersectionLocationPositionArray[17];
	// uint32 numberOfOldIntersections;
	// MAreal rangeStartParameter;
	// uint32 currentOldIntersectionLocationIndex;
	// uint32 currentNewIntersectionLocationIndex;
	// MAreal result;
	// struct AI__Road__Class &road;
	// float minimumParameter;
	// struct MAv4 intersectionPosition;
	// struct MAv2 intersectionPositionInPingSpace;
	// MAreal x;
	// MAreal y;
	// struct MAv2 &rhs;
	// MAreal rhs;
	// MAv2ref pingSpacePosition;
	// MAv2ref pingSpaceDirectionUnit;
	// PS2 FPU: floats compared with c.olt.s (ordered, false on NaN) = C++ '<'
	struct MAv2 pingRadiusMin;
	struct MAv2 pingRadiusMax;
	pingRadiusMin.m_Vector.v[0] = positionNew.m_Vector.v[0] - radiusNew;
	pingRadiusMin.m_Vector.v[1] = positionNew.m_Vector.v[1] - radiusNew;
	pingRadiusMax.m_Vector.v[0] = positionNew.m_Vector.v[0] + radiusNew;
	pingRadiusMax.m_Vector.v[1] = positionNew.m_Vector.v[1] + radiusNew;
	float radiusNewSquared = radiusNew * radiusNew;
	float radiusOldSquared = radiusOld * radiusOld;
	int minIndexS = 0;
	int minIndexT = 0;
	int maxIndexS = 0;
	int maxIndexT = 0;
	unsigned int numberOfRoadPtrs = 0;
	AI__Atlas__SpatialUnit__index2D(pingRadiusMin, minIndexS, minIndexT);
	AI__Atlas__SpatialUnit__index2D(pingRadiusMax, maxIndexS, maxIndexT);
	numberOfInitialPingRanges = 0;
	numberOfSubsequentPingLocations = 0;
	totalLengthOfPingRanges = 0.0f;
	for (int currentIndexT = minIndexT; currentIndexT <= maxIndexT; currentIndexT++) {
		for (int currentIndexS = minIndexS; currentIndexS <= maxIndexS; currentIndexS++) {
			if (!atlas.validIndex2D(currentIndexS, currentIndexT)) {
				continue;
			}
			struct AI__Atlas__SpatialUnit__Class *unit = &dpl_ptr32<struct AI__Atlas__SpatialUnit__Class>(atlas.m_spatialUnitArray)[atlas.index(currentIndexS, currentIndexT)];
			struct AI__Atlas__SpatialUnit__RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
			AIAtlasSpatialUnitEndRoadIterator.m_ptr = unit;
			AIAtlasSpatialUnitEndRoadIterator.m_index = unit->m_roadIndexArraySize;
			struct AI__Atlas__SpatialUnit__RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
			AIAtlasSpatialUnitRoadIterator.m_ptr = unit;
			AIAtlasSpatialUnitRoadIterator.m_index = 0;
			while (AIAtlasSpatialUnitRoadIterator.m_ptr != AIAtlasSpatialUnitEndRoadIterator.m_ptr ||
			       AIAtlasSpatialUnitRoadIterator.m_index != AIAtlasSpatialUnitEndRoadIterator.m_index) {
				do {
					if (!(numberOfRoadPtrs < 0x40)) {
						break;
					}
					struct AI__Road__Class *roadPtr = &*AIAtlasSpatialUnitRoadIterator;
					bool alreadyInRoadPtrArray = false;
					for (unsigned int i = 0; i < numberOfRoadPtrs && !alreadyInRoadPtrArray; i++) {
						if (AIPingRoadPtrArray[i] == roadPtr) {
							alreadyInRoadPtrArray = true;
						}
					}
					if (alreadyInRoadPtrArray) {
						break;
					}
					if (!roadPredicateFunctionPtr(*roadPtr)) {
						break;
					}
					AIPingRoadPtrArray[numberOfRoadPtrs] = roadPtr;
					numberOfRoadPtrs++;
					struct MAv4 roadStartPosition = roadPtr->position(AIExtremityStart);
					float startPosition[4];
					memcpy(startPosition, &roadStartPosition.m_Vector, 16);
					float dnx = positionNew.m_Vector.v[0] - startPosition[0];
					float dny = positionNew.m_Vector.v[1] - startPosition[2];
					bool currentlyInNewCircle = dnx * dnx + dny * dny < radiusNewSquared;
					float NewIntersectionLocationParameterArray[17] = {};
					struct MAv4 NewIntersectionLocationPositionArray[17] = {};
					unsigned int numberOfNewIntersections = roadPtr->intersectHorizontalCircle(positionNew, radiusNewSquared, NewIntersectionLocationParameterArray, NewIntersectionLocationPositionArray, 0x10);
					NewIntersectionLocationParameterArray[numberOfNewIntersections] = 2.0f;
					float dox = positionOld.m_Vector.v[0] - startPosition[0];
					float doy = positionOld.m_Vector.v[1] - startPosition[2];
					bool currentlyInOldCircle = dox * dox + doy * doy < radiusOldSquared;
					float OldIntersectionLocationParameterArray[17] = {};
					struct MAv4 OldIntersectionLocationPositionArray[17] = {};
					unsigned int numberOfOldIntersections = roadPtr->intersectHorizontalCircle(positionOld, radiusOldSquared, OldIntersectionLocationParameterArray, OldIntersectionLocationPositionArray, 0x10);
					OldIntersectionLocationParameterArray[numberOfOldIntersections] = 2.0f;
					if (!(numberOfInitialPingRanges < InitialPingRangeArraySize)) {
						break;
					}
					float rangeStartParameter = 0.0f;
					unsigned int currentOldIntersectionLocationIndex = 0;
					unsigned int currentNewIntersectionLocationIndex = 0;
					if (numberOfOldIntersections != 0 || numberOfNewIntersections != 0) {
						do {
							float newParameter = NewIntersectionLocationParameterArray[currentNewIntersectionLocationIndex];
							float oldParameter = OldIntersectionLocationParameterArray[currentOldIntersectionLocationIndex];
							if (oldParameter < newParameter) {
								if (!currentlyInOldCircle && currentlyInNewCircle) {
									struct AIPingRoadDiscIntersectionRangeClass &range = InitialPingRangeArray[numberOfInitialPingRanges];
									range.m_roadPtr = roadPtr;
									range.m_minimumParameter = rangeStartParameter;
									range.m_parameterRange = oldParameter - rangeStartParameter;
									totalLengthOfPingRanges = totalLengthOfPingRanges + range.m_parameterRange * range.m_roadPtr->m_length;
									numberOfInitialPingRanges++;
								}
								currentlyInOldCircle = !currentlyInOldCircle;
								if (!currentlyInOldCircle && currentlyInNewCircle) {
									rangeStartParameter = OldIntersectionLocationParameterArray[currentOldIntersectionLocationIndex];
								}
								currentOldIntersectionLocationIndex++;
							} else {
								if (numberOfSubsequentPingLocations < PingLocationArraySize) {
									float intersectionPosition[4];
									memcpy(intersectionPosition, &NewIntersectionLocationPositionArray[currentNewIntersectionLocationIndex].m_Vector, 16);
									struct AIPingRoadDoughnutIntersectionClass &location = PingLocationArray[numberOfSubsequentPingLocations];
									float px = intersectionPosition[0] - positionNew.m_Vector.v[0];
									float py = intersectionPosition[2] - positionNew.m_Vector.v[1];
									location.m_roadPtr = roadPtr;
									location.m_pingSpacePosition.m_Vector.v[0] = px;
									location.m_pingSpacePosition.m_Vector.v[1] = py;
									location.m_pingSpaceDirectionUnit.m_Vector.v[0] = px / radiusNew;
									location.m_pingSpaceDirectionUnit.m_Vector.v[1] = py / radiusNew;
									location.m_parameter = newParameter;
									numberOfSubsequentPingLocations++;
								}
								if (!currentlyInOldCircle && currentlyInNewCircle) {
									struct AIPingRoadDiscIntersectionRangeClass &range = InitialPingRangeArray[numberOfInitialPingRanges];
									range.m_roadPtr = roadPtr;
									range.m_minimumParameter = rangeStartParameter;
									range.m_parameterRange = NewIntersectionLocationParameterArray[currentNewIntersectionLocationIndex] - rangeStartParameter;
									totalLengthOfPingRanges = totalLengthOfPingRanges + range.m_parameterRange * range.m_roadPtr->m_length;
									numberOfInitialPingRanges++;
								}
								currentlyInNewCircle = !currentlyInNewCircle;
								if (!currentlyInOldCircle && currentlyInNewCircle) {
									rangeStartParameter = NewIntersectionLocationParameterArray[currentNewIntersectionLocationIndex];
								}
								currentNewIntersectionLocationIndex++;
							}
							if (!(numberOfInitialPingRanges < InitialPingRangeArraySize)) {
								goto next_road;
							}
						} while (currentOldIntersectionLocationIndex < numberOfOldIntersections ||
						         currentNewIntersectionLocationIndex < numberOfNewIntersections);
					}
					if (!(numberOfInitialPingRanges < InitialPingRangeArraySize)) {
						break;
					}
					if (!currentlyInOldCircle && currentlyInNewCircle) {
						struct AIPingRoadDiscIntersectionRangeClass &range = InitialPingRangeArray[numberOfInitialPingRanges];
						range.m_roadPtr = roadPtr;
						range.m_minimumParameter = rangeStartParameter;
						range.m_parameterRange = 1.0f - rangeStartParameter;
						totalLengthOfPingRanges = totalLengthOfPingRanges + range.m_parameterRange * range.m_roadPtr->m_length;
						numberOfInitialPingRanges++;
					}
				} while (0);
next_road:
				AIAtlasSpatialUnitRoadIterator.m_index = (unsigned short)(AIAtlasSpatialUnitRoadIterator.m_index + 1);
			}
		}
	}
}

