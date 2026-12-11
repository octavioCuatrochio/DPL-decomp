// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Sound/SpooledSpeechSoundModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Sound/SpooledSpeechSoundModule.cpp
#include "dpl.h"
#include <string.h>

// 0x1656e0 SpooledSpeechSoundModule::RegisterData
bool SpooledSpeechSoundModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	int *chunk = (int *)pFileChunker->GetChunkData(nChunk);
	if (chunk[0] == 0x32315353) {
		int *pData = (int *)0;
		if (chunk[2] != 0) {
			pData = (int *)((char *)chunk + chunk[2]);
		}
		if (pData != (int *)0) {
			this->m_bankID = pData[0];
			if (((struct CSoundSystem *)_7hamster_g_aSingletons[0x1b])->LoadBankFromMemory(this->m_addr, pData[0], pData, (uint)(pData[2] + pData[3]))) {
				uint64_t *src = (chunk[4] == 0) ? (uint64_t *)0 : (uint64_t *)((char *)chunk + chunk[4]);
				if (src == (uint64_t *)0) {
					memset(this->m_pSubtitles, 0, 0x1000);
				} else {
					uint64_t *dst = (uint64_t *)this->m_pSubtitles;
					for (int i = 0; i < 0x200; i++) {
						dst[i] = src[i];
					}
				}
				this->m_bDone = false;
				this->m_bRegistered = true;
				return true;
			}
		}
	}
	this->m_bankID = -1;
	this->m_bDone = true;
	this->m_bRegistered = false;
	return false;
}

// 0x165860 SpooledSpeechSoundModule::SpooledSpeechSoundModule
SpooledSpeechSoundModule::SpooledSpeechSoundModule() {
	this->m_pSubtitles = (struct SSubtitleHeader *)malloc_dbg(0x1000, (char *)"z:/Projects/Driver4/Data/Sound/SpooledSoundModule.h", 0xe);
	this->m_addr = (int)((struct CSoundSystem *)_7hamster_g_aSingletons[0x1b])->AllocateSoundMemory(0x15000);
	this->m_bDone = true;
	this->m_bankID = -1;
	this->m_bRegistered = false;
}

// 0x1658e0 SpooledSpeechSoundModule::~SpooledSpeechSoundModule
SpooledSpeechSoundModule::~SpooledSpeechSoundModule() {
	this->m_bRegistered = false;
	this->ReallyUnregisterData();
	((struct CSoundSystem *)_7hamster_g_aSingletons[0x1b])->ReleaseSoundMemory(this->m_addr);
	// The remaining base ~SpooledSoundModule (vtable reset + free_dbg(m_pSubtitles)) and the
	// conditional delete(this) are emitted by C++.
}

// 0x165958 SpooledSpeechSoundModule::ReallyUnregisterData
void SpooledSpeechSoundModule::ReallyUnregisterData() {
	if (this->m_bankID != -1) {
		((struct CSoundSystem *)_7hamster_g_aSingletons[0x1b])->UnloadBankFromMemory(this->m_bankID);
		this->m_bankID = -1;
	}
	this->m_bDone = true;
}

// 0x1659a8 SpooledSpeechSoundModule::AreYouDoneYet
bool SpooledSpeechSoundModule::AreYouDoneYet() {
	bool done = this->m_bDone;
	if (!done) {
		this->m_bDone = ((struct CSoundSystem *)_7hamster_g_aSingletons[0x1b])->IsBankLoadedFromMemoryYet(this->m_bankID);
		done = this->m_bDone;
	}
	return done;
}
