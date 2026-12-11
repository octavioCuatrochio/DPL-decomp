// STATUS: NOT STARTED

#include "CopSoundManager.h"

struct SHamsterObject_OnHeap<CCopSoundManager,hamster::ESingletonType,ESingletonType_CopSoundManager,CCopSoundManager> {
	SHamsterObject_OnHeap<CCopSoundManager,hamster::ESingletonType,ESingletonType_CopSoundManager,CCopSoundManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CCopSoundManager,hamster::ESingletonType,ESingletonType_CopSoundManager,CCopSoundManager>,hamster::SHamsterObject_InCage<CCopSoundManager,hamster::ESingletonType,ESingletonType_CopSoundManager,CCopSoundManager,ECageType_End> > : SHamsterObject_OnHeap<CCopSoundManager,hamster::ESingletonType,ESingletonType_CopSoundManager,CCopSoundManager> {
};

struct CHamsterObject<CCopSoundManager,hamster::ESingletonType,ESingletonType_CopSoundManager,CCopSoundManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CCopSoundManager,hamster::ESingletonType,ESingletonType_CopSoundManager,CCopSoundManager>,hamster::SHamsterObject_InCage<CCopSoundManager,hamster::ESingletonType,ESingletonType_CopSoundManager,CCopSoundManager,ECageType_End> > {
};

struct CSingleton<CCopSoundManager,ESingletonType_CopSoundManager,ECageType_End> : CHamsterObject<CCopSoundManager,hamster::ESingletonType,ESingletonType_CopSoundManager,CCopSoundManager,ECageType_End> {
};

CSingleton<CCopSoundManager,ESingletonType_CopSoundManager,ECageType_End> singleton_CopSoundManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CCopSoundManager* CCopSoundManager::CCopSoundManager() {}

void CCopSoundManager::~CCopSoundManager(int __in_chrg) {}

void CCopSoundManager::Initialise(SGameSoundHeader *pHeader) {
	int i;
}

void CCopSoundManager::Release() {
	int i;
}

void CCopSoundManager::Step(uint32 loadBalanceFrame) {
	COneTimeSound *this;
	CAutoPtr<ISound3D,int> *this;
	int bank;
	int sample;
	int volume;
}

void CCopSoundManager::Silence() {}

void CCopSoundManager::TriggerSpeech(ECopSpeech *pSampleList, int nSamples) {
	int bank;
	int sample;
	int volume;
	int i;
}

void CCopSoundManager::GetSample(ECopSpeech eSample, int &bank, int &sample, int &volume) {}

void CCopSoundManager::LoadBank(int bank) {}

void CCopSoundManager::UnloadBank(int bank) {}

creator_function_return_type hamster::CHamsterObjectCreator<CCopSoundManager, CCopSoundManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_CopSoundManager.cpp6Oaaaa() {}
