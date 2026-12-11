// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Hud/Bar/Control/LifeNode_HUDBarControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Hud/Bar/Control/LifeNode_HUDBarControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1bd878 CLifeNode_HUDBarControl::OnInitialise
void CLifeNode_HUDBarControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int iIndex;
	// float fValue;
	// EType__10_7258 eEra;
	// long long dummy;
	// uint128_t t1;
	// uint128_t t2;
  CGameOverlay *pCVar1;
  EOverlayGroup EVar2;
  EOverlayID EVar3;
  long lVar4;
  EOverlayID EVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int iIndex;
  float fValue;
  
  fVar8 = 1.0f;
  lVar4 = ((CInitialisationData *)(_7hamster_g_aSingletons[0x4e]))->GetEra();
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Index", iIndex);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", this->m_iActivity);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Value", fValue);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetVector3((char *)"Colour", this->m_colour);
  fVar6 = AP_F4((this->m_colour).m_Vector)[1];
  fVar7 = AP_F4((this->m_colour).m_Vector)[2];
  AP_F4((this->m_colour).m_Vector)[0] = AP_F4((this->m_colour).m_Vector)[0];
  AP_F4((this->m_colour).m_Vector)[1] = fVar6;
  AP_F4((this->m_colour).m_Vector)[2] = fVar7;
  AP_F4((this->m_colour).m_Vector)[3] = fVar8 * 1.0f;
  this->m_iValue = (int)(fValue * 100.0001f);
  if (iIndex == 2) {
    if (lVar4 == 0) {
      EVar2 = GROUPID_BAR2;
    }
    else {
      EVar2 = GROUPID_BAR2;
      if (lVar4 == 1) {
        EVar2 = GROUPID_06BAR2;
      }
    }
    this->m_eGroupIndex = EVar2;
    EVar3 = OVERLAYID_BAR2TEXT;
    EVar5 = OVERLAYID_BAR2FILLER;
  }
  else if (iIndex < 3) {
    if (iIndex != 1) goto LAB_001bda08;
    EVar2 = GROUPID_BAR1;
    if ((lVar4 != 0) && (lVar4 == 1)) {
      EVar2 = GROUPID_06BAR1;
    }
    this->m_eGroupIndex = EVar2;
    EVar3 = OVERLAYID_BAR1TEXT;
    EVar5 = OVERLAYID_BAR1FILLER;
  }
  else {
    if (iIndex != 3) goto LAB_001bda08;
    if (lVar4 == 0) {
      EVar2 = GROUPID_BAR3;
    }
    else {
      EVar2 = GROUPID_BAR3;
      if (lVar4 == 1) {
        EVar2 = GROUPID_06BAR3;
      }
    }
    this->m_eGroupIndex = EVar2;
    EVar3 = OVERLAYID_BAR3TEXT;
    EVar5 = OVERLAYID_BAR3FILLER;
  }
  this->m_eTextIndex = EVar3;
  this->m_eFillerIndex = EVar5;
LAB_001bda08:
  pCVar1 = (*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piGameOverlay.m_pPointer);
  this->m_bHasChangedColour = false;
  (this->m_piOverlay).m_pPointer = pCVar1;
  AP_F4((this->m_defaultColour).m_Vector)[0] = 0.0f;
  AP_F4((this->m_defaultColour).m_Vector)[1] = 1.0f;
  AP_F4((this->m_defaultColour).m_Vector)[2] = 0.0f;
  AP_F4((this->m_defaultColour).m_Vector)[3] = 1.0f;
  return;
}

// 0x1bda48 CLifeNode_HUDBarControl::OnEnable
void CLifeNode_HUDBarControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bIsAutoUpdateBar;
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  bool bIsAutoUpdateBar;
  int32 iVar2;
  CGameOverlay *this_00;
  EOverlayID eWhichOverlay;
  int iVal1;
  
  bIsAutoUpdateBar = ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::IsAutoUpdateOverlay(this->m_eFillerIndex);
  switch(this->m_iActivity) {
  case 1:
    if (bIsAutoUpdateBar) {
      *wireToFire__p = eWire_Success;
      goto LAB_001bdbc0;
    }
    iVal1 = this->m_iValue;
    this_00 = (this->m_piOverlay).m_pPointer;
    eWhichOverlay = this->m_eFillerIndex;
    break;
  case 2:
    if (bIsAutoUpdateBar) {
      *wireToFire__p = eWire_Success;
      goto LAB_001bdbc0;
    }
    iVar2 = ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::GetValueFromOverlayElement(this->m_eFillerIndex);
    eWhichOverlay = this->m_eFillerIndex;
    this_00 = (this->m_piOverlay).m_pPointer;
    iVal1 = iVar2 + this->m_iValue;
    break;
  case 3:
    if (bIsAutoUpdateBar) {
      *wireToFire__p = eWire_Success;
      goto LAB_001bdbc0;
    }
    iVar2 = ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::GetValueFromOverlayElement(this->m_eFillerIndex);
    eWhichOverlay = this->m_eFillerIndex;
    this_00 = (this->m_piOverlay).m_pPointer;
    iVal1 = iVar2 - this->m_iValue;
    break;
  case 4:
    ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::DisableOverlayGroup(this->m_eGroupIndex);
    ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::DisableOverlayElement(this->m_eTextIndex);
    ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::DisableOverlayElement(this->m_eFillerIndex);
    ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::DeActivateAutoUpdateOverlay(this->m_eFillerIndex);
    *wireToFire__p = eWire_Success;
    goto LAB_001bdbc0;
  case 5:
    ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::EnableOverlayGroup(this->m_eGroupIndex);
    *wireToFire__p = eWire_Success;
    goto LAB_001bdbc0;
  case 6:
    ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::DisableOverlayGroup(this->m_eGroupIndex);
    *wireToFire__p = eWire_Success;
    goto LAB_001bdbc0;
  case 7:
    ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::SetOverlayColour(this->m_eFillerIndex, AP_VEC<MAv4ref>(*&(this->m_colour).m_Vector));
    this->m_bHasChangedColour = true;
  default:
switchD_001bda9c_default:
    *wireToFire__p = eWire_Success;
    goto LAB_001bdbc0;
  case 8:
    ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::SetOverlayColour(this->m_eFillerIndex, AP_VEC<MAv4ref>(*&(this->m_defaultColour).m_Vector));
    goto switchD_001bda9c_default;
  }
  ((CGameOverlay *)(this_00))->CGameOverlay::AssignValuesToOverlayElement(eWhichOverlay, iVal1, 0, 0, 0);
  *wireToFire__p = eWire_Success;
LAB_001bdbc0:
  *enabled__p = false;
  return;
}

// 0x1bdc20 CLifeNode_HUDBarControl::~CLifeNode_HUDBarControl
CLifeNode_HUDBarControl::~CLifeNode_HUDBarControl() {

  if (this->m_bHasChangedColour != false) {
    ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->CGameOverlay::SetOverlayColour(this->m_eFillerIndex, AP_VEC<MAv4ref>(*&(this->m_defaultColour).m_Vector));
  }

  return;
}

// 0x1bdc80 CLifeNode_HUDBarControl::OnDisable
void CLifeNode_HUDBarControl::OnDisable() {
  return;
}

