// STATUS: PORTED (tester gap: ResetToOriginalState/ForceElementsWithinToDeactivateStage/ListCtrlButtonPressed crash natively in 1-3 trials where m_nState is garbage (e.g. 4294967221): m_buttonStates.m_array[m_nState] is far outside the object; the PS2 emulator reads it without detecting out-of-bounds)
// bucket: vecmath   PS2 file: Projects/Driver4/Menu/CMenuElement_Button.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuElement_Button.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// The per-element code the PS2 repeats (inlined) for each element type in Serialise.
template <class TElement>
static CMenuElement_Base *ButtonSerialiseElement(CMenuElement_Button *button, TElement *element, char *&pBuffer,
	struct SMenuDataSizes *pDataSizes, struct IMenuGUI *pOwner, bool setEffectsOffset) {
	element->Serialise(pBuffer, pDataSizes, pOwner);   // virtual
	float offsetX = element->m_BaseExpData.fTopLeftX;
	float offsetY = element->m_BaseExpData.fTopLeftY;
	element->m_OffsetData.fX = offsetX;
	element->m_OffsetData.fY = offsetY;
	element->m_BaseExpData.fTopLeftX = offsetX + button->m_BaseExpData.fTopLeftX;
	element->m_BaseExpData.fTopLeftY = offsetY + button->m_BaseExpData.fTopLeftY;
	if (setEffectsOffset && element->m_pCEffects != nullptr)
		element->m_pCEffects->SetOffset(offsetX, offsetY);
	if (button->m_BaseExpData.nOnActivate >= 0) {
		SMenuEffect *pEffect = pOwner->GetEffectMemory(button->m_BaseExpData.nOnActivate);
		if (pEffect != nullptr) {
			for (int k = 0; k < 2; k++) {
				if (pEffect->nType[k] == 1) {
					element->m_BaseExpData.nOnActivate = button->m_BaseExpData.nOnActivate;
					element->AllocateEffectsMemoryAndInit();
				}
			}
		}
	}
	if (button->m_BaseExpData.nOnDeactivate >= 0) {
		SMenuEffect *pEffect = pOwner->GetEffectMemory(button->m_BaseExpData.nOnDeactivate);
		if (pEffect != nullptr) {
			for (int k = 0; k < 2; k++) {
				if (pEffect->nType[k] == 0x10) {
					element->m_BaseExpData.nOnDeactivate = button->m_BaseExpData.nOnDeactivate;
					element->AllocateEffectsMemoryAndInit();
				}
			}
		}
	}
	return element;
}

