// STATUS: NOT STARTED

#include "AISearchMicroPathFinder.h"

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

AISearchMicroPathFinderClass* AISearchMicroPathFinderClass::AISearchMicroPathFinderClass() {}

bool UpdateStatus__28AISearchMicroPathFinderClassRC28AISearchPathFinderStateClassGQ27hamstert8CAutoPtr2ZC8IVehicleZiT2RC19AIVector2FloatClassffT4UcfRt30AISearchRoutePathTemplateClass1Z28AISearchPathFinderStateClassT10_bN212_(AISearchPathFinderStateClass &theCurrentCopCellMapState, CAutoPtr<const IVehicle,int> chaseCarVehiclePtr, CAutoPtr<const IVehicle,int> targetCarVehiclePtr, AIVector2FloatClass &pixiePositionVector, MAreal pixieHeading, MAreal pixieSpeed, AIVector2FloatClass &targetPositionVector, uint8 targetHeight, MAreal targetHeading, AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMacroWaypointPath, AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMicroPath, bool targetSet, bool isTank, bool isRaceAI) {
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMicroPath;
	bool targetSet;
	bool isTank;
	bool isRaceAI;
	AIVector2FloatClass temp;
	AIVector3FloatClass vehiclePosition3D;
	bool grabbedNewWaypointThisTime;
	bool test;
	AIVector2FloatClass pixieToWaypointVector;
	AIVector2FloatClass chaseVehicleHeadingVector;
	MAreal chaseVehicleHeadingVectorDotPixieToWaypointVector;
	MAreal testMultiplier;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass &rhs;
	AISearchPathFinderStateClass *this;
	int32 predictedPixieTargetIncrements;
	int32 incrementCounter;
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
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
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
	float y;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass &rhs;
	float s;
	float t;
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
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass &rhs;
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
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass &rhs;
	float s;
	MAv4 *this;
	float t;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchMicroPathFinderClass *this;
}

bool AISearchMicroPathFinderClass::UpdatePath(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMicroPath, AIVector2FloatClass &targetPositionVector, uint8 targetHeight, MAreal targetHeading, bool targetSet) {
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass startPosition;
	AIVector2FloatClass endPosition;
	MAreal A;
	MAreal B;
	MAreal C;
	MAreal startToEndDistSquared;
	MAreal recipStartToEndDistSquared;
	MAreal maxBend;
	MAreal minBend;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	AISearchPathFinderStateClass temp;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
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
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	AISearchPathFinderStateClass *currentSolutionStatePtr;
	MAreal totalBendyness;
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
	MAreal alpha;
	MAreal distanceSquaredFromLine;
	MAreal newBendValue;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	MAreal inRouteBendyness;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass &rhs;
	AIVector2FloatClass &rhs;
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
}

void AISearchMicroPathFinderClass::GenerateTwinStartStates(AIVector2FloatClass startPositionVector, uint8 startHeight, MAreal startHeading, MAreal startSpeed) {
	AIVector2U32Class startCellMapCoords;
	AIVector2FloatClass startAlignedPositionVector;
	AIVector2FloatClass startFacingUnitVect;
	MAreal startOffset;
	AIVector2FloatClass startAPositionVector;
	AIVector2FloatClass startBPositionVector;
	uint8 startHeadingIndexA;
	uint8 startHeadingIndexB;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	uint8 inHeightLevel;
	uint8 inHeadingDirection;
	uint8 i;
	uint8 inHeightLevel;
	uint8 inHeadingDirection;
	uint8 inHeightLevel;
	uint8 inHeadingDirection;
	int i;
	uint8 inHeightLevel;
	uint8 inHeadingDirection;
}

void AISearchMicroPathFinderClass::GenerateGoalState(AIVector2FloatClass goalPositionVector, uint8 goalHeight, MAreal goalHeading) {
	AIVector2U32Class goalCellMapCoords;
	AIVector2FloatClass goalAlignedPositionVector;
	uint8 goalHeadingIndex;
	uint8 inHeightLevel;
	uint8 inHeadingDirection;
	uint8 i;
	uint8 inHeightLevel;
	uint8 inHeadingDirection;
}

