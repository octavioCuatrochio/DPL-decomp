// STATUS: NOT STARTED

#include "AICivilianRoadMap.h"

struct fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AICivilianRoadMapBlockageClass& operator*();
	AICivilianRoadMapBlockageClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AICivilianRoadMapBlockageClass& operator*();
	AICivilianRoadMapBlockageClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct SHamsterObject_OnHeap<AICivilianRoadMapClass,hamster::ESingletonType,ESingletonType_AICivilianRoadMap,AICivilianRoadMapClass> {
	SHamsterObject_OnHeap<AICivilianRoadMapClass,hamster::ESingletonType,ESingletonType_AICivilianRoadMap,AICivilianRoadMapClass>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AICivilianRoadMapClass,hamster::ESingletonType,ESingletonType_AICivilianRoadMap,AICivilianRoadMapClass>,hamster::SHamsterObject_InCage<AICivilianRoadMapClass,hamster::ESingletonType,ESingletonType_AICivilianRoadMap,AICivilianRoadMapClass,ECageType_End> > : SHamsterObject_OnHeap<AICivilianRoadMapClass,hamster::ESingletonType,ESingletonType_AICivilianRoadMap,AICivilianRoadMapClass> {
};

struct CHamsterObject<AICivilianRoadMapClass,hamster::ESingletonType,ESingletonType_AICivilianRoadMap,AICivilianRoadMapClass,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AICivilianRoadMapClass,hamster::ESingletonType,ESingletonType_AICivilianRoadMap,AICivilianRoadMapClass>,hamster::SHamsterObject_InCage<AICivilianRoadMapClass,hamster::ESingletonType,ESingletonType_AICivilianRoadMap,AICivilianRoadMapClass,ECageType_End> > {
};

struct CSingleton<AICivilianRoadMapClass,ESingletonType_AICivilianRoadMap,ECageType_End> : CHamsterObject<AICivilianRoadMapClass,hamster::ESingletonType,ESingletonType_AICivilianRoadMap,AICivilianRoadMapClass,ECageType_End> {
};

__vtbl_ptr_type AICivilianRoadMapClass virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICivilianRoadMapClass::~AICivilianRoadMapClass,
		/* .__delta2 = */ -12752
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AICivilianRoadMapClass::residentAreaChangedEvent,
		/* .__delta2 = */ -30232
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

MAv2 previousSpoolCentrePosition;
CSingleton<AICivilianRoadMapClass,ESingletonType_AICivilianRoadMap,ECageType_End> AICivilianRoadMapSingleton;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

AICivilianRoadMapClass* AICivilianRoadMapClass::AICivilianRoadMapClass() {
	ResidentAreaChangedEventInterface *this;
	IInterface *this;
	MAv2 result;
	MAv2 result;
}

void AICivilianRoadMapClass::residentAreaChangedEvent() {
	CAutoPtr<SpoolCentre,int> primarySpoolCentreAutoPtr;
	unsigned int pingTypeIndex;
	MAv2 spoolCentrePositionMAv2;
	unsigned int pingTypeIndex;
}

void AICivilianRoadMapClass::GenerateSpecialCasePingRanges(MAreal maximumRadiusOverride) {
	CAutoPtr<SpoolCentre,int> primarySpoolCentreAutoPtr;
	unsigned int pingTypeIndex;
	MAv2 spoolCentrePositionMAv2;
	unsigned int pingTypeIndex;
	MAreal radiusToUse;
}

void AICivilianRoadMapClass::addBlockage(Class &roadNormalLane) {
	Class &roadNormalLane;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AICivilianRoadMapBlockageClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianRoadMapBlockageClass,32,ri::fuz_container_failure_policy> *this;
	AICivilianRoadMapClass *this;
	Class &roadNormalLane;
	fixed_node<AICivilianRoadMapBlockageClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<AICivilianRoadMapBlockageClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AICivilianRoadMapBlockageClass,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void AICivilianRoadMapClass::removeBlockage(Class &roadNormalLane) {
	Class &roadNormalLane;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

bool AICivilianRoadMapClass::blocked(Class &roadNormalLane) {
	Class &roadNormalLane;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	MAv2 result;
}

void AICivilianRoadMapClass::~AICivilianRoadMapClass(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	ResidentAreaChangedEventInterface *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool AICivilianRoadMapClass::GetPreviousSpoolDataIsValid() {}

void AICivilianRoadMapClass::SetPreviousSpoolDataIsValid(bool inPreviousSpoolDataIsValid) {}

void AICivilianRoadMapClass::initialise(float civilianCarMaximumRadius, float pedestrianMaximumRadius, Class &atlas) {}

unsigned int AICivilianRoadMapClass::numberOfPingRoadDoughnutIntersections(AICivilianRoadMapAIPingTypeEnum pingType) {}

unsigned int AICivilianRoadMapClass::numberOfPingRoadDiscIntersectionRanges(AICivilianRoadMapAIPingTypeEnum pingType) {}

MAreal AICivilianRoadMapClass::totalLengthOfPingRanges(AICivilianRoadMapAIPingTypeEnum pingType) {}

Class* AICivilianRoadMapClass::pingRoadDoughnutIntersectionRoadPtr(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int pingRoadDoughnutIntersectionIndex) {
	AIPingRoadDoughnutIntersectionClass *this;
}

float AICivilianRoadMapClass::pingRoadDoughnutIntersectionParameter(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int pingRoadDoughnutIntersectionIndex) {
	AIPingRoadDoughnutIntersectionClass *this;
}

MAv2 AICivilianRoadMapClass::pingRoadDoughnutIntersectionPingSpacePosition(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int pingRoadDoughnutIntersectionIndex) {
	AIPingRoadDoughnutIntersectionClass *this;
}

MAv2 AICivilianRoadMapClass::pingRoadDoughnutIntersectionPingSpaceDirectionUnit(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int pingRoadDoughnutIntersectionIndex) {
	AIPingRoadDoughnutIntersectionClass *this;
}

Class* AICivilianRoadMapClass::pingRoadDiscIntersectionRangeRoadPtr(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int AIPingAIRoadDiscIntersectionRangeIndex) {
	AIPingRoadDiscIntersectionRangeClass *this;
}

float AICivilianRoadMapClass::pingRoadDiscIntersectionRangeMinimumParameter(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int AIPingAIRoadDiscIntersectionRangeIndex) {
	AIPingRoadDiscIntersectionRangeClass *this;
}

float AICivilianRoadMapClass::pingRoadDiscIntersectionRangeParameterRange(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int AIPingAIRoadDiscIntersectionRangeIndex) {
	AIPingRoadDiscIntersectionRangeClass *this;
}

void AICivilianRoadMapClass::setMaximumRadius(AICivilianRoadMapAIPingTypeEnum pingType, float maximumRadius) {}

bool AICivilianRoadMapClass::generateDiscPingLocation(AICivilianRoadMapAIPingTypeEnum pingType, AICivilianRoadMapLaneEnum lane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr) {
	AIDirectionEnum &returnLaneDirection;
	float &returnLaneParameter;
	HamsterRandomClass *hamsterRandomAutoPtr;
}

bool AICivilianRoadMapClass::generateDoughnutPingLocation(AICivilianRoadMapAIPingTypeEnum pingType, AICivilianRoadMapLaneEnum lane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr) {
	AIDirectionEnum &returnLaneDirection;
}

bool AICivilianRoadMapClass::addBlockagePossible() {}

uint8 AICivilianRoadMapClass::GetBlockageLaneCount() {}

uint8 AICivilianRoadMapClass::GetBlockageLaneReferenceCount() {
	uint8 blockageLaneReferenceCount;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

AICivilianRoadMapAutoPtrClass AICivilianRoadMapGetSingleton() {}

AICivilianRoadMapAutoPtrClass AICivilianRoadMapNew(float civilianCarMaximumRadius, float pedestrianMaximumRadius, Class &atlas) {
	creator_function_return_type p;
	float civilianCarMaximumRadius;
	float pedestrianMaximumRadius;
	Class &atlas;
}

void AICivilianRoadMapDelete(AICivilianRoadMapAutoPtrClass &autoPtr) {}

creator_function_return_type hamster::CHamsterObjectCreator<AICivilianRoadMapClass, AICivilianRoadMapClass>::Create() {}

void void hamster::DeleteSingletonObjectVar<AICivilianRoadMapClass>(ESingletonType eSingletonType) {
	void *&r;
	AICivilianRoadMapClass *p;
	AICivilianRoadMapClass *pPointer;
	ECageType eCage;
	AICivilianRoadMapClass *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_Civilian_RoadMap_AICivilianRoadMap.cpp7Iaaaa() {}