// 0x1ea608 CMenuElement_Button::Serialise
void CMenuElement_Button::Serialise(char *&pBuffer, struct SMenuDataSizes *pDataSizes, struct IMenuGUI *pOwner) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 numContainers;
	// int test;
	// size_t size;
	// uint32 i;
	// struct fixed_vector_hamster__CAutoPtr_CMenuElement_Base_int__8_ri__fuz_container_failure_policy_ menuElements;
	// uint32 numElements;
	// uint32 elementCnt;
	// uint8 elementCode;
	// struct SMenuEffect *pEffect;
	// size_t index;
	this->m_mouseOverHighlight = false;
	this->m_RotateGameData.nRotating = 0;
	this->m_RotateGameData.fTargetX = 0.0f;
	this->m_RotateGameData.fTargetY = 0.0f;
	this->m_RotateGameData.fSpeedX = 0.0f;
	this->m_RotateGameData.fSpeedY = 0.0f;
	this->m_RotateGameData.nDirection = 1;
	CMenuElement_Base::Serialise(pBuffer, pDataSizes, pOwner);
	uint32 numContainers = 0;   // (PC: deterministic if ReadMenuData reads nothing)
	ReadMenuData(&numContainers, 4, pBuffer);
	for (uint32 i = 0; i < numContainers; i++) {
		struct fixed_vector_hamster__CAutoPtr_CMenuElement_Base_int__8_ri__fuz_container_failure_policy_ menuElements;
		menuElements.m_size = 0;
		uint32 numElements = 0;
		ReadMenuData(&numElements, 4, pBuffer);
		for (uint32 elementCnt = 0; elementCnt < numElements; elementCnt++) {
			uint8 elementCode = 0;
			ReadMenuData(&elementCode, 1, pBuffer);
			CMenuElement_Base *element;
			switch (elementCode) {
			case 1: element = ButtonSerialiseElement(this, pOwner->GetIconMemory(), pBuffer, pDataSizes, pOwner, true); break;
			case 2: element = ButtonSerialiseElement(this, pOwner->GetTextMemory(), pBuffer, pDataSizes, pOwner, false); break;
			case 4: element = ButtonSerialiseElement(this, pOwner->GetMovieMemory(), pBuffer, pDataSizes, pOwner, false); break;
			case 5: element = ButtonSerialiseElement(this, pOwner->GetProgressMemory(), pBuffer, pDataSizes, pOwner, false); break;
			case 6: element = ButtonSerialiseElement(this, pOwner->GetListboxMemory(), pBuffer, pDataSizes, pOwner, false); break;
			case 7: element = ButtonSerialiseElement(this, pOwner->GetCheckboxMemory(), pBuffer, pDataSizes, pOwner, false); break;
			case 8: element = ButtonSerialiseElement(this, pOwner->GetAdvTextboxMemory(), pBuffer, pDataSizes, pOwner, false); break;
			default: continue;   // 3 (button) and unknown codes: nothing is created
			}
			// inlined fixed_vector::push_back (no capacity check in the asm)
			menuElements.m_array[menuElements.m_size].m_pPointer = element;
			menuElements.m_size = menuElements.m_size + 1;
		}
		// inlined m_buttonStates.push_back(menuElements)
		auto &dest = this->m_buttonStates.m_array[this->m_buttonStates.m_size];
		dest.m_size = menuElements.m_size;
		for (size_t index = 0; index < menuElements.m_size; index++)
			dest.m_array[index] = menuElements.m_array[index];
		this->m_buttonStates.m_size = this->m_buttonStates.m_size + 1;
	}
	ReadMenuData(&this->m_ExtraData, pDataSizes->nButtonElement, 0x198, pBuffer);
	this->AllocateEffectsMemoryAndInit();
	this->FillBackupData(this->m_ExtraData.RotatoryData.nFlags);
	if (CMenuElement_Button__Serialise__test == 0)
		this->m_nState = 0;
	else
		this->m_nState = 1;
	CMenuElement_Button__Serialise__test = CMenuElement_Button__Serialise__test + 1;
}

// 0x1eb0c0 CMenuElement_Button::Draw
void CMenuElement_Button::Draw(struct CAutoPtr_IViewport_int_ piViewport, uint8 containerID) {
	if (strcasecmp(this->m_ExtraData.strReqStateMsg, "<NoAction>") != 0)
		this->m_nState = (uint)((IGameMenuLink *)_7hamster_g_aSingletons[ESingletonType_GameMenuLink])->GetMenuState(
			(EMenuState)this->m_nState, this->m_ExtraData.strReqStateMsg);
	int state = this->m_mouseOverHighlight ? 3 : (int)this->m_nState;   // 32-bit index maths (mult)
	auto &elements = this->m_buttonStates.m_array[state];
	for (size_t i = 0; i != elements.m_size; i++) {
		elements.m_array[i].m_pPointer->SetPosition(this->m_BaseExpData.fTopLeftX, this->m_BaseExpData.fTopLeftY);
		CMenuEffects *effects = elements.m_array[i].m_pPointer->m_pCEffects;
		if (effects != nullptr) {
			if (effects->GetSlideState() == eMenuSlideState_Idle ||
				elements.m_array[i].m_pPointer->m_pCEffects->GetSlideState() == eMenuSlideState_Completed)
				elements.m_array[i].m_pPointer->m_pCEffects->Step();
		}
		elements.m_array[i].m_pPointer->ButtonTextMonitoring(this->m_nState);
		if ((this->m_ExtraData.RotatoryData.nFlags & 1) == 0) {
			elements.m_array[i].m_pPointer->Draw(piViewport, containerID);
		} else {
			elements.m_array[i].m_pPointer->SetPosition(this->m_BaseExpData.fTopLeftX, this->m_BaseExpData.fTopLeftY);
			if ((this->m_ExtraData.RotatoryData.nFlags & 0x10) != 0)
				elements.m_array[i].m_pPointer->Draw(piViewport, containerID);
		}
	}
}

