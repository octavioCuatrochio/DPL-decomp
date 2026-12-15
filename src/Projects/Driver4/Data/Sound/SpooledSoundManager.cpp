// STATUS: PORTED (ctor: operator new size is the PC sizeof)
// bucket: auto   PS2 file: Projects/Driver4/Data/Sound/SpooledSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Sound/SpooledSoundManager.cpp
#include "dpl.h"
#include <new>

static SpoolableResourceManager *ResourceManager() {
	return (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
}

static CInGameSubtitles *InGameSubtitles() {
	return (CInGameSubtitles *)_7hamster_g_aSingletons[ESingletonType_InGameSubtitles];
}

// Show the subtitle of `sample` from a loaded module (inlined twice on PS2).
static bool ShowModuleSubtitle(SpooledSoundManager &manager, SpooledSoundModule *&slot, int sample) {
	struct SSubtitleEntry *entry = &slot->m_pSubtitles->entries[sample];
	if (entry->offsetSBN == 0 || entry->offsetTXT == 0) {
		return false;
	}
	manager.DeactivateSubtitle(manager.m_iSubtitleBank, manager.m_iSubtitleSample);
	SpooledSoundModule *module = slot;
	void *pSBN = module->MakePointer(module->m_pSubtitles->entries[sample].offsetSBN);
	void *pTXT = module->MakePointer(module->m_pSubtitles->entries[sample].offsetTXT);
	if (pSBN == nullptr || pTXT == nullptr) {
		return false;
	}
	return InGameSubtitles()->ActivateFromMemory(pSBN, pTXT);
}

// 0x164838 SpooledSoundManager::SpooledSoundManager
SpooledSoundManager::SpooledSoundManager(int unused0) {
	// unused0 is the compiler's "in charge" flag: it sets up the virtual CChunkDataReceiver base.
	// asm: the virtual base is set up when __in_chrg ($5) != 0; unused0 ($6) is never read. Built most-derived only (PC callers and the PS2 ones): always in charge.
	_vb9619 = static_cast<CChunkDataReceiver *>(this);
	_vb9619->m_nChunkID = 0x42534753;
	m_position.m_Vector.v[1] = 0.0f;
	m_position.m_Vector.v[0] = 0.0f;
	// PS2: operator new(0x1c, __FILE__, line) then the constructor (PC: sizeof of the PC class)
	for (int i = 0; i < 3; i++) {
		void *mem = operator_new(sizeof(SpooledMissionSoundModule), const_cast<char *>("z:/Projects/Driver4/Data/Sound/SpooledSoundManager.cpp"), 0x29);
		m_piMissionModules[i] = new (mem) SpooledMissionSoundModule();
	}
	for (int i = 0; i < 1; i++) {
		void *mem = operator_new(sizeof(SpooledSpeechSoundModule), const_cast<char *>("z:/Projects/Driver4/Data/Sound/SpooledSoundManager.cpp"), 0x2e);
		m_piSpeechModules[i] = new (mem) SpooledSpeechSoundModule();
	}
	m_uRequestedBankID = 0xffff;
	m_piActiveModule = nullptr;
	m_bRequestInProgress = false;
	m_bUnregisterOnCompletion = false;
	m_bMissionBank = false;
	m_iMissionTimeout = 0;
}

// 0x164950 SpooledSoundManager::~SpooledSoundManager
SpooledSoundManager::~SpooledSoundManager() {
	m_piActiveModule = nullptr;
	for (int i = 0; i < 3; i++) {
		if (m_piMissionModules[i] != nullptr) {
			delete m_piMissionModules[i];
		}
	}
	for (int i = 0; i < 1; i++) {
		if (m_piSpeechModules[i] != nullptr) {
			delete m_piSpeechModules[i];
		}
	}
}

// 0x164a40 SpooledSoundManager::RegisterMissionBank
bool SpooledSoundManager::RegisterMissionBank(int bankID, MAv2ref position) {
	if ((uint32)bankID >= 0x160) {
		return true;
	}
	if (m_bRequestInProgress) {
		if (m_uRequestedBankID == bankID) {
			m_bUnregisterOnCompletion = false;
			return true;
		}
		if (m_piActiveModule != nullptr) {
			return false;
		}
		if (ResourceManager()->IsEntityLoading(SpooledPackageType_Audio, m_uRequestedBankID)) {
			return false;
		}
		if (m_bMissionBank) {
			m_iMissionTimeout = m_iMissionTimeout + 1;
			if (m_iMissionTimeout >= 0xf0) {
				UnregisterBank(m_uRequestedBankID);
			}
			return false;
		}
		ResourceManager()->ReleaseEntity(SpooledPackageType_Audio, m_uRequestedBankID, nullptr, ESpoolPriority_Preferred);
		m_bRequestInProgress = false;
		m_uRequestedBankID = 0xffff;
		m_bUnregisterOnCompletion = false;
		m_iMissionTimeout = 0;
	}
	if (ResourceManager()->IsEntityLoaded(SpooledPackageType_Audio, (SpooledEntryID)bankID)) {
		return true;
	}
	if (IsBankLoaded(bankID)) {
		Resurrect(bankID);
		return true;
	}
	m_uRequestedBankID = (uint16)bankID;
	m_bMissionBank = true;
	m_bRequestInProgress = true;
	m_bUnregisterOnCompletion = false;
	m_iMissionTimeout = 0;
	m_position = position;
	ResourceManager()->RequestEntity(SpooledPackageType_Audio, (SpooledEntryID)bankID, &m_position, ESpoolPriority_Required);
	return true;
}

// 0x164bb8 SpooledSoundManager::RegisterBank
bool SpooledSoundManager::RegisterBank(int bankID) {
	if ((uint32)bankID >= 0x160) {
		return false;
	}
	if (m_bRequestInProgress) {
		if (m_uRequestedBankID == bankID) {
			m_bUnregisterOnCompletion = false;
			return true;
		}
		if (m_bMissionBank) {
			m_iMissionTimeout = m_iMissionTimeout + 1;
			if (m_iMissionTimeout >= 0xf0) {
				UnregisterBank(m_uRequestedBankID);
			}
		}
		return false;
	}
	if (ResourceManager()->IsEntityLoaded(SpooledPackageType_Audio, (SpooledEntryID)bankID)) {
		return true;
	}
	if (IsBankLoaded(bankID)) {
		Resurrect(bankID);
		return true;
	}
	m_uRequestedBankID = (uint16)bankID;
	m_bRequestInProgress = true;
	m_iMissionTimeout = 0;
	m_bUnregisterOnCompletion = false;
	m_bMissionBank = false;
	ResourceManager()->RequestEntity(SpooledPackageType_Audio, (SpooledEntryID)bankID, nullptr, ESpoolPriority_Preferred);
	return true;
}

// 0x164cd0 SpooledSoundManager::UnregisterBank
void SpooledSoundManager::UnregisterBank(int bankID) {
	if (!m_bRequestInProgress || m_uRequestedBankID != bankID) {
		for (int i = 0; i < 3; i++) {
			if (m_piMissionModules[i]->GetBank() == bankID) {
				m_piMissionModules[i]->UnRegisterData();
				return;
			}
		}
		for (int i = 0; i < 1; i++) {
			if (m_piSpeechModules[i]->GetBank() == bankID) {
				m_piSpeechModules[i]->UnRegisterData();
				return;
			}
		}
		return;
	}
	if (m_piActiveModule != nullptr ||
	    ResourceManager()->IsEntityLoading(SpooledPackageType_Audio, (SpooledEntryID)bankID)) {
		m_bUnregisterOnCompletion = true;
		return;
	}
	if (!m_bMissionBank) {
		ResourceManager()->ReleaseEntity(SpooledPackageType_Audio, m_uRequestedBankID, nullptr, ESpoolPriority_Preferred);
	} else {
		ResourceManager()->ReleaseEntity(SpooledPackageType_Audio, m_uRequestedBankID, &m_position, ESpoolPriority_Required);
	}
	m_iMissionTimeout = 0;
	m_uRequestedBankID = 0xffff;
	m_bRequestInProgress = false;
	m_bUnregisterOnCompletion = false;
}

// 0x164e60 SpooledSoundManager::IsBankLoaded
bool SpooledSoundManager::IsBankLoaded(int bankID) {
	if (m_piActiveModule != nullptr && m_piActiveModule->GetBank() == bankID) {
		return false;
	}
	for (int i = 0; i < 3; i++) {
		if (m_piMissionModules[i]->GetBank() == bankID) {
			return true;
		}
	}
	for (int i = 0; i < 1; i++) {
		if (m_piSpeechModules[i]->GetBank() == bankID) {
			return true;
		}
	}
	return false;
}

// 0x164f50 SpooledSoundManager::ActivateSubtitle
bool SpooledSoundManager::ActivateSubtitle(int bankID, int sample) {
	for (int i = 0; i < 3; i++) {
		if (m_piMissionModules[i]->GetBank() == bankID) {
			SpooledSoundModule *module = m_piMissionModules[i];
			if (!ShowModuleSubtitle(*this, module, sample)) {
				return false;
			}
			m_iSubtitleSample = sample;
			m_iSubtitleBank = bankID;
			return true;
		}
	}
	for (int i = 0; i < 1; i++) {
		if (m_piSpeechModules[i]->GetBank() == bankID) {
			SpooledSoundModule *module = m_piSpeechModules[i];
			if (!ShowModuleSubtitle(*this, module, sample)) {
				return false;
			}
			m_iSubtitleSample = sample;
			m_iSubtitleBank = bankID;
			return true;
		}
	}
	return false;
}

// 0x165190 SpooledSoundManager::DeactivateSubtitle
void SpooledSoundManager::DeactivateSubtitle(int bankID, int sample) {
	if (m_iSubtitleBank < 0 || m_iSubtitleSample < 0 || m_iSubtitleBank != bankID || m_iSubtitleSample != sample) {
		return;
	}
	bool found = false;
	for (int i = 0; i < 3 && !found; i++) {
		found = m_piMissionModules[i]->GetBank() == bankID;
	}
	for (int i = 0; i < 1 && !found; i++) {
		found = m_piSpeechModules[i]->GetBank() == bankID;
	}
	if (found) {
		InGameSubtitles()->Deactivate();
		m_iSubtitleSample = -1;
		m_iSubtitleBank = -1;
	}
}

// 0x1652a8 SpooledSoundManager::AreYouDoneYet
bool SpooledSoundManager::AreYouDoneYet() {
	if (m_piActiveModule == nullptr) {
		return true;
	}
	if (!m_piActiveModule->AreYouDoneYet()) {
		return false;
	}
	if (m_bUnregisterOnCompletion) {
		m_piActiveModule->UnRegisterData();
	}
	if (m_bMissionBank) {
		ResourceManager()->ReleaseEntity(SpooledPackageType_Audio, m_uRequestedBankID, &m_position, ESpoolPriority_Required);
	}
	m_iMissionTimeout = 0;
	m_uRequestedBankID = 0xffff;
	m_piActiveModule = nullptr;
	m_bRequestInProgress = false;
	m_bUnregisterOnCompletion = false;
	m_bMissionBank = false;
	return true;
}

// 0x165398 SpooledSoundManager::RegisterData
void SpooledSoundManager::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	uint32_t magic = *(uint32_t *)pFileChunker->GetChunkData(nChunk);
	if (magic == 0x3231534d) {
		m_piActiveModule = FindMissionModule();
	} else if (magic == 0x32315353) {
		m_piActiveModule = FindSpeechModule();
	} else {
		m_piActiveModule = nullptr;
	}
	if (m_piActiveModule == nullptr) {
		m_iMissionTimeout = 0;
		m_uRequestedBankID = 0xffff;
	} else {
		if (m_piActiveModule->RegisterData(pFileChunker, nChunk)) {
			return;
		}
		m_iMissionTimeout = 0;
		m_uRequestedBankID = 0xffff;
		m_piActiveModule = nullptr;
	}
	m_bRequestInProgress = false;
	m_bUnregisterOnCompletion = false;
}

