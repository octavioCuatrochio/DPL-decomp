// STATUS: NOT STARTED

#include "VehicleSound.h"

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
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

CVehicleSound* CVehicleSound::CVehicleSound() {
	MAv4 *this;
}

void CVehicleSound::~CVehicleSound(int __in_chrg) {
	CSound3DWrapper *this;
	CSound3DWrapper *this;
	CSound3DWrapper *this;
}

void CVehicleSound::Update() {
	VEHICLE_SOUND_DATA data;
	uint32 i;
	float rpm;
	float load;
	float sqld;
	float squld;
	float volume;
	MAreal x;
	float volume;
	float pitch;
	float pitch;
	float volume;
	float pitch;
	MAv4 *position;
	MAv4 *velocity;
	float pitch;
	COneTimeSound *this;
	CAutoPtr<ISound3D,int> *this;
	CSound3DWrapper *this;
	CAutoPtr<ISound3D,int> *this;
	MAv4 *position;
	MAv4 *velocity;
}

void CVehicleSound::Commit() {
	uint32 i;
	uint32 i;
}

bool CVehicleSound::Start(VEHICLE_SOUND_DATA &data) {
	uint i;
	CSound3DWrapper *this;
	CAutoPtr<ISound3D,int> *this;
	CSound3DWrapper *this;
	MAv4 *position;
	MAv4 *velocity;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
	CSound3DWrapper *this;
	CAutoPtr<ISound3D,int> *this;
	CSound3DWrapper *this;
	MAv4 *position;
	MAv4 *velocity;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
	CSound3DWrapper *this;
	CAutoPtr<ISound3D,int> *this;
	MAv4 *position;
	MAv4 *velocity;
	MAv4 *position;
	MAv4 *velocity;
	MAv4 *position;
	MAv4 *velocity;
}

void CVehicleSound::Stop() {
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

VEHICLE_SOUND_DATA2* VEHICLE_SOUND_DATA2::VEHICLE_SOUND_DATA2() {
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
}

void CSound3DWrapper::SoundCallback(ESoundCallbackCause cause, int param) {}

void CSound3DWrapper::Release() {
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
}

bool CVehicleSound::Activate(CAutoPtr<const IVehicle,int> piVehicle) {
	VEHICLE_SOUND_DATA data;
}

void CVehicleSound::Deactivate() {}

float CVehicleSound::CalculateVolume(float rpm, SEngGraph &graph) {
	float range;
}

void CVehicleSound::HookUp(bool bHooked) {
	int sample;
}

void CVehicleSound::DoorOpen(bool bOpened) {
	SSampleSpec *pSpec;
}

void CVehicleSound::StartEngine() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_VehicleSound.cppRTaaaa() {}
