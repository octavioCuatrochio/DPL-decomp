// STATUS: PORTED fails: 0x1e9e70 ~CMenuEffects (call #1: PS2 no call, port __builtin_delete of garbage m_pReverse outside every test object; code matches asm, tester?) untested (reviewed twice against asm): 0x1e8bc0 FadeInitialise, 0x1e8c90 FadeStep, 0x1e8da0 KerningStep, 0x1e8f70 ScalingStep, 0x1e9160 AlphaBlendingStep, 0x1e9850 ScaleUpStep, 0x1e9980 ScaleDownStep, 0x1e9ac8 EffectMoverInitialise, 0x1e9bc0 EffectMoverStep (PS2 crashes on every random input)
// bucket: vecmath   PS2 file: Projects/Driver4/Menu/CMenuEffects.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuEffects.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x1e8378 CMenuEffects::Initialise
void CMenuEffects::Initialise(struct CAutoPtr_IMenuGUI_int_ pGui, struct SMenuBaseExpData *pBase, struct SMenuExpBackupData *pBackup, bool bSkipActivateStage) {
  // locals in the PS2 build (incl. inlined callees):
  // struct SMenuEffect *pTemp;
  // int32 nIndex;
  m_pBackup = pBackup;
  m_pGui = pGui;
  EMenuEffectStage stage = bSkipActivateStage ? eMenuEffectStage_EnterStepping : eMenuEffectStage_EnterActivate;
  m_pBaseData = pBase;
  m_BaseEffCurData.v4Colour = pBase->v4Colour;
  m_eStage = stage;
  m_BaseEffCurData.fScale = pBase->fScale;
  if (!(pBase->nOnActivate < 0)) {
    SMenuEffect *pEffect = m_pGui.m_pPointer->GetEffectMemory(pBase->nOnActivate);
    m_pCurEffect = pEffect;
    if (pEffect == nullptr) {
      m_eStage = eMenuEffectStage_EnterStepping;
      m_eSlideState = eMenuSlideState_Completed;
    } else {
      if (pEffect->nType[1] == 1) {
        FadeInitialise(bSkipActivateStage, 1, pEffect);
      }
      pEffect = m_pCurEffect;
      unsigned short type0 = pEffect->nType[0];
      if (type0 < 4) {
        if (type0 >= 2) {
          SlideInitialise(bSkipActivateStage, pEffect);
        } else if (type0 == 1) {
          FadeInitialise(bSkipActivateStage, 0, pEffect);
        }
      }
    }
  }
  if (m_pReverse == nullptr) {
    SMenuEffect *pDeactivate;
    if (m_pBaseData->nOnDeactivate < 0) {
      pDeactivate = nullptr;
    } else {
      pDeactivate = m_pGui.m_pPointer->GetEffectMemory(m_pBaseData->nOnDeactivate);
    }
    if (pDeactivate != nullptr && (pDeactivate->nType[0] == 0xf || pDeactivate->nType[1] == 0xf)) {
      if (_7hamster_g_aSingletons[ESingletonType_SpoolManager] == 0 || !((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferIsLocked()) {
        m_pReverse = (SMenuEffect *)operator_new(sizeof(SMenuEffect), (char *)"z:/Projects/Driver4/Menu/CMenuEffects.cpp", 0xdf);
      } else {
        m_pReverse = (SMenuEffect *)((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlloc(sizeof(SMenuEffect));
      }
      memset(m_pReverse, 0, sizeof(SMenuEffect));
    }
  }
}

// 0x1e8538 CMenuEffects::DeactivateInitialise
void CMenuEffects::DeactivateInitialise() {
  // locals in the PS2 build (incl. inlined callees):
  // struct SMenuEffect *pEffect;
  // int32 nIndex;
  switch (m_pCurEffect->nType[0]) {
  case 0xf: {
    SMenuEffect *pEffect;
    if (m_pBaseData->nOnActivate < 0) {
      pEffect = nullptr;
    } else {
      pEffect = m_pGui.m_pPointer->GetEffectMemory(m_pBaseData->nOnActivate);
    }
    if (pEffect == nullptr || m_pReverse == nullptr) {
      m_eStage = eMenuEffectStage_DeactivateFinished;
      return;
    }
    unsigned short type0 = pEffect->nType[0];
    if (type0 == 1) {
      m_pReverse->nType[0] = 0x10;
      m_pReverse->fData[0] = pEffect->fData[0];
      m_pReverse->fTime[0] = pEffect->fTime[0];
      FadeInitialise(false, 0, m_pReverse);
      return;
    }
    unsigned short reverseType;
    if (type0 == 2) {
      reverseType = 0x11;
    } else if (type0 == 3) {
      reverseType = 0x12;
    } else {
      return;
    }
    m_pReverse->nType[0] = reverseType;
    m_pReverse->fTime[0] = pEffect->fTime[0];
    m_pReverse->fData[0] = pEffect->fData[0];
    SlideInitialise(false, m_pReverse);
    return;
  }
  case 0x10:
    FadeInitialise(false, 0, m_pCurEffect);
    return;
  case 0x11:
    m_fInitialSlideOutPos = m_pBaseData->fTopLeftX;
    SlideInitialise(false, m_pCurEffect);
    return;
  case 0x12:
    m_fInitialSlideOutPos = m_pBaseData->fTopLeftY;
    SlideInitialise(false, m_pCurEffect);
    return;
  default:
    m_eStage = eMenuEffectStage_DeactivateFinished;
    return;
  }
}

// 0x1e86d0 CMenuEffects::Step
void CMenuEffects::Step() {
  // locals in the PS2 build (incl. inlined callees):
  // int32 nIndex;
  // struct SMenuEffect *pOnStepping;
  // uint8 i;
  // struct SMenuEffect *pEffect;
  // uint8 nEffectNum;
  // The stages run into each other: Activate (0) -> ProcessActivate (1); EnterStepping (2) -> ProcessStepping (3);
  // EnterDeactivate (4) -> ProcessDeactivate (5).
  unsigned int stage = (unsigned int)m_eStage;
  if (stage >= 7) return;
  switch (stage) {
  case 0: goto enterActivate;
  case 1: goto processActivate;
  case 2: goto enterStepping;
  case 3: goto processStepping;
  case 4: goto enterDeactivate;
  case 5: goto processDeactivate;
  default: return;
  }
enterActivate : {
  SMenuEffect *pEffect;
  if (m_pBaseData->nOnActivate < 0) {
    pEffect = nullptr;
  } else {
    pEffect = m_pGui.m_pPointer->GetEffectMemory(m_pBaseData->nOnActivate);
  }
  EMenuEffectStage next = eMenuEffectStage_ProcessActivate;
  if (pEffect == nullptr) next = eMenuEffectStage_EnterStepping;
  m_pCurEffect = pEffect;
  m_eStage = next;
}
processActivate : {
  SMenuEffect *pEffect = m_pCurEffect;
  if (pEffect == nullptr) return;
  unsigned short type0 = pEffect->nType[0];
  if (type0 < 4) {
    if (type0 < 2) {
      if (type0 != 1) {
        m_eStage = eMenuEffectStage_EnterStepping;
      } else if (this->FadeStep(0, pEffect)) {
        m_eStage = eMenuEffectStage_EnterStepping;
      }
    } else if (SlideStep(pEffect, false)) {
      m_eStage = eMenuEffectStage_EnterStepping;
    }
  } else {
    m_eStage = eMenuEffectStage_EnterStepping;
  }
  pEffect = m_pCurEffect;
  if (pEffect->nType[1] == 1) {
    if (!this->FadeStep(1, pEffect)) return;
    if (m_eSlideState == eMenuSlideState_Completed) {
      m_eStage = eMenuEffectStage_EnterStepping;
    }
    return;
  }
  if (pEffect->nType[1] == 8) {
    m_eStage = eMenuEffectStage_EnterStepping;
  }
  return;
}
enterStepping : {
  int16 nOnStepping = m_pBaseData->nOnStepping;
  if (nOnStepping > 0) {
    SMenuEffect *pOnStepping = m_pGui.m_pPointer->GetEffectMemory(nOnStepping);
    if (pOnStepping != nullptr) {
      for (unsigned int i = 0; i < 2; i = (i + 1) & 0xff) {
        unsigned short type = pOnStepping->nType[i];
        if (type < 0x17 && type >= 0x13) {
          EffectMoverInitialise((uint8)i, pOnStepping);
        } else {
          m_nDirection[i] = 0;
          m_fLength[i] = pOnStepping->fTime[i];
          float frameTime = m_pGui.m_pPointer->GetFrameTime();
          m_fStartTime[i] = frameTime;
          m_fEndTime[i] = frameTime + m_fLength[i];
        }
      }
    }
    nOnStepping = m_pBaseData->nOnStepping;
  }
  SMenuEffect *pEffect;
  if (nOnStepping < 0) {
    pEffect = nullptr;
  } else {
    pEffect = m_pGui.m_pPointer->GetEffectMemory(nOnStepping);
  }
  EMenuEffectStage next = eMenuEffectStage_ProcessStepping;
  if (pEffect == nullptr) next = eMenuEffectStage_ProcessDeactivate;
  m_pCurEffect = pEffect;
  m_eStage = next;
}
processStepping : {
  if (m_pCurEffect == nullptr) return;
  for (unsigned int i = 0; i < 2; i = (i + 1) & 0xff) {
    unsigned short type = m_pCurEffect->nType[i];
    switch (type) {
    case 10: AlphaBlendingStep((uint8)i); break;
    case 0xb: ScalingStep((uint8)i); break;
    case 0xc: KerningStep((uint8)i); break;
    case 0xd: ScaleUpStep((uint8)i); break;
    case 0xe: ScaleDownStep((uint8)i); break;
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16: EffectMoverStep((uint8)i); break;
    default: break;
    }
  }
  return;
}
enterDeactivate : {
  SMenuEffect *pEffect;
  if (m_pBaseData->nOnDeactivate < 0) {
    pEffect = nullptr;
  } else {
    pEffect = m_pGui.m_pPointer->GetEffectMemory(m_pBaseData->nOnDeactivate);
  }
  m_pCurEffect = pEffect;
  EMenuEffectStage next;
  if (pEffect != nullptr) {
    DeactivateInitialise();
    next = eMenuEffectStage_ProcessDeactivate;
  } else {
    next = eMenuEffectStage_DeactivateFinished;
  }
  m_eStage = next;
}
processDeactivate : {
  SMenuEffect *pEffect = m_pCurEffect;
  if (pEffect == nullptr) {
    m_eStage = eMenuEffectStage_DeactivateFinished;
    return;
  }
  unsigned short type0 = pEffect->nType[0];
  if (type0 == 0x10) {
    if (this->FadeStep(0, pEffect)) m_eStage = eMenuEffectStage_DeactivateFinished;
    return;
  }
  if (type0 < 0x11) {
    if (type0 != 0xf) {
      m_eStage = eMenuEffectStage_DeactivateFinished;
      return;
    }
    SMenuEffect *pReverse = m_pReverse;
    if (pReverse == nullptr) return;
    unsigned short reverseType = pReverse->nType[0];
    if (reverseType == 0x10) {
      if (this->FadeStep(0, pReverse)) m_eStage = eMenuEffectStage_DeactivateFinished;
      return;
    }
    if (reverseType < 0x10) return;
    if (reverseType >= 0x13) return;
    if (SlideStep(pReverse, true)) m_eStage = eMenuEffectStage_DeactivateFinished;
    return;
  }
  if (type0 >= 0x13) {
    m_eStage = eMenuEffectStage_DeactivateFinished;
    return;
  }
  SlideStep(pEffect, false);
  if (m_eSlideState == eMenuSlideState_Completed) {
    m_eStage = eMenuEffectStage_DeactivateFinished;
  }
  return;
}
}

// 0x1e8bc0 CMenuEffects::FadeInitialise
void CMenuEffects::FadeInitialise(bool bSkipActivateStage, uint8 nEffectNum, struct SMenuEffect *pEffect) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMenuEffect *pEffect;
	// uint8 nEffectNum;
  IMenuGUI *pIVar1;
  float bITCAST;
  
  if (pEffect->nType[nEffectNum] == 1) {
    if (bSkipActivateStage) {
      AP_F4((this->m_BaseEffCurData).v4Colour.m_Vector)[3] = 1.0f;
      this->m_fEndTime[nEffectNum] = 0.0f;
      this->m_fStartTime[nEffectNum] = 0.0f;
      this->m_fLength[nEffectNum] = 0.0f;
      return;
    }
    AP_F4((this->m_BaseEffCurData).v4Colour.m_Vector)[3] = 0.0f;
  }
  this->m_fLength[nEffectNum] = this->m_pCurEffect->fTime[nEffectNum];
  pIVar1 = (this->m_pGui).m_pPointer;
  bITCAST = BITCAST(float,pIVar1->GetFrameTime());
  this->m_fStartTime[nEffectNum] = bITCAST;
  this->m_fEndTime[nEffectNum] = bITCAST + this->m_fLength[nEffectNum];
  return;
}

// 0x1e8c90 CMenuEffects::FadeStep
bool CMenuEffects::FadeStep(uint8 nEffectNum, struct SMenuEffect *pEffect) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fExt;
	// MAreal fAmount;
  IMenuGUI *pIVar1;
  bool bVar3;
  float fVar4;
  
  pIVar1 = (this->m_pGui).m_pPointer;
  fVar4 = BITCAST(float,pIVar1->GetFrameTime());
  if (fVar4 < this->m_fEndTime[nEffectNum]) {
    pIVar1 = (this->m_pGui).m_pPointer;
    fVar4 = BITCAST(float,pIVar1->GetFrameTime());
    fVar4 = (fVar4 - this->m_fStartTime[nEffectNum]) / this->m_fLength[nEffectNum];
    if (pEffect->nType[nEffectNum] != 1) {
      fVar4 = 1.0f - fVar4;
    }
    AP_F4((this->m_BaseEffCurData).v4Colour.m_Vector)[3] = fVar4;
    bVar3 = false;
  }
  else {
    if (pEffect->nType[nEffectNum] == 1) {
      AP_F4((this->m_BaseEffCurData).v4Colour.m_Vector)[3] = 1.0f;
    }
    else {
      AP_F4((this->m_BaseEffCurData).v4Colour.m_Vector)[3] = 0.0f;
    }
    bVar3 = true;
  }
  return bVar3;
}

// 0x1e8da0 CMenuEffects::KerningStep
void CMenuEffects::KerningStep(uint8 nEffectNum) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMenuEffect *pEffect;
	// uint8 nEffectNum;
	// MAreal fExt;
	// MAreal fAmount;
  IMenuGUI *pIVar1;
  signed char *psVar3;
  float fVar4;
  float fVar5;
  MAreal MVar6;
  
  psVar3 = this->m_nDirection + nEffectNum;
  if (*psVar3 == '\0') {
    *psVar3 = '\x01';
    (this->m_BaseEffCurData).fSpacing = 0.0f;
    this->m_fLength[nEffectNum] = this->m_pCurEffect->fTime[nEffectNum];
    pIVar1 = (this->m_pGui).m_pPointer;
    fVar4 = BITCAST(float,pIVar1->GetFrameTime());
    this->m_fStartTime[nEffectNum] = fVar4;
    this->m_fEndTime[nEffectNum] = fVar4 + this->m_fLength[nEffectNum];
  }
  else {
    pIVar1 = (this->m_pGui).m_pPointer;
    fVar4 = BITCAST(float,pIVar1->GetFrameTime());
    if (fVar4 < this->m_fEndTime[nEffectNum]) {
      pIVar1 = (this->m_pGui).m_pPointer;
      fVar5 = BITCAST(float,pIVar1->GetFrameTime());
      fVar4 = this->m_pCurEffect->fData[nEffectNum];
      fVar5 = fVar4 * ((fVar5 - this->m_fStartTime[nEffectNum]) / this->m_fLength[nEffectNum]);
      if (*psVar3 < '\x01') {
        (this->m_BaseEffCurData).fSpacing = fVar4 - fVar5;
      }
      else {
        (this->m_BaseEffCurData).fSpacing = fVar5;
      }
    }
    else {
      if (*psVar3 < '\0') {
        MVar6 = 0.0f;
      }
      else {
        MVar6 = this->m_pCurEffect->fData[nEffectNum];
      }
      (this->m_BaseEffCurData).fSpacing = MVar6;
      this->m_nDirection[nEffectNum] = -this->m_nDirection[nEffectNum];
      this->m_fLength[nEffectNum] = this->m_pCurEffect->fTime[nEffectNum];
      pIVar1 = (this->m_pGui).m_pPointer;
      fVar4 = BITCAST(float,pIVar1->GetFrameTime());
      this->m_fStartTime[nEffectNum] = fVar4;
      this->m_fEndTime[nEffectNum] = fVar4 + this->m_fLength[nEffectNum];
    }
  }
  return;
}

// 0x1e8f70 CMenuEffects::ScalingStep
void CMenuEffects::ScalingStep(uint8 nEffectNum) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMenuEffect *pEffect;
	// uint8 nEffectNum;
	// MAreal fExt;
	// MAreal fAmount;
  IMenuGUI *pIVar1;
  signed char *psVar3;
  float fVar4;
  MAreal MVar5;
  float fVar6;
  
  psVar3 = this->m_nDirection + nEffectNum;
  if (*psVar3 == '\0') {
    *psVar3 = -1;
    (this->m_BaseEffCurData).fScale = 1.0f;
    this->m_fLength[nEffectNum] = this->m_pCurEffect->fTime[nEffectNum];
    pIVar1 = (this->m_pGui).m_pPointer;
    fVar4 = BITCAST(float,pIVar1->GetFrameTime());
    this->m_fStartTime[nEffectNum] = fVar4;
    this->m_fEndTime[nEffectNum] = fVar4 + this->m_fLength[nEffectNum];
  }
  else {
    pIVar1 = (this->m_pGui).m_pPointer;
    fVar4 = BITCAST(float,pIVar1->GetFrameTime());
    if (fVar4 < this->m_fEndTime[nEffectNum]) {
      pIVar1 = (this->m_pGui).m_pPointer;
      fVar4 = BITCAST(float,pIVar1->GetFrameTime());
      fVar6 = this->m_pCurEffect->fData[nEffectNum];
      fVar4 = (1.0f - fVar6) *
              ((fVar4 - this->m_fStartTime[nEffectNum]) / this->m_fLength[nEffectNum]);
      if (*psVar3 < '\0') {
        (this->m_BaseEffCurData).fScale = 1.0f - fVar4;
      }
      else {
        (this->m_BaseEffCurData).fScale = fVar6 + fVar4;
      }
    }
    else {
      if (*psVar3 < '\0') {
        MVar5 = this->m_pCurEffect->fData[nEffectNum];
      }
      else {
        MVar5 = 1.0f;
      }
      (this->m_BaseEffCurData).fScale = MVar5;
      this->m_nDirection[nEffectNum] = -this->m_nDirection[nEffectNum];
      this->m_fLength[nEffectNum] = this->m_pCurEffect->fTime[nEffectNum];
      pIVar1 = (this->m_pGui).m_pPointer;
      fVar4 = BITCAST(float,pIVar1->GetFrameTime());
      this->m_fStartTime[nEffectNum] = fVar4;
      this->m_fEndTime[nEffectNum] = fVar4 + this->m_fLength[nEffectNum];
    }
  }
  return;
}

