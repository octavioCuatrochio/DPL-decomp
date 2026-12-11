// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/CivilianVehicleType/LifeNode_CivilianVehicleTypeControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/CivilianVehicleType/LifeNode_CivilianVehicleTypeControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1cb560 CLifeNode_CivilianVehicleTypeControl::OnInitialise
void CLifeNode_CivilianVehicleTypeControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  (*(uint32_t *)&this->m_assetID) = 0xffffffff;
  (*(uint32_t *)&this->m_activity) = 0;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetAssetID((char *)"Vehicle Type", *(((int *)&this->m_assetID)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  return;
}

// 0x1cb5c8 CLifeNode_CivilianVehicleTypeControl::OnEnable
void CLifeNode_CivilianVehicleTypeControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  bool isEnabled;
  
  isEnabled = (this)->IsEnabled();
  if (!isEnabled) {
    if (this->m_activity == 1) {
      ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->IncludeCivilianVehicle(this->m_assetID);
      enabled = false;
    }
    else if (this->m_activity == 2) {
      ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->ExcludeCivilianVehicle(this->m_assetID);
      enabled = false;
    }
    else {
      enabled = false;
    }
    wireToFire = eWire_Success;
  }
  return;
}

// 0x1cb660 CLifeNode_CivilianVehicleTypeControl::OnDisable
void CLifeNode_CivilianVehicleTypeControl::OnDisable() {
  return;
}

// 0x1cb668 CLifeNode_CivilianVehicleTypeControl::OnUpdate
int CLifeNode_CivilianVehicleTypeControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

