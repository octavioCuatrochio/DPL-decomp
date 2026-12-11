// STATUS: NOT STARTED

#include "SProfileSettings.h"

int8 NProfileSettings::SDefaultSettings::iTerritory = 0;
int8 NProfileSettings::SDefaultSettings::iTextLocale = 0;
int8 NProfileSettings::SDefaultSettings::iAudioLocale = 0;
int8 NProfileSettings::SDefaultSettings::iSoundMode = 1;
int8 NProfileSettings::SDefaultSettings::iDisplayMode = 0;
int8 NProfileSettings::SDefaultSettings::iDisplayOverscan = 0;
int8 NProfileSettings::SDefaultSettings::iDisplayAspect = 0;
bool NProfileSettings::SDefaultSettings::bVibration = true;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
SActions NProfileSettings::SDefaultSettings::sActionMaps;

void NProfileSettings::SDefaultSettings::Initialise() {}

SProfileSettings* NProfileSettings::SProfileSettings::SProfileSettings() {}

SMusic* NProfileSettings::SMusic::SMusic() {
	int offset;
	uint8 i;
	char fn[16];
}

SLocale* NProfileSettings::SLocale::SLocale() {}

SAudio* NProfileSettings::SAudio::SAudio() {}

SGameplay* NProfileSettings::SGameplay::SGameplay() {}

SController* NProfileSettings::SController::SController() {}

SDisplay* NProfileSettings::SDisplay::SDisplay() {}

SCamera* NProfileSettings::SCamera::SCamera() {}

SCheats* NProfileSettings::SCheats::SCheats() {
	int i;
}

void NProfileSettings::SGameSettings::UnlockVehicle(uint nVID) {
	int index;
	int value;
}

SGameSettings* NProfileSettings::SGameSettings::SGameSettings() {
	SGameSettings *this;
}

SNetworkInfo* NProfileSettings::SNetworkInfo::SNetworkInfo() {}

SMiniGameInfo* NProfileSettings::SMiniGameInfo::SMiniGameInfo() {}
