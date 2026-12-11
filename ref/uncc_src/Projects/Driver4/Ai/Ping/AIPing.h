// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_PING_AIPING_H
#define PROJECTS_DRIVER4_AI_PING_AIPING_H

typedef MAv2 MAv2ref;

struct AIPingRoadDoughnutIntersectionClass {
private:
	Class *m_roadPtr;
	MAv2 m_pingSpacePosition;
	MAv2 m_pingSpaceDirectionUnit;
	float m_parameter;
	
public:
	AIPingRoadDoughnutIntersectionClass& operator=();
	AIPingRoadDoughnutIntersectionClass();
	AIPingRoadDoughnutIntersectionClass();
	AIPingRoadDoughnutIntersectionClass();
	Class* roadPtr();
	float parameter();
	MAv2 pingSpacePosition();
	MAv2 pingSpaceDirectionUnit();
};

struct AIPingRoadDiscIntersectionRangeClass {
private:
	Class *m_roadPtr;
	float m_minimumParameter;
	float m_parameterRange;
	
public:
	AIPingRoadDiscIntersectionRangeClass& operator=();
	AIPingRoadDiscIntersectionRangeClass();
	AIPingRoadDiscIntersectionRangeClass();
	AIPingRoadDiscIntersectionRangeClass();
	Class* roadPtr();
	float minimumParameter();
	float parameterRange();
};

extern MAv4 AIPingAIRoadIntersectHorizontalCircleIntersectionPositionArray[16];
extern Class *AIPingRoadPtrArray[64];
extern float AIPingAIRoadIntersectHorizontalCircleIntersectionParameterArray[16];
extern float AIPingGenerateDoughnutPingLocationWeightArray[128];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

unsigned int AIPingAIRoadIntersectHorizontalCircleActuallyIntersect(Class &road, MAv2ref position, float radiusSquared, AIPingAIRoadIntersectStateEnum &AIPingAIRoadIntersectState);
unsigned int AIPingAIRoadIntersectHorizontalCircleCollectDoughnuts(Class &road, MAv2ref position, float reciprocalRadius, AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState, unsigned int numberOfIntersections, AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize);
void AIPingAtlasRoadIntersectHorizontalCircle(Class &atlas, MAv2ref position, float radiusSquared, float reciprocalRadius, AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize, unsigned int &numberOfAIPingAIRoadDoughnutIntersections, AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize, unsigned int &numberOfAIPingAIRoadDiscIntersectionRanges);
unsigned int AIPingAtlasRoadDoughnutIntersectHorizontalCircle(Class &atlas, MAv2ref position, float radiusSquared, float reciprocalRadius, AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize);
unsigned int AIPingAtlasRoadDiscIntersectHorizontalCircle(Class &atlas, MAv2ref position, float radiusSquared, AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize);
bool AIPingGenerateDoughnutPingLocation(AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize, float speed, MAv2ref directionUnit, AICivilianRoadMapLaneEnum civilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr);
bool AIPingGenerateDiscPingLocation(AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize, AICivilianRoadMapLaneEnum civilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr);
void GenerateInitialPingRangesAndSubsequentPingLocations(Class &atlas, bool (*roadPredicateFunctionPtr)(/* parameters unknown */), MAv2ref positionNew, MAreal radiusNew, MAv2ref positionOld, MAreal radiusOld, AIPingRoadDiscIntersectionRangeClass *InitialPingRangeArray, uint32 InitialPingRangeArraySize, uint32 &numberOfInitialPingRanges, MAreal &totalLengthOfPingRanges, AIPingRoadDoughnutIntersectionClass *PingLocationArray, uint32 PingLocationArraySize, uint32 &numberOfSubsequentPingLocations);
void AIPingAIRoadIntersectHorizontalCircle(Class &road, MAv2ref position, float radiusSquared, float reciprocalRadius, AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize, unsigned int &numberOfAIPingAIRoadDoughnutIntersections, AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize, unsigned int &numberOfAIPingAIRoadDiscIntersectionRanges);
unsigned int AIPingAIRoadIntersectHorizontalCircleCollectDiscs(Class &road, AIPingAIRoadIntersectStateEnum AIPingAIRoadIntersectState, unsigned int numberOfIntersections, AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize);
unsigned int AIPingAIRoadDoughnutIntersectHorizontalCircle(Class &road, MAv2ref position, float radiusSquared, float reciprocalRadius, AIPingRoadDoughnutIntersectionClass *roadDoughnutIntersectionArray, unsigned int roadDoughnutIntersectionArraySize);
unsigned int AIPingAIRoadDiscIntersectHorizontalCircle(Class &road, MAv2ref position, float radiusSquared, AIPingRoadDiscIntersectionRangeClass *roadDiscIntersectionRangeArray, unsigned int roadDiscIntersectionRangeArraySize);
void _GLOBAL_$I$z__Projects_Driver4_Ai_Ping_AIPing.cpphIaaaa();

#endif // PROJECTS_DRIVER4_AI_PING_AIPING_H
