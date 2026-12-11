// STATUS: PORTED
// note (regression 2026-12-11): Initialise/AreYouDoneYet port crash = real fileOpen -> hamster::CreateObject calls an unregistered factory leaf() (null on PC in the test; see ActionMaps.cpp note)
// bucket: auto   PS2 file: Projects/Driver4/Simulation/Audio/VehicleSoundSpecManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/VehicleSoundSpecManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x223d10 CVehicleSoundSpecManager::~CVehicleSoundSpecManager
CVehicleSoundSpecManager::~CVehicleSoundSpecManager() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// int __in_chrg;
	// vtable stores have no PC equivalent; the deleting-destructor "delete this" is C++'s job
	if (this->m_pHeader != nullptr) {
		unsigned int i = 0;
		if (this->m_pVBList->nSampleBanks != 0) {
			do {
				((CSoundSystem *)_7hamster_g_aSingletons[0x1b])->UnloadBank((int)this->m_pVBList->sampleBanks[i]);
				i = i + 1;
			} while (i < (unsigned int)this->m_pVBList->nSampleBanks);
		}
		free_dbg(this->m_pHeader);
	}
}

// 0x223df0 CVehicleSoundSpecManager::Initialise
bool CVehicleSoundSpecManager::Initialise(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// int size;
	// struct CVehicleSoundSpecManager *pToCopy;
	// struct CVehicleSoundSpecManager *from;
	// struct CVehicleSoundSpecManager *p;
  RI_HFILE iHandle;
  unsigned int _size;
  SVehicleSoundHeader *lpData;
  ITask *ppIVar1;
  
  iHandle = fileOpen(szFilename,0);
  this->m_hFile = iHandle;
  if (iHandle != -1) {
    _size = fileSize(iHandle);
    lpData = (SVehicleSoundHeader *)(memalign_dbg(0x40,_size,(char *)"z:/Projects/Driver4/Simulation/Audio/VehicleSoundSpecManager.cpp",0x58));
    this->m_pHeader = lpData;
    if (lpData != (SVehicleSoundHeader *)0x0) {
      fileRead(this->m_hFile,lpData,_size);
      ppIVar1 = this;
      if (this == (CVehicleSoundSpecManager *)0x0) {
        ppIVar1 = (ITask *)0x0;
      }
      ((CTaskManager *)(_7hamster_g_aSingletons[9]))->AddTask(CAutoPtr_ITask_int_{(decltype(CAutoPtr_ITask_int_::m_pPointer))(ppIVar1)});
      return true;
    }
    fileClose(this->m_hFile);
    this->m_hFile = -1;
  }
  return false;
}

// 0x223eb0 CVehicleSoundSpecManager::UnregisterVehicleSoundSpec
void CVehicleSoundSpecManager::UnregisterVehicleSoundSpec(struct SVehicleSoundSpec *pSpec) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct SVehicleSoundSpec **from;
	// size_t size;
	// std::find inlined as a linear search over the used elements
	size_t size = this->m_vSoundSpecs.m_size;
	size_t index = 0;
	while (index < size && this->m_vSoundSpecs.m_array[index] != pSpec) {
		index = index + 1;
	}
	if (index != size) {
		for (size_t n = index; n + 1 < size; n++) {
			this->m_vSoundSpecs.m_array[n] = this->m_vSoundSpecs.m_array[n + 1];
		}
		this->m_vSoundSpecs.m_size = this->m_vSoundSpecs.m_size - 1;
	}
}

// 0x223f70 CVehicleSoundSpecManager::AreYouDoneYet
bool CVehicleSoundSpecManager::AreYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	if (fileIsBusy(this->m_hFile)) {
		return false;
	}
	fileClose(this->m_hFile);
	SVehicleSoundHeader *p = this->m_pHeader;
	this->m_hFile = -1;
	if (p->headerID == 0x30314256) {
		this->m_pVSSpec = (SVehicleSoundSpec *)((char *)p + p->offVehicleDefSound);
		this->m_pVBList = (SVehicleBankList *)((char *)p + p->offVehicleBankList);
		unsigned int i = 0;
		if (this->m_pVBList->nSampleBanks != 0) {
			do {
				((CSoundSystem *)_7hamster_g_aSingletons[0x1b])->LoadBank((int)this->m_pVBList->sampleBanks[i]);
				i = i + 1;
			} while (i < (unsigned int)this->m_pVBList->nSampleBanks);
		}
	} else {
		free_dbg(p);
		this->m_pHeader = nullptr;
	}
	return true;
}

// 0x224088 CVehicleSoundSpecManager::RegisterVehicleSoundSpec
void CVehicleSoundSpecManager::RegisterVehicleSoundSpec(struct SVehicleSoundSpec *pSpec) {
	// locals in the PS2 build (incl. inlined callees):
	// PS2 asm: append at m_array[m_size] and bump the count (count is the word at +0x48 on PS2)
	m_vSoundSpecs.m_array[m_vSoundSpecs.m_size] = pSpec;
	m_vSoundSpecs.m_size = m_vSoundSpecs.m_size + 1;
}

// 0x2240b8 CVehicleSoundSpecManager::GetVehicleSoundSpec
struct SVehicleSoundSpec *CVehicleSoundSpecManager::GetVehicleSoundSpec(tVehicleModelUID tVehicleModelUID) {
	// locals in the PS2 build (incl. inlined callees):
	// PS2 asm: linear search over m_vSoundSpecs comparing the first word of each spec with uid & 0xfff;
	// falls back to m_pVSSpec when the list is empty or nothing matches.
	size_t uVar1 = m_vSoundSpecs.m_size;
	size_t uVar3 = 0;
	if (uVar1 != 0) {
		do {
			uVar3 = uVar3 + 1;
			if (*(const uint32_t *)m_vSoundSpecs.m_array[uVar3 - 1] == (tVehicleModelUID & 0xfff)) {
				return m_vSoundSpecs.m_array[uVar3 - 1];
			}
		} while (uVar3 < uVar1);
	}
	return m_pVSSpec;
}

