// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/VEdit/LifeNode_VeditControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/VEdit/LifeNode_VeditControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c9bf0 CLifeNode_VeditControl::OnEnable
void CLifeNode_VeditControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  bool bVar1;
  int iVar2;
  
  bVar1 = (this)->IsEnabled();
  if (bVar1) {
    return;
  }
  switch(this->m_activity) {
  case 3:
    ((SimulationInputManager *)(_7hamster_g_aSingletons[0x74]))->Reconnect();
    ((VisualsInputManager *)(_7hamster_g_aSingletons[0x75]))->Reconnect();
    ((FrontendInputManager *)(_7hamster_g_aSingletons[0x76]))->Reconnect();
    ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->EnableInput(0);
    _12garage_store_bBypassCharacterDraw = true;
    ((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"vedit_enter", CAutoPtr_IUserCommand_int_{nullptr});
    *enabled__p = true;
    return;
  case 4:
    garage_store__SetFreeOfCharge(true);
    *enabled__p = false;
    break;
  case 5:
    garage_store__SetFreeOfCharge(false);
    *enabled__p = false;
    break;
  case 6:
    garage_store__SetTutorial(true);
    *enabled__p = false;
    break;
  case 7:
    garage_store__SetTutorial(false);
    *enabled__p = false;
    break;
  case 8:
    if ((this->m_flags & 0x200000U) != 0) {
      veditGarage__EnableGarageOption(eGarageOptions_Accessories,false);
    }
    if ((this->m_flags & 0x80000U) != 0) {
      veditGarage__EnableGarageOption(eGarageOptions_Bodywork,false);
    }
    if ((this->m_flags & 0x800000U) != 0) {
      veditGarage__EnableGarageOption(eGarageOptions_Teleport,false);
    }
    if ((this->m_flags & 0x20000U) != 0) {
      veditGarage__EnableGarageOption(eGarageOptions_MaskID,false);
    }
    if ((this->m_flags & 0x100000U) != 0) {
      veditGarage__EnableGarageOption(eGarageOptions_PerformanceParts,false);
    }
    if ((this->m_flags & 0x10000U) != 0) {
      veditGarage__EnableGarageOption(eGarageOptions_Repair,false);
    }
    if ((this->m_flags & 0x400000U) != 0) {
      veditGarage__EnableGarageOption(eGarageOptions_Respray,false);
    }
    if ((this->m_flags & 0x1000000U) != 0) {
      veditGarage__EnableGarageOption(eGarageOptions_Safehouse,false);
    }
    if ((this->m_flags & 0x40000U) != 0) {
      veditGarage__EnableGarageOption(eGarageOptions_VehicleSelect,false);
    }
    if ((this->m_flags & 0x2000000U) == 0) {
      *enabled__p = false;
    }
    else {
      veditGarage__EnableGarageOption(eGarageOptions_TestTrack,false);
      *enabled__p = false;
    }
    break;
  case 9:
    veditGarage__InitGarageOptions();
    *enabled__p = false;
    break;
  case 10:
    iVar2 = veditGarage__FindCarInGarage((tVehicleModelUID)(this->m_optionalVehicleType));
    if (iVar2 == 0) {
      veditGarage__AddVehicleToGarage((tVehicleModelUID)(this->m_optionalVehicleType));
      *wireToFire__p = eWire_Success;
    }
    else {
      *wireToFire__p = eWire_Fail;
    }
    *enabled__p = false;
    return;
  case 0xb:
    ((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"launch_vedit_teleport_scr", CAutoPtr_IUserCommand_int_{nullptr});
  default:
    *enabled__p = false;
  }
  *wireToFire__p = eWire_Success;
  return;
}

// 0x1c9f28 CLifeNode_VeditControl::OnInitialise
void CLifeNode_VeditControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Garage", *(((int *)&this->m_garage)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetFlags((char *)"V-Edit Flags", *(((int *)&this->m_flags)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetAssetID((char *)"Vehicle Type", *(((int *)&this->m_optionalVehicleType)));
  return;
}

// 0x1c9fa8 CLifeNode_VeditControl::OnDisable
void CLifeNode_VeditControl::OnDisable() {
  ((CLoadingScreen *)(_7hamster_g_aSingletons[ESingletonType_LoadingScreen]))->Deactivate();
  _12garage_store_bBypassCharacterDraw = false;
  return;
}

// 0x1c9fd8 CLifeNode_VeditControl::OnUpdate
int CLifeNode_VeditControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  if (_11veditGarage_g_veditInfo.m_bTestTrackActive) {
    if (!_11veditGarage_g_veditInfo.m_bWasInGarage) {
      return 0x1e;
    }
    _11veditGarage_g_veditInfo.m_bWasInGarage = false;
    wireToFire = eWire_Fail;
    this->m_fired = 1;
  }
  else {
    enabled = false;
    wireToFire = eWire_Success;
  }
  _12garage_store_bBypassCharacterDraw = false;
  return 0x1e;
}

