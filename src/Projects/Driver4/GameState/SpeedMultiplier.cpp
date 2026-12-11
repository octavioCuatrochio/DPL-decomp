// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/GameState/SpeedMultiplier.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/SpeedMultiplier.cpp
#include "dpl.h"

// 0x17ef88 speed::GetMasterSpeedMultiplier
float speed__GetMasterSpeedMultiplier() {
	return _5speed_g_speed_multiplier;
}

// 0x17ef98 speed::SetCameraSpeedMultiplier
void speed__SetCameraSpeedMultiplier(float speed_multiplier) {
	_5speed_g_camera_multiplier = speed_multiplier;
	SetGameSpeedMultiplier(speed_multiplier * _5speed_g_speed_multiplier);
}

// 0x17efc8 speed::SetMasterSpeedMultiplier
void speed__SetMasterSpeedMultiplier(float speed_multiplier) {
	_5speed_g_speed_multiplier = speed_multiplier;
	SetGameSpeedMultiplier(_5speed_g_camera_multiplier * speed_multiplier);
}
