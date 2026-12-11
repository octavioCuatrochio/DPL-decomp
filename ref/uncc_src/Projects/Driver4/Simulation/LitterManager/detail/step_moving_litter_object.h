// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_STEP_MOVING_LITTER_OBJECT_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_STEP_MOVING_LITTER_OBJECT_H

struct step_moving_litter_object {
	step_moving_litter_object& operator=();
	step_moving_litter_object();
	step_moving_litter_object();
	void operator()(moving_litter_type &litter);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_STEP_MOVING_LITTER_OBJECT_H
