// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/DisplayMessage/LifeNode_DisplayMessage.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/DisplayMessage/LifeNode_DisplayMessage.cpp
#include "dpl.h"

// 0x1bb640 CLifeNode_DisplayMessage::OnUpdate
int CLifeNode_DisplayMessage::OnUpdate() {
	if (this->m_bStayOnScreen == false) {
		struct CLifeSystemCommentLog *commentLog = (struct CLifeSystemCommentLog *)_7hamster_g_aSingletons[0xb5];
		if (commentLog->MessageDisplaying(this->m_message)) {
			this->m_bHasBeenDisplayed = true;
			float currentTimer = this->m_currentTimer - 0.008333334f;
			this->m_currentTimer = currentTimer;
			if (0.0f < currentTimer) {
				return 1;
			}
		} else if (this->m_bHasBeenDisplayed == false) {
			return 1;
		}
		this->m_wireCollection.NotifySuccess();
		this->Disable();
		return 1;
	}
	return 0x78;
}

// 0x1bb750 CLifeNode_DisplayMessage::~CLifeNode_DisplayMessage
CLifeNode_DisplayMessage::~CLifeNode_DisplayMessage() {
	struct CLifeSystemCommentLog *commentLog = (struct CLifeSystemCommentLog *)_7hamster_g_aSingletons[0xb5];
	commentLog->RemoveMissionComment(this->m_message);
	// then the compiler destroys m_message, m_wireCollection and the BaseLifeNode base, and deletes
	// `this` when (__in_chrg & 1).
}

// 0x1bb7e0 CLifeNode_DisplayMessage::OnInitialise
void CLifeNode_DisplayMessage::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	this->m_tempText = (char *)0;
	propertiesStream.m_pPointer->GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
	propertiesStream.m_pPointer->GetLocalisedString((char *)"Message", this->m_message);
	propertiesStream.m_pPointer->GetString((char *)"Temp Text", this->m_tempText);
	propertiesStream.m_pPointer->GetScalar((char *)"Timer", this->m_timer);
	this->m_currentTimer = this->m_timer;
	this->m_message.SetNonLocalisedString(this->m_tempText);
	this->m_bStayOnScreen = false;
	if (this->m_timer <= 1e-06f) {
		this->m_bStayOnScreen = true;
	}
}

// 0x1bb8b8 CLifeNode_DisplayMessage::OnEnable
void CLifeNode_DisplayMessage::OnEnable() {
	struct CLifeSystemCommentLog *commentLog = (struct CLifeSystemCommentLog *)_7hamster_g_aSingletons[0xb5];
	this->m_bHasBeenDisplayed = false;
	this->m_currentTimer = this->m_timer;
	commentLog->AddMissionComment(this->m_message, this->m_timer, (bool)(this->m_bStayOnScreen ^ 1));
}

// 0x1bb918 CLifeNode_DisplayMessage::OnDisable
void CLifeNode_DisplayMessage::OnDisable() {
	struct CLifeSystemCommentLog *commentLog = (struct CLifeSystemCommentLog *)_7hamster_g_aSingletons[0xb5];
	commentLog->RemoveMissionComment(this->m_message);
}