// 0x165478 SpooledSoundManager::UnRegisterData
void SpooledSoundManager::UnRegisterData() {
	// empty in original
}

// 0x165480 SpooledSoundManager::Resurrect
void SpooledSoundManager::Resurrect(int bankID) {
	for (int i = 0; i < 3; i++) {
		if (m_piMissionModules[i]->GetBank() == bankID) {
			m_piMissionModules[i]->m_bRegistered = true;
			return;
		}
	}
	for (int i = 0; i < 1; i++) {
		if (m_piSpeechModules[i]->GetBank() == bankID) {
			m_piSpeechModules[i]->m_bRegistered = true;
			return;
		}
	}
}

// 0x165550 SpooledSoundManager::FindMissionModule
struct SpooledSoundModule *SpooledSoundManager::FindMissionModule() {
	for (int i = 0; i < 3; i++) {
		if (!m_piMissionModules[i]->m_bRegistered) {
			DeactivateSubtitle(m_piMissionModules[i]);
			m_piMissionModules[i]->ReallyUnregisterData();
			return m_piMissionModules[i];
		}
	}
	return nullptr;
}

// 0x1655b0 SpooledSoundManager::FindSpeechModule
struct SpooledSoundModule *SpooledSoundManager::FindSpeechModule() {
	for (int i = 0; i < 1; i++) {
		if (!m_piSpeechModules[i]->m_bRegistered) {
			DeactivateSubtitle(m_piSpeechModules[i]);
			m_piSpeechModules[i]->ReallyUnregisterData();
			return m_piSpeechModules[i];
		}
	}
	m_piSpeechModules[0]->UnRegisterData();
	DeactivateSubtitle(m_piSpeechModules[0]);
	m_piSpeechModules[0]->ReallyUnregisterData();
	return m_piSpeechModules[0];
}

// 0x165648 SpooledSoundManager::DeactivateSubtitle
void SpooledSoundManager::DeactivateSubtitle(struct SpooledSoundModule *pModule) {
	if (m_iSubtitleBank >= 0 && m_iSubtitleSample >= 0 && pModule != nullptr &&
	    pModule->GetBank() == m_iSubtitleBank) {
		InGameSubtitles()->Deactivate();
		m_iSubtitleSample = -1;
		m_iSubtitleBank = -1;
	}
}