// 0x1eb2a8 CMenuElement_Button::ResetElementsScale
void CMenuElement_Button::ResetElementsScale() {
	for (int state = 0; state < 2; state++) {
		auto &elements = this->m_buttonStates.m_array[state];
		for (size_t i = 0; i < elements.m_size; i++) {
			CMenuEffects *effects = elements.m_array[i].m_pPointer->m_pCEffects;
			if (effects != nullptr)
				effects->ButtonEffectReset();
		}
	}
}

// 0x1eb390 CMenuElement_Button::GetNewIndex
void CMenuElement_Button::GetNewIndex(EInputAction eAction, struct SGetMenuNavigationHelper &rsHelper, bool bReverse) {
	rsHelper.index = -1;
	rsHelper.actionWanted = 0;
	int nNav[4] = {0, 1, 2, 3};   // .rodata 0x43c2b0
	if (bReverse) {
		nNav[0] = 1;
		nNav[1] = 0;
		nNav[2] = 3;
		nNav[3] = 2;
	}
	int navIndex;
	char *command;
	bool caseInsensitive = false;
	switch ((int)eAction) {
	case EInputAction_Menu_Up:     navIndex = nNav[0]; command = this->m_ExtraData.strOnUpCmd; caseInsensitive = true; break;
	case EInputAction_Menu_Down:   navIndex = nNav[1]; command = this->m_ExtraData.strOnDownCmd; caseInsensitive = true; break;
	case EInputAction_Menu_Left:   navIndex = nNav[2]; command = this->m_ExtraData.strOnLeftCmd; break;
	case EInputAction_Menu_Right:  navIndex = nNav[3]; command = this->m_ExtraData.strOnRightCmd; break;
	case EInputAction_Menu_Select: navIndex = 4; command = this->m_ExtraData.strOnClickCmd; break;
	case EInputAction_Menu_ExtraFirst:
	case EInputAction_Menu_ExtraSecond:
		command = (int)eAction == EInputAction_Menu_ExtraFirst ? this->m_ExtraData.strOnExtra1Cmd : this->m_ExtraData.strOnExtra2Cmd;
		if (strcmp(command, "<NoAction>") == 0)
			return;
		if (strcmp(command, "") == 0)
			return;
		rsHelper.message = command;
		rsHelper.actionWanted = rsHelper.actionWanted | 4;
		((IMenuSound *)_7hamster_g_aSingletons[ESingletonType_MenuSound])->PlaySample(EMenuSample_Accept, false);
		return;
	default:
		return;
	}
	char navType = this->m_ExtraData.navigation[navIndex].nType;
	if (navType == 0 || navType == 1) {
		rsHelper.actionWanted = navType == 0 ? 1u : 2u;
		rsHelper.index = this->m_ExtraData.navigation[navIndex].nIndex;
	}
	int compare = caseInsensitive ? strcasecmp(command, "<NoAction>") : strcmp(command, "<NoAction>");
	if (compare == 0)
		return;
	rsHelper.message = command;
	rsHelper.actionWanted = rsHelper.actionWanted | 4;
}

// 0x1eb680 CMenuElement_Button::ResetToOriginalState
void CMenuElement_Button::ResetToOriginalState(bool bResetRotatory, bool bSkipActivateStage) {
	if (bResetRotatory || !(this->m_ExtraData.RotatoryData.nFlags & 1)) {
		this->RestoreBackupPosition();
		this->m_ExtraData.RotatoryData.nFlags = this->m_BackupData.nFlags;
	}
	if (this->m_pCEffects != nullptr)
		this->m_pCEffects->Reset(bSkipActivateStage);
	this->StopRotating();   // virtual
	int state = this->m_mouseOverHighlight ? 3 : (int)this->m_nState;   // 32-bit index maths (mult)
	auto &elements = this->m_buttonStates.m_array[state];
	for (size_t i = 0; i != elements.m_size; i++) {
		CMenuEffects *effects = elements.m_array[i].m_pPointer->m_pCEffects;
		if (effects != nullptr)
			effects->Reset(bSkipActivateStage);
	}
}

