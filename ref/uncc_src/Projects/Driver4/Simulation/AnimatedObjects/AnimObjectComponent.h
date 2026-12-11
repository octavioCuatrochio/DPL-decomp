// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMOBJECTCOMPONENT_H
#define PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMOBJECTCOMPONENT_H

struct Component {
	MAv3 m_displacement;
	float m_max_time;
	float m_time;
	float m_multiplier;
	EType m_type;
	EMotion m_motion;
	
	Component& operator=();
	Component();
	Component();
	void Reset();
	MAv3 Step(uint32_t steps_elapsed);
	MAv3 GetVelocity();
	float NormaliseTime();
	float GetNormalisedTime();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void _GLOBAL_$I$z__Projects_Driver4_Simulation_AnimatedObjects_AnimObjectComponent.cppjLaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMOBJECTCOMPONENT_H
