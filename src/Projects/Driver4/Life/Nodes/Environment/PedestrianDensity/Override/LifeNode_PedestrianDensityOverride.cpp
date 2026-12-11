// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/PedestrianDensity/Override/LifeNode_PedestrianDensityOverride.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/PedestrianDensity/Override/LifeNode_PedestrianDensityOverride.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ca568 CLifeNode_PedestrianDensityOverride::OnInitialise
void CLifeNode_PedestrianDensityOverride::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  (*(uint32_t *)&this->m_pedDensityOverride) = 0x3f800000;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Pedestrian Density Override", *(((float *)&this->m_pedDensityOverride)));
  return;
}

// 0x1ca5a0 CLifeNode_PedestrianDensityOverride::OnEnable
void CLifeNode_PedestrianDensityOverride::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  bool isEnabled;
  
  isEnabled = (this)->IsEnabled();
  if (!isEnabled) {
    ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->SetPopulationOverrideDensity(EDT_PEDESTRIAN, this->m_pedDensityOverride);
    enabled = false;
    wireToFire = eWire_Success;
  }
  return;
}

// 0x1ca610 CLifeNode_PedestrianDensityOverride::OnDisable
void CLifeNode_PedestrianDensityOverride::OnDisable() {
  return;
}

// 0x1ca618 CLifeNode_PedestrianDensityOverride::OnUpdate
int CLifeNode_PedestrianDensityOverride::OnUpdate(bool &unused0, eNodeFireWire &unused1) {
	auto *param_2 = &unused0;
	auto *param_3 = &unused1;
  return 0x400;
}

