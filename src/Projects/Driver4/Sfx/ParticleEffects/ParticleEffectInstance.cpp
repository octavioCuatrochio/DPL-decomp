// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/ParticleEffects/ParticleEffectInstance.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/ParticleEffects/ParticleEffectInstance.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x217d50 CParticleEffectInstance::Initialise
bool CParticleEffectInstance::Initialise(struct CParticleEffectData *pEffectData, MAm4ref m4Transform) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t uiNumEmitters;
	// uint32_t uiCurEmitter;
	// struct CEmitterData *pCurEmitterData;
  CEmitterInstance *this_00;
  bool bVar1;
  unsigned int uVar2;
  CEmitterData *pData;
  float fVar3;
  float fVar4;
  float fVar5;
  uint uVar6;
  MAreal MVar7;
  
  uVar6 = 0;
  this->m_pParticleEffectData = pEffectData;
  this->m_bAlive = true;
  fVar3 = AP_F4((m4Transform.m_Matrix).col[0])[1];
  fVar4 = AP_F4((m4Transform.m_Matrix).col[0])[2];
  fVar5 = AP_F4((m4Transform.m_Matrix).col[0])[3];
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[0] = AP_F4((m4Transform.m_Matrix).col[0])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[1] = fVar3;
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[2] = fVar4;
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[3] = fVar5;
  fVar3 = AP_F4((m4Transform.m_Matrix).col[1])[1];
  fVar4 = AP_F4((m4Transform.m_Matrix).col[1])[2];
  fVar5 = AP_F4((m4Transform.m_Matrix).col[1])[3];
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[0] = AP_F4((m4Transform.m_Matrix).col[1])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[1] = fVar3;
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[2] = fVar4;
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[3] = fVar5;
  fVar3 = AP_F4((m4Transform.m_Matrix).col[2])[1];
  fVar4 = AP_F4((m4Transform.m_Matrix).col[2])[2];
  fVar5 = AP_F4((m4Transform.m_Matrix).col[2])[3];
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[0] = AP_F4((m4Transform.m_Matrix).col[2])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[1] = fVar3;
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[2] = fVar4;
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[3] = fVar5;
  fVar3 = AP_F4((m4Transform.m_Matrix).col[3])[1];
  fVar4 = AP_F4((m4Transform.m_Matrix).col[3])[2];
  fVar5 = AP_F4((m4Transform.m_Matrix).col[3])[3];
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[0] = AP_F4((m4Transform.m_Matrix).col[3])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[1] = fVar3;
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[2] = fVar4;
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[3] = fVar5;
  uVar2 = ((CParticleEffectData *)(pEffectData))->CParticleEffectData::GetNumEmitters();
  if (uVar2 != 0) {
    do {
      bVar1 = ((CParticleEffectGFXMemoryManager *)(_7hamster_g_aSingletons[0x7d]))->CParticleEffectGFXMemoryManager::AllocateEmitterMemory(this->m_EmitterInstanceChain);
      if (!bVar1) {
        return false;
      }
      pData = ((CParticleEffectData *)(pEffectData))->CParticleEffectData::GetEmitterData(uVar6);
      this_00 = (CEmitterInstance *)(this->m_EmitterInstanceChain).m_prev;
      bVar1 = ((CParticleEffectData *)(this->m_pParticleEffectData))->CParticleEffectData::IsMidPointStart();
      bVar1 = ((CEmitterInstance *)(this_00))->CEmitterInstance::Initialise(pData, this->m_m4Transform, bVar1);
      uVar6 = uVar6 + 1;
      if (!bVar1) {
        return false;
      }
    } while (uVar6 < uVar2);
  }
  this->m_uiStepCounter = 0;
  bVar1 = ((CParticleEffectData *)(this->m_pParticleEffectData))->CParticleEffectData::IsMidPointStart();
  if (bVar1) {
    MVar7 = this->GetHighestParticleLifetime();
    uVar6 = this->m_uiStepCounter;
    while (uVar6 < (uint)(int)(MVar7)) {
      this->Step();
      uVar6 = this->m_uiStepCounter;
    }
  }
  return true;
}

