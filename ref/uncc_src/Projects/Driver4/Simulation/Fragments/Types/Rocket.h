// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_ROCKET_H
#define PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_ROCKET_H

struct Rocket {
private:
	MAm4 m_instance_to_world;
	MAv4 m_direction;
	PI_MODEL_HANDLE m_model_handle;
	float m_velocity;
	float m_acceleration;
	float m_max_velocity;
	float m_range;
	CAutoPtr<ICharacter,int> m_p_charIgnore;
	CAutoPtr<IVehicle,int> m_p_vehIgnore;
	PARTICLE_EFFECT_HANDLE m_smoke_trail;
	Handle m_light_handle;
	COneTimeSound m_cSound;
	
public:
	Rocket& operator=();
	Rocket();
	Rocket();
	Rocket(Rocket*, int, void);
	bool Create(SCreateRocket &create_parameters);
	void Delete();
	StepResult Step();
	void Draw(SDrawHelper &draw_helper, float step_fraction);
	bool IsResident();
	bool IsInRegion();
	bool UsesContainer();
	MAm4ref GetFragmentToWorld();
	MAv4 GetVelocity();
	static bool CanUseThisContainer(/* parameters unknown */);
	static float CalculateStepFraction(/* parameters unknown */);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Fragments_Types_Rocket.cppcyaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_ROCKET_H
