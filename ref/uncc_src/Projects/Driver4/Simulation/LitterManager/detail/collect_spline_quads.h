// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_COLLECT_SPLINE_QUADS_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_COLLECT_SPLINE_QUADS_H

struct collect_spline_quads {
private:
	MAv2 m_spool_centre;
	source_quad_container &m_source_quads;
	distribution_enum m_distribution;
	float m_road_diameter;
	float m_search_radius;
	
public:
	collect_spline_quads& operator=();
	collect_spline_quads();
	collect_spline_quads();
	void operator()(Class &spline);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_COLLECT_SPLINE_QUADS_H