// 0x1e9160 CMenuEffects::AlphaBlendingStep
void CMenuEffects::AlphaBlendingStep(uint8 nEffectNum) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMenuEffect *pEffect;
	// uint8 nEffectNum;
	// MAreal fExt;
	// MAreal fAmount;
  IMenuGUI *pIVar1;
  SMenuEffect *pEffect;
  signed char *psVar4;
  float fVar5;
  float fVar6;
  float v4Colour_w;
  
  psVar4 = this->m_nDirection + nEffectNum;
  if (*psVar4 == '\0') {
    *psVar4 = -1;
    pEffect = this->m_pCurEffect;
    AP_F4((this->m_BaseEffCurData).v4Colour.m_Vector)[3] = AP_F4((this->m_pBaseData->v4Colour).m_Vector)[3];
    this->m_fLength[nEffectNum] = pEffect->fTime[nEffectNum];
    pIVar1 = (this->m_pGui).m_pPointer;
    fVar5 = BITCAST(float,pIVar1->GetFrameTime());
    this->m_fStartTime[nEffectNum] = fVar5;
    this->m_fEndTime[nEffectNum] = fVar5 + this->m_fLength[nEffectNum];
  }
  else {
    pIVar1 = (this->m_pGui).m_pPointer;
    fVar5 = BITCAST(float,pIVar1->GetFrameTime());
    if (fVar5 < this->m_fEndTime[nEffectNum]) {
      pIVar1 = (this->m_pGui).m_pPointer;
      fVar5 = BITCAST(float,pIVar1->GetFrameTime());
      fVar6 = this->m_pCurEffect->fData[nEffectNum] * 0.003921569f;
      v4Colour_w = AP_F4((this->m_pBaseData->v4Colour).m_Vector)[3];
      fVar5 = (v4Colour_w - fVar6) *
              ((fVar5 - this->m_fStartTime[nEffectNum]) / this->m_fLength[nEffectNum]);
      if (*psVar4 < '\0') {
        AP_F4((this->m_BaseEffCurData).v4Colour.m_Vector)[3] = v4Colour_w - fVar5;
      }
      else {
        AP_F4((this->m_BaseEffCurData).v4Colour.m_Vector)[3] = fVar6 + fVar5;
      }
    }
    else {
      if (*psVar4 < '\0') {
        fVar5 = this->m_pCurEffect->fData[nEffectNum] * 0.003921569f;
      }
      else {
        fVar5 = AP_F4((this->m_pBaseData->v4Colour).m_Vector)[3];
      }
      AP_F4((this->m_BaseEffCurData).v4Colour.m_Vector)[3] = fVar5;
      this->m_nDirection[nEffectNum] = -this->m_nDirection[nEffectNum];
      this->m_fLength[nEffectNum] = this->m_pCurEffect->fTime[nEffectNum];
      pIVar1 = (this->m_pGui).m_pPointer;
      fVar5 = BITCAST(float,pIVar1->GetFrameTime());
      this->m_fStartTime[nEffectNum] = fVar5;
      this->m_fEndTime[nEffectNum] = fVar5 + this->m_fLength[nEffectNum];
    }
  }
  return;
}

