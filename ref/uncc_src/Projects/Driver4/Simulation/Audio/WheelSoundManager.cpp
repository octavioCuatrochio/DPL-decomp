// STATUS: NOT STARTED

#include "WheelSoundManager.h"

struct SHamsterObject_OnHeap<CWheelSoundManager,hamster::ESingletonType,ESingletonType_WheelSoundManager,CWheelSoundManager> {
	SHamsterObject_OnHeap<CWheelSoundManager,hamster::ESingletonType,ESingletonType_WheelSoundManager,CWheelSoundManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CWheelSoundManager,hamster::ESingletonType,ESingletonType_WheelSoundManager,CWheelSoundManager>,hamster::SHamsterObject_InCage<CWheelSoundManager,hamster::ESingletonType,ESingletonType_WheelSoundManager,CWheelSoundManager,ECageType_End> > : SHamsterObject_OnHeap<CWheelSoundManager,hamster::ESingletonType,ESingletonType_WheelSoundManager,CWheelSoundManager> {
};

struct CHamsterObject<CWheelSoundManager,hamster::ESingletonType,ESingletonType_WheelSoundManager,CWheelSoundManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CWheelSoundManager,hamster::ESingletonType,ESingletonType_WheelSoundManager,CWheelSoundManager>,hamster::SHamsterObject_InCage<CWheelSoundManager,hamster::ESingletonType,ESingletonType_WheelSoundManager,CWheelSoundManager,ECageType_End> > {
};

struct CSingleton<CWheelSoundManager,ESingletonType_WheelSoundManager,ECageType_End> : CHamsterObject<CWheelSoundManager,hamster::ESingletonType,ESingletonType_WheelSoundManager,CWheelSoundManager,ECageType_End> {
};

CSingleton<CWheelSoundManager,ESingletonType_WheelSoundManager,ECageType_End> singleton_WheelSoundManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CWheelSoundManager::QueryWheelSkid(uint32 vehicleType, int surface, bool rim, SSurfaceInfo &si) {
	uint64 val;
	uint32 i;
}

void CWheelSoundManager::QuerySurfaceNoise(int surface, bool rim, SSurfaceInfo &si) {
	uint64 val;
	uint32 i;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CWheelSoundManager* CWheelSoundManager::CWheelSoundManager() {}

void CWheelSoundManager::~CWheelSoundManager(int __in_chrg) {}

void CWheelSoundManager::Initialise(SGameSoundHeader *pHeader) {}

void CWheelSoundManager::Release() {}

int CWheelSoundManager::GetWheelSkidBank() {}

int CWheelSoundManager::GetSurfaceNoiseBank() {}

creator_function_return_type hamster::CHamsterObjectCreator<CWheelSoundManager, CWheelSoundManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_WheelSoundManager.cppEEaaaa() {}
