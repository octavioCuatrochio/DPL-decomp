// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/PermanentSoundBankTable.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/PermanentSoundBankTable.cpp
#include "dpl.h"

// 0x1a6330 CLifePermanentSoundBankTable::~CLifePermanentSoundBankTable
CLifePermanentSoundBankTable::~CLifePermanentSoundBankTable() {
	struct CSoundSystem *soundSystem = (struct CSoundSystem *)_7hamster_g_aSingletons[0x1b];
	for (size_t i = 0; i < this->m_vBanks.m_size; ++i) {
		int bankID;
		memcpy(&bankID, &this->m_vBanks.m_array[i], sizeof(bankID));
		soundSystem->UnloadBank(bankID);
	}
}

// 0x1a63c8 CLifePermanentSoundBankTable::Initialise
void CLifePermanentSoundBankTable::Initialise(void *pData, unsigned int unused1) {
	struct CSoundSystem *soundSystem = (struct CSoundSystem *)_7hamster_g_aSingletons[0x1b];
	int count = *(int *)pData;
	int *pBank = (int *)((char *)pData + 4);
	if (count != 0) {
		if (count > 0) {
			int bankID = *pBank;
			while (true) {
				pBank = pBank + 1;
				bool loaded = soundSystem->LoadBank(bankID);
				count = count - 1;
				if (loaded) {
					memcpy(&this->m_vBanks.m_array[this->m_vBanks.m_size], &bankID, sizeof(bankID));
					this->m_vBanks.m_size = this->m_vBanks.m_size + 1;
				}
				if (count == 0) {
					break;
				}
				bankID = *pBank;
			}
		}
		soundSystem->FlushCache();
	}
}
