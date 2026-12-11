// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Hud/DistanceControl/LifeNode_HUDDistanceControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Hud/DistanceControl/LifeNode_HUDDistanceControl.cpp
#include "dpl.h"

// 0x1bec58 CLifeNode_HUDDistanceControl::OnEnable
void CLifeNode_HUDDistanceControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	struct CGameOverlayManager *overlayManager = (struct CGameOverlayManager *)_7hamster_g_aSingletons[0x80];
	struct CGameOverlay *overlay = (struct CGameOverlay *)overlayManager->m_piGameOverlay.m_pPointer;
	if (overlay != (struct CGameOverlay *)0) {
		if (this->m_iActivity == 1) {
			overlay->ActivateAutoUpdateOverlay(OVERLAYID_DISTANCE, this->m_pFirstActor, this->m_pSecondActor);
			if (this->m_text.IsValid()) {
				struct ISpoolingTextManager *spoolingTextManager = (struct ISpoolingTextManager *)_7hamster_g_aSingletons[0x49];
				RI_HTEXT hText = spoolingTextManager->GetTextHandle((uint16)this->m_text.GetMissionID());
				if (hText != (RI_HTEXT)-1) {
					struct CTextManager *textManager = (struct CTextManager *)_7hamster_g_aSingletons[0xb];
					UTF16 *text = textManager->GetString(hText, this->m_text.GetTextID());
					this->m_pUTFText = text;
					if (text != (UTF16 *)0) {
						overlay->AssignStringToOverlayElement(OVERLAYID_DISTANCE, text);
					}
				}
			}
			overlay->EnableOverlayElement(OVERLAYID_DISTANCE);
			wireToFire = eWire_Success;
		} else if (this->m_iActivity == 2) {
			overlay->DeActivateAutoUpdateOverlay(OVERLAYID_DISTANCE);
			overlay->DisableOverlayElement(OVERLAYID_DISTANCE);
			wireToFire = eWire_Success;
		} else {
			wireToFire = eWire_Success;
		}
		enabled = false;
		this->m_bHasBeenEnabled = true;
	}
}

// 0x1bee08 CLifeNode_HUDDistanceControl::~CLifeNode_HUDDistanceControl
CLifeNode_HUDDistanceControl::~CLifeNode_HUDDistanceControl() {
	if (this->m_bHasBeenEnabled != false) {
		struct CGameOverlayManager *overlayManager = (struct CGameOverlayManager *)_7hamster_g_aSingletons[0x80];
		struct CGameOverlay *overlay = (struct CGameOverlay *)overlayManager->m_piGameOverlay.m_pPointer;
		if (overlay != (struct CGameOverlay *)0) {
			overlay->DeActivateAutoUpdateOverlay(OVERLAYID_DISTANCE);
			overlay->DisableOverlayElement(OVERLAYID_DISTANCE);
		}
	}
	// then the compiler destroys m_text and the BaseLifeNode base, and deletes `this` when
	// (__in_chrg & 1).
}

// 0x1bee90 CLifeNode_HUDDistanceControl::OnInitialise
void CLifeNode_HUDDistanceControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	propertiesStream.m_pPointer->GetEnum((char *)"Activity", this->m_iActivity);
	propertiesStream.m_pPointer->GetActor((char *)"First Actor", this->m_pFirstActor);
	propertiesStream.m_pPointer->GetActor((char *)"Second Actor", this->m_pSecondActor);
	propertiesStream.m_pPointer->GetLocalisedString((char *)"Message", this->m_text);
	this->m_bHasBeenEnabled = false;
}

// 0x1bef10 CLifeNode_HUDDistanceControl::OnDisable
void CLifeNode_HUDDistanceControl::OnDisable() {
	// empty in original
}