// 0x1e9370 CMenuEffects::SlideStep
bool CMenuEffects::SlideStep(struct SMenuEffect *pEffect, bool bReverse) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fExt;
	// MAreal fAmount;
  ushort uVar1;
  IMenuGUI *pIVar2;
  SMenuBaseExpData *pSVar4;
  float fVar5;
  MAreal MVar6;
  float fVar7;
  
  if (this->m_eSlideState == eMenuSlideState_Completed) {
    return true;
  }
  uVar1 = pEffect->nType[0];
  if (uVar1 == 3) {
    pIVar2 = (this->m_pGui).m_pPointer;
    fVar5 = BITCAST(float,pIVar2->GetFrameTime());
    if (fVar5 < this->m_fEndTime[0]) {
      pIVar2 = (this->m_pGui).m_pPointer;
      fVar5 = BITCAST(float,pIVar2->GetFrameTime());
      fVar7 = this->m_pBackup->fY;
      pSVar4 = this->m_pBaseData;
      MVar6 = fVar7 + (pEffect->fData[0] - fVar7) *
                      ((fVar5 - this->m_fStartTime[0]) / this->m_fLength[0]);
LAB_001e962c:
      pSVar4->fTopLeftY = MVar6;
      this->m_eSlideState = eMenuSlideState_Sliding;
      return false;
    }
    MVar6 = pEffect->fData[0];
LAB_001e9638:
    this->m_pBaseData->fTopLeftY = MVar6;
  }
  else {
    if (uVar1 < 4) {
      if (uVar1 != 2) goto LAB_001e9648;
      pIVar2 = (this->m_pGui).m_pPointer;
      fVar5 = BITCAST(float,pIVar2->GetFrameTime());
      if (fVar5 < this->m_fEndTime[0]) {
        pIVar2 = (this->m_pGui).m_pPointer;
        fVar5 = BITCAST(float,pIVar2->GetFrameTime());
        fVar7 = this->m_pBackup->fX;
        pSVar4 = this->m_pBaseData;
        MVar6 = fVar7 + (pEffect->fData[0] - fVar7) *
                        ((fVar5 - this->m_fStartTime[0]) / this->m_fLength[0]);
LAB_001e94fc:
        pSVar4->fTopLeftX = MVar6;
        this->m_eSlideState = eMenuSlideState_Sliding;
        return false;
      }
      MVar6 = pEffect->fData[0];
    }
    else {
      if (uVar1 != 0x11) {
        if (uVar1 != 0x12) goto LAB_001e9648;
        pIVar2 = (this->m_pGui).m_pPointer;
        fVar5 = BITCAST(float,pIVar2->GetFrameTime());
        if (fVar5 < this->m_fEndTime[0]) {
          pIVar2 = (this->m_pGui).m_pPointer;
          fVar5 = BITCAST(float,pIVar2->GetFrameTime() );
          fVar5 = fVar5 - this->m_fStartTime[0];
          if (bReverse) {
            MVar6 = pEffect->fData[0] +
                    (this->m_pBackup->fY - pEffect->fData[0]) * (fVar5 / this->m_fLength[0]);
          }
          else {
            MVar6 = this->m_fInitialSlideOutPos +
                    (pEffect->fData[0] - this->m_fInitialSlideOutPos) * (fVar5 / this->m_fLength[0])
            ;
          }
          pSVar4 = this->m_pBaseData;
          goto LAB_001e962c;
        }
        MVar6 = pEffect->fData[0];
        goto LAB_001e9638;
      }
      pIVar2 = (this->m_pGui).m_pPointer;
      fVar5 = BITCAST(float,pIVar2->GetFrameTime());
      if (fVar5 < this->m_fEndTime[0]) {
        pIVar2 = (this->m_pGui).m_pPointer;
        fVar5 = BITCAST(float,pIVar2->GetFrameTime());
        fVar5 = fVar5 - this->m_fStartTime[0];
        if (bReverse) {
          MVar6 = pEffect->fData[0] +
                  (this->m_pBackup->fX - pEffect->fData[0]) * (fVar5 / this->m_fLength[0]);
        }
        else {
          MVar6 = this->m_fInitialSlideOutPos +
                  (pEffect->fData[0] - this->m_fInitialSlideOutPos) * (fVar5 / this->m_fLength[0]);
        }
        pSVar4 = this->m_pBaseData;
        goto LAB_001e94fc;
      }
      MVar6 = pEffect->fData[0];
    }
    this->m_pBaseData->fTopLeftX = MVar6;
  }
