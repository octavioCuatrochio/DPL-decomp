// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_TRANSFORM_MOVING_LITTER_TO_STATIC_LITTER_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_TRANSFORM_MOVING_LITTER_TO_STATIC_LITTER_H

struct transform_moving_litter_to_static_litter {
	static_litter_type m_static;
	
	transform_moving_litter_to_static_litter& operator=();
	transform_moving_litter_to_static_litter();
	transform_moving_litter_to_static_litter();
	static_litter_type operator()(moving_litter_type &moving_litter);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_TRANSFORM_MOVING_LITTER_TO_STATIC_LITTER_H
