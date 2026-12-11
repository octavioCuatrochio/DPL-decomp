// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LITTER_PARAMS_TYPE_H
#define PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LITTER_PARAMS_TYPE_H

struct litter_params_type {
	float litter_offset;
	float terminal_vel_up;
	float terminal_vel_down;
	float terminal_vel_horz;
	float air_resistance;
	float ground_resistance;
	float initial_speed;
	float initial_y;
	float radial_scale;
	float max_spin_angle;
	float min_dist_effect;
	float max_car_speed;
	float bounce;
	float settle_speed;
	float big_bounce_freq;
	float big_bounce_scale;
	int reset_axis;
};

extern litter_params_type litter_manager::g_litter_params[2];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SIMULATION_LITTERMANAGER_DETAIL_LITTER_PARAMS_TYPE_H