LAB_001e9648:
  this->m_eSlideState = eMenuSlideState_Completed;
  return true;
}

// 0x1e9668 CMenuEffects::ButtonEffectReset
void CMenuEffects::ButtonEffectReset() {
  // locals in the PS2 build (incl. inlined callees):
  // int32 nIndex;
  // uint8 i;
  // uint8 nEffectNum;
  SMenuEffect *pEffect;
  if (m_pBaseData->nOnActivate < 0) {
    pEffect = nullptr;
  } else {
    pEffect = m_pGui.m_pPointer->GetEffectMemory(m_pBaseData->nOnActivate);
  }
  m_pCurEffect = pEffect;
  for (unsigned int i = 0; i < 2; i = (i + 1) & 0xff) {
    pEffect = m_pCurEffect;
    if (pEffect != nullptr && pEffect->nType[i] == 1) {
      FadeInitialise(true, (uint8)i, pEffect);
    }
  }
  if (m_pBaseData->nOnStepping < 0) {
    pEffect = nullptr;
  } else {
    pEffect = m_pGui.m_pPointer->GetEffectMemory(m_pBaseData->nOnStepping);
  }
  m_pCurEffect = pEffect;
  for (unsigned int i = 0; i < 2; i = (i + 1) & 0xff) {
    pEffect = m_pCurEffect;
    if (pEffect == nullptr) continue;
    unsigned short type = pEffect->nType[i];
    if (type == 0xe) {
      m_nDirection[i] = 1;
    } else if (type == 0xd) {
      m_nDirection[i] = 0;
    } else if (type >= 0x13 && type < 0x17) {
      m_fLength[i] = pEffect->fTime[i];
      float frameTime = m_pGui.m_pPointer->GetFrameTime();
      m_fStartTime[i] = frameTime;
      m_fEndTime[i] = frameTime + m_fLength[i];
    }
  }
}

