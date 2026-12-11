// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_SINKING_CSINKINGVEHICLEHANDLING_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_SINKING_CSINKINGVEHICLEHANDLING_H

struct CSinkingVehicleHandling {
private:
	bool m_initialised;
	CAutoPtr<const IVehicleSpecification,int> m_piSpecification;
	PHobject *m_body;
	float m_springDecay[4];
	float m_depth[4];
	float m_maxdepth;
	
public:
	CSinkingVehicleHandling& operator=();
	CSinkingVehicleHandling();
	CSinkingVehicleHandling();
	CSinkingVehicleHandling(CSinkingVehicleHandling*, int, void);
	void Initialise(PHobject *body, CAutoPtr<const IVehicleSpecification,int> piSpecification);
	float Step(MAv3 &impulse, MAv3 &twist, bool doPoolWaterTest, int &wheelsInWaterCount);
	float Depth(eWheelIndex wi);
	float MaxDepth();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

bool IsInWater(MAv3 &waterPos, bool doPoolWaterTest, PHobject *ignore);
void CSinkingVehicleHandling::~CSinkingVehicleHandling(int __in_chrg);

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_SINKING_CSINKINGVEHICLEHANDLING_H
