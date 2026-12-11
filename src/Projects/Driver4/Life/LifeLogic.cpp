// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/LifeLogic.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeLogic.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x187e78 CLifeLogic::Draw
void CLifeLogic::Draw(struct CAutoPtr_IViewport_Draw_int_ pViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FontSpecs specs;
	// uint128_t t2;
	// uint128_t t1;
	if (!this->HasFailed()) {
		if (!this->HasSucceeded()) {
			return;
		}
	}
	if (this->m_bTerminated == false) {
		LocalisedString *message = &this->m_EndMessage;
		if (message->IsValid()) {
			FontSpecs specs;
			specs.w = -1.0f;
			AP_SET4(specs.colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
			specs.textType = 0;
			specs.x = 0.0f;
			specs.y = 0.0f;
			specs.xScale = 1.0f;
			specs.yScale = 1.0f;
			specs.spacing = 0.0f;
			specs.justify = (EJustify)0;
			specs.flags = 0;
			specs.fontType = 0;
			ISpoolingTextManager *textManager = (ISpoolingTextManager *)_7hamster_g_aSingletons[0x49];
			specs.textType = textManager->GetTextHandle((uint16)message->GetMissionID());
			specs.justify = EJustify_Centered;
			specs.x = 0.1f;
			specs.y = 0.25f;
			specs.w = 0.8f;
			specs.yScale = 1.0f;
			specs.xScale = 1.0f;
			CFontManager *fonts = (CFontManager *)_7hamster_g_aSingletons[10];
			CAutoPtr_IViewport_int_ viewport;
			viewport.m_pPointer = pViewport.m_pPointer;
			fonts->Print(viewport, specs, message->GetTextID());
		}
	}
}

// 0x188028 CLifeLogic::~CLifeLogic
CLifeLogic::~CLifeLogic() {

  return;
}

// 0x188078 CLifeLogic::Reset
void CLifeLogic::Reset() {
  this->m_fEndTimer = 0.0f;
  this->m_bTerminated = false;
  this->m_bRestartOnTerminate = false;
  this->m_bPerformTermination = false;
  return;
}

// 0x188090 CLifeLogic::Update
void CLifeLogic::Update(struct CAutoPtr_CActiveNodeCollectionManager_int_ pActiveNodeManager) {
  float fVar1;
  
  ((CActiveNodeCollectionManager *)(pActiveNodeManager.m_pPointer))->Apply();
  ((CLifeSystemCommentLog *)(_7hamster_g_aSingletons[ESingletonType_LifeCommentLog]))->Step();
  ((CActiveNodeCollectionManager *)(pActiveNodeManager.m_pPointer))->BroadcastUpdate();
  ((CActiveNodeCollectionManager *)(pActiveNodeManager.m_pPointer))->Apply();
  if (this->m_bPerformTermination != false) {
    this->m_bPerformTermination = false;
    this->DisableActiveNodes(pActiveNodeManager);
    fVar1 = this->m_fEndTimer;
    if (0.0f < fVar1) goto LAB_0018810c;
    this->TerminateMission();
  }
  fVar1 = this->m_fEndTimer;
LAB_0018810c:
  if ((0.0f < fVar1) && (this->m_fEndTimer = fVar1 - 0.008333334f, fVar1 - 0.008333334f <= 0.0f)) {
    this->TerminateMission();
  }
  return;
}

// 0x188168 CLifeLogic::HasFailed
bool CLifeLogic::HasFailed() {
  return this->m_eResult == kMissionFailed;
}

// 0x188178 CLifeLogic::HasSucceeded
bool CLifeLogic::HasSucceeded() {
  return this->m_eResult == kMissionSucceeded;
}

// 0x188190 CLifeLogic::End
void CLifeLogic::End(struct LocalisedString &message) {
  this->m_bRestartOnTerminate = false;
  if (this->m_eResult == kMissionFailed) {
    this->m_bRestartOnTerminate = true;
  }
  this->m_bPerformTermination = true;
  return;
}

// 0x1881b8 CLifeLogic::End
void CLifeLogic::End(kMissionResult result, struct LocalisedString &message, float fDelay) {
	this->m_eResult = result;
	this->m_EndMessage = message;
	this->m_fEndTimer = fDelay;
	this->m_bRestartOnTerminate = false;
	if (result == kMissionFailed) {
		this->m_bRestartOnTerminate = true;
	}
	this->m_bPerformTermination = true;
}

// 0x188210 CLifeLogic::SetTerminationReason
void CLifeLogic::SetTerminationReason(kMissionResult result) {
  this->m_eResult = result;
  return;
}

// 0x188218 CLifeLogic::Initialise
struct CLifeLogic *CLifeLogic::Initialise(EMS_MissionID ID) {
  this->m_eLifeEventID = ID;
  this->m_eResult = kInvalidResult;
  this->m_bTerminated = false;
  this->m_bRestartOnTerminate = false;
  this->m_bPerformTermination = false;
  this->m_fEndTimer = 0.0f;
  return this;
}

// 0x188238 CLifeLogic::DisableActiveNodes
void CLifeLogic::DisableActiveNodes(struct CAutoPtr_CActiveNodeCollectionManager_int_ pActiveNodeManager) {
  ((CActiveNodeCollectionManager *)(pActiveNodeManager.m_pPointer))->DisableActiveNodes();
  return;
}

// 0x188258 CLifeLogic::TerminateMission
void CLifeLogic::TerminateMission() {
  this->m_bTerminated = true;
  GetLifeProgression().InformLogicStopped(this->m_eLifeEventID);
  if (this->m_bRestartOnTerminate == false) {
    GetLifeProgression().RemoveLifeEventFromSpooling((SpooledEntryID)this->m_eLifeEventID);
    ((CLifeEventDataManager *)(_7hamster_g_aSingletons[0xa9]))->EndLifeEvent(this->m_eLifeEventID, false);
  }
  else {
    ((CLifeEventDataManager *)(_7hamster_g_aSingletons[0xa9]))->EndLifeEvent(this->m_eLifeEventID, true);
    ((CLifeEventDataManager *)(_7hamster_g_aSingletons[0xa9]))->ReLoadLifeEvent(this->m_eLifeEventID, false, false);
  }
  return;
}