// 0x1e9850 CMenuEffects::ScaleUpStep
void CMenuEffects::ScaleUpStep(uint8 nEffectNum) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMenuEffect *pEffect;
	// uint8 nEffectNum;
	// MAreal fExt;
	// MAreal fAmount;
  IMenuGUI *pIVar1;
  float fVar3;
  
  if (this->m_nDirection[nEffectNum] == '\0') {
    this->m_nDirection[nEffectNum] = -1;
    (this->m_BaseEffCurData).fScale = 1.0f;
    this->m_fLength[nEffectNum] = this->m_pCurEffect->fTime[nEffectNum];
    pIVar1 = (this->m_pGui).m_pPointer;
    fVar3 = BITCAST(float,pIVar1->GetFrameTime());
    this->m_fStartTime[nEffectNum] = fVar3;
    this->m_fEndTime[nEffectNum] = fVar3 + this->m_fLength[nEffectNum];
  }
  else {
    pIVar1 = (this->m_pGui).m_pPointer;
    fVar3 = BITCAST(float,pIVar1->GetFrameTime());
    if (fVar3 < this->m_fEndTime[nEffectNum]) {
      pIVar1 = (this->m_pGui).m_pPointer;
      fVar3 = BITCAST(float,pIVar1->GetFrameTime());
      (this->m_BaseEffCurData).fScale =
           (this->m_pCurEffect->fData[nEffectNum] - 1.0f) *
           ((fVar3 - this->m_fStartTime[nEffectNum]) / this->m_fLength[nEffectNum]) + 1.0f;
    }
  }
  return;
}

