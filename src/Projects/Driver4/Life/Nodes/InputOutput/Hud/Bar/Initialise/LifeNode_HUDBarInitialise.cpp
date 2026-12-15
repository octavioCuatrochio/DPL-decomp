// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Hud/Bar/Initialise/LifeNode_HUDBarInitialise.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Hud/Bar/Initialise/LifeNode_HUDBarInitialise.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1bdca8 CLifeNode_HUDBarInitialise::OnInitialise
void CLifeNode_HUDBarInitialise::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int iIndex;
	// float fInitialValue;
	// EType__10_7258 eEra;
  EOverlayGroup EVar1;
  EOverlayID EVar2;
  long lVar3;
  EOverlayID EVar4;
  int iIndex = 0;
  float fInitialValue = 0.0f;
  
  lVar3 = ((CInitialisationData *)(_7hamster_g_aSingletons[0x4e]))->GetEra();
  (this->m_pLinkedActor).m_pPointer = (ILifeActor *)0x0;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Index", iIndex);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetLocalisedString((char *)"Message", this->m_text);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Linked Actor", this->m_pLinkedActor);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Initial Value", fInitialValue);
  this->m_iInitialValue = (int)(fInitialValue * 100.0001f);
  if (iIndex == 2) {
    if (lVar3 == 0) {
      EVar1 = GROUPID_BAR2;
    }
    else {
      EVar1 = GROUPID_BAR2;
      if (lVar3 == 1) {
        EVar1 = GROUPID_06BAR2;
      }
    }
    this->m_eGroupIndex = EVar1;
    EVar2 = OVERLAYID_BAR2TEXT;
    EVar4 = OVERLAYID_BAR2FILLER;
  }
  else if (iIndex < 3) {
    if (iIndex != 1) {
      this->m_bHasBeenEnabled = false;
      return;
    }
    EVar1 = GROUPID_BAR1;
    if ((lVar3 != 0) && (lVar3 == 1)) {
      EVar1 = GROUPID_06BAR1;
    }
    this->m_eGroupIndex = EVar1;
    EVar2 = OVERLAYID_BAR1TEXT;
    EVar4 = OVERLAYID_BAR1FILLER;
  }
  else {
    if (iIndex != 3) {
      this->m_bHasBeenEnabled = false;
      return;
    }
    if (lVar3 == 0) {
      EVar1 = GROUPID_BAR3;
    }
    else {
      EVar1 = GROUPID_BAR3;
      if (lVar3 == 1) {
        EVar1 = GROUPID_06BAR3;
      }
    }
    this->m_eGroupIndex = EVar1;
    EVar2 = OVERLAYID_BAR3TEXT;
    EVar4 = OVERLAYID_BAR3FILLER;
  }
  this->m_eTextIndex = EVar2;
  this->m_eFillerIndex = EVar4;
  this->m_bHasBeenEnabled = false;
  return;
}

// 0x1bde38 CLifeNode_HUDBarInitialise::OnEnable
void CLifeNode_HUDBarInitialise::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HTEXT hText;
	CGameOverlay *overlay = ((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->m_piGameOverlay.m_pPointer;
	if (overlay == nullptr) {
		return;
	}
	overlay->DisableOverlayElement(this->m_eTextIndex);
	if (this->m_text.IsValid()) {
		RI_HTEXT hText = ((ISpoolingTextManager *)_7hamster_g_aSingletons[0x49])->GetTextHandle((uint16)(this->m_text.GetMissionID() & 0xffff));
		if (hText != -1) {
			uint32 textID = this->m_text.GetTextID();
			this->m_pUTFText = ((ITextManager *)_7hamster_g_aSingletons[0xb])->GetString(hText, textID);
			if (this->m_pUTFText != nullptr) {
				overlay->AssignStringToOverlayElement(this->m_eTextIndex, this->m_pUTFText);
				overlay->EnableOverlayElement(this->m_eTextIndex);
			}
		}
	}
	overlay->EnableOverlayElement(this->m_eFillerIndex);
	overlay->EnableOverlayGroup(this->m_eGroupIndex);
	ILifeActor *actor = this->m_pLinkedActor.m_pPointer;
	if (actor == nullptr) {
		overlay->AssignValuesToOverlayElement(this->m_eFillerIndex, this->m_iInitialValue, 0, 0, 0);
		wireToFire = eWire_Success;
	} else {
		EFactoryType factoryType = actor->hamsterFactoryType();
		struct CAutoPtr_ILifeActor_int_ noActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
		noActor.m_pPointer = nullptr;
		if (factoryType == EFactoryType_LifeActor_Character) {
			overlay->ActivateAutoUpdateOverlay(this->m_eFillerIndex, this->m_pLinkedActor, noActor);
			wireToFire = eWire_Success;
		} else if ((int)factoryType > 0x71) {
			if (factoryType == EFactoryType_LifeActor_Marker) {
				overlay->ActivateAutoUpdateOverlay(this->m_eFillerIndex, this->m_pLinkedActor, noActor);
				overlay->AssignValuesToOverlayElement(this->m_eFillerIndex, this->m_iInitialValue, 0, 0, 0);
			}
			wireToFire = eWire_Success;
		} else if (factoryType == EFactoryType_LifeActor_Vehicle) {
			overlay->ActivateAutoUpdateOverlay(this->m_eFillerIndex, this->m_pLinkedActor, noActor);
			wireToFire = eWire_Success;
		} else {
			wireToFire = eWire_Success;
		}
	}
	enabled = false;
	this->m_bHasBeenEnabled = true;
}

// 0x1be080 CLifeNode_HUDBarInitialise::~CLifeNode_HUDBarInitialise
CLifeNode_HUDBarInitialise::~CLifeNode_HUDBarInitialise() {
  CGameOverlay *this_00;

  if ((this->m_bHasBeenEnabled != false) && (this_00 = (*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer), this_00 != nullptr)) {
    this_00->DeActivateAutoUpdateOverlay(this->m_eFillerIndex);
    this_00->DisableOverlayGroup(this->m_eGroupIndex);
    this_00->DisableOverlayElement(this->m_eTextIndex);
    this_00->DisableOverlayElement(this->m_eFillerIndex);
  }

  return;
}

// 0x1be128 CLifeNode_HUDBarInitialise::OnDisable
void CLifeNode_HUDBarInitialise::OnDisable() {
  return;
}

