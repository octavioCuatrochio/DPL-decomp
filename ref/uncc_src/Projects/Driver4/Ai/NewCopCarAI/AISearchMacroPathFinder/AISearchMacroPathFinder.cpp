// STATUS: NOT STARTED

#include "AISearchMacroPathFinder.h"

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

AISearchMacroPathFinderClass* AISearchMacroPathFinderClass::AISearchMacroPathFinderClass() {
	HamsterRandomClass *this;
	uint32 t;
	int seed;
	int i;
}

void AISearchMacroPathFinderClass::UpdateStatus(AISearchPathFinderStateClass &theCurrentCopCellMapState, AIVector3FloatClass &v3VehiclePositionVector, MAreal vehicleHeading, MAreal vehicleSpeed, AIVector3FloatClass &v3TargetPositionVector, uint8 targetHeight, MAreal targetHeading, AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> &theCurrentRoute, AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMacroWaypointPath, bool targetSet, bool isRaceAI) {
	AIVector2FloatClass v2VehiclePositionVector;
	AIVector2FloatClass v2TargetPositionVector;
	AISearchRouteFinderStateClass *currentRouteState;
	AIDirectionEnum directionOfTravel;
	Class *roadToUse;
	Class *laneToUse;
	unsigned char numberOfNormalLanesInDirectionOfTravel;
	MAreal currentRoadEndTime;
	MAreal currentRoadStartTime;
	bool moveSuccess;
	MAreal vehiclePositionToNearestRoadDistanceSquared;
	MAv4 vehiclePositionSnappedToNearestRoad;
	MAreal parameterOfVehiclePositionSnappedToNearestRoad;
	bool junctionCrossing;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AIVector3FloatClass &rhs;
	MAv4 pixiesPositionSnappedToNearestRoad;
	MAreal dontCareAboutDistSquared;
	MAv4 temp3DPosVect;
	AIVector3FloatClass targetPositionVector;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	Class *this;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	MAreal result;
	MAreal result;
	MAreal result;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderStateClass &rhs;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AIVector3FloatClass &rhs;
	AISearchPathFinderStateClass *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderStateClass start;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRouteFinderStateClass *this;
	MAreal inStartTime;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AIDirectionEnum directionOfTravel;
	MAreal multiplier;
	MAreal nearestRoadToTargetDistSquared;
	MAv4 positionOnNearestRoadToTarget;
	MAreal parameterOnNearestRoadToTarget;
	MAreal parameterOffset;
	MAreal endParameter;
	MAreal newRoadParameterLength;
	MAreal newRoadLength;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	MAv4 tempDirVect;
	AIVector3FloatClass endOfCurrentRoadHeadingVector;
	MAreal endOfCurrentRoadHeadingAngle;
	MAv4 temp3DPosVect;
	AIVector3FloatClass endOfCurrentRoadPosition;
	AIVector3FloatClass startOfNextRoadHeadingVector;
	MAreal startOfNextRoadHeadingAngle;
	AIVector3FloatClass startOfNextRoadPosition;
	AIVector3FloatClass crossJunctionVector;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	Class *this;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	Class *this;
	AIDirectionEnum direction;
	AISearchRouteFinderStateClass *this;
	MAreal dummy;
	MAreal dummy;
	MAv4 &rhs;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	Class *this;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	Class *this;
	AIDirectionEnum direction;
	AISearchRouteFinderStateClass *this;
	MAreal dummy;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	Class *this;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	MAreal step;
	MAreal currentWaypointTime;
	AISearchRouteFinderStateClass *this;
	uint32 stepCount;
	MAv4 tempDirVect;
	MAreal waypointHeading;
	MAv4 temp3DPosVect;
	AIVector3FloatClass waypointPositionVector;
	MAreal s;
	MAreal s;
	MAreal result;
	MAreal result;
	MAreal result;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AIVector3FloatClass &rhs;
	MAreal newRoadParameterLength;
	MAreal newRoadLength;
	AIDirectionEnum directionOfTravel;
	MAreal multiplier;
	MAreal step;
	MAreal currentWaypointTime;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	MAv4 tempDirVect;
	AIVector3FloatClass endOfCurrentRoadHeadingVector;
	MAreal endOfCurrentRoadHeadingAngle;
	MAv4 temp3DPosVect;
	AIVector3FloatClass endOfCurrentRoadPosition;
	AIVector3FloatClass startOfNextRoadHeadingVector;
	MAreal startOfNextRoadHeadingAngle;
	AIVector3FloatClass startOfNexRoadPosition;
	AIVector3FloatClass crossJunctionVector;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	Class *this;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	Class *this;
	AIDirectionEnum direction;
	AISearchRouteFinderStateClass *this;
	MAreal dummy;
	MAreal dummy;
	MAv4 &rhs;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	Class *this;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	Class *this;
	AIDirectionEnum direction;
	AISearchRouteFinderStateClass *this;
	MAreal dummy;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	Class *this;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	Class *this;
	AIDirectionEnum direction;
	AISearchRouteFinderStateClass *this;
	uint32 stepCount;
	MAv4 tempDirVect;
	MAreal waypointHeading;
	MAv4 temp3DPosVect;
	AIVector3FloatClass waypointPositionVector;
	MAreal s;
	MAreal s;
	MAreal result;
	MAreal result;
	MAreal result;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderStateClass *this;
	bool continueRollBack;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	uint8 goalStateHeadingDirection;
	AIVector2FloatClass waypointHeadingVector;
	AIVector2FloatClass waypointToTargetHeadingVector;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
}