// 0x1e9980 CMenuEffects::ScaleDownStep
void CMenuEffects::ScaleDownStep(uint8 nEffectNum) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 nEffectNum;
	// MAreal fExt;
	// MAreal fAmount;
  IMenuGUI *pIVar1;
  SMenuEffect *pCurEffect;
  signed char *psVar4;
  float fVar5;
  
  psVar4 = this->m_nDirection + nEffectNum;
  if (*psVar4 == '\x01') {
    *psVar4 = -1;
    pCurEffect = this->m_pCurEffect;
    (this->m_BaseEffCurData).fScale = pCurEffect->fData[nEffectNum];
    this->m_fLength[nEffectNum] = pCurEffect->fTime[nEffectNum];
    pIVar1 = (this->m_pGui).m_pPointer;
    fVar5 = BITCAST(float,pIVar1->GetFrameTime());
    this->m_fStartTime[nEffectNum] = fVar5;
    this->m_fEndTime[nEffectNum] = fVar5 + this->m_fLength[nEffectNum];
  }
  else {
    pIVar1 = (this->m_pGui).m_pPointer;
    fVar5 = BITCAST(float,pIVar1->GetFrameTime());
    if ((fVar5 < this->m_fEndTime[nEffectNum]) && (*psVar4 == -1)) {
      pIVar1 = (this->m_pGui).m_pPointer;
      fVar5 = BITCAST(float,pIVar1->GetFrameTime());
      (this->m_BaseEffCurData).fScale =
           (this->m_pCurEffect->fData[nEffectNum] - 1.0f) *
           (1.0f - (fVar5 - this->m_fStartTime[nEffectNum]) / this->m_fLength[nEffectNum]) + 1.0f;
    }
  }
  return;
}

