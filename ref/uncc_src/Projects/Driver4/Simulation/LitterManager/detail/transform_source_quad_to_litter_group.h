// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_TRANSFORM_SOURCE_QUAD_TO_LITTER_GROUP_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_TRANSFORM_SOURCE_QUAD_TO_LITTER_GROUP_H

struct transform_source_quad_to_litter_group {
	transform_source_quad_to_litter_group& operator=();
	transform_source_quad_to_litter_group();
	transform_source_quad_to_litter_group();
	litter_group_type operator()(source_quad_type &quad_t);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_TRANSFORM_SOURCE_QUAD_TO_LITTER_GROUP_H
