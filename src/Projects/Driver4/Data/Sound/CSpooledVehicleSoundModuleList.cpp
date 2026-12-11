// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Sound/CSpooledVehicleSoundModuleList.cpp
#include "dpl.h"

// 0x1642b8 CSpooledVehicleSoundModuleList::RemoveModule
void CSpooledVehicleSoundModuleList::RemoveModule(struct CSpooledVehicleSoundModule *pModule) {
	// find<> (0x39ba38) is a linear search; written inline here.
	size_t size = m_vModules.m_size;
	size_t i = 0;
	while (i < size && m_vModules.m_array[i] != pModule) i++;
	if (i != size) {
		for (size_t j = i; j + 1 < size; j++)
			m_vModules.m_array[j] = m_vModules.m_array[j + 1];
		m_vModules.m_size = m_vModules.m_size - 1;
	}
}

// 0x164380 CSpooledVehicleSoundModuleList::AddModule
void CSpooledVehicleSoundModuleList::AddModule(struct CSpooledVehicleSoundModule *pModule) {
	m_vModules.m_array[m_vModules.m_size] = pModule;
	m_vModules.m_size = m_vModules.m_size + 1;
}

// 0x1643a0 CSpooledVehicleSoundModuleList::FindModuleByBank
struct CSpooledVehicleSoundModule *CSpooledVehicleSoundModuleList::FindModuleByBank(struct CSpooledVehicleSoundModule *pIgnore, int bank, bool bScanAll) {
	for (size_t i = 0; i != m_vModules.m_size; i++) {
		CSpooledVehicleSoundModule *m = m_vModules.m_array[i];
		if (m == pIgnore) continue;
		if (m->GetBankID(bScanAll) == bank) return m;
	}
	return (struct CSpooledVehicleSoundModule *)0;
}
