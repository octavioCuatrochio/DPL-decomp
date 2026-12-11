// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_TRANSFORM_STATIC_LITTER_TO_MOVING_LITTER_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_TRANSFORM_STATIC_LITTER_TO_MOVING_LITTER_H

struct transform_static_litter_to_moving_litter {
	moving_litter_type m_moving;
	
	transform_static_litter_to_moving_litter& operator=();
	transform_static_litter_to_moving_litter();
	transform_static_litter_to_moving_litter();
	moving_litter_type operator()(static_litter_type &static_litter);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_TRANSFORM_STATIC_LITTER_TO_MOVING_LITTER_H
