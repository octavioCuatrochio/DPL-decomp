// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Sfx/ParticleEffects/ParticleEffectEmitterData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/ParticleEffects/ParticleEffectEmitterData.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x215008 CEmitterData::CEmitterData
CEmitterData::CEmitterData(struct SEmitterData *pData) {
	// locals in the PS2 build (incl. inlined callees):
	// float fHighestEmissionRate;
	// float fHighestEmissionRateVar;
	// float fHighestLifetime;
	// float fHighestLifetimeVar;
	// float fMaxEmissionRate;
	// float fMaxLifetime;
	// float fMaxNumParticles;
	// uint32_t uiCurFrame;
	// struct SParticleFrame *pCurFrame;
	// float fNumParticlesPerSecond;
  SEmitterData *pEmitterData;
  Type__8_26368 ePropertyType2;
  SParticleFrame *pCurFrame;
  uint32_t uiCurFrame;
  double dVar5;
  uint uiFrameNum;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  
  uiFrameNum = 0;
  this->m_pEmitterData = nullptr;
  this->m_uiMaxNumParticlesFromEmitter = 0;
  (this->m_pFrames).m_size = 0;
  this->ReadData(pData);
  pEmitterData = this->m_pEmitterData;
  fVar9 = pEmitterData->fParticleLifetimeVar;
  fVar10 = pEmitterData->fEmissionRate;
  fVar8 = pEmitterData->fEmissionRateVar;
  fVar7 = pEmitterData->fParticleLifetime;
  while (uiCurFrame = this->GetNumFrames(), uiFrameNum < uiCurFrame) {
    pCurFrame = this->GetFrame(uiFrameNum);
    if (pCurFrame->eActionType == ChangeProperty) {
      ePropertyType2 = pCurFrame->ePropertyType;
      if ((ePropertyType2 == ParticleEmissionRate) && (fVar10 < pCurFrame->fNewVal)) {
        fVar10 = pCurFrame->fNewVal;
      }
      if ((ePropertyType2 == ParticleEmissionRateVar) && (fVar8 < pCurFrame->fNewVal)) {
        fVar8 = pCurFrame->fNewVal;
      }
      if ((ePropertyType2 == ParticleLife) && (fVar7 < pCurFrame->fNewVal)) {
        fVar7 = pCurFrame->fNewVal;
      }
      if (ePropertyType2 == ParticleLifeVar) {
        if (fVar9 < pCurFrame->fNewVal) {
          fVar9 = pCurFrame->fNewVal;
        }
        uiFrameNum = uiFrameNum + 1;
      }
      else {
        uiFrameNum = uiFrameNum + 1;
      }
    }
    else {
      uiFrameNum = uiFrameNum + 1;
    }
  }
  fVar7 = fVar7 + fVar9;
  dVar5 = BITCAST(double,ceil(BITCAST(double,(double)((fVar10 + fVar8) * fVar7))));
  fVar9 = (float)dVar5;
  if (((this->m_pEmitterData->nFlags & 2U) == 0) && (fVar6 = this->m_pEmitterData->fEmitterLifeTime, fVar6 < fVar7)) {
    dVar5 = BITCAST(double,ceil(BITCAST(double,(double)(((fVar10 + fVar8) / fVar7) * fVar6))));
    fVar9 = (float)dVar5;
  }
  this->m_uiMaxNumParticlesFromEmitter = (int)(fVar9);
  this->ConvertData();
}

// 0x2151d0 CEmitterData::ConvertData
void CEmitterData::ConvertData() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t uiCurFrame;
	// size_t index;
  fixed_vector_ParticleEffectData__SParticleFrame___10_ri__fuz_container_failure_policy_ *pfVar1;
  uint uVar2;
  
  this->m_pEmitterData->fEmitterLifeTime = this->m_pEmitterData->fEmitterLifeTime * 60.0f;
  this->m_pEmitterData->fParticleLifetime = this->m_pEmitterData->fParticleLifetime * 60.0f;
  this->m_pEmitterData->fParticleLifetimeVar = this->m_pEmitterData->fParticleLifetimeVar * 60.0f;
                    /* inlined from Z:/SDK/fuz/fuz/container/fixed_vector.hpp */
                    /* end of inlined section */
  uVar2 = 0;
  if ((this->m_pFrames).m_size != 0) {
    pfVar1 = &this->m_pFrames;
    do {
      uVar2 = uVar2 + 1;
      *(float *)pfVar1->m_array[0] = *(float *)pfVar1->m_array[0] * 60.0f;
      pfVar1 = (fixed_vector_ParticleEffectData__SParticleFrame___10_ri__fuz_container_failure_policy_ *)(pfVar1->m_array + 1);
    } while (uVar2 < (this->m_pFrames).m_size);
  }
  this->m_pEmitterData->fParticleStartSpeed =
       this->m_pEmitterData->fParticleStartSpeed * 0.016666668f;
  this->m_pEmitterData->fParticleStartSpeedVar =
       this->m_pEmitterData->fParticleStartSpeedVar * 0.016666668f;
  this->m_pEmitterData->fParticleEndSpeed = this->m_pEmitterData->fParticleEndSpeed * 0.016666668f;
  this->m_pEmitterData->fParticleEndSpeedVar =
       this->m_pEmitterData->fParticleEndSpeedVar * 0.016666668f;
  this->m_pEmitterData->fParticleAccelerationX =
       this->m_pEmitterData->fParticleAccelerationX * 0.00027777778f;
  this->m_pEmitterData->fParticleAccelerationY =
       this->m_pEmitterData->fParticleAccelerationY * 0.00027777778f;
  this->m_pEmitterData->fParticleAccelerationZ =
       this->m_pEmitterData->fParticleAccelerationZ * 0.00027777778f;
  return;
}

// 0x2152c8 CEmitterData::~CEmitterData
CEmitterData::~CEmitterData() {
  (this->m_pFrames).m_size = 0;
  return;
}

// 0x2152f0 CEmitterData::GetData
struct SEmitterData *CEmitterData::GetData() {
  return this->m_pEmitterData;
}

// 0x2152f8 CEmitterData::GetMaxNumParticles
uint32_t CEmitterData::GetMaxNumParticles() {
  return this->m_uiMaxNumParticlesFromEmitter;
}

// 0x215300 CEmitterData::GetFrame
struct SParticleFrame *CEmitterData::GetFrame(uint32_t uiFrameNum) {
  return (SParticleFrame *)(this->m_pFrames).m_array[uiFrameNum];
}

// 0x215310 CEmitterData::GetNumFrames
uint32_t CEmitterData::GetNumFrames() {
  return (this->m_pFrames).m_size;
}

// 0x215318 CEmitterData::ReadData
void CEmitterData::ReadData(struct SEmitterData *pData) {
	// PS2: the frames follow the SEmitterData header (pData + 0x110); each frame pointer is appended
	// to m_pFrames (size counter incremented each time)
	this->m_pEmitterData = pData;
	if (pData->nFrames > 0) {
		int i = 0;
		SParticleFrame *frame = (SParticleFrame *)((char *)pData + 0x110);
		do {
			this->m_pFrames.m_array[this->m_pFrames.m_size] = frame;
			this->m_pFrames.m_size++;
			i++;
			frame++;
		} while (i < pData->nFrames);
	}
}

