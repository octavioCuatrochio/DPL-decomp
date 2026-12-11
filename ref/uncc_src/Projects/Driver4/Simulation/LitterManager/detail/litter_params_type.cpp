// STATUS: NOT STARTED

#include "litter_params_type.h"

litter_params_type litter_manager::g_litter_params[2] = {
	/* [0] = */ {
		/* .litter_offset = */ 0.11f,
		/* .terminal_vel_up = */ 1.f,
		/* .terminal_vel_down = */ 1.f,
		/* .terminal_vel_horz = */ 1.f,
		/* .air_resistance = */ 0.999f,
		/* .ground_resistance = */ 0.975f,
		/* .initial_speed = */ 0.005f,
		/* .initial_y = */ 0.005f,
		/* .radial_scale = */ 0.05f,
		/* .max_spin_angle = */ 0.05f,
		/* .min_dist_effect = */ 1.f,
		/* .max_car_speed = */ 35.f,
		/* .bounce = */ 0.5f,
		/* .settle_speed = */ 0.01f,
		/* .big_bounce_freq = */ 0.15f,
		/* .big_bounce_scale = */ 0.25f,
		/* .reset_axis = */ 0
	},
	/* [1] = */ {
		/* .litter_offset = */ 0.1f,
		/* .terminal_vel_up = */ 0.06f,
		/* .terminal_vel_down = */ 0.02f,
		/* .terminal_vel_horz = */ 0.02f,
		/* .air_resistance = */ 0.999f,
		/* .ground_resistance = */ 0.7f,
		/* .initial_speed = */ 0.01f,
		/* .initial_y = */ 0.005f,
		/* .radial_scale = */ 0.15f,
		/* .max_spin_angle = */ 0.05f,
		/* .min_dist_effect = */ 1.f,
		/* .max_car_speed = */ 35.f,
		/* .bounce = */ 0.f,
		/* .settle_speed = */ 0.02f,
		/* .big_bounce_freq = */ 0.f,
		/* .big_bounce_scale = */ 0.f,
		/* .reset_axis = */ 1
	}
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
