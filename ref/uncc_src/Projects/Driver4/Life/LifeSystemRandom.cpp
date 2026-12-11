// STATUS: NOT STARTED

#include "LifeSystemRandom.h"

struct SHamsterObject_OnHeap<CLifeSystemRandom,hamster::ESingletonType,ESingletonType_LifeSystemRandom,CLifeSystemRandom> {
	SHamsterObject_OnHeap<CLifeSystemRandom,hamster::ESingletonType,ESingletonType_LifeSystemRandom,CLifeSystemRandom>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSystemRandom,hamster::ESingletonType,ESingletonType_LifeSystemRandom,CLifeSystemRandom>,hamster::SHamsterObject_InCage<CLifeSystemRandom,hamster::ESingletonType,ESingletonType_LifeSystemRandom,CLifeSystemRandom,ECageType_End> > : SHamsterObject_OnHeap<CLifeSystemRandom,hamster::ESingletonType,ESingletonType_LifeSystemRandom,CLifeSystemRandom> {
};

struct CHamsterObject<CLifeSystemRandom,hamster::ESingletonType,ESingletonType_LifeSystemRandom,CLifeSystemRandom,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSystemRandom,hamster::ESingletonType,ESingletonType_LifeSystemRandom,CLifeSystemRandom>,hamster::SHamsterObject_InCage<CLifeSystemRandom,hamster::ESingletonType,ESingletonType_LifeSystemRandom,CLifeSystemRandom,ECageType_End> > {
};

struct CSingleton<CLifeSystemRandom,ESingletonType_LifeSystemRandom,ECageType_End> : CHamsterObject<CLifeSystemRandom,hamster::ESingletonType,ESingletonType_LifeSystemRandom,CLifeSystemRandom,ECageType_End> {
};

CSingleton<CLifeSystemRandom,ESingletonType_LifeSystemRandom,ECageType_End> singleton_missionRandom;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeSystemRandom::~CLifeSystemRandom(int __in_chrg) {}

CLifeSystemRandom* CLifeSystemRandom::Initialise() {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeSystemRandom, CLifeSystemRandom>::Create() {}

void HamsterRandomClass::seed(int seed) {
	int i;
}

int32 HamsterRandomClass::asInt32() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_LifeSystemRandom.cppQEaaaa() {}
