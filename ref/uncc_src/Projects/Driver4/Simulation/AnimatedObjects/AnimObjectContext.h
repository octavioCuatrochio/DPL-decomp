// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMOBJECTCONTEXT_H
#define PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMOBJECTCONTEXT_H

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	EState_NotInitialised = 0,
	EState_Play = 1,
	EState_Pause = 2
};

struct Context {
private:
	MAm4 m_anim_transform;
	Component m_trans;
	Component m_rot;
	EState m_state;
	bool m_inverted;
	
public:
	Context& operator=();
	Context();
	Context();
	void Initialise(AnimData &anim_data);
	void Step(uint32_t elapsed_steps);
	void SetAnimTime(float anim_time, EComponent component);
	void SetAnimSpeed();
	void SetInverted(bool invert);
	void Play();
	void Pause();
	EState GetState();
	MAm4ref GetAnimationOffset();
	float GetAnimTime();
	MAv4 GetVelocity();
	MAv4 GetAngularVelocity();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMOBJECTCONTEXT_H
