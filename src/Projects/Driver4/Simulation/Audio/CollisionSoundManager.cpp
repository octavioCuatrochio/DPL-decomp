// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/CollisionSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/CollisionSoundManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x21d0a0 CCollisionSoundManager::Step
void CCollisionSoundManager::Step(struct MAv4 unused0, unsigned int unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  CSoundChannel *this_00;
  bool bVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  CScrapeSound *pCVar5;
  COneTimeSound *this_01;
  int iVar6;
  float fVar7;
  float fVar8;
  
  this_01 = &this->m_cScrapes[0].m_channel;
  iVar6 = 0;
  pCVar5 = (CScrapeSound *)this_01;
  do {
    if (pCVar5->m_alive != 0) {
      fVar7 = (pCVar5->m_volume).value;
      fVar8 = (pCVar5->m_volume).target;
      if (fVar7 < fVar8) {
        fVar7 = fVar7 + (pCVar5->m_volume).incStep;
        bVar1 = fVar8 < fVar7;
        (pCVar5->m_volume).value = fVar7;
LAB_0021d128:
        if (bVar1) {
          (pCVar5->m_volume).value = fVar8;
        }
        fVar7 = AP_F4((pCVar5->m_position).m_Vector)[0];
        fVar8 = AP_F4((pCVar5->m_position).m_Vector)[1];
        fVar3 = AP_F4((pCVar5->m_position).m_Vector)[2];
        fVar4 = AP_F4((pCVar5->m_position).m_Vector)[3];
      }
      else {
        if (fVar8 < fVar7) {
          fVar7 = fVar7 - (pCVar5->m_volume).decStep;
          bVar1 = fVar7 < fVar8;
          (pCVar5->m_volume).value = fVar7;
          goto LAB_0021d128;
        }
        fVar7 = AP_F4((pCVar5->m_position).m_Vector)[0];
        fVar8 = AP_F4((pCVar5->m_position).m_Vector)[1];
        fVar3 = AP_F4((pCVar5->m_position).m_Vector)[2];
        fVar4 = AP_F4((pCVar5->m_position).m_Vector)[3];
      }
      this_00 = (pCVar5->m_channel).m_piChannel.m_pPointer;
      AP_SET4((pCVar5->m_channel).m_pos.m_Vector, fVar7, fVar8, fVar3, fVar4);
      if (this_00 != nullptr) {
        this_00->SetVolume((pCVar5->m_volume).value);
      }
      iVar2 = pCVar5->m_alive + -1;
      pCVar5->m_alive = iVar2;
      if (iVar2 == 0) {
        this_01->Stop();
      }
    }
    iVar6 = iVar6 + 1;
    pCVar5 = pCVar5 + 1;
    this_01 = this_01 + 2;
    if (2 < iVar6) {
      if (0 < this->m_collisionDelay) {
        this->m_collisionDelay = this->m_collisionDelay + -1;
      }
      return;
    }
  } while( true );
}

// 0x21d1a8 CCollisionSoundManager::AddCollision
void CCollisionSoundManager::AddCollision(struct SSpotFX_Collision &sCol) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCollisionSound *pMatch;
	// int impulse;
	// uint64 m1;
	// uint64 m2;
	// MAreal result;
	// uint32 i;
	// int i;
	if (m_collisionDelay == 0) {
		float imp[4];
		memcpy(imp, &sCol.impulse, 16);
		uint64 m1 = 1ULL << (sCol.material1 & 63);  // dsllv: shift count mod 64
		uint64 m2 = 1ULL << (sCol.material2 & 63);
		float sum = vu0_add(vu0_add(vu0_add(vu0_mul(imp[0], imp[0]), vu0_mul(imp[1], imp[1])), vu0_mul(imp[2], imp[2])), vu0_mul(imp[3], imp[3]));
		int impulse = (int)sqrtf(fabsf(sum));  // cvt.w.s truncates
		SCollisionSound *pMatch = nullptr;
		for (uint32 i = 0; i < m_nCollisions; i++) {
			SCollisionSound *c = &m_pCollisions[i];
			if (MaterialMatch(m1, m2, c->material1BitArray, c->material2BitArray) && !(impulse < c->iLowerImpulse) && !(c->iUpperImpulse < impulse)) {
				pMatch = c;
				break;
			}
		}
		if (pMatch != nullptr) {
			for (int i = 0; i < 6; i++) {
				if (m_channels[i].m_piChannel.m_pPointer == nullptr) {
					m_channels[i].Trigger((int)pMatch->iBank, (int)pMatch->iSample, pMatch->fPitch, (float)(int)pMatch->iVolume * 0.01f, AP_VEC<MAv4ref>(*&sCol.position.m_Vector));
					uint32 pitchBits;
					memcpy(&pitchBits, &pMatch->fPitch, 4);
					m_collisionDelay = (pitchBits & 0xf) + 4;
					break;
				}
			}
		}
	}
	AddScrape(sCol);
}

