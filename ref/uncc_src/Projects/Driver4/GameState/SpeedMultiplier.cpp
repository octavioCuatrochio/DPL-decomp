// STATUS: NOT STARTED

#include "SpeedMultiplier.h"

float speed::g_camera_multiplier = 1.f;
float speed::g_speed_multiplier = 1.f;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

float speed::GetMasterSpeedMultiplier() {}

void speed::SetCameraSpeedMultiplier(float speed_multiplier) {}

void speed::SetMasterSpeedMultiplier(float speed_multiplier) {}
