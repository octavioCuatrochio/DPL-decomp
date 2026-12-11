// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Sound/CSpooledVehicleSoundModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Sound/CSpooledVehicleSoundModule.cpp
#include "dpl.h"

// 0x163f68 CSpooledVehicleSoundModule::RegisterData
void CSpooledVehicleSoundModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	// Chunk header: magic "VS11", offset of the sound spec, offset of the sound bank (0 = none).
	uint32_t *pHeader = (uint32_t *)pFileChunker->GetChunkData(nChunk);
	if (pHeader[0] != 0x31315356) {
		return;
	}
	m_pVSS = pHeader[1] != 0 ? (struct SVehicleSoundSpec *)((char *)pHeader + pHeader[1]) : nullptr;
	m_pSBK = pHeader[2] != 0 ? (struct SNDBankHeader *)((char *)pHeader + pHeader[2]) : nullptr;
	if (m_pVSS != nullptr) {
		((CVehicleSoundSpecManager *)_7hamster_g_aSingletons[ESingletonType_VehicleSoundSpecManager])->RegisterVehicleSoundSpec(m_pVSS);
	}
	if (m_pSBK != nullptr) {
		struct CSpooledVehicleSoundModule *pOther = g_CSpooledVehicleSoundModuleList.FindModuleByBank(this, m_pSBK->bankID, false);
		if (pOther != nullptr) {
			m_addr = pOther->SwapAddress(m_addr, true);
			m_bSwapped = false;
		}
		bool loading = ((CSoundSystem *)_7hamster_g_aSingletons[ESingletonType_SoundSystem])->LoadBankFromMemory(
		    m_addr, m_pSBK->bankID, m_pSBK, m_pSBK->dataOffset + m_pSBK->dataSize);
		m_bDone = !loading;
	}
}

// 0x164068 CSpooledVehicleSoundModule::UnRegisterData
void CSpooledVehicleSoundModule::UnRegisterData() {
	if (m_pSBK != nullptr) {
		if (!m_bSwapped) {
			struct CSpooledVehicleSoundModule *pOther = g_CSpooledVehicleSoundModuleList.FindModuleByBank(this, m_pSBK->bankID, true);
			if (pOther != nullptr) {
				m_addr = pOther->SwapAddress(m_addr, false);
				m_bSwapped = true;
			}
		}
		((CSoundSystem *)_7hamster_g_aSingletons[ESingletonType_SoundSystem])->UnloadBankFromMemory(m_pSBK->bankID);
		m_pSBK = nullptr;
	}
	if (m_pVSS != nullptr) {
		((CVehicleSoundSpecManager *)_7hamster_g_aSingletons[ESingletonType_VehicleSoundSpecManager])->UnregisterVehicleSoundSpec(m_pVSS);
		m_pVSS = nullptr;
	}
	m_bSwapped = false;
	m_bDone = true;
}

// 0x164158 CSpooledVehicleSoundModule::~CSpooledVehicleSoundModule
CSpooledVehicleSoundModule::~CSpooledVehicleSoundModule() {
	g_CSpooledVehicleSoundModuleList.RemoveModule(this);
	((CSoundSystem *)_7hamster_g_aSingletons[ESingletonType_SoundSystem])->ReleaseSoundMemory(m_addr);
}

// 0x1641d0 CSpooledVehicleSoundModule::RegisterData
void CSpooledVehicleSoundModule::RegisterData(unsigned int unused0, struct CFileChunker *pFileChunker, uint32 nChunk) {
	RegisterData(pFileChunker, nChunk);
}

// 0x164200 CSpooledVehicleSoundModule::AreYouDoneYet
bool CSpooledVehicleSoundModule::AreYouDoneYet() {
	if (!m_bDone) {
		m_bDone = ((CSoundSystem *)_7hamster_g_aSingletons[ESingletonType_SoundSystem])->IsBankLoadedFromMemoryYet(m_pSBK->bankID);
	}
	return m_bDone;
}

// 0x164248 CSpooledVehicleSoundModule::GetBankID
int CSpooledVehicleSoundModule::GetBankID(bool bScanAll) {
	if (m_pSBK != nullptr && (bScanAll || !m_bSwapped)) {
		return m_pSBK->bankID;
	}
	return -1;
}

// 0x164278 CSpooledVehicleSoundModule::SwapAddress
int CSpooledVehicleSoundModule::SwapAddress(int address, bool bSetSwappedTo) {
	int old = m_addr;
	m_bSwapped = bSetSwappedTo;
	m_addr = address;
	return old;
}

// 0x164288 CSpooledVehicleSoundModule::GetChunkID
uint32 CSpooledVehicleSoundModule::GetChunkID() {
	return 0x4b425353;
}
