// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Settings/SVEditSettings.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Settings/SVEditSettings.cpp
#include "dpl.h"

// 0x200420 NVEditSettings::SVEditSettings::Initialise
void NVEditSettings__SVEditSettings::Initialise() {
	crc = 0;
	for (int i = 0; i < 128; ++i) {
		sGarage.vehicles[i].version = 2;
		sGarage.vehicles[i].make_ID = 0xc9;
		sGarage.vehicles[i].felony = 0.0f;
		sGarage.vehicles[i].mod_state.Reset();
	}
}
