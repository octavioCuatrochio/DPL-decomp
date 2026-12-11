// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_COLLECT_ROAD_QUADS_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_COLLECT_ROAD_QUADS_H

struct collect_road_quads {
	MAv2 m_spool_centre;
	float m_search_radius;
	source_quad_container &m_source_quads;
	
	collect_road_quads& operator=();
	collect_road_quads();
	collect_road_quads();
	void operator()(Class &road);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

pair<const AI::Road::NormalLane::Class *,const AI::Road::NormalLane::Class *> pair<AI::Road::NormalLane::Class *, AI::Road::NormalLane::Class *> ri::minmax_element<AI::Road::NormalLane::Class *, litter_manager::position_x_less_than>(Class *begin, Class *end, position_x_less_than pred);
pair<const AI::Road::ParkingLane::Class *,const AI::Road::ParkingLane::Class *> pair<AI::Road::ParkingLane::Class *, AI::Road::ParkingLane::Class *> ri::minmax_element<AI::Road::ParkingLane::Class *, litter_manager::position_x_less_than>(Class *begin, Class *end, position_x_less_than pred);
pair<const AI::Road::PavementLane::Class *,const AI::Road::PavementLane::Class *> pair<AI::Road::PavementLane::Class *, AI::Road::PavementLane::Class *> ri::minmax_element<AI::Road::PavementLane::Class *, litter_manager::position_x_less_than>(Class *begin, Class *end, position_x_less_than pred);
collect_spline_quads litter_manager::collect_spline_quads for_each<AI::Spline::Class *, litter_manager::collect_spline_quads>(Class *__first, Class *__last, collect_spline_quads __f);

#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_COLLECT_ROAD_QUADS_H
