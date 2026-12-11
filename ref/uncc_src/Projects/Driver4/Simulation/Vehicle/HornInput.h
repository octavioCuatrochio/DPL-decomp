// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_VEHICLE_HORNINPUT_H
#define PROJECTS_DRIVER4_SIMULATION_VEHICLE_HORNINPUT_H

extern bool horn_input::g_enabled;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void horn_input::Enable(bool enable);
bool horn_input::IsEnabled();

#endif // PROJECTS_DRIVER4_SIMULATION_VEHICLE_HORNINPUT_H
