// STATUS: NOT STARTED

#include "AITrafficlightSingleton.h"

struct SHamsterObject_OnHeap<AITrafficlightSingletonClass,hamster::ESingletonType,ESingletonType_Trafficlight_Singleton,AITrafficlightSingletonClass> {
	SHamsterObject_OnHeap<AITrafficlightSingletonClass,hamster::ESingletonType,ESingletonType_Trafficlight_Singleton,AITrafficlightSingletonClass>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AITrafficlightSingletonClass,hamster::ESingletonType,ESingletonType_Trafficlight_Singleton,AITrafficlightSingletonClass>,hamster::SHamsterObject_InCage<AITrafficlightSingletonClass,hamster::ESingletonType,ESingletonType_Trafficlight_Singleton,AITrafficlightSingletonClass,ECageType_End> > : SHamsterObject_OnHeap<AITrafficlightSingletonClass,hamster::ESingletonType,ESingletonType_Trafficlight_Singleton,AITrafficlightSingletonClass> {
};

struct CHamsterObject<AITrafficlightSingletonClass,hamster::ESingletonType,ESingletonType_Trafficlight_Singleton,AITrafficlightSingletonClass,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AITrafficlightSingletonClass,hamster::ESingletonType,ESingletonType_Trafficlight_Singleton,AITrafficlightSingletonClass>,hamster::SHamsterObject_InCage<AITrafficlightSingletonClass,hamster::ESingletonType,ESingletonType_Trafficlight_Singleton,AITrafficlightSingletonClass,ECageType_End> > {
};

struct CSingleton<AITrafficlightSingletonClass,ESingletonType_Trafficlight_Singleton,ECageType_End> : CHamsterObject<AITrafficlightSingletonClass,hamster::ESingletonType,ESingletonType_Trafficlight_Singleton,AITrafficlightSingletonClass,ECageType_End> {
};

CSingleton<AITrafficlightSingletonClass,ESingletonType_Trafficlight_Singleton,ECageType_End> singleton_AITrafficlight;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

AITrafficlightSingletonClass* AITrafficlightSingletonClass::AITrafficlightSingletonClass() {
	AITrafficLightManager *this;
}

void AITrafficlightSingletonClass::step() {}

Enum AITrafficlightSingletonClass::getTrafficlightState(uint32 indexCode) {
	uint16 ui16JunctionIndex;
	uint16 ui16LightIndex;
}

void AITrafficlightSingletonClass::GetTrafficJunctionLightIndicesFrom32(uint32 ui32IndexCode, uint16 &ui16JunctionIndex, uint16 &ui16LightIndex) {}

creator_function_return_type hamster::CHamsterObjectCreator<AITrafficlightSingletonClass, AITrafficlightSingletonClass>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Ai_Trafficlight_AITrafficlightSingleton.cpp9Kaaaa() {}