// 0x21d348 CCollisionSoundManager::AddScrape
void CCollisionSoundManager::AddScrape(struct SSpotFX_Collision &sScrape) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SScrapeSound *pMatch;
	// float impulse;
	// uint64 m1;
	// uint64 m2;
	// MAreal result;
	// uint32 i;
	// bool bFound;
	// int freeScrape;
	// int i;
	auto *sScrape__p = &sScrape;
  bool bVar1;
  bool bVar2;
  SScrapeSound *pSVar3;
  int iVar4;
  SScrapeSound *pSVar5;
  int iVar6;
  uint uVar7;
  SScrapeSound *pMatch;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  
  uVar7 = 0;
  fVar8 = AP_F4((sScrape__p->impulse).m_Vector)[0];
  fVar9 = AP_F4((sScrape__p->impulse).m_Vector)[1];
  fVar10 = AP_F4((sScrape__p->impulse).m_Vector)[2];
  fVar11 = AP_F4((sScrape__p->impulse).m_Vector)[3];
  iVar6 = sScrape__p->material1;
  iVar4 = sScrape__p->material2;
  pSVar5 = this->m_pScrapes;
  fVar8 = SQRT(fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11);
  pSVar3 = pSVar5;
  while (pMatch = (SScrapeSound *)0x0, uVar7 < this->m_nScrapes) {
    bVar1 = this->MaterialMatch(1L << (long)iVar6, 1L << (long)iVar4, pSVar3->material1BitArray, pSVar3->material2BitArray);
    uVar7 = uVar7 + 1;
    if (((bVar1) && (pSVar3->fTangent < sScrape__p->tangent)) && (sScrape__p->tangent < pSVar3->fMaxTangent)) {
      pMatch = pSVar5;
      break;
    }
    pSVar3 = pSVar3 + 1;
    pSVar5 = pSVar5 + 1;
  }
  bVar1 = false;
  if (pMatch != (SScrapeSound *)0x0) {
    iVar6 = -1;
    for (iVar4 = 0; iVar4 < 3; iVar4 = iVar4 + 1) {
      bVar2 = ((CScrapeSound *)(this->m_cScrapes + iVar4))->CScrapeSound::IsProbable(pMatch, AP_VEC<MAv4ref>(*&(sScrape__p->position).m_Vector), fVar8);
      if (bVar2) {
        bVar1 = true;
        break;
      }
      iVar6 = iVar4;
    }
    if ((!bVar1) && (-1 < iVar6)) {
      ((CScrapeSound *)(this->m_cScrapes + iVar6))->CScrapeSound::Trigger(pMatch, AP_VEC<MAv4ref>(*&(sScrape__p->position).m_Vector), fVar8);
    }
  }
  return;
}

// 0x21d518 CCollisionSoundManager::~CCollisionSoundManager
CCollisionSoundManager::~CCollisionSoundManager() {
  COneTimeSound *this_00;
  COneTimeSound *pCVar1;
  CScrapeSound *this_01;
  COneTimeSound *pCVar2;
  
  if ((this != (CCollisionSoundManager *)0xfffffec0) && (this->m_cScrapes != (CScrapeSound *)&this->m_collisionDelay)) {
    this_01 = this->m_cScrapes + 2;
    while( true ) {
      this_01->Stop();
      ((COneTimeSound *)(&this_01->m_channel))->~COneTimeSound();
      if (this->m_cScrapes == this_01) break;
      this_01 = this_01 + -1;
    }
  }
  if (this != (CCollisionSoundManager *)0xffffffe0) {
    pCVar1 = this->m_channels + 5;
    pCVar2 = &this->m_cScrapes[0].m_channel;
    while (this_00 = pCVar1, this->m_channels != pCVar2) {
      this_00->~COneTimeSound();
      pCVar1 = this_00 + -1;
      pCVar2 = this_00;
    }
  }
  return;
}

