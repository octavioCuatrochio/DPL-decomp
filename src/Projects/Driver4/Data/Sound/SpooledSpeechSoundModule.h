// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Sound/SpooledSpeechSoundModule.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Sound/SpooledSpeechSoundModule.h
#include "dpl.h"

// 0x39bc50 SpooledSpeechSoundModule::UnRegisterData
void SpooledSpeechSoundModule::UnRegisterData() {
	m_bRegistered = false;
}

// 0x39bc58 SpooledSpeechSoundModule::GetBank
int SpooledSpeechSoundModule::GetBank() {
	return m_bankID;
}
