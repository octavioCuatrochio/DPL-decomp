// STATUS: NOT STARTED

#include "collect_road_quads.h"

struct position_x_less_than {
};

struct pair<const AI::Road::NormalLane::Class *,const AI::Road::NormalLane::Class *> {
	Class *first;
	Class *second;
};

struct pair<const AI::Road::ParkingLane::Class *,const AI::Road::ParkingLane::Class *> {
	Class *first;
	Class *second;
};

struct pair<const AI::Road::PavementLane::Class *,const AI::Road::PavementLane::Class *> {
	Class *first;
	Class *second;
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void litter_manager::collect_road_quads::operator()(Class &road) {
	unsigned char num_lanes_with;
	unsigned char num_lanes_against;
	unsigned char num_parking_lanes;
	unsigned char num_pavement_lanes;
	int num_lanes;
	Class *spline_array_begin;
	Class *spline_array_end;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	MAv2ref spool_centre;
	float search_radius;
	source_quad_container &source_quads;
	float min_x;
	float max_x;
	float road_diameter;
	pair<const AI::Road::NormalLane::Class *,const AI::Road::NormalLane::Class *> lane_with_extents;
	pair<const AI::Road::NormalLane::Class *,const AI::Road::NormalLane::Class *> lane_against_extents;
	float &__b;
	float &__b;
	Class *parking_lane_array_start;
	pair<const AI::Road::ParkingLane::Class *,const AI::Road::ParkingLane::Class *> parking_lane_extents;
	float &__b;
	float &__b;
	MAv2ref spool_centre;
	float search_radius;
	source_quad_container &source_quads;
	float road_diameter;
	Class *pavement_lane_array_start;
	float pavement_offset;
	MAv2ref spool_centre;
	float search_radius;
	source_quad_container &source_quads;
	MAv2ref spool_centre;
	float search_radius;
	source_quad_container &source_quads;
	pair<const AI::Road::PavementLane::Class *,const AI::Road::PavementLane::Class *> pavement_lane_extents;
	float road_diameter;
	MAv2ref spool_centre;
	float search_radius;
	source_quad_container &source_quads;
	float road_diameter;
}

pair<const AI::Road::NormalLane::Class *,const AI::Road::NormalLane::Class *> pair<AI::Road::NormalLane::Class *, AI::Road::NormalLane::Class *> ri::minmax_element<AI::Road::NormalLane::Class *, litter_manager::position_x_less_than>(Class *begin, Class *end, position_x_less_than pred) {
	pair<const AI::Road::NormalLane::Class *,const AI::Road::NormalLane::Class *> result;
	Class &rhs;
	Class &lhs;
}

pair<const AI::Road::ParkingLane::Class *,const AI::Road::ParkingLane::Class *> pair<AI::Road::ParkingLane::Class *, AI::Road::ParkingLane::Class *> ri::minmax_element<AI::Road::ParkingLane::Class *, litter_manager::position_x_less_than>(Class *begin, Class *end, position_x_less_than pred) {
	pair<const AI::Road::ParkingLane::Class *,const AI::Road::ParkingLane::Class *> result;
	Class &rhs;
	Class &lhs;
}

pair<const AI::Road::PavementLane::Class *,const AI::Road::PavementLane::Class *> pair<AI::Road::PavementLane::Class *, AI::Road::PavementLane::Class *> ri::minmax_element<AI::Road::PavementLane::Class *, litter_manager::position_x_less_than>(Class *begin, Class *end, position_x_less_than pred) {
	pair<const AI::Road::PavementLane::Class *,const AI::Road::PavementLane::Class *> result;
	Class &rhs;
	Class &lhs;
}

collect_spline_quads litter_manager::collect_spline_quads for_each<AI::Spline::Class *, litter_manager::collect_spline_quads>(Class *__first, Class *__last, collect_spline_quads __f) {}
