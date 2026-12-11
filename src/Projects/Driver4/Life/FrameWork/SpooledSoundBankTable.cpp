// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/SpooledSoundBankTable.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/SpooledSoundBankTable.cpp
#include "dpl.h"

static SpooledSoundManager *SoundManager() {
	return (SpooledSoundManager *)_7hamster_g_aSingletons[ESingletonType_SpooledSoundManager];
}

// 0x1a68b8 CLifeSpooledSoundBankTable::~CLifeSpooledSoundBankTable
CLifeSpooledSoundBankTable::~CLifeSpooledSoundBankTable() {
	// empty in original
}

// 0x1a68e0 CLifeSpooledSoundBankTable::Initialise
void CLifeSpooledSoundBankTable::Initialise(void *pData, unsigned int unused1) {
	const int32 *data = (const int32 *)pData;
	if (data[0] == 0) {
		m_bRegistered = true;
		m_bank = -1;
		return;
	}
	int32 bank = data[1];
	m_bRegistered = false;
	m_bank = bank;
}

// 0x1a6910 CLifeSpooledSoundBankTable::Release
void CLifeSpooledSoundBankTable::Release() {
	if (m_bank != -1) {
		SoundManager()->UnregisterBank(m_bank);
		m_bank = -1;
	}
}

// 0x1a6958 CLifeSpooledSoundBankTable::RequestData
void CLifeSpooledSoundBankTable::RequestData(uint16 missionId) {
	if (m_bank >= 0) {
		SpoolableResourceManager *resources =
			(SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
		resources->GetEntityPosition(SpooledPackageType_Missions, missionId, m_position);
		m_bRegistered = SoundManager()->RegisterMissionBank(m_bank, m_position);
	}
}

// 0x1a69c0 CLifeSpooledSoundBankTable::AreYouDoneYet
bool CLifeSpooledSoundBankTable::AreYouDoneYet() {
	if (m_bank >= 0) {
		if (m_bRegistered) {
			return m_bRegistered;
		}
		m_bRegistered = SoundManager()->RegisterMissionBank(m_bank, m_position);
		return m_bRegistered;
	}
	return true;
}
