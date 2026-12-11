// STATUS: NOT STARTED

#include "AIPing.h"

enum AIPingAIRoadIntersectStateEnum {
	AIPingAIRoadIntersectStateOutside = 0,
	AIPingAIRoadIntersectStateInside = 1,
	AIPingAIRoadIntersectStateNumberOf = 2
};

MAv4 AIPingAIRoadIntersectHorizontalCircleIntersectionPositionArray[16];
Class *AIPingRoadPtrArray[64];
float AIPingAIRoadIntersectHorizontalCircleIntersectionParameterArray[16];
float AIPingGenerateDoughnutPingLocationWeightArray[128];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

unsigned int AIPingAIRoadIntersectHorizontalCircleActuallyIntersect(Class &road, MAv2ref position, float radiusSquared, AIPingAIRoadIntersectStateEnum &AIPingAIRoadIntersectState) {
	unsigned int numberOfIntersections;
	MAv4 startPosition;
	MAv2 startPositionToPosition;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
}

unsigned int AIPingAIRoadIntersectHorizontalCircleCollectDoughnuts(Class &road, MAv2ref position, float reciprocalRadius, AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState, unsigned int numberOfIntersections, AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize) {
	unsigned int numberOfAIPingAIRoadDoughnutIntersections;
	float *intersectionParameterPtr;
	float *endIntersectionParameterPtr;
	MAv2 doughnutIntersectionPingSpacePosition;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 &rhs;
	MAv2 result;
	MAreal rhs;
	MAv2 result;
	Class &road;
	float parameter;
	MAv2ref pingSpacePosition;
	MAv2ref pingSpaceDirectionUnit;
}

void AIPingAtlasRoadIntersectHorizontalCircle(Class &atlas, MAv2ref position, float radiusSquared, float reciprocalRadius, AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize, unsigned int &numberOfAIPingAIRoadDoughnutIntersections, AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize, unsigned int &numberOfAIPingAIRoadDiscIntersectionRanges) {
	int indexS;
	int indexT;
	unsigned int numberOfRoadPtrs;
	int beginIndexS;
	int endIndexS;
	int endIndexT;
	int y;
	int x;
	RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
	Class *this;
	RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
	Class &AIAtlasSpatialUnitRoad;
	bool alreadyInRoadPtrArray;
	unsigned int AIPingAIRoadAutoPtrIndex;
	RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
	Class *this;
	RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
	unsigned int AIPingAIRoadAutoPtrIndex;
	Class &road;
	MAv2ref position;
	float radiusSquared;
	float reciprocalRadius;
	AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray;
	AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray;
	AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
}

unsigned int AIPingAtlasRoadDoughnutIntersectHorizontalCircle(Class &atlas, MAv2ref position, float radiusSquared, float reciprocalRadius, AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize) {
	unsigned int numberOfAIPingAIRoadDoughnutIntersections;
	int indexS;
	int indexT;
	unsigned int numberOfRoadPtrs;
	int beginIndexS;
	int endIndexS;
	int endIndexT;
	int y;
	int x;
	RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
	Class *this;
	RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
	Class *roadPtr;
	bool alreadyInRoadPtrArray;
	unsigned int AIPingAIRoadAutoPtrIndex;
	Class &road;
	MAv2ref position;
	float radiusSquared;
	float reciprocalRadius;
	AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray;
	AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
	RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
	Class *this;
	RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
	MAv2ref position;
	float radiusSquared;
	float reciprocalRadius;
	AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray;
	AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
}

unsigned int AIPingAtlasRoadDiscIntersectHorizontalCircle(Class &atlas, MAv2ref position, float radiusSquared, AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize) {
	unsigned int numberOfAIPingAIRoadDiscIntersectionRanges;
	int indexS;
	int indexT;
	unsigned int numberOfRoadPtrs;
	int beginIndexS;
	int endIndexS;
	int endIndexT;
	int y;
	int x;
	RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
	Class *this;
	RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
	Class *roadPtr;
	bool alreadyInRoadPtrArray;
	unsigned int AIPingAIRoadAutoPtrIndex;
	Class &road;
	MAv2ref position;
	float radiusSquared;
	AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray;
	unsigned int numberOfIntersections;
	AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
	AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray;
	unsigned int numberOfIntersections;
	AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
	Class &road;
	unsigned int numberOfAIPingAIRoadDiscIntersectionRanges;
	float *intersectionParameterPtr;
	float *endIntersectionParameterPtr;
	float discIntersectionRangeMinimumParameter;
	Class &road;
	float minimumParameter;
	Class &road;
	float minimumParameter;
	RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
	Class *this;
	RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
	MAv2ref position;
	float radiusSquared;
	AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray;
	unsigned int numberOfIntersections;
	AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
	AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray;
	unsigned int numberOfIntersections;
	AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
	unsigned int numberOfAIPingAIRoadDiscIntersectionRanges;
	float *intersectionParameterPtr;
	float *endIntersectionParameterPtr;
	float discIntersectionRangeMinimumParameter;
	float minimumParameter;
	float minimumParameter;
}

