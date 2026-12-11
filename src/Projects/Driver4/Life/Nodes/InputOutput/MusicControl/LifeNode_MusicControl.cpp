// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/MusicControl/LifeNode_MusicControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/MusicControl/LifeNode_MusicControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c1680 CLifeNode_MusicControl::OnInitialise
void CLifeNode_MusicControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetInteger((char *)"Track", *(((int *)&this->m_track)));
  return;
}

// 0x1c16d8 CLifeNode_MusicControl::OnEnable
void CLifeNode_MusicControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  int activity;
  
  activity = this->m_activity;
  if (activity == 2) {
    ((CAmbientSoundManager *)(_7hamster_g_aSingletons[ESingletonType_AmbientSoundManager]))->EnableMusic(false);
    enabled = false;
  }
  else if (activity < 3) {
    if (activity == 1) {
      ((CAmbientSoundManager *)(_7hamster_g_aSingletons[ESingletonType_AmbientSoundManager]))->EnableMusic(true);
      enabled = false;
    }
    else {
      enabled = false;
    }
  }
  else if (activity == 3) {
    ((CAmbientSoundManager *)(_7hamster_g_aSingletons[ESingletonType_AmbientSoundManager]))->SetMusicTrack(this->m_track);
    enabled = false;
  }
  else {
    enabled = false;
  }
  wireToFire = eWire_Success;
  return;
}

// 0x1c1780 CLifeNode_MusicControl::OnDisable
void CLifeNode_MusicControl::OnDisable() {
  return;
}

// 0x1c1788 CLifeNode_MusicControl::OnUpdate
int CLifeNode_MusicControl::OnUpdate(bool &unused0, eNodeFireWire &unused1) {
	auto *param_2 = &unused0;
	auto *param_3 = &unused1;
  return 0x78;
}