// 0x1eb788 CMenuElement_Button::RotateProcess
void CMenuElement_Button::RotateProcess() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// MAreal y;
  float fVar2;
  float fVar3;
  float fVar4;
  float yPos;
  float xPos;
  
  if ((this->m_RotateGameData).nRotating != 0) {
    fVar3 = (float)(this->m_RotateGameData).nDirection;
    fVar4 = (this->m_RotateGameData).fTargetX;
    xPos = (this->m_BaseExpData).fTopLeftX + (this->m_RotateGameData).fSpeedX * fVar3;
    yPos = (this->m_BaseExpData).fTopLeftY + (this->m_RotateGameData).fSpeedY * fVar3;
    if (fVar4 * fVar3 <= xPos * fVar3) {
      xPos = fVar4;
    }
    fVar2 = (this->m_RotateGameData).fTargetY;
    if (fVar2 * fVar3 <= yPos * fVar3) {
      yPos = fVar2;
    }
    if (xPos == fVar4) {
      if (yPos == fVar2) {
        (this->m_RotateGameData).nRotating = 0;
      }
    }
    else {
    }
    (this)->SetPosition(xPos, yPos);
  }
  return;
}

// 0x1eb840 CMenuElement_Button::FadeStep
bool CMenuElement_Button::FadeStep(int nEffectNum, struct SMenuEffect *pEffect) {
	if (this->m_pCEffects == nullptr)
		return true;
	int state = this->m_mouseOverHighlight ? 3 : (int)this->m_nState;   // 32-bit index maths (mult)
	auto &elements = this->m_buttonStates.m_array[state];
	float now = this->m_pGui.m_pPointer->GetFrameTime();
	if (now < this->m_pCEffects->m_fEndTime[nEffectNum]) {
		float time = this->m_pGui.m_pPointer->GetFrameTime();
		CMenuEffects *effects = this->m_pCEffects;
		float alpha = AP_F4(effects->m_pBaseData->v4Colour.m_Vector)[3] *
			((time - effects->m_fStartTime[nEffectNum]) / effects->m_fLength[nEffectNum]);
		for (size_t i = 0; i != elements.m_size; i++) {
			float value = alpha;
			if (pEffect->nType[nEffectNum] != 1)
				value = 1.0f - alpha;
			AP_F4(elements.m_array[i].m_pPointer->m_pCEffects->m_BaseEffCurData.v4Colour.m_Vector)[3] = value;
		}
		return false;
	}
	for (size_t i = 0; i != elements.m_size; i++) {
		float value = 0.0f;
		if (pEffect->nType[nEffectNum] == 1)
			value = AP_F4(this->m_BaseExpData.v4Colour.m_Vector)[3];
		AP_F4(elements.m_array[i].m_pPointer->m_pCEffects->m_BaseEffCurData.v4Colour.m_Vector)[3] = value;
	}
	return true;
}

// 0x1eb9f0 CMenuElement_Button::~CMenuElement_Button
CMenuElement_Button::~CMenuElement_Button() {
	this->ReleaseEffectsMemory();
	// the CAutoPtr element destructors are empty (inlined no-op loop on the PS2)
}

// 0x1ebab8 CMenuElement_Button::SetPosition
void CMenuElement_Button::SetPosition(MAreal xPos, MAreal yPos) {
  (this->m_BaseExpData).fTopLeftY = yPos;
  (this->m_BaseExpData).fTopLeftX = xPos;
  return;
}

