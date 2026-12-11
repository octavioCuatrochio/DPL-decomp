// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Sound/SpooledSoundModule.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Sound/SpooledSoundModule.h
#include "dpl.h"

// 0x39bb60 SpooledSoundModule::~SpooledSoundModule
SpooledSoundModule::~SpooledSoundModule() {
	free_dbg(this->m_pSubtitles);
	// vtable reset + conditional delete(this) are emitted by C++.
}

// 0x39bbb8 SpooledSoundModule::RegisterData
bool SpooledSoundModule::RegisterData(struct CFileChunker *unused0, unsigned int unused1) {
	return false;
}

// 0x39bbc0 SpooledSoundModule::UnRegisterData
void SpooledSoundModule::UnRegisterData() {
	// empty in original
}

// 0x39bbc8 SpooledSoundModule::AreYouDoneYet
bool SpooledSoundModule::AreYouDoneYet() {
	return true;
}

// 0x39bbd0 SpooledSoundModule::GetBank
int SpooledSoundModule::GetBank() {
	return -1;
}

// 0x39bbd8 SpooledSoundModule::MakePointer
void *SpooledSoundModule::MakePointer(uint32 offset) {
	if (this->m_pSubtitles == (struct SSubtitleHeader *)0 || offset == 0) {
		return (void *)0;
	}
	return (char *)this->m_pSubtitles + offset;
}
