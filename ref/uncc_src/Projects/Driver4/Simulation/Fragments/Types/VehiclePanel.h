// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_VEHICLEPANEL_H
#define PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_VEHICLEPANEL_H

struct VehiclePanel : Physical {
private:
	SColour32 m_rgba_colour;
	unsigned int m_substance;
	bool m_morphable;
	float m_zone1;
	float m_zone2;
	
public:
	VehiclePanel& operator=();
	VehiclePanel();
	VehiclePanel();
	VehiclePanel(VehiclePanel*, int, void);
	bool Create(SCreateVehiclePanel1 &create_parameters);
	void Draw(SDrawHelper &draw_helper, float step_fraction);
	bool UsesContainer();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

MAm4 maSimpleBlend(MAm4ref from, MAm4ref to, float fraction);

#endif // PROJECTS_DRIVER4_SIMULATION_FRAGMENTS_TYPES_VEHICLEPANEL_H
