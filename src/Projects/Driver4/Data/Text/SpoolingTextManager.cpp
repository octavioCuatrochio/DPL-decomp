// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Text/SpoolingTextManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Text/SpoolingTextManager.cpp
#include "dpl.h"

// 0x165ac0 SpoolingTextManager::~SpoolingTextManager
SpoolingTextManager::~SpoolingTextManager() {
	// empty in original: only the inlined destructors of m_modules[6] (vtable resets), done by C++.
}

// 0x165b60 SpoolingTextManager::CreateModule
struct CAutoPtr_IChunkDataModule_int_ SpoolingTextManager::CreateModule() {
	struct CAutoPtr_IChunkDataModule_int_ result;
	result.m_pPointer = nullptr;
	for (int i = 0; i < 6; i++) {
		if (!m_modules[i].bInUse) {
			m_modules[i].bInUse = true;
			result.m_pPointer = &m_modules[i].module;
			break;
		}
	}
	return result;
}

// 0x165ba8 SpoolingTextManager::DeleteModule
void SpoolingTextManager::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &piModule) {
	for (int i = 0; i < 6; i++) {
		if (static_cast<struct IChunkDataModule *>(&m_modules[i].module) == piModule.m_pPointer) {
			m_modules[i].bInUse = false;
			return;
		}
	}
}

// 0x165be8 SpoolingTextManager::GetTextHandle
RI_HTEXT SpoolingTextManager::GetTextHandle(uint16 textID) {
	for (int i = 0; i < 6; i++) {
		if (m_modules[i].module.m_textID == textID) {
			return m_modules[i].module.m_hText;
		}
	}
	return (RI_HTEXT)-1;
}
