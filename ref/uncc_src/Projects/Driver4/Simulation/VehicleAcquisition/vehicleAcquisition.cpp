// STATUS: NOT STARTED

#include "vehicleAcquisition.h"

struct SHamsterObject_OnHeap<VehicleAcquisitionClass,hamster::ESingletonType,ESingletonType_vehicleAcquisition,VehicleAcquisitionClass> {
	SHamsterObject_OnHeap<VehicleAcquisitionClass,hamster::ESingletonType,ESingletonType_vehicleAcquisition,VehicleAcquisitionClass>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<VehicleAcquisitionClass,hamster::ESingletonType,ESingletonType_vehicleAcquisition,VehicleAcquisitionClass>,hamster::SHamsterObject_InCage<VehicleAcquisitionClass,hamster::ESingletonType,ESingletonType_vehicleAcquisition,VehicleAcquisitionClass,ECageType_End> > : SHamsterObject_OnHeap<VehicleAcquisitionClass,hamster::ESingletonType,ESingletonType_vehicleAcquisition,VehicleAcquisitionClass> {
};

struct CHamsterObject<VehicleAcquisitionClass,hamster::ESingletonType,ESingletonType_vehicleAcquisition,VehicleAcquisitionClass,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<VehicleAcquisitionClass,hamster::ESingletonType,ESingletonType_vehicleAcquisition,VehicleAcquisitionClass>,hamster::SHamsterObject_InCage<VehicleAcquisitionClass,hamster::ESingletonType,ESingletonType_vehicleAcquisition,VehicleAcquisitionClass,ECageType_End> > {
};

struct CSingleton<VehicleAcquisitionClass,ESingletonType_vehicleAcquisition,ECageType_End> : CHamsterObject<VehicleAcquisitionClass,hamster::ESingletonType,ESingletonType_vehicleAcquisition,VehicleAcquisitionClass,ECageType_End> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type VehicleAcquisitionClass virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleAcquisitionClass::~VehicleAcquisitionClass,
		/* .__delta2 = */ 28072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleAcquisitionClass::acquirableVehicleManagerMaximumHeight,
		/* .__delta2 = */ 28120
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleAcquisitionClass::acquirableVehicleManagerMaximumDistance,
		/* .__delta2 = */ 27560
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleAcquisitionClass::acquirableVehicleManagerNumberOfVehicles,
		/* .__delta2 = */ 27448
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleAcquisitionClass::acquirableVehicleManagerVehicle,
		/* .__delta2 = */ 26880
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleAcquisitionClass::acquirableVehicleManagerClosestVehicle,
		/* .__delta2 = */ 28160
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleAcquisitionClass::acquirableVehicleManagerBorrowVehicle,
		/* .__delta2 = */ 27672
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleAcquisitionClass::acquirableVehicleManagerReturnVehicle,
		/* .__delta2 = */ 27776
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<VehicleAcquisitionClass,ESingletonType_vehicleAcquisition,ECageType_End> VehicleAcquisitionSingleton;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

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

CAutoPtr<IVehicle,int> VehicleAcquisitionClass::acquirableVehicleManagerVehicle(unsigned int index) {
	unsigned int subIndex;
	unsigned int AIManagerNumberOfVehicles;
	unsigned int missionNumberOfVehicles;
	unsigned int felonyNumberOfVehicles;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

void VehicleAcquisitionClass::~VehicleAcquisitionClass(int __in_chrg) {
	AcquirableVehicleManagerInterface *this;
	IInterface *this;
}

float VehicleAcquisitionClass::acquirableVehicleManagerMaximumHeight() {}

float VehicleAcquisitionClass::acquirableVehicleManagerDefaultMaximumDistance() {}

CAutoPtr<IVehicle,int> VehicleAcquisitionClass::acquirableVehicleManagerClosestVehicle(CAutoPtr<const ICharacter,int> piCharacter, float maximumDistance, float maximumSpeed) {}

unsigned int VehicleAcquisitionClass::acquirableVehicleManagerNumberOfVehicles() {
	unsigned int returnValue;
}

float VehicleAcquisitionClass::acquirableVehicleManagerMaximumDistance() {
	float maximumDistance;
	float managerMaximumDistance;
}

void VehicleAcquisitionClass::acquirableVehicleManagerBorrowVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr) {}

void VehicleAcquisitionClass::acquirableVehicleManagerReturnVehicle(CAutoPtr<IVehicle,int> &vehicleAutoPtr) {}

VehicleAcquisitionAutoPtrClass vehicleAcquisitionGetSingleton() {}

VehicleAcquisitionAutoPtrClass vehicleAcquisitionNew() {
	creator_function_return_type p;
}

void vehicleAcquisitionDelete(VehicleAcquisitionAutoPtrClass &vehicleAcquisitionAutoPtr) {}

creator_function_return_type hamster::CHamsterObjectCreator<VehicleAcquisitionClass, VehicleAcquisitionClass>::Create() {}

void void hamster::DeleteSingletonObjectVar<VehicleAcquisitionClass>(ESingletonType eSingletonType) {
	void *&r;
	VehicleAcquisitionClass *p;
	VehicleAcquisitionClass *pPointer;
	ECageType eCage;
	VehicleAcquisitionClass *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_VehicleAcquisition_vehicleAcquisition.cppDFaaaa() {}
