// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Progression/PlayFMV/LifeNode_PlayFMV.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Progression/PlayFMV/LifeNode_PlayFMV.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c3fd0 CLifeNode_PlayFMV::OnInitialise
void CLifeNode_PlayFMV::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", *(((WireCollection *)&this->m_wireCollection)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetString((char *)"FMV Filename", *(((char **)&this->m_fmvFilename)));
  return;
}

// 0x1c4028 CLifeNode_PlayFMV::OnEnable
void CLifeNode_PlayFMV::OnEnable() {
	// locals in the PS2 build (incl. inlined callees):
	char c[256];
	snprintf(c, 0xff, "FMV\\%s", this->m_fmvFilename);
	((CLifeVisuals *)_7hamster_g_aSingletons[0xad])->Enable(false);
	((CInGameMovie *)_7hamster_g_aSingletons[0x9d])->PlayMovie(c, false, false, 3);
}

// 0x1c4088 CLifeNode_PlayFMV::OnDisable
void CLifeNode_PlayFMV::OnDisable() {
  return;
}

// 0x1c4090 CLifeNode_PlayFMV::OnUpdate
int CLifeNode_PlayFMV::OnUpdate() {
  ((CLifeVisuals *)(_7hamster_g_aSingletons[ESingletonType_LifeVisuals]))->Enable(true);
  ((WireCollection *)(&this->m_wireCollection))->NotifySuccess();
  (this)->Disable();
  return 1;
}