bool AIPingGenerateDoughnutPingLocation(AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize, float speed, MAv2ref directionUnit, AICivilianRoadMapLaneEnum civilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr) {
	AIDirectionEnum &returnLaneDirection;
	HamsterRandomClass *hamsterRandomAutoPtr;
	float totalWeight;
	unsigned int AIPingAIRoadDoughnutIntersectionIndex;
	float value;
	unsigned int selectedAIPingAIRoadDoughnutIntersectionIndex;
	float AIRoadNumberOfLanesFloat;
	MAv2 *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	AIPingRoadDoughnutIntersectionClass *this;
	unsigned char numberOfPavementLanes;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	unsigned char numberOfParkingLanes;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	Class *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	AIPingRoadDoughnutIntersectionClass *this;
}

bool AIPingGenerateDiscPingLocation(AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize, AICivilianRoadMapLaneEnum civilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr) {
	AIDirectionEnum &returnLaneDirection;
	HamsterRandomClass *hamsterRandomAutoPtr;
	unsigned int AIPingAIRoadDiscIntersectionRangeIndex;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	AIPingRoadDiscIntersectionRangeClass *this;
	unsigned char numberOfPavementLanes;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	unsigned char numberOfParkingLanes;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	Class *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	AIPingRoadDiscIntersectionRangeClass *this;
	AIPingRoadDiscIntersectionRangeClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
}

void GenerateInitialPingRangesAndSubsequentPingLocations(Class &atlas, bool (*roadPredicateFunctionPtr)(/* parameters unknown */), MAv2ref positionNew, MAreal radiusNew, MAv2ref positionOld, MAreal radiusOld, AIPingRoadDiscIntersectionRangeClass *InitialPingRangeArray, uint32 InitialPingRangeArraySize, uint32 &numberOfInitialPingRanges, MAreal &totalLengthOfPingRanges, AIPingRoadDoughnutIntersectionClass *PingLocationArray, uint32 PingLocationArraySize, uint32 &numberOfSubsequentPingLocations) {
	MAv2 pingRadiusMin;
	MAv2 pingRadiusMax;
	int minIndexS;
	int minIndexT;
	int maxIndexS;
	int maxIndexT;
	uint32 numberOfRoadPtrs;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
	int currentIndexT;
	int currentIndexS;
	RoadIteratorClass AIAtlasSpatialUnitEndRoadIterator;
	Class *this;
	RoadIteratorClass AIAtlasSpatialUnitRoadIterator;
	Class *roadPtr;
	bool alreadyInRoadPtrArray;
	unsigned int AIPingAIRoadAutoPtrIndex;
	MAv4 roadStartPosition;
	MAv2 startPositionToPositionNew;
	bool currentlyInNewCircle;
	float NewIntersectionLocationParameterArray[17];
	MAv4 NewIntersectionLocationPositionArray[17];
	uint32 numberOfNewIntersections;
	MAv2 startPositionToPositionOld;
	bool currentlyInOldCircle;
	float OldIntersectionLocationParameterArray[17];
	MAv4 OldIntersectionLocationPositionArray[17];
	uint32 numberOfOldIntersections;
	MAreal rangeStartParameter;
	uint32 currentOldIntersectionLocationIndex;
	uint32 currentNewIntersectionLocationIndex;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	Class &road;
	float minimumParameter;
	AIPingRoadDiscIntersectionRangeClass *this;
	AIPingRoadDiscIntersectionRangeClass *this;
	MAv4 intersectionPosition;
	MAv2 intersectionPositionInPingSpace;
	MAv4 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAv2 &rhs;
	MAv2 result;
	MAreal rhs;
	MAv2 result;
	Class &road;
	MAv2ref pingSpacePosition;
	MAv2ref pingSpaceDirectionUnit;
	Class &road;
	float minimumParameter;
	AIPingRoadDiscIntersectionRangeClass *this;
	AIPingRoadDiscIntersectionRangeClass *this;
	Class &road;
	float minimumParameter;
	AIPingRoadDiscIntersectionRangeClass *this;
	AIPingRoadDiscIntersectionRangeClass *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void AIPingAIRoadIntersectHorizontalCircle(Class &road, MAv2ref position, float radiusSquared, float reciprocalRadius, AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize, unsigned int &numberOfAIPingAIRoadDoughnutIntersections, AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize, unsigned int &numberOfAIPingAIRoadDiscIntersectionRanges) {
	AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
}

unsigned int AIPingAIRoadIntersectHorizontalCircleCollectDiscs(Class &road, AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState, unsigned int numberOfIntersections, AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize) {
	unsigned int numberOfAIPingAIRoadDiscIntersectionRanges;
	float *intersectionParameterPtr;
	float *endIntersectionParameterPtr;
	float discIntersectionRangeMinimumParameter;
	Class &road;
	float minimumParameter;
	Class &road;
	float minimumParameter;
}

unsigned int AIPingAIRoadDoughnutIntersectHorizontalCircle(Class &road, MAv2ref position, float radiusSquared, float reciprocalRadius, AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize) {
	AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
}

unsigned int AIPingAIRoadDiscIntersectHorizontalCircle(Class &road, MAv2ref position, float radiusSquared, AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize) {
	AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
	unsigned int numberOfIntersections;
	Class &road;
	AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState;
	unsigned int numberOfIntersections;
	AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray;
	unsigned int roadDiscIntersectionRangeArraySize;
	unsigned int numberOfAIPingAIRoadDiscIntersectionRanges;
	float discIntersectionRangeMinimumParameter;
	float *endIntersectionParameterPtr;
	float *intersectionParameterPtr;
	float minimumParameter;
	Class &road;
	float minimumParameter;
	Class &road;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_Ping_AIPing.cpphIaaaa() {}