// 0x217ea0 CParticleEffectInstance::Step
void CParticleEffectInstance::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct iterator_CEmitterInstance_ri__chain__impl__DefaultGroupId_ itor;
	// bool bEffectAlive;
	// bool bEmitterAlive;
  CEmitterInstance *this_00;
  bool isAlive;
  bool bVar2;
  
  bVar2 = false;
  for (this_00 = (CEmitterInstance *)(this->m_EmitterInstanceChain).m_next; this_00 != (CEmitterInstance *)&this->m_EmitterInstanceChain; this_00 = (CEmitterInstance *)this_00->m_next) {
    isAlive = this_00->IsAlive();
    if (isAlive) {
      this_00->Step(this->m_uiStepCounter);
    }
    bVar2 = (bool)(bVar2 | isAlive);
  }
  this->m_bAlive = bVar2;
  this->m_uiStepCounter = this->m_uiStepCounter + 1;
  return;
}

// 0x217f30 CParticleEffectInstance::SetDistanceAlpha
void CParticleEffectInstance::SetDistanceAlpha() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4Pos;
	// MAreal fDist;
	// float fEffectDist;
	// float fDistPercentage;
	// MAreal result;
  GameCamera *this_00;
  MAv4 MVar1;
  float fVar2;
  MAm4 MStack_60;
  MAv4 v4Pos;
  
  MVar1 = this->GetPosition();
  AP_F4(v4Pos.m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
  AP_F4(v4Pos.m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
  AP_F4(v4Pos.m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
  AP_F4(v4Pos.m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
  this_00 = GameCamera::GetInstance();
  MStack_60 = this_00->GetCameraMatrix();   // asm: $4 = &MStack_60 (hidden result), $5 = GetInstance()
  fVar2 = SQRT((AP_F4(MStack_60.m_Matrix.col[3])[0] - AP_F4(v4Pos.m_Vector)[0]) * (AP_F4(MStack_60.m_Matrix.col[3])[0] - AP_F4(v4Pos.m_Vector)[0]) + (AP_F4(MStack_60.m_Matrix.col[3])[1] - AP_F4(v4Pos.m_Vector)[1]) * (AP_F4(MStack_60.m_Matrix.col[3])[1] - AP_F4(v4Pos.m_Vector)[1]) + (AP_F4(MStack_60.m_Matrix.col[3])[2] - AP_F4(v4Pos.m_Vector)[2]) * (AP_F4(MStack_60.m_Matrix.col[3])[2] - AP_F4(v4Pos.m_Vector)[2]) + (AP_F4(MStack_60.m_Matrix.col[3])[3] - AP_F4(v4Pos.m_Vector)[3]) * (AP_F4(MStack_60.m_Matrix.col[3])[3] - AP_F4(v4Pos.m_Vector)[3]));
  if (fVar2 < PARTICLE_FADE_IN_COMPLETION_POINT) {
    fVar2 = 1.0f;
  }
  else {
    if (fVar2 <= PARTICLE_ATTRACTOR_SEARCH_DIST) {
      this->SetAlphaMultiplier(1.0f - (fVar2 - PARTICLE_FADE_IN_COMPLETION_POINT) / PARTICLE_FADE_IN_OUT_DISTANCE);
      return;
    }
    fVar2 = 0.0f;
  }
  this->SetAlphaMultiplier(fVar2);
  return;
}

// 0x218010 CParticleEffectInstance::GetHighestParticleLifetime
MAreal CParticleEffectInstance::GetHighestParticleLifetime() {
	// locals in the PS2 build (incl. inlined callees):
	// struct const_iterator_CEmitterInstance_ri__chain__impl__DefaultGroupId_ itor;
	// float fHighestParticleLife;
	// float fParticleLife;
  CEmitterInstance *this_00;
  float particleLifetime;
  float particleLifetimeVar;
  MAreal MVar3;
  
  MVar3 = 0.0f;
  for (this_00 = (CEmitterInstance *)(this->m_EmitterInstanceChain).m_next; this_00 != (CEmitterInstance *)&this->m_EmitterInstanceChain; this_00 = (CEmitterInstance *)this_00->m_next) {
    particleLifetime = this_00->GetParticleLifetime();
    particleLifetimeVar = this_00->GetParticleLifetimeVar();
    if (MVar3 < particleLifetime + particleLifetimeVar) {
      MVar3 = particleLifetime + particleLifetimeVar;
    }
  }
  return MVar3;
}

// 0x2180d0 CParticleEffectInstance::CParticleEffectInstance
CParticleEffectInstance::CParticleEffectInstance() {
  (this->m_EmitterInstanceChain).m_next =
       (link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *)&this->m_EmitterInstanceChain;
  this->m_prev = (link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *)this;
  this->m_next = (link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *)this;
  this->m_bAlive = false;
  this->m_uiStepCounter = 0;
  this->m_pParticleEffectData = nullptr;
  (this->m_EmitterInstanceChain).m_prev =
       (link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *)&this->m_EmitterInstanceChain;
  this->m_uiIssueNum = 0;
}

// 0x218100 CParticleEffectInstance::~CParticleEffectInstance
CParticleEffectInstance::~CParticleEffectInstance() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  this->Release();
  void_ri__chain__unlink_CEmitterInstance__ri__chain__impl__DefaultGroupId_(*((link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *)&this->m_EmitterInstanceChain));
  void_ri__chain__unlink_CParticleEffectInstance__ri__chain__impl__DefaultGroupId_(*((link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *)this));
  return;
}

// 0x218158 CParticleEffectInstance::Release
void CParticleEffectInstance::Release() {
  CEmitterInstance *this_00;
  bool bVar1;
  
  while( true ) {
    this_00 = (CEmitterInstance *)(this->m_EmitterInstanceChain).m_next;
    bVar1 = false;
    if (this_00 == (CEmitterInstance *)&this->m_EmitterInstanceChain) {
      bVar1 = (CEmitterInstance *)(this->m_EmitterInstanceChain).m_prev == this_00;
    }
    if (bVar1) break;
    ((CEmitterInstance *)(this_00))->CEmitterInstance::Release();
    ((CParticleEffectGFXMemoryManager *)(_7hamster_g_aSingletons[0x7d]))->CParticleEffectGFXMemoryManager::ReleaseEmitterMemory(*((CEmitterInstance *)(this->m_EmitterInstanceChain).m_next));
  }
  this->m_uiStepCounter = 0;
  this->m_pParticleEffectData = (CParticleEffectData *)0x0;
  this->m_uiIssueNum = this->m_uiIssueNum + 1;
  return;
}

// 0x2181e0 CParticleEffectInstance::Draw
void CParticleEffectInstance::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct iterator_CEmitterInstance_ri__chain__impl__DefaultGroupId_ itor;
  CEmitterInstance *this_00;
  bool isAlive;
  
  this_00 = (CEmitterInstance *)(this->m_EmitterInstanceChain).m_next;
  while (this_00 != (CEmitterInstance *)&this->m_EmitterInstanceChain) {
    isAlive = this_00->IsAlive();
    if (isAlive) {
      this->SetDistanceAlpha();
      this_00->Draw(piViewport, this->m_uiStepCounter);
      this_00 = (CEmitterInstance *)this_00->m_next;
    }
    else {
      this_00 = (CEmitterInstance *)this_00->m_next;
    }
  }
  return;
}

// 0x218260 CParticleEffectInstance::IsContinuous
bool CParticleEffectInstance::IsContinuous() {
  bool bVar1;
  
  bVar1 = false;
  if (this->m_pParticleEffectData != nullptr) {
    bVar1 = ((CParticleEffectData *)(this->m_pParticleEffectData))->IsContinuous();
  }
  return bVar1;
}

// 0x218290 CParticleEffectInstance::IsAlive
bool CParticleEffectInstance::IsAlive() {
  return this->m_bAlive;
}

// 0x218298 CParticleEffectInstance::SetAlphaMultiplier
void CParticleEffectInstance::SetAlphaMultiplier(float fAlpha) {
	// locals in the PS2 build (incl. inlined callees):
	// struct iterator_CEmitterInstance_ri__chain__impl__DefaultGroupId_ itor;
  CEmitterInstance *this_00;
  
  for (this_00 = (CEmitterInstance *)(this->m_EmitterInstanceChain).m_next; this_00 != (CEmitterInstance *)&this->m_EmitterInstanceChain; this_00 = (CEmitterInstance *)this_00->m_next) {
    this_00->SetAlphaMultiplier(fAlpha);
  }
  return;
}

// 0x2182f0 CParticleEffectInstance::KillEffect
void CParticleEffectInstance::KillEffect() {
	// locals in the PS2 build (incl. inlined callees):
	// struct iterator_CEmitterInstance_ri__chain__impl__DefaultGroupId_ itor;
  uint32_t uiStepCounter;
  CEmitterInstance *this_00;
  
  this_00 = (CEmitterInstance *)(this->m_EmitterInstanceChain).m_next;
  if (this_00 != (CEmitterInstance *)&this->m_EmitterInstanceChain) {
    uiStepCounter = this->m_uiStepCounter;
    while( true ) {
      this_00->Deactivate(uiStepCounter);
      this_00 = (CEmitterInstance *)this_00->m_next;
      if (this_00 == (CEmitterInstance *)&this->m_EmitterInstanceChain) break;
      uiStepCounter = this->m_uiStepCounter;
    }
  }
  return;
}

// 0x218350 CParticleEffectInstance::SetTransform
void CParticleEffectInstance::SetTransform(MAm4ref m4Transform) {
	// locals in the PS2 build (incl. inlined callees):
	// struct iterator_CEmitterInstance_ri__chain__impl__DefaultGroupId_ itor;
  float fVar1;
  float fVar2;
  float fVar3;
  CEmitterInstance *this_00;
  
  fVar1 = AP_F4((m4Transform.m_Matrix).col[0])[1];
  fVar2 = AP_F4((m4Transform.m_Matrix).col[0])[2];
  fVar3 = AP_F4((m4Transform.m_Matrix).col[0])[3];
  this_00 = (CEmitterInstance *)(this->m_EmitterInstanceChain).m_next;
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[0] = AP_F4((m4Transform.m_Matrix).col[0])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[1] = fVar1;
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[2] = fVar2;
  AP_F4((this->m_m4Transform).m_Matrix.col[0])[3] = fVar3;
  fVar1 = AP_F4((m4Transform.m_Matrix).col[1])[1];
  fVar2 = AP_F4((m4Transform.m_Matrix).col[1])[2];
  fVar3 = AP_F4((m4Transform.m_Matrix).col[1])[3];
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[0] = AP_F4((m4Transform.m_Matrix).col[1])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[1] = fVar1;
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[2] = fVar2;
  AP_F4((this->m_m4Transform).m_Matrix.col[1])[3] = fVar3;
  fVar1 = AP_F4((m4Transform.m_Matrix).col[2])[1];
  fVar2 = AP_F4((m4Transform.m_Matrix).col[2])[2];
  fVar3 = AP_F4((m4Transform.m_Matrix).col[2])[3];
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[0] = AP_F4((m4Transform.m_Matrix).col[2])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[1] = fVar1;
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[2] = fVar2;
  AP_F4((this->m_m4Transform).m_Matrix.col[2])[3] = fVar3;
  fVar1 = AP_F4((m4Transform.m_Matrix).col[3])[1];
  fVar2 = AP_F4((m4Transform.m_Matrix).col[3])[2];
  fVar3 = AP_F4((m4Transform.m_Matrix).col[3])[3];
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[0] = AP_F4((m4Transform.m_Matrix).col[3])[0];
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[1] = fVar1;
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[2] = fVar2;
  AP_F4((this->m_m4Transform).m_Matrix.col[3])[3] = fVar3;
  if (this_00 != (CEmitterInstance *)&this->m_EmitterInstanceChain) {
    do {
      ((CEmitterInstance *)(this_00))->CEmitterInstance::SetTransform(m4Transform);
      this_00 = (CEmitterInstance *)this_00->m_next;
    } while (this_00 != (CEmitterInstance *)&this->m_EmitterInstanceChain);
  }
  return;
}

// 0x2183c8 CParticleEffectInstance::GetType
uint32_t CParticleEffectInstance::GetType() {
  unsigned int iD;
  
  iD = ((CParticleEffectData *)(this->m_pParticleEffectData))->GetID();
  return iD;
}

// 0x2183e8 CParticleEffectInstance::GetPosition
struct MAv4 CParticleEffectInstance::GetPosition() {
  return AP_VEC<MAv4>((this->m_m4Transform).m_Matrix.col[3]);
}

// 0x2183f0 CParticleEffectInstance::GetIntensity
float CParticleEffectInstance::GetIntensity() {
	// locals in the PS2 build (incl. inlined callees):
	// struct const_iterator_CEmitterInstance_ri__chain__impl__DefaultGroupId_ itor;
	// float fHighestEmissionRate;
	// float fEmissionRate;
  CEmitterInstance *this_00;
  float emissionRate;
  float fVar2;
  
  fVar2 = 0.0f;
  for (this_00 = (CEmitterInstance *)(this->m_EmitterInstanceChain).m_next; this_00 != (CEmitterInstance *)&this->m_EmitterInstanceChain; this_00 = (CEmitterInstance *)this_00->m_next) {
    emissionRate = this_00->GetEmissionRate();
    if (fVar2 < emissionRate) {
      fVar2 = emissionRate;
    }
  }
  return fVar2;
}

// 0x218458 CParticleEffectInstance::GetBoundingRadius
MAreal CParticleEffectInstance::GetBoundingRadius() {
  SParticleEffect *header;
  
  header = ((CParticleEffectData *)(this->m_pParticleEffectData))->GetHeader();
  return header->fClipRadius;
}

// 0x218478 CParticleEffectInstance::GetIssueNum
uint32_t CParticleEffectInstance::GetIssueNum() {
  return this->m_uiIssueNum;
}

