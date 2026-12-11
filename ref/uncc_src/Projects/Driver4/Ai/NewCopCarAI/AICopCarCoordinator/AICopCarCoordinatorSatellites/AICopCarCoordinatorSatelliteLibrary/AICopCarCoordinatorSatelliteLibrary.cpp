// STATUS: NOT STARTED

#include "AICopCarCoordinatorSatelliteLibrary.h"

float AICopCarCoordinatorSatelliteLibraryClass::AICopCarCoordinatorSatelliteLevelValuesArray[5] = {
	/* [0] = */ -10.f,
	/* [1] = */ -2.5f,
	/* [2] = */ 1.f,
	/* [3] = */ 4.f,
	/* [4] = */ 7.f
};

float AICopCarCoordinatorSatelliteLibraryClass::AICopCarCoordinatorSatelliteOffsetValuesArray[3] = {
	/* [0] = */ 2.5f,
	/* [1] = */ 0.f,
	/* [2] = */ -2.5f
};

AICopCarCoordinatorSatelliteClass AICopCarCoordinatorSatelliteLibraryClass::AICopCarCoordinatorSatelliteLibraryArray[15];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void AICopCarCoordinatorSatelliteLibraryClass::GenerateSatelliteManouvreList(AICopCarCoordinatorSatelliteEnum startSatelliteEnum, AICopCarCoordinatorSatelliteEnum endSatelliteEnum, fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> &outSatelliteList) {
	AICopCarCoordinatorSatelliteOffsetEnum currentSatelliteOffset;
	int32 currentSatelliteLevelAsInt;
	AICopCarCoordinatorSatelliteEnum satelliteEnum;
	AICopCarCoordinatorSatelliteClass *this;
	AICopCarCoordinatorSatelliteEnum satelliteEnum;
	AICopCarCoordinatorSatelliteEnum satelliteEnum;
	AICopCarCoordinatorSatelliteEnum satelliteEnum;
	AICopCarCoordinatorSatelliteClass *this;
	AICopCarCoordinatorSatelliteEnum satelliteEnum;
	AICopCarCoordinatorSatelliteLevelEnum satelliteLevelEnum;
	AICopCarCoordinatorSatelliteOffsetEnum satelliteOffsetEnum;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	AICopCarCoordinatorSatelliteEnum satelliteEnum;
	AICopCarCoordinatorSatelliteClass *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	AICopCarCoordinatorSatelliteEnum satelliteEnum;
	AICopCarCoordinatorSatelliteClass *this;
	AICopCarCoordinatorSatelliteEnum satelliteEnum;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	AICopCarCoordinatorSatelliteClass *this;
	AICopCarCoordinatorSatelliteEnum satelliteEnum;
	AICopCarCoordinatorSatelliteClass *this;
	AICopCarCoordinatorSatelliteClass *this;
	AICopCarCoordinatorSatelliteClass *this;
	AICopCarCoordinatorSatelliteLevelEnum satelliteLevelEnum;
	AICopCarCoordinatorSatelliteOffsetEnum satelliteOffsetEnum;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

AICopCarCoordinatorSatelliteLibraryClass* AICopCarCoordinatorSatelliteLibraryClass::AICopCarCoordinatorSatelliteLibraryClass() {}

AICopCarCoordinatorSatelliteEnum AICopCarCoordinatorSatelliteLibraryClass::GetSatelliteFromSatelliteLevelAndOffset(AICopCarCoordinatorSatelliteLevelEnum satelliteLevelEnum, AICopCarCoordinatorSatelliteOffsetEnum satelliteOffsetEnum) {}

void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinatorSatellites_AICopCarCoordinatorSatelliteLibrary_AICopCarCoordinatorSatelliteLibrary.cppxKaaaa() {}