// 0x21d5d0 CCollisionSoundManager::Initialise
void CCollisionSoundManager::Initialise(struct SGameSoundHeader *pHeader) {
	if (pHeader == nullptr) {
		m_nCollisions = 0;
		m_pCollisions = nullptr;
		m_nScrapes = 0;
		m_pScrapes = nullptr;
	} else {
		m_nCollisions = pHeader->nCollisions;
		m_pCollisions = pHeader->offsetCollisions == 0 ? nullptr : (SCollisionSound *)((char *)pHeader + pHeader->offsetCollisions);
		m_nScrapes = pHeader->nScrapes;
		m_pScrapes = pHeader->offsetScrapes == 0 ? nullptr : (SScrapeSound *)((char *)pHeader + pHeader->offsetScrapes);
	}
	m_collisionDelay = 0;
	m_bInitialised = true;
}

// 0x21d630 CCollisionSoundManager::Release
void CCollisionSoundManager::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  CScrapeSound *pCVar1;
  COneTimeSound *this_00;
  int i;
  
  this_00 = &this->m_cScrapes[0].m_channel;
  i = 0;
  this->m_nCollisions = 0;
  this->m_nScrapes = 0;
  pCVar1 = (CScrapeSound *)this_00;
  do {
    if ((pCVar1->m_channel).m_piChannel.m_pPointer != nullptr) {
      this_00->Stop();
      pCVar1->m_alive = 0;
    }
    i = i + 1;
    pCVar1 = pCVar1 + 1;
    this_00 = this_00 + 2;
  } while (i < 3);
  this->m_bInitialised = false;
  return;
}

// 0x21d6b0 CCollisionSoundManager::Silence
void CCollisionSoundManager::Silence() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  CScrapeSound *pCVar1;
  COneTimeSound *this_00;
  int i;
  
  this_00 = &this->m_cScrapes[0].m_channel;
  i = 0;
  pCVar1 = (CScrapeSound *)this_00;
  do {
    if ((pCVar1->m_channel).m_piChannel.m_pPointer != nullptr) {
      this_00->Stop();
      pCVar1->m_alive = 0;
    }
    i = i + 1;
    pCVar1 = pCVar1 + 1;
    this_00 = this_00 + 2;
  } while (i < 3);
  return;
}

// 0x21d718 CCollisionSoundManager::MaterialMatch
bool CCollisionSoundManager::MaterialMatch(uint64 m1, uint64 m2, uint64 array1, uint64 array2) {
  if ((((array1 & m1) == 0) || ((array2 & m2) == 0)) && (((array1 & m2) == 0 || ((array2 & m1) == 0)))) {
    return false;
  }
  return true;
}

// 0x21d750 CScrapeSound::Trigger
void CScrapeSound::Trigger(struct SScrapeSound *pMatch, MAv4ref position, float impulse) {
	if (m_channel.m_piChannel.m_pPointer == nullptr) {
		m_alive = 10;
		memcpy(&m_position, &position, 16);
		m_pScrape = pMatch;
		float t = impulse - 5.0f;
		if (!(t > 0.0f)) t = 0.0f;
		t = t * 0.002f;
		if (!(t < 1.0f)) t = 1.0f;
		m_volume.target = t * 0.01f * (float)(int)pMatch->iVolume;
		m_channel.Trigger((int)pMatch->iBank, (int)pMatch->iSample, pMatch->fPitch, m_volume.value, position);
	}
}

// 0x3b2cd0 CScrapeSound::IsProbable
bool CScrapeSound::IsProbable(struct SScrapeSound *pMatch, MAv4ref position, float impulse) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	if (m_alive != 0 && m_pScrape == pMatch) {
		float cur[4], pos[4], d[4];
		memcpy(cur, &m_position, 16);
		memcpy(pos, &position, 16);
		for (int i = 0; i < 4; i++) d[i] = vu0_sub(cur[i], pos[i]);
		float sum = vu0_add(vu0_add(vu0_add(vu0_mul(d[0], d[0]), vu0_mul(d[1], d[1])), vu0_mul(d[2], d[2])), vu0_mul(d[3], d[3]));
		if (sqrtf(fabsf(sum)) < 1.0f) {
			memcpy(&m_position, &position, 16);
			m_alive = 10;
			float t = impulse - 5.0f;
			if (!(t > 0.0f)) t = 0.0f;
			t = t * 0.002f;
			if (!(t < 1.0f)) t = 1.0f;
			m_volume.target = t * 0.01f * (float)(int)pMatch->iVolume;
			return true;
		}
	}
	return false;
}