void AISearchMicroPathFinderClass::CopySolutionPathFullToExternalPathClass(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMicroPath) {
	AISearchPathFinderStateClass *temp;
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
	AISearchMicroPathFinderClass *this;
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
	AISearchMicroPathFinderClass *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
}

void AISearchMicroPathFinderClass::AppendSolutionPathFullToExternalPathClass(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMicroPath) {
	AISearchPathFinderStateClass *temp;
	AISearchMicroPathFinderClass *this;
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
	AISearchMicroPathFinderClass *this;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
}

void AISearchMicroPathFinderClass::GetNearestCivCarsToStartPosition(AIVector3FloatClass &positionToCheck, uint8 HeightLevelToCheck, CAutoPtr<const IVehicle,int> chaseCarVehiclePtr, CAutoPtr<const IVehicle,int> targetCarVehiclePtr, bool isRaceAI) {
	static CAutoPtr<const IMovingObject,int> movingObjectAutoPtrArray[64];
	static CAutoPtr<const IMovingObject,int> characterMovingObjectAutoPtrArray[64];
	bool typesToConsiderArray[4];
	uint32 numberOfVehicleMovingObjectsInCylinder;
	uint32 numberOfCharacterMovingObjectsInCylinder;
	sTemporaryBlockage tempTemporaryBlockage;
	MAv4 chaseCarPos3D;
	MAv4 chaseCarVel3D;
	MAv4 chaseCarHeading3D;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *this;
	size_t size;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	float s;
	float t;
	float s;
	float t;
	float s;
	float t;
	size_t index;
	unsigned int vehicleMovingObjectInCylinderIndex;
	MAv4 tempPos3D;
	MAv4 tempVel3D;
	MAv4 tempHdg3D;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *this;
	unsigned int characterMovingObjectInCylinderIndex;
	IMovingObject *p;
	IMovingObject *p;
	MAv4 tempPos3D;
	MAv4 tempVel3D;
	MAv4 tempHdg3D;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *this;
}

void AISearchMicroPathFinderClass::UpdateTemporaryBlockagesPositions() {
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *this;
	sTemporaryBlockage *iter;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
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

void AISearchMicroPathFinderClass::Initialise(AISearchPathFinderCellMapClass &theCellMapIn, FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> &PathFinderMemIn) {
	AISearchPathFinderCellMapClass &theMapIn;
}

void AISearchMicroPathFinderClass::SetMapPointer(AISearchPathFinderCellMapClass &theCellMapIn) {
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

eSearchStatus AISearchMicroPathFinderClass::PerformNStepSearch(short unsigned int steps) {}

eSearchStatus AISearchMicroPathFinderClass::PerformFullSearch() {}

eSearchStatus AISearchMicroPathFinderClass::AcceptBestSoFar(bool inFavourStart) {}

AIVector2FloatClass* AISearchMicroPathFinderClass::GetSolutionPathStartAsPositionVector() {}

int AISearchMicroPathFinderClass::GetSolutionPathStartAsDirection() {}

AISearchPathFinderStateClass* AISearchMicroPathFinderClass::GetSolutionPathStartAsStatePointer() {}

AIVector2FloatClass* AISearchMicroPathFinderClass::GetSolutionPathGoalAsPositionVector() {}

int AISearchMicroPathFinderClass::GetSolutionPathGoalAsDirection() {}

AISearchPathFinderStateClass* AISearchMicroPathFinderClass::GetSolutionPathGoalAsStatePointer() {}

AIVector2FloatClass* AISearchMicroPathFinderClass::GetSolutionPathNextAsPositionVector() {
	AISearchPathFinderStateClass *theNextState;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	AISearchPathFinderStateClass *this;
}

int AISearchMicroPathFinderClass::GetSolutionPathNextAsDirection() {
	AISearchPathFinderStateClass *theNextState;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	AISearchPathFinderStateClass *this;
}

AISearchPathFinderStateClass* AISearchMicroPathFinderClass::GetSolutionPathNextAsStatePointer() {
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
}

AISearchPathFinderCellMapClass* AISearchMicroPathFinderClass::GetAISearchPathFinderCellMapPointer() {}

AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>& AISearchMicroPathFinderClass::GetAISearchAStar() {}

void AISearchMicroPathFinderClass::Cleanup() {}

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

void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchMicroPathFinder_AISearchMicroPathFinder.cppXCaaaa() {}