// 0x1e9ac8 CMenuEffects::EffectMoverInitialise
void CMenuEffects::EffectMoverInitialise(uint8 nEffectNum, struct SMenuEffect *pEffect) {
  // locals in the PS2 build (incl. inlined callees):
  // struct SMenuEffect *pEffect;
  // uint8 nEffectNum;
  unsigned short type = pEffect->nType[nEffectNum];
  if (type == 0x14) {
    m_nDirection[nEffectNum] = 1;
  } else if (type == 0x13) {
    m_nDirection[nEffectNum] = 0;
  } else if (type == 0x15) {
    m_nDirection[nEffectNum] = 2;
  } else if (type == 0x16) {
    m_nDirection[nEffectNum] = 3;
  } else {
    m_nDirection[nEffectNum] = 4;
  }
  m_fLength[nEffectNum] = pEffect->fTime[nEffectNum];
  float frameTime = m_pGui.m_pPointer->GetFrameTime();
  m_fStartTime[nEffectNum] = frameTime;
  m_fEndTime[nEffectNum] = frameTime + m_fLength[nEffectNum];
}

// 0x1e9bc0 CMenuEffects::EffectMoverStep
void CMenuEffects::EffectMoverStep(uint8 nEffectNum) {
  // locals in the PS2 build (incl. inlined callees):
  // MAreal fExt;
  // MAreal fCurrentDuration;
  float elapsed = m_pGui.m_pPointer->GetFrameTime();
  float fraction = (elapsed - m_fStartTime[nEffectNum]) / m_fLength[nEffectNum];
  float now = m_pGui.m_pPointer->GetFrameTime();
  if (!(now < m_fEndTime[nEffectNum])) {
    float duration = m_pCurEffect->fTime[nEffectNum];
    m_fLength[nEffectNum] = duration;
    float start = m_fStartTime[nEffectNum] + duration;
    m_fStartTime[nEffectNum] = start;
    m_fEndTime[nEffectNum] = start + m_fLength[nEffectNum];
    return;
  }
  const float twoPi = BITCAST(float, 0x40c90fdbu);
  const float halfPi = BITCAST(float, 0x3fc90fdbu);
  float value;
  switch ((unsigned char)m_nDirection[nEffectNum]) {
  case 0:
    value = vu0_cos(fraction * twoPi + halfPi);
    m_fOffsetData[0] = value * m_pCurEffect->fData[nEffectNum];
    break;
  case 1:
    value = vu0_sin(fraction * twoPi);
    m_fOffsetData[0] = value * m_pCurEffect->fData[nEffectNum];
    break;
  case 2:
    value = vu0_cos(fraction * twoPi + halfPi);
    m_fOffsetData[1] = value * m_pCurEffect->fData[nEffectNum];
    break;
  case 3:
    value = vu0_sin(fraction * twoPi);
    m_fOffsetData[1] = value * m_pCurEffect->fData[nEffectNum];
    break;
  default:
    break;
  }
}

