// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Settings/CProfileSettings.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Settings/CProfileSettings.h
#include "dpl.h"

// default state of every garage slot
static void resetGarage(SGarage &garage) {
	for (int i = 0; i < 128; ++i) {
		garage.vehicles[i].version = 2;
		garage.vehicles[i].make_ID = 0xc9;
		garage.vehicles[i].felony = 0.0f;
		garage.vehicles[i].mod_state.Reset();
	}
}

// 0x3acdc0 CProfileSettings::CProfileSettings
CProfileSettings::CProfileSettings() {
	resetGarage(m_vedit.sGarage);
	resetGarage(m_backupVEdit.sGarage);
}

// 0x3acec0 CProfileSettings::~CProfileSettings
CProfileSettings::~CProfileSettings() {
	// empty in original: only resets the vtable pointer; delete is done by C++.
}
