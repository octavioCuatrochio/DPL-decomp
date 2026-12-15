// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Unclassified/LifeNode_VEdit.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Unclassified/LifeNode_VEdit.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b4028 CLifeNode_VEditLaunch::~CLifeNode_VEditLaunch
CLifeNode_VEditLaunch::~CLifeNode_VEditLaunch() {


  return;
}

// 0x1b4078 CLifeNode_VEditLaunch::OnInitialise
void CLifeNode_VEditLaunch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ properties, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
  ((CLifePropertyStream *)(properties.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_WireCollection);
  this->m_bEnabled = false;
  return;
}

// 0x1b40b0 CLifeNode_VEditLaunch::OnEnable
void CLifeNode_VEditLaunch::OnEnable() {
  this->m_bEnabled = true;
  ((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"vedit_enter", CAutoPtr_IUserCommand_int_{nullptr});
  return;
}

// 0x1b40f8 CLifeNode_VEditLaunch::OnDisable
void CLifeNode_VEditLaunch::OnDisable() {
  return;
}

// 0x1b4100 CLifeNode_VEditLaunch::OnUpdate
int CLifeNode_VEditLaunch::OnUpdate() {
  return 0x78;
}

