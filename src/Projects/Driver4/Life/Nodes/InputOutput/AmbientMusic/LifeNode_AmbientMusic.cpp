// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/AmbientMusic/LifeNode_AmbientMusic.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/AmbientMusic/LifeNode_AmbientMusic.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c1598 CLifeNode_AmbientMusic::OnInitialise
void CLifeNode_AmbientMusic::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  this->m_musicFilename = 0;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetString((char *)"File Name", *(((char **)&this->m_musicFilename)));
  return;
}

// 0x1c15c8 CLifeNode_AmbientMusic::OnEnable
void CLifeNode_AmbientMusic::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  ((CAmbientSoundManager *)(_7hamster_g_aSingletons[ESingletonType_AmbientSoundManager]))->SetAmbientTrack(this->m_musicFilename);
  enabled = false;
  wireToFire = eWire_Success;
  return;
}

// 0x1c1610 CLifeNode_AmbientMusic::OnDisable
void CLifeNode_AmbientMusic::OnDisable() {
  return;
}

// 0x1c1618 CLifeNode_AmbientMusic::OnUpdate
int CLifeNode_AmbientMusic::OnUpdate(bool &unused0, eNodeFireWire &unused1) {
	auto *param_2 = &unused0;
	auto *param_3 = &unused1;
  return 0x78;
}

