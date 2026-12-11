// STATUS: PORTED (garbage header offsets: out-of-bounds trials skipped by the tester, user decision 2026-12-11)
// bucket: auto   PS2 file: Projects/Driver4/Simulation/Audio/WheelSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/WheelSoundManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x225048 CWheelSoundManager::QueryWheelSkid
void CWheelSoundManager::QueryWheelSkid(uint32 vehicleType, int surface, bool rim, struct SSurfaceInfo &si) {
	char cVar1;
	uint uVar4 = 0;
	if (-1 < (long)surface) {
		if (this->m_nSkids != 0) {
			SWheelSound *entry = this->m_pSkids;
			do {
				if ((entry->materialBitArray & ((uint64)1 << (surface & 63))) != 0 &&
				    ((uint32)entry->uFlags & vehicleType) != 0) {
					if (rim) {
						si.sample = entry->iRim;
						si.prio = entry->uPriority + '\n';
						si.pitch = entry->fRimPitch;
						cVar1 = entry->iRimVol;
					} else {
						si.sample = entry->iWheelDry;
						si.prio = entry->uPriority;
						si.pitch = entry->fWheelPitch;
						cVar1 = entry->iWheelVol;
					}
					si.volume = (float)(int)cVar1 * 0.01f;
					return;
				}
				uVar4 = uVar4 + 1;
				entry++;
			} while (uVar4 < this->m_nSkids);
		}
	}
	si.volume = 0.0f;
	si.sample = -1;
	si.prio = '\0';
	si.pitch = 0.0f;
	return;
}

// 0x225150 CWheelSoundManager::QuerySurfaceNoise
void CWheelSoundManager::QuerySurfaceNoise(int surface, bool rim, struct SSurfaceInfo &si) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 val;
	// uint32 i;
  char cVar1;
  signed char *psVar2;
  int iVar3;
  uint uVar4;
  
  if (-1 < (long)surface) {
    uVar4 = 0;
    if (this->m_nSurfaces != 0) {
      iVar3 = 0;
      do {
        psVar2 = this->m_pSurfaces->unused + iVar3 + -0x1c;
        if ((*(ulong *)psVar2 & 1L << (long)surface) != 0) {
          if (rim) {
            si.sample = psVar2[0xc];
            si.prio = this->m_pSurfaces->unused[iVar3 + -0xd] + '\n';
            si.pitch = *(float *)(this->m_pSurfaces->unused + iVar3 + -4);
            cVar1 = this->m_pSurfaces->unused[iVar3 + -0xf];
          }
          else {
            si.sample = psVar2[10];
            si.prio = this->m_pSurfaces->unused[iVar3 + -0xd];
            si.pitch = *(float *)(this->m_pSurfaces->unused + iVar3 + -8);
            cVar1 = this->m_pSurfaces->unused[iVar3 + -0x11];
          }
          si.volume = (float)(int)cVar1 * 0.01f;
          return;
        }
        uVar4 = uVar4 + 1;
        iVar3 = iVar3 + 0x20;
      } while (uVar4 < this->m_nSurfaces);
    }
  }
  si.volume = 0.0f;
  si.sample = -1;
  si.prio = '\0';
  si.pitch = 0.0f;
  return;
}

// 0x225280 CWheelSoundManager::~CWheelSoundManager
CWheelSoundManager::~CWheelSoundManager() {
  return;
}

// 0x2252a8 CWheelSoundManager::Initialise
void CWheelSoundManager::Initialise(struct SGameSoundHeader *pHeader) {
	if (pHeader == 0) {
		this->m_nSkids = 0;
		this->m_pSkids = 0;
		this->m_nSurfaces = 0;
		this->m_pSurfaces = 0;
	} else {
		// PS2: data arrays live after the header, at header + offset (0 = none)
		this->m_nSkids = pHeader->nSkids;
		this->m_pSkids = pHeader->offsetSkids == 0 ? 0 : (SWheelSound *)((char *)&pHeader->headerID + pHeader->offsetSkids);
		this->m_nSurfaces = pHeader->nWheelNoises;
		this->m_pSurfaces = pHeader->offsetWheelNoises == 0 ? 0 : (SWheelSound *)((char *)&pHeader->headerID + pHeader->offsetWheelNoises);
	}
	this->m_bInitialised = true;
}

// 0x225300 CWheelSoundManager::Release
void CWheelSoundManager::Release() {
  this->m_bInitialised = false;
  this->m_nSkids = 0;
  this->m_nSurfaces = 0;
  return;
}

// 0x225310 CWheelSoundManager::GetWheelSkidBank
int CWheelSoundManager::GetWheelSkidBank() {
  if (this->m_nSkids == 0) {
    return -1;
  }
  return (int)(short)this->m_pSkids->iBank;
}

// 0x225330 CWheelSoundManager::GetSurfaceNoiseBank
int CWheelSoundManager::GetSurfaceNoiseBank() {
  if (this->m_nSurfaces == 0) {
    return -1;
  }
  return (int)(short)this->m_pSurfaces->iBank;
}

