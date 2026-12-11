// STATUS: NOT STARTED

#include "VehicleSoundManager.h"

struct SHamsterObject_OnHeap<CVehicleSoundManager,hamster::ESingletonType,ESingletonType_VehicleSoundManager,CVehicleSoundManager> {
	SHamsterObject_OnHeap<CVehicleSoundManager,hamster::ESingletonType,ESingletonType_VehicleSoundManager,CVehicleSoundManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CVehicleSoundManager,hamster::ESingletonType,ESingletonType_VehicleSoundManager,CVehicleSoundManager>,hamster::SHamsterObject_InCage<CVehicleSoundManager,hamster::ESingletonType,ESingletonType_VehicleSoundManager,CVehicleSoundManager,ECageType_End> > : SHamsterObject_OnHeap<CVehicleSoundManager,hamster::ESingletonType,ESingletonType_VehicleSoundManager,CVehicleSoundManager> {
};

struct CHamsterObject<CVehicleSoundManager,hamster::ESingletonType,ESingletonType_VehicleSoundManager,CVehicleSoundManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CVehicleSoundManager,hamster::ESingletonType,ESingletonType_VehicleSoundManager,CVehicleSoundManager>,hamster::SHamsterObject_InCage<CVehicleSoundManager,hamster::ESingletonType,ESingletonType_VehicleSoundManager,CVehicleSoundManager,ECageType_End> > {
};

struct CSingleton<CVehicleSoundManager,ESingletonType_VehicleSoundManager,ECageType_End> : CHamsterObject<CVehicleSoundManager,hamster::ESingletonType,ESingletonType_VehicleSoundManager,CVehicleSoundManager,ECageType_End> {
};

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
CSingleton<CVehicleSoundManager,ESingletonType_VehicleSoundManager,ECageType_End> singleton_VehicleSoundManager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

CVehicleSoundManager* CVehicleSoundManager::CVehicleSoundManager() {
	uint i;
}

void CVehicleSoundManager::~CVehicleSoundManager(int __in_chrg) {
	uint i;
	SVirtualVehicleSound *this;
	SFullFatVehicleSound *this;
}

void CVehicleSoundManager::Step(MAv4 &camPos, uint32 loadBalanceFrame) {
	CAutoPtr<AIVirtualVehicleClass,int> piList[8];
	uint count;
	uint i;
	CAutoPtr<const AIVirtualVehicleClass,int> *this;
	CVirtualVehicleSound *this;
	CAutoPtr<const AIVirtualVehicleClass,int> *this;
	bool bFound;
	uint j;
	CAutoPtr<const AIVirtualVehicleClass,int> &lhs;
	uint i;
	CAutoPtr<const AIVirtualVehicleClass,int> *this;
	uint j;
	CAutoPtr<const AIVirtualVehicleClass,int> *this;
	AIVirtualVehicleClass *p;
	AIVirtualVehicleClass *from;
	CAutoPtr<IVehicle,int> piList[8];
	uint count;
	uint inserted;
	uint lowestPrio;
	uint i;
	bool found;
	CAutoPtr<const IVehicle,int> *this;
	uint j;
	CAutoPtr<const IVehicle,int> &lhs;
	uint i;
	CAutoPtr<const IVehicle,int> *this;
	uint j;
	IVehicle *p;
	IVehicle *from;
	CAutoPtr<CCharacter,int> piChar;
	CAutoPtr<IVehicle,int> piVehicle;
	uint j;
	IVehicle *p;
	IVehicle *from;
	uint i;
	uint i;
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

void CVehicleSoundManager::Silence() {
	uint i;
}

void CVehicleSoundManager::RemoveVehicle(CAutoPtr<const IVehicle,int> piVehicle) {}

void CVehicleSoundManager::RemoveVirtualVehicle(CAutoPtr<const AIVirtualVehicleClass,int> piVehicle) {
	uint i;
}

void CVehicleSoundManager::HookUp(CAutoPtr<const IVehicle,int> piVehicle) {
	uint i;
	CAutoPtr<const IVehicle,int> &lhs;
}

void CVehicleSoundManager::UnHook(CAutoPtr<const IVehicle,int> piVehicle) {
	uint i;
	CAutoPtr<const IVehicle,int> &lhs;
}

void CVehicleSoundManager::OpenDoor(CAutoPtr<const IVehicle,int> piVehicle) {
	uint i;
	CAutoPtr<const IVehicle,int> &lhs;
}

void CVehicleSoundManager::CloseDoor(CAutoPtr<const IVehicle,int> piVehicle) {
	uint i;
	CAutoPtr<const IVehicle,int> &lhs;
}

creator_function_return_type hamster::CHamsterObjectCreator<CVehicleSoundManager, CVehicleSoundManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_VehicleSoundManager.cppSLaaaa() {}
