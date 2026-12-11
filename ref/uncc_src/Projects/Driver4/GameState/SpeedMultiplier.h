// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_SPEEDMULTIPLIER_H
#define PROJECTS_DRIVER4_GAMESTATE_SPEEDMULTIPLIER_H

extern float speed::g_camera_multiplier;
extern float speed::g_speed_multiplier;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

float speed::GetMasterSpeedMultiplier();
void speed::SetCameraSpeedMultiplier(float speed_multiplier);
void speed::SetMasterSpeedMultiplier(float speed_multiplier);

#endif // PROJECTS_DRIVER4_GAMESTATE_SPEEDMULTIPLIER_H
