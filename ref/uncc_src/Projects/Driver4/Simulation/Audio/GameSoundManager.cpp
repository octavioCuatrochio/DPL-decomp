// STATUS: NOT STARTED

#include "GameSoundManager.h"

struct SHamsterObject_OnHeap<CGameSoundManager,hamster::ESingletonType,ESingletonType_GameSoundManager,CGameSoundManager> {
	SHamsterObject_OnHeap<CGameSoundManager,hamster::ESingletonType,ESingletonType_GameSoundManager,CGameSoundManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGameSoundManager,hamster::ESingletonType,ESingletonType_GameSoundManager,CGameSoundManager>,hamster::SHamsterObject_InCage<CGameSoundManager,hamster::ESingletonType,ESingletonType_GameSoundManager,CGameSoundManager,ECageType_End> > : SHamsterObject_OnHeap<CGameSoundManager,hamster::ESingletonType,ESingletonType_GameSoundManager,CGameSoundManager> {
};

struct CHamsterObject<CGameSoundManager,hamster::ESingletonType,ESingletonType_GameSoundManager,CGameSoundManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGameSoundManager,hamster::ESingletonType,ESingletonType_GameSoundManager,CGameSoundManager>,hamster::SHamsterObject_InCage<CGameSoundManager,hamster::ESingletonType,ESingletonType_GameSoundManager,CGameSoundManager,ECageType_End> > {
};

struct CSingleton<CGameSoundManager,ESingletonType_GameSoundManager,ECageType_End> : CHamsterObject<CGameSoundManager,hamster::ESingletonType,ESingletonType_GameSoundManager,CGameSoundManager,ECageType_End> {
};

__vtbl_ptr_type CGameSoundManager virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameSoundManager::~CGameSoundManager,
		/* .__delta2 = */ -4960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameSoundManager::AreYouDoneYet,
		/* .__delta2 = */ -6160
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CGameSoundManager,ESingletonType_GameSoundManager,ECageType_End> singleton_GameSoundManager;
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

CGameSoundManager* CGameSoundManager::CGameSoundManager() {
	ITask *this;
	IInterface *this;
}

void CGameSoundManager::Initialise(char *szFilename) {
	int size;
	CGameSoundManager *pToCopy;
	CGameSoundManager *from;
	CGameSoundManager *p;
	ITask *from;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	uint128_t t1;
	uint128_t t2;
}

void CGameSoundManager::Release() {
	int16 *pBanks;
	uint32 i;
	uint32 i;
	uint32 i;
}

bool CGameSoundManager::AreYouDoneYet() {
	int16 *pBanks;
	uint32 i;
	uint32 i;
	uint32 i;
}

void CGameSoundManager::Step(bool bStepAll) {
	float factor;
}

void CGameSoundManager::StopAllSounds() {}

void void hamster::DeleteSingletonObjectVar<CObjectSoundManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CObjectSoundManager *p;
	CObjectSoundManager *pPointer;
	ECageType eCage;
	CObjectSoundManager *ptr;
	ECageType eCage;
	CObjectSoundManager *this;
	CObjectSoundManager *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

bool CGameSoundManager::IsPaused() {}

void CGameSoundManager::~CGameSoundManager(int __in_chrg) {
	ITask *this;
	IInterface *this;
}

void CGameSoundManager::Reset() {}

void CGameSoundManager::SetCameraData(MAm4 &matrix, MAv4 &velocity) {}

void CGameSoundManager::CameraChanged() {}

void CGameSoundManager::SetSpeedMultiplier(float fSpeedMultiplier) {}

void CGameSoundManager::Pause() {}

void CGameSoundManager::UnPause() {}

void void hamster::DeleteSingletonObjectVar<CCopSoundManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CCopSoundManager *p;
	CCopSoundManager *pPointer;
	ECageType eCage;
	CCopSoundManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CReverbSoundManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CReverbSoundManager *p;
	CReverbSoundManager *pPointer;
	ECageType eCage;
	CReverbSoundManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CAmbientSoundManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CAmbientSoundManager *p;
	CAmbientSoundManager *pPointer;
	ECageType eCage;
	CAmbientSoundManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CVehicleSoundManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CVehicleSoundManager *p;
	CVehicleSoundManager *pPointer;
	ECageType eCage;
	CVehicleSoundManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CGunSoundManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CGunSoundManager *p;
	CGunSoundManager *pPointer;
	ECageType eCage;
	CGunSoundManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CCharacterSoundManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CCharacterSoundManager *p;
	CCharacterSoundManager *pPointer;
	ECageType eCage;
	CCharacterSoundManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CCollisionSoundManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CCollisionSoundManager *p;
	CCollisionSoundManager *pPointer;
	ECageType eCage;
	CCollisionSoundManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CWheelSoundManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CWheelSoundManager *p;
	CWheelSoundManager *pPointer;
	ECageType eCage;
	CWheelSoundManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IVehicleSoundSpecManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IVehicleSoundSpecManager *p;
	IVehicleSoundSpecManager *pPointer;
	ECageType eCage;
	IVehicleSoundSpecManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CGameMusicManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CGameMusicManager *p;
	CGameMusicManager *pPointer;
	ECageType eCage;
	CGameMusicManager *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CGameSoundManager, CGameSoundManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_GameSoundManager.cppGqaaaa() {}