void AISearchMacroPathFinderClass::GenerateTwinStartStates(AIVector3FloatClass startPositionVector, uint8 startHeight, MAreal startHeading, MAreal startSpeed) {
	AIVector3FloatClass startFacingUnitVect;
	AIVector3FloatClass startAPositionVector;
	AIVector3FloatClass startBPositionVector;
	uint8 startHeadingIndexA;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	MAreal x;
	MAreal x;
}

void AISearchMacroPathFinderClass::ExtractAndOverwriteWaypointsFromCurrentPath(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMacroWaypointPath) {
	uint32 solutionLength;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	int numberOfWaypoints;
	int wayPointStep;
	int initialStepOverCount;
	AISearchPathFinderStateClass *temp;
	AISearchMacroPathFinderClass *this;
	int stepOverStates;
	AISearchMacroPathFinderClass *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	int waypointCounter;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	AISearchPathFinderStateClass &stateToAppend;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderStateClass &val;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	int stepOverStates;
	AISearchMacroPathFinderClass *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
}

void AISearchMacroPathFinderClass::ExtractAndAppendWaypointsFromCurrentPath(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMacroWaypointPath) {
	uint32 solutionLength;
	int numberOfWaypoints;
	int wayPointStep;
	int initialStepOverCount;
	AISearchPathFinderStateClass *temp;
	AISearchMacroPathFinderClass *this;
	int stepOverStates;
	AISearchMacroPathFinderClass *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	int waypointCounter;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	AISearchPathFinderStateClass &stateToAppend;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderStateClass &val;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	int stepOverStates;
	AISearchMacroPathFinderClass *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

void void __adjust_heap<AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node **, int, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node *, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::HeapCompare_f>(Node **__first, int __holeIndex, int __len, Node *__value, HeapCompare_f __comp) {
	int __topIndex;
	int __secondChild;
	Node *x;
	Node *y;
	Node **__first;
	int __holeIndex;
	int __topIndex;
	Node *__value;
	int __parent;
	Node *y;
	Node *x;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

AIVector2FloatClass& AISearchPathFinderStateClass::GetPositionVector() {}

int32 AISearchPathFinderStateClass::GetRegionIndex() {}

AIVector2U32Class AISearchPathFinderStateClass::GetCellMapCoords() {
	AIVector2IntegerClassTemplate<unsigned int> *this;
}

uint8 AISearchPathFinderStateClass::GetHeightLevel() {}

uint8 AISearchPathFinderStateClass::GetHeadingDirection() {}

int8 AISearchPathFinderStateClass::GetParentTurning() {}

uint8 AISearchPathFinderStateClass::GetPortalIndex() {}

void HamsterRandomClass::seed(int seed) {
	int i;
}

int32 HamsterRandomClass::asInt32() {}

void AISearchMacroPathFinderClass::Initialise(AISearchPathFinderCellMapClass &theCellMapIn, FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> &PathFinderMemIn) {
	AISearchPathFinderCellMapClass &theMapIn;
	uint32 t;
	HamsterRandomClass *this;
	int seed;
	int i;
}

void AISearchMacroPathFinderClass::SetMapPointer(AISearchPathFinderCellMapClass &theCellMapIn) {
	AISearchPathFinderCellMapClass &theMapIn;
}

void AISearchRoutePathTemplateClass<AISearchPathFinderStateClass>::DeleteStartState() {
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<AISearchPathFinderStateClass, 200, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(AISearchPathFinderStateClass &val) {
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers> *to;
	AISearchPathFinderStateClass &from;
	void *place;
	AISearchPathFinderStateClass &val;
	AISearchPathFinderStateClass &rhs;
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers> *to;
	AISearchPathFinderStateClass &from;
	void *place;
	AISearchPathFinderStateClass &val;
	AISearchPathFinderStateClass &rhs;
}

void AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::SetTwinStartAndGoalStates(AISearchPathFinderStateClass &StartA, AISearchPathFinderStateClass &StartB, AISearchPathFinderStateClass &GoalA, AISearchPathFinderStateClass &GoalB) {
	MAreal goalADistEstA;
	MAreal goalBDistEstA;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	void *place;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	void *place;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass &rhs;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	void *place;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass &rhs;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	MAreal goalADistEstB;
	MAreal goalBDistEstB;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	void *place;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
}

void AISearchRoutePathTemplateClass<AISearchPathFinderStateClass>::DeleteGoalState() {
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
}

bool AISearchMacroPathFinderClass::UpdatePath(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMacroWaypointPath) {}

void AISearchMacroPathFinderClass::GenerateGoalState(AIVector3FloatClass goalPositionVector, uint8 goalHeight, MAreal goalHeading) {}

void AISearchMacroPathFinderClass::SetTwinStartStates(AISearchPathFinderStateClass &startStateA, AISearchPathFinderStateClass &startStateB) {}

void AISearchMacroPathFinderClass::SetGoalState(AISearchPathFinderStateClass &goalState) {}

void AISearchMacroPathFinderClass::InitialiseTwinSearch() {}

void AISearchMacroPathFinderClass::InitialiseSearch(AISearchPathFinderStateClass &startState, AISearchPathFinderStateClass &goalState) {}

void AISearchMacroPathFinderClass::InitialiseTwinSearch(AISearchPathFinderStateClass &startStateA, AISearchPathFinderStateClass &startStateB, AISearchPathFinderStateClass &goalState) {}

eSearchStatus AISearchMacroPathFinderClass::PerformNStepSearch(short unsigned int steps) {}

eSearchStatus AISearchMacroPathFinderClass::PerformFullSearch() {}

eSearchStatus AISearchMacroPathFinderClass::AcceptBestSoFar() {}

AIVector2FloatClass* AISearchMacroPathFinderClass::GetSolutionPathStartAsPositionVector() {}

int AISearchMacroPathFinderClass::GetSolutionPathStartAsDirection() {}

AISearchPathFinderStateClass* AISearchMacroPathFinderClass::GetSolutionPathStartAsStatePointer() {}

AIVector2FloatClass* AISearchMacroPathFinderClass::GetSolutionPathGoalAsPositionVector() {}

int AISearchMacroPathFinderClass::GetSolutionPathGoalAsDirection() {}

AISearchPathFinderStateClass* AISearchMacroPathFinderClass::GetSolutionPathGoalAsStatePointer() {}

AIVector2FloatClass* AISearchMacroPathFinderClass::GetSolutionPathNextAsPositionVector() {
	AISearchPathFinderStateClass *theNextState;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	AISearchPathFinderStateClass *this;
}

int AISearchMacroPathFinderClass::GetSolutionPathNextAsDirection() {
	AISearchPathFinderStateClass *theNextState;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	AISearchPathFinderStateClass *this;
}

AISearchPathFinderStateClass* AISearchMacroPathFinderClass::GetSolutionPathNextAsStatePointer() {
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
}

AISearchPathFinderStateClass* AISearchMacroPathFinderClass::GetSolutionPathPrevAsStatePointer() {
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
}

AISearchPathFinderCellMapClass* AISearchMacroPathFinderClass::GetAISearchPathFinderCellMapPointer() {}

AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>& AISearchMacroPathFinderClass::GetAISearchAStar() {}

void AISearchMacroPathFinderClass::Cleanup() {}

void AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::FreeAllNodes() {
	Node **iterOpen;
	Node **iterClosed;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
}

void AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::SetStartAndGoalStates(AISearchPathFinderStateClass &Start, AISearchPathFinderStateClass &Goal) {
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	void *place;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	void *place;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
}

eSearchStatus AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::SearchStep() {
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node *__value;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass &rhs;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass &rhs;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	Node *nodeChild;
	Node *nodeParent;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	Node **successor;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	size_t index;
	Node **successor;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	MAreal goalADistEst;
	MAreal goalBDistEst;
	MAreal newg;
	Node **openlistResult;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass &rhs;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node **remove;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node **from;
	size_t size;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node **closedlistResult;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass &rhs;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *node;
	Node *&user_data;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	FSA_ELEMENT *pNode;
	Node **remove;
	size_t index;
	Node **from;
	size_t size;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node *&val;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node *&from;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	Node **__first;
	size_t index;
}

eSearchStatus AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::AcceptBestSoFar(bool favourStart) {
	Node *nodeChild;
	Node *nodeParent;
	Node *this;
	Node *this;
	Node &_ctor_arg;
}

void void __push_heap<AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node **, int, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node *, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::HeapCompare_f>(Node **__first, int __holeIndex, int __topIndex, Node *__value, HeapCompare_f __comp) {
	int __parent;
	Node *x;
	Node *y;
}

void void __make_heap<AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node **, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::HeapCompare_f, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node *, int>(Node **__first, Node **__last, HeapCompare_f __comp) {
	ptrdiff_t __parent;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchMacroPathFinder_AISearchMacroPathFinder.cpppGaaaa() {}