// 0x1e9de0 CMenuEffects::CMenuEffects
CMenuEffects::CMenuEffects() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 i;
  float *pfVar1;
  signed char *psVar2;
  int i;

  memset((void *)&m_BaseEffCurData, 0, 0x20);
  this->m_pReverse = nullptr;
  i = 1;
  (this->m_pGui).m_pPointer = nullptr;
  pfVar1 = this->m_fLength;
  this->m_pBaseData = nullptr;
  psVar2 = this->m_nDirection;
  this->m_pCurEffect = nullptr;
  this->m_eStage = eMenuEffectStage_EnterActivate;
  this->m_eSlideState = eMenuSlideState_Idle;
  do {
    pfVar1[-4] = 0.0f;
    i = i + -1;
    pfVar1[-2] = 0.0f;
    *pfVar1 = 0.0f;
    *psVar2 = '\0';
    pfVar1 = pfVar1 + 1;
    psVar2 = psVar2 + 1;
  } while (-1 < i);
  this->m_fOffsetData[0] = 0.0f;
  this->m_fOffsetData[1] = 0.0f;
}

// 0x1e9e70 CMenuEffects::~CMenuEffects
CMenuEffects::~CMenuEffects() {
  bool bVar1;

  if (this->m_pReverse != nullptr) {
    if ((_7hamster_g_aSingletons[ESingletonType_SpoolManager] == 0) || (bVar1 = ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferIsLocked(), !bVar1)) {
      __builtin_delete(this->m_pReverse);
      this->m_pReverse = nullptr;
    }
    else {
      ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferFree(this->m_pReverse);
      this->m_pReverse = nullptr;
    }
  }
  return;
}

// 0x1e9f18 CMenuEffects::SetOffset
void CMenuEffects::SetOffset(MAreal pOffsetDataX, MAreal pOffsetDataY) {
  this->m_fOffsetData[1] = pOffsetDataY;
  this->m_fOffsetData[0] = pOffsetDataX;
  return;
}

// 0x1e9f30 CMenuEffects::EnterDeactivateStage
void CMenuEffects::EnterDeactivateStage() {
  this->m_eStage = eMenuEffectStage_EnterDeactivate;
  return;
}

// 0x1e9f40 CMenuEffects::IsDeactivateStageFinished
bool CMenuEffects::IsDeactivateStageFinished() {
  return this->m_eStage == eMenuEffectStage_DeactivateFinished;
}

// 0x1e9f50 CMenuEffects::Reset
void CMenuEffects::Reset(bool bSkipActivateStage) {
  this->Initialise(CAutoPtr_IMenuGUI_int_{(decltype(CAutoPtr_IMenuGUI_int_::m_pPointer))((this->m_pGui).m_pPointer)}, this->m_pBaseData, this->m_pBackup, bSkipActivateStage);
  return;
}

// 0x1e9f78 CMenuEffects::GetSlideState
EMenuSlideState CMenuEffects::GetSlideState() {
  return this->m_eSlideState;
}

// 0x1e9f80 CMenuEffects::SlideInitialise
void CMenuEffects::SlideInitialise(bool bSkipActivateStage, struct SMenuEffect *pEffect) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMenuEffect *pEffect;
  IMenuGUI *pIVar1;
  float bITCAST;
  
  if (bSkipActivateStage) {
    if (pEffect->nType[0] == 2) {
      this->m_pBaseData->fTopLeftX = this->m_pCurEffect->fData[0];
      this->m_eSlideState = eMenuSlideState_Completed;
    }
    else if (pEffect->nType[0] == 3) {
      this->m_pBaseData->fTopLeftY = this->m_pCurEffect->fData[0];
      this->m_eSlideState = eMenuSlideState_Completed;
    }
  }
  else {
    pIVar1 = (this->m_pGui).m_pPointer;
    this->m_eSlideState = eMenuSlideState_Sliding;
    this->m_fLength[0] = pEffect->fTime[0];
    bITCAST = BITCAST(float,pIVar1->GetFrameTime());
    this->m_fStartTime[0] = bITCAST;
    this->m_fEndTime[0] = bITCAST + this->m_fLength[0];
  }
  return;
}

