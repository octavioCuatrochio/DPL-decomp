// STATUS: NOT STARTED

#include "source_random.h"

struct SHamsterObject_OnHeap<HamsterRandomClass,hamster::EFactoryType,EFactoryType_hamsterRandom,HamsterRandomClass> {
	SHamsterObject_OnHeap<HamsterRandomClass,hamster::EFactoryType,EFactoryType_hamsterRandom,HamsterRandomClass>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<HamsterRandomClass,hamster::EFactoryType,EFactoryType_hamsterRandom,HamsterRandomClass>,hamster::SHamsterObject_InCage<HamsterRandomClass,hamster::EFactoryType,EFactoryType_hamsterRandom,HamsterRandomClass,ECageType_End> > : SHamsterObject_OnHeap<HamsterRandomClass,hamster::EFactoryType,EFactoryType_hamsterRandom,HamsterRandomClass> {
};

struct CHamsterObject<HamsterRandomClass,hamster::EFactoryType,EFactoryType_hamsterRandom,HamsterRandomClass,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<HamsterRandomClass,hamster::EFactoryType,EFactoryType_hamsterRandom,HamsterRandomClass>,hamster::SHamsterObject_InCage<HamsterRandomClass,hamster::EFactoryType,EFactoryType_hamsterRandom,HamsterRandomClass,ECageType_End> > {
};

struct CFactory<HamsterRandomClass,EFactoryType_hamsterRandom,ECageType_End> : CHamsterObject<HamsterRandomClass,hamster::EFactoryType,EFactoryType_hamsterRandom,HamsterRandomClass,ECageType_End> {
};

CFactory<HamsterRandomClass,EFactoryType_hamsterRandom,ECageType_End> HamsterRandomFactory;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

creator_function_return_type hamster::CHamsterObjectCreator<HamsterRandomClass, HamsterRandomClass>::Create() {}

void HamsterRandomClass::seed(int seed) {
	int i;
}

int32 HamsterRandomClass::asInt32() {}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Random_source_random.cppdzaaaa() {}
