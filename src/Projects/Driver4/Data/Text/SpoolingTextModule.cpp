// STATUS: PORTED untested: 0x165c60,0x165cb8 RegisterData (PS2 crashes on every random input: null chunk data / null text-manager singleton) - both reviewed twice against asm
// bucket: auto   PS2 file: Projects/Driver4/Data/Text/SpoolingTextModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Text/SpoolingTextModule.cpp
#include "dpl.h"

// 0x165c40 SpoolingTextModule::SpoolingTextModule
SpoolingTextModule::SpoolingTextModule() {
	this->m_hText = -1;
	this->m_textID = -1;
}

// 0x165c60 SpoolingTextModule::RegisterData
void SpoolingTextModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	uint16_t *chunk = (uint16_t *)pFileChunker->GetChunkData(nChunk);
	this->m_textID = (int)*chunk;
	this->m_hText = ((struct CTextManager *)_7hamster_g_aSingletons[0xb])->LoadTextFromMemory((UTF16 *)(chunk + 1));
}

// 0x165cb8 SpoolingTextModule::RegisterData
void SpoolingTextModule::RegisterData(unsigned int unused0, struct CFileChunker *pFileChunker, uint32 nChunk) {
	this->RegisterData(pFileChunker, nChunk);
}

// 0x165ce8 SpoolingTextModule::UnRegisterData
void SpoolingTextModule::UnRegisterData() {
	if (this->m_hText != -1) {
		((struct CTextManager *)_7hamster_g_aSingletons[0xb])->UnloadText(this->m_hText);
		this->m_hText = -1;
	}
	this->m_textID = -1;
}

// 0x165d40 SpoolingTextModule::AreYouDoneYet
bool SpoolingTextModule::AreYouDoneYet() {
	return true;
}
