// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_FLASH_H
#define PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_FLASH_H

enum StepResult {
	Active = 0,
	Inactive = 1
};

struct Flash {
private:
	MAm4 m_instance_to_world;
	PI_MODEL_HANDLE m_model_handle;
	bool m_bFirstPerson;
	float m_fAlpha;
	float m_fAlphaLast;
	
public:
	Flash& operator=();
	Flash();
	Flash();
	bool Create(SCreateFlash &create_parameters);
	void Delete();
	void Draw(SDrawHelper &draw_helper, float fStepFraction);
	bool UsesContainer();
	StepResult Step();
	static float CalculateStepFraction(/* parameters unknown */);
	static bool CanUseThisContainer(/* parameters unknown */);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Fragments_Types_Flash.cpp0Kaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_FLASH_H