// 0x1ebad0 CMenuElement_Button::GetMouseActions
void CMenuElement_Button::GetMouseActions(EMouseEvent mouseEvent, struct SGetMenuNavigationHelper &rsHelper) {
  long strcasecmp2;
  char *pcVar2;
  
  if (mouseEvent == EMouseEvent_WheelScrollUp) {
    pcVar2 = (this->m_ExtraData).strMouseWheelUpMsg;
  }
  else {
    pcVar2 = (this->m_ExtraData).strMouseWheelDownMsg;
    if (mouseEvent != EMouseEvent_WheelDown) {
      return;
    }
  }
  strcasecmp2 = strcasecmp(pcVar2,(char *)"<NoAction>");
  if (strcasecmp2 != 0) {
    rsHelper.message = pcVar2;
    rsHelper.actionWanted = rsHelper.actionWanted | 4;
  }
  return;
}

// 0x1ebb40 CMenuElement_Button::TurnOn
void CMenuElement_Button::TurnOn() {
  this->m_nState = 0;
  return;
}

// 0x1ebb48 CMenuElement_Button::TurnOff
void CMenuElement_Button::TurnOff() {
	this->m_nState = 1;
	auto &elements = this->m_buttonStates.m_array[0];
	for (size_t i = 0; i != elements.m_size; i++)
		elements.m_array[i].m_pPointer->ButtonTextMonitoring(this->m_nState);   // virtual
}

// 0x1ebbe0 CMenuElement_Button::Disable
void CMenuElement_Button::Disable() {
  this->m_nState = 2;
  return;
}

// 0x1ebbf0 CMenuElement_Button::Highlight
void CMenuElement_Button::Highlight(bool highlight) {
  this->m_mouseOverHighlight = highlight;
  return;
}

// 0x1ebbf8 CMenuElement_Button::GetHotspot
void CMenuElement_Button::GetHotspot(MAreal &topX, MAreal &topY, MAreal &width, MAreal &height) {
  topX = (this->m_BaseExpData).fTopLeftX;
  topY = (this->m_BaseExpData).fTopLeftY;
  width = (this->m_BaseExpData).fSizeX;
  height = (this->m_BaseExpData).fSizeY;
  return;
}

// 0x1ebc20 CMenuElement_Button::CheckHotspot
bool CMenuElement_Button::CheckHotspot(MAreal xpos, MAreal ypos) {
  bool bVar1;
  float fVar2;
  
  if ((this->m_nState == 2) || ((this->m_ExtraData).nAllowInteraction == '\0')) {
    return false;
  }
  fVar2 = (this->m_BaseExpData).fTopLeftX;
  bVar1 = false;
  if ((fVar2 < xpos) && (((xpos < fVar2 + (this->m_BaseExpData).fSizeX && (fVar2 = (this->m_BaseExpData).fTopLeftY, fVar2 < ypos)) && (bVar1 = true, fVar2 + (this->m_BaseExpData).fSizeY <= ypos)))) {
    bVar1 = false;
  }
  return bVar1;
}

// 0x1ebcb0 CMenuElement_Button::StopRotating
void CMenuElement_Button::StopRotating() {
  MAreal MVar1;
  
  if ((this->m_RotateGameData).nRotating != 0) {
    MVar1 = (this->m_RotateGameData).fTargetY;
    (this->m_BaseExpData).fTopLeftX = (this->m_RotateGameData).fTargetX;
    (this->m_BaseExpData).fTopLeftY = MVar1;
    (this->m_RotateGameData).nRotating = 0;
  }
  return;
}

// 0x1ebcd8 CMenuElement_Button::IsRotating
bool CMenuElement_Button::IsRotating() {
  return (this->m_RotateGameData).nRotating == 1;
}

// 0x1ebce8 CMenuElement_Button::IsRotatoryItem
bool CMenuElement_Button::IsRotatoryItem() {
  return (bool)((this->m_ExtraData).RotatoryData.nFlags & 1);
}

// 0x1ebcf8 CMenuElement_Button::GetRotatoryItemDrawFlag
bool CMenuElement_Button::GetRotatoryItemDrawFlag() {
  return (bool)((this->m_ExtraData).RotatoryData.nFlags >> 4 & 1);
}

// 0x1ebd08 CMenuElement_Button::SetRotatoryItemDrawFlag
void CMenuElement_Button::SetRotatoryItemDrawFlag(bool bOn) {
  byte bVar1;
  
  bVar1 = (this->m_ExtraData).RotatoryData.nFlags;
  if (bOn) {
    (this->m_ExtraData).RotatoryData.nFlags = bVar1 | 0x10;
    return;
  }
  (this->m_ExtraData).RotatoryData.nFlags = bVar1 & 0xef;
  return;
}

