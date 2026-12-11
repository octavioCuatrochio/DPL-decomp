// STATUS: NOT STARTED

#include "ReverbSoundManager.h"

struct SReverb {
	int32 iType;
	float fFactor;
	float fDelay;
	float fFeedback;
};

struct SHamsterObject_OnHeap<CReverbSoundManager,hamster::ESingletonType,ESingletonType_ReverbSoundManager,CReverbSoundManager> {
	SHamsterObject_OnHeap<CReverbSoundManager,hamster::ESingletonType,ESingletonType_ReverbSoundManager,CReverbSoundManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CReverbSoundManager,hamster::ESingletonType,ESingletonType_ReverbSoundManager,CReverbSoundManager>,hamster::SHamsterObject_InCage<CReverbSoundManager,hamster::ESingletonType,ESingletonType_ReverbSoundManager,CReverbSoundManager,ECageType_End> > : SHamsterObject_OnHeap<CReverbSoundManager,hamster::ESingletonType,ESingletonType_ReverbSoundManager,CReverbSoundManager> {
};

struct CHamsterObject<CReverbSoundManager,hamster::ESingletonType,ESingletonType_ReverbSoundManager,CReverbSoundManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CReverbSoundManager,hamster::ESingletonType,ESingletonType_ReverbSoundManager,CReverbSoundManager>,hamster::SHamsterObject_InCage<CReverbSoundManager,hamster::ESingletonType,ESingletonType_ReverbSoundManager,CReverbSoundManager,ECageType_End> > {
};

struct CSingleton<CReverbSoundManager,ESingletonType_ReverbSoundManager,ECageType_End> : CHamsterObject<CReverbSoundManager,hamster::ESingletonType,ESingletonType_ReverbSoundManager,CReverbSoundManager,ECageType_End> {
};

CSingleton<CReverbSoundManager,ESingletonType_ReverbSoundManager,ECageType_End> singleton_ReverbSoundManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CReverbSoundManager::Initialise(SGameSoundHeader *pHeader) {
	SReverb *pRev;
}

void CReverbSoundManager::Step(MAv4ref camera, uint32 loadBalance) {
	float depth;
	float delay;
	float feedback;
	float t;
	float t;
	CNumberSlew *this;
}

void CReverbSoundManager::PausedStep() {
	CNumberSlew *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CReverbSoundManager::Release() {}

creator_function_return_type hamster::CHamsterObjectCreator<CReverbSoundManager, CReverbSoundManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_ReverbSoundManager.cppKTaaaa() {}
