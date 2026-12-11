// STATUS: NOT STARTED

#include "ObjectSoundManager.h"

struct SChopper {
	int16 iThenBank;
	int8 iThenSample;
	int8 iThenVolume;
	int16 iNowBank;
	int8 iNowSample;
	int8 iNowVolume;
};

struct SHamsterObject_OnHeap<CObjectSoundManager,hamster::ESingletonType,ESingletonType_ObjectSoundManager,CObjectSoundManager> {
	SHamsterObject_OnHeap<CObjectSoundManager,hamster::ESingletonType,ESingletonType_ObjectSoundManager,CObjectSoundManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CObjectSoundManager,hamster::ESingletonType,ESingletonType_ObjectSoundManager,CObjectSoundManager>,hamster::SHamsterObject_InCage<CObjectSoundManager,hamster::ESingletonType,ESingletonType_ObjectSoundManager,CObjectSoundManager,ECageType_End> > : SHamsterObject_OnHeap<CObjectSoundManager,hamster::ESingletonType,ESingletonType_ObjectSoundManager,CObjectSoundManager> {
};

struct CHamsterObject<CObjectSoundManager,hamster::ESingletonType,ESingletonType_ObjectSoundManager,CObjectSoundManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CObjectSoundManager,hamster::ESingletonType,ESingletonType_ObjectSoundManager,CObjectSoundManager>,hamster::SHamsterObject_InCage<CObjectSoundManager,hamster::ESingletonType,ESingletonType_ObjectSoundManager,CObjectSoundManager,ECageType_End> > {
};

struct CSingleton<CObjectSoundManager,ESingletonType_ObjectSoundManager,ECageType_End> : CHamsterObject<CObjectSoundManager,hamster::ESingletonType,ESingletonType_ObjectSoundManager,CObjectSoundManager,ECageType_End> {
};

CSingleton<CObjectSoundManager,ESingletonType_ObjectSoundManager,ECageType_End> singleton_ObjectSoundManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CObjectSoundManager::Initialise(SGameSoundHeader *pHeader) {
	SChopper *pChopper;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CObjectSoundManager::Release() {}

void CObjectSoundManager::Silence() {}

void CObjectSoundManager::TriggerSample(SObjectSound &sObject) {
	CObjectSound *this;
	CAutoPtr<ISound3D,int> *this;
}

void CObjectSoundManager::StartChopper(MAv4ref position) {}

void CObjectSoundManager::UpdateChopper(MAv4ref position) {}

void CObjectSoundManager::StopChopper() {}

creator_function_return_type hamster::CHamsterObjectCreator<CObjectSoundManager, CObjectSoundManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_ObjectSoundManager.cpptnaaaa() {}
