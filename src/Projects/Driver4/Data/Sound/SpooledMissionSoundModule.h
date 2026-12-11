// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Sound/SpooledMissionSoundModule.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Sound/SpooledMissionSoundModule.h
#include "dpl.h"

// 0x39bb48 SpooledMissionSoundModule::UnRegisterData
void SpooledMissionSoundModule::UnRegisterData() {
	this->m_bRegistered = false;
}

// 0x39bb50 SpooledMissionSoundModule::GetBank
int SpooledMissionSoundModule::GetBank() {
	return this->m_bankID;
}
