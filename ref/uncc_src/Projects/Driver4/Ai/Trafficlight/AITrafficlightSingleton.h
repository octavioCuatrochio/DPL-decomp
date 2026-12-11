// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_TRAFFICLIGHT_AITRAFFICLIGHTSINGLETON_H
#define PROJECTS_DRIVER4_AI_TRAFFICLIGHT_AITRAFFICLIGHTSINGLETON_H

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	Stop = 0,
	Go = 1,
	PrepareToStop = 2,
	NumberOf = 3
};

struct AITrafficlightSingletonClass {
	AITrafficLightManager m_AITrafficLightManager;
	
	AITrafficlightSingletonClass& operator=();
	AITrafficlightSingletonClass();
	AITrafficlightSingletonClass();
	void step();
	Enum getTrafficlightState(uint32 indexCode);
	void GetTrafficJunctionLightIndicesFrom32(uint32 ui32IndexCode, uint16 &ui16JunctionIndex, uint16 &ui16LightIndex);
};

extern CSingleton<AITrafficlightSingletonClass,ESingletonType_Trafficlight_Singleton,ECageType_End> singleton_AITrafficlight;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

creator_function_return_type hamster::CHamsterObjectCreator<AITrafficlightSingletonClass, AITrafficlightSingletonClass>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Ai_Trafficlight_AITrafficlightSingleton.cpp9Kaaaa();

#endif // PROJECTS_DRIVER4_AI_TRAFFICLIGHT_AITRAFFICLIGHTSINGLETON_H
