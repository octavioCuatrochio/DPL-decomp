// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/CivilianTraffic/Override/LifeNode_CivilianTrafficOverride.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/CivilianTraffic/Override/LifeNode_CivilianTrafficOverride.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c94b8 CLifeNode_CivilianTrafficOverride::OnInitialise
void CLifeNode_CivilianTrafficOverride::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  (*(uint32_t *)&this->m_parkedTrafficDensity) = 0x3f800000;
  (*(uint32_t *)&this->m_activeTrafficDensity) = 0x3f800000;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Active Traffic Override", *(((float *)&this->m_activeTrafficDensity)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Parked Traffic Override", *(((float *)&this->m_parkedTrafficDensity)));
  return;
}

// 0x1c9520 CLifeNode_CivilianTrafficOverride::OnEnable
void CLifeNode_CivilianTrafficOverride::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  bool isEnabled;
  
  isEnabled = (this)->IsEnabled();
  if (!isEnabled) {
    ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->SetPopulationOverrideDensity(EDT_TRAFFIC, this->m_activeTrafficDensity);
    ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->SetPopulationOverrideDensity(EDT_PARKED, this->m_activeTrafficDensity);
    enabled = false;
    wireToFire = eWire_Success;
  }
  return;
}

// 0x1c95b0 CLifeNode_CivilianTrafficOverride::OnDisable
void CLifeNode_CivilianTrafficOverride::OnDisable() {
  return;
}

// 0x1c95b8 CLifeNode_CivilianTrafficOverride::OnUpdate
int CLifeNode_CivilianTrafficOverride::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x400;
}