// 0x1ebd28 CMenuElement_Button::SetRotateData
void CMenuElement_Button::SetRotateData(MAreal x, MAreal y, int nDir, uint16 nStepX, uint16 nStepY) {
  float fVar1;
  MAreal MVar2;
  
  (this->m_RotateGameData).nRotating = 1;
  (this->m_RotateGameData).nDirection = nDir;
  (this->m_RotateGameData).fTargetX = x;
  (this->m_RotateGameData).fTargetY = y;
  if (nDir < 1) {
    if ((this->m_BaseExpData).fTopLeftX < x) {
      (this->m_BaseExpData).fTopLeftX = x + (this->m_BaseExpData).fSizeX;
      fVar1 = (this->m_BaseExpData).fTopLeftY;
    }
    else {
      fVar1 = (this->m_BaseExpData).fTopLeftY;
    }
    if (y <= fVar1) {
      fVar1 = (this->m_RotateGameData).fTargetX;
      goto LAB_001ebdcc;
    }
    MVar2 = y + (this->m_BaseExpData).fSizeY;
  }
  else {
    if (x < (this->m_BaseExpData).fTopLeftX) {
      (this->m_BaseExpData).fTopLeftX = x - (this->m_BaseExpData).fSizeX;
      fVar1 = (this->m_BaseExpData).fTopLeftY;
    }
    else {
      fVar1 = (this->m_BaseExpData).fTopLeftY;
    }
    if (fVar1 <= y) {
      fVar1 = (this->m_RotateGameData).fTargetX;
      goto LAB_001ebdcc;
    }
    MVar2 = y - (this->m_BaseExpData).fSizeY;
  }
  (this->m_BaseExpData).fTopLeftY = MVar2;
  fVar1 = (this->m_RotateGameData).fTargetX;
LAB_001ebdcc:
  fVar1 = (fVar1 - (this->m_BaseExpData).fTopLeftX) / (float)(ushort)nStepX;
  (this->m_RotateGameData).fSpeedX = fVar1;
  if (fVar1 < 0.0f) {
    (this->m_RotateGameData).fSpeedX = -fVar1;
  }
  fVar1 = ((this->m_RotateGameData).fTargetY - (this->m_BaseExpData).fTopLeftY) /
          (float)(ushort)nStepY;
  (this->m_RotateGameData).fSpeedY = fVar1;
  if (fVar1 < 0.0f) {
    (this->m_RotateGameData).fSpeedY = -fVar1;
  }
  return;
}

// 0x1ebe40 CMenuElement_Button::ForceElementsWithinToDeactivateStage
void CMenuElement_Button::ForceElementsWithinToDeactivateStage() {
	int state = this->m_mouseOverHighlight ? 3 : (int)this->m_nState;   // 32-bit index maths (mult)
	auto &elements = this->m_buttonStates.m_array[state];
	for (size_t i = 0; i != elements.m_size; i++) {
		CMenuEffects *effects = elements.m_array[i].m_pPointer->m_pCEffects;
		if (effects != nullptr)
			effects->EnterDeactivateStage();
	}
}

// 0x1ebed8 CMenuElement_Button::ListCtrlButtonPressed
void CMenuElement_Button::ListCtrlButtonPressed(EInputAction eAction) {
	int state = this->m_mouseOverHighlight ? 3 : (int)this->m_nState;   // 32-bit index maths (mult)
	auto &elements = this->m_buttonStates.m_array[state];
	for (size_t i = 0; i != elements.m_size; i++)
		elements.m_array[i].m_pPointer->ListCtrlButtonPressed(eAction);   // virtual
}

// 0x1ebf80 CMenuElement_Button::IsListbox
bool CMenuElement_Button::IsListbox() {
	if (this->m_buttonStates.m_array[0].m_size == 0)
		return false;
	return this->m_buttonStates.m_array[0].m_array[0].m_pPointer->IsListbox();   // virtual
}

