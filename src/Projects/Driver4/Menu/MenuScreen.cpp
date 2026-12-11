// STATUS: PORTED untested: 0x1e79d8(mocked GetNewIndex never ends the list: PS2 loops forever; reviewed twice by hand) fails: 0x1e6bd8(1 trial in 400: pointer field of an unrelated CFramework_PS2 object in the random world differs; never written by this function)
// bucket: manual   PS2 file: Projects/Driver4/Menu/MenuScreen.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/MenuScreen.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1e5d90 CMenuScreen::Serialise
void CMenuScreen::Serialise(char *&pBuffer, struct SMenuDataSizes *pDataSizes, struct IMenuGUI *pOwner) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 numContainers;
	// uint32 i;
	// uint32 numElements;
	// size_t size;
	// uint32 elementCnt;
	// uint8 elementCode;
	// size_t index;
	ResetDisableChecksVars();
	ReadMenuData(&m_ExpData, pDataSizes->nScreen, 0x5c, pBuffer);
	uint32 numGroups = 0;
	ReadMenuData(&numGroups, 4, pBuffer);
	for (uint32 group = 0; group < numGroups; group++) {
		uint32 numElements = 0;
		ReadMenuData(&numElements, 4, pBuffer);
		for (uint32 i = 0; i < numElements; i++) {
			uint8 elementType = 0;
			ReadMenuData(&elementType, 1, pBuffer);
			struct CMenuElement_Base *element;
			switch (elementType) {
			case 1: element = pOwner->GetIconMemory(); break;
			case 2: element = pOwner->GetTextMemory(); break;
			case 3: element = pOwner->GetButtonMemory(); break;
			case 4: element = pOwner->GetMovieMemory(); break;
			case 5: element = pOwner->GetProgressMemory(); break;
			case 6: element = pOwner->GetListboxMemory(); break;
			case 7: element = pOwner->GetCheckboxMemory(); break;
			case 8: element = pOwner->GetAdvTextboxMemory(); break;
			default: continue;
			}
			element->Serialise(pBuffer, pDataSizes, pOwner);
			// fixed_vector::push_back, inlined without the capacity check
			uint32 size = (uint32)m_menuElements.m_size;
			m_menuElements.m_array[size].m_pPointer = element;
			m_menuElements.m_size = (uint32)(m_menuElements.m_size + 1);
		}
	}
	m_nSelectedButtonIndex = m_ExpData.nDefaultButtonIndex;
	ActivateDefaultButton();
}

// 0x1e5f90 CMenuScreen::Activate
void CMenuScreen::Activate(bool bActivateDefaultButton) {
	ResetDisableChecksVars();
	if (m_bSpoolMode) {
		((CMenuScreenLoader *)_7hamster_g_aSingletons[ESingletonType_MenuScreenLoader])->LoadMaterials(m_ExpData.strScreenTag, m_ExpData.nMaterialChunkIndex);
	}
	CAutoPtr_IUserCommand_int_ noSender;
	noSender.m_pPointer = nullptr;
	((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand(m_ExpData.strActivateMsg, noSender);
	if (bActivateDefaultButton) {
		ActivateDefaultButton();
	} else {
		SetActiveButton(m_nSelectedButtonIndex);
	}
}

// 0x1e6040 CMenuScreen::DeActivate
void CMenuScreen::DeActivate(bool bSkipDeactivateEffects) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CMenuElement_Base_int_ *itElements;
	// size_t index;
	uint32 count = (uint32)m_menuElements.m_size;
	for (uint32 i = 0; i != count; i++) {
		struct CAutoPtr_CMenuElement_Base_int_ &itElements = m_menuElements.m_array[i];
		if (!bSkipDeactivateEffects && itElements.m_pPointer->m_pCEffects != nullptr) {
			itElements.m_pPointer->m_pCEffects->EnterDeactivateStage();
			itElements.m_pPointer->ForceElementsWithinToDeactivateStage();
		}
		if (itElements.m_pPointer->GetState() == 2) {
			itElements.m_pPointer->TurnOff();
		}
	}
}

// 0x1e6120 CMenuScreen::Draw
void CMenuScreen::Draw(struct CAutoPtr_IViewport_int_ piViewport, uint8 containerID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CMenuElement_Base_int_ *itElements;
	// size_t index;
	// struct SSpriteInstance backSprite;
	// struct Sprite spr;
	// unsigned int containerId;
	// struct SMovieDetails movieDetails;
	if (m_bSpoolMode) {
		if (!((CMenuScreenLoader *)_7hamster_g_aSingletons[ESingletonType_MenuScreenLoader])->IsMaterialsLoaded(m_ExpData.strScreenTag)) return;
	}
	CPS2Viewport *viewport = (CPS2Viewport *)piViewport.m_pPointer;
	viewport->SetAspectRatio(1.7777778f); // 0x3fe38e39
	viewport->SetFOV(1.0f);
	uint32 count = (uint32)m_menuElements.m_size;
	for (uint32 i = 0; i != count; i++) {
		struct CAutoPtr_CMenuElement_Base_int_ &itElements = m_menuElements.m_array[i];
		itElements.m_pPointer->RotateProcess();
		if (itElements.m_pPointer->m_pCEffects != nullptr) {
			itElements.m_pPointer->m_pCEffects->Step();
		}
		itElements.m_pPointer->Draw(piViewport, containerID);
	}
	int32 index = m_ExpData.nBackgroundTextureIndex;
	const float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
	if (index >= 0) {
		struct Sprite spr;
		memcpy(&spr.colour.m_Vector, white, sizeof white);
		spr.positionX = 0.0f;
		spr.positionY = 0.0f;
		spr.sizeX = 1.0f;
		spr.sizeY = 1.0f;
		spr.topLeftU = 0.0f;
		spr.topLeftV = 0.0f;
		spr.bottomRightU = 1.0f;
		spr.bottomRightV = 1.0f;
		struct SSpriteInstance backSprite;
		backSprite.numSprites = 1;
		backSprite.materialID.handle_m = ((uint32)containerID << 16) | (uint32)index;
		backSprite.sprites = &spr;
		backSprite.whichSubstance = 0;
		viewport->AddSpriteInstance(&backSprite);
	} else if (index == -2) {
		struct SMovieDetails movieDetails;
		memset(&movieDetails, 0, sizeof movieDetails);
		movieDetails.materialHandle.handle_m = 0xcccccccc;
		if (((IMenuMovie *)_7hamster_g_aSingletons[ESingletonType_MenuMovie])->GetMovieDetails(movieDetails)) {
			struct Sprite spr;
			memcpy(&spr.colour.m_Vector, white, sizeof white);
			spr.positionX = 0.0f;
			spr.positionY = 0.0f;
			spr.sizeX = 1.0f;
			spr.sizeY = 1.0f;
			spr.topLeftU = 0.0f;
			spr.topLeftV = 0.0f;
			spr.bottomRightU = (movieDetails.videoWidth / movieDetails.textureWidth) * movieDetails.uFactor;
			spr.bottomRightV = (movieDetails.videoHeight / movieDetails.textureHeight) * movieDetails.vFactor;
			struct SSpriteInstance backSprite;
			backSprite.numSprites = 1;
			backSprite.materialID = movieDetails.materialHandle;
			backSprite.sprites = &spr;
			backSprite.whichSubstance = 0;
			viewport->AddSpriteInstance(&backSprite);
		}
	}
}

// 0x1e6398 CMenuScreen::Step
void CMenuScreen::Step(struct SGetMenuNavigationHelper &rsHelper) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bPressed;
	// bool bProcessedMouse;
	// uint i;
	// size_t index;
	bool handled = false;
	bool mouseHandled = false;
	memcpy(&m_mouseData, &rsHelper.mouseHelper, sizeof m_mouseData);
	AdvanceDisabledSelectedButton(rsHelper);
	CAutoPtr_IUserCommand_int_ noSender;
	noSender.m_pPointer = nullptr;
	if (m_DisableChecks.bAutoDropback) {
		rsHelper.actionWanted = 8;
		if (strcasecmp(m_ExpData.strCancelMsg, "<NoAction>") != 0) {
			rsHelper.message = m_ExpData.strCancelMsg;
			rsHelper.actionWanted = rsHelper.actionWanted | 4;
		}
		m_DisableChecks.bAutoDropback = false;
		return;
	}
	if (((IMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager])->GetInputState()) {
		if (m_bAllowMouseSelect) {
			for (uint32 i = 0; i < (uint32)m_menuElements.m_size; i++) {
				if (m_menuElements.m_array[i].m_pPointer->CheckHotspot(m_mouseData.xPos, m_mouseData.yPos)) {
					SetActiveButton(i);
				}
			}
		}
		if (rsHelper.mouseHelper.haveEvent) {
			mouseHandled = ProcessMouse(rsHelper);
		}
		if (!mouseHandled) {
			EInputAction listAction = (EInputAction)0;
			bool listCtrl = false;
			if (IsMenuButtonPressed((EInputAction)5, rsHelper)) {
				if (m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->IsListbox()) {
					listCtrl = true;
					listAction = (EInputAction)5;
				} else {
					handled = true;
					WorkoutNextButton((EInputAction)5, rsHelper);
				}
			} else if (IsMenuButtonPressed((EInputAction)6, rsHelper)) {
				if (m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->IsListbox()) {
					listCtrl = true;
					listAction = (EInputAction)6;
				} else {
					handled = true;
					WorkoutNextButton((EInputAction)6, rsHelper);
				}
			} else if (IsMenuButtonPressed((EInputAction)7, rsHelper)) {
				handled = true;
				WorkoutNextButton((EInputAction)7, rsHelper);
			} else if (IsMenuButtonPressed((EInputAction)8, rsHelper)) {
				handled = true;
				WorkoutNextButton((EInputAction)8, rsHelper);
			} else if (IsMenuButtonPressed((EInputAction)9, rsHelper)) {
				if (m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->IsListbox()) {
					listCtrl = true;
					listAction = (EInputAction)9;
				} else {
					m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->GetNewIndex((EInputAction)9, rsHelper, false);
					StopRotataryItemsMovement();
					handled = true;
					if (!_12garage_store_bDontPlayAcceptSound) {
						((IMenuSound *)_7hamster_g_aSingletons[ESingletonType_MenuSound])->PlaySample(EMenuSample_Accept, false);
					}
				}
			} else if (IsMenuButtonPressed((EInputAction)10, rsHelper)) {
				rsHelper.actionWanted = 8;
				if (strcasecmp(m_ExpData.strCancelMsg, "<NoAction>") != 0) {
					rsHelper.message = m_ExpData.strCancelMsg;
					rsHelper.actionWanted = rsHelper.actionWanted | 4;
				}
				handled = true;
				((IMenuSound *)_7hamster_g_aSingletons[ESingletonType_MenuSound])->PlaySample(EMenuSample_Cancel, false);
			} else if (IsMenuButtonPressed((EInputAction)12, rsHelper)) {
				handled = true;
				WorkoutNextButton((EInputAction)12, rsHelper);
			} else if (IsMenuButtonPressed((EInputAction)13, rsHelper)) {
				handled = true;
				WorkoutNextButton((EInputAction)13, rsHelper);
			}
			if (listCtrl) {
				m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->ListCtrlButtonPressed(listAction);
				((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"reset_attractmode", noSender);
				return;
			}
		}
		if (handled) {
			m_bAllowMouseSelect = false;
			((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"reset_attractmode", noSender);
		}
	}
	if (((IMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager])->GetActiveMenuID() == (EMenu)6) {
		((CInGameSubtitles *)_7hamster_g_aSingletons[ESingletonType_InGameSubtitles])->Step();
	}
}

// 0x1e6848 CMenuScreen::IsAllDeactivateEffectsFinished
bool CMenuScreen::IsAllDeactivateEffectsFinished() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CMenuElement_Base_int_ *itElements;
	// size_t index;
	uint32 count = (uint32)m_menuElements.m_size;
	for (uint32 i = 0; i != count; i++) {
		struct CMenuEffects *effects = m_menuElements.m_array[i].m_pPointer->m_pCEffects;
		if (effects != nullptr && !effects->IsDeactivateStageFinished()) return false;
	}
	((CMenuScreenLoader *)_7hamster_g_aSingletons[ESingletonType_MenuScreenLoader])->UnloadMaterials(m_ExpData.strScreenTag, false);
	return true;
}

// 0x1e68f0 CMenuScreen::ActivateDefaultButton
void CMenuScreen::ActivateDefaultButton() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 index;
	// size_t index;
	uint32 size = (uint32)m_menuElements.m_size;
	if (size == 0) return;
	uint32 index = 0;
	if (m_ExpData.nDefaultButtonIndex < size) index = m_ExpData.nDefaultButtonIndex;
	m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->TurnOff();
	m_nSelectedButtonIndex = index;
	m_menuElements.m_array[index].m_pPointer->TurnOn();
}

// 0x1e6988 CMenuScreen::ResetButtons
void CMenuScreen::ResetButtons(bool bSkipActivateStage, bool bResetRotatory, bool bResetDefaultButton) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CMenuElement_Base_int_ *itElements;
	// size_t index;
	uint32 count = (uint32)m_menuElements.m_size;
	if (bResetDefaultButton) ActivateDefaultButton();
	if ((m_ExpData.nActivateEffectsFlag & 1) != 0) bSkipActivateStage = false;
	for (uint32 i = 0; i != count; i++) {
		struct CMenuElement_Base *element = m_menuElements.m_array[i].m_pPointer;
		element->TurnOn();
		m_menuElements.m_array[i].m_pPointer->ResetToOriginalState(bResetRotatory, bSkipActivateStage);
		m_menuElements.m_array[i].m_pPointer->TurnOff();
		m_menuElements.m_array[i].m_pPointer->ResetToOriginalState(bResetRotatory, bSkipActivateStage);
	}
}

// 0x1e6a88 CMenuScreen::IsMenuButtonPressed
bool CMenuScreen::IsMenuButtonPressed(EInputAction eInputAction, struct SGetMenuNavigationHelper &rsHelper) {
	// locals in the PS2 build (incl. inlined callees):
	// int delay[32];
	// EInputAction action;
	int slot = (int)eInputAction - (int)EInputAction_Menu_Up;
	bool justPressed = false;
	if (rsHelper.inputs.inputs[slot].input_.m_pPointer->IsPressed()) {
		justPressed = rsHelper.inputs.inputs[slot].was_pressed_ == false;
	}
	if (justPressed) {
		CMenuScreen__IsMenuButtonPressed__delay[slot] = 0x1e;
		return true;
	}
	if (eInputAction == EInputAction_Menu_Select || eInputAction == EInputAction_Menu_Cancel) return false;
	if (!rsHelper.inputs.inputs[slot].input_.m_pPointer->IsPressed()) return false;
	int delay = CMenuScreen__IsMenuButtonPressed__delay[slot] - 1;
	CMenuScreen__IsMenuButtonPressed__delay[slot] = delay;
	if (delay > 0) return false;
	// auto-repeat: faster when the stick is pushed further
	if (0.7f < rsHelper.inputs.inputs[slot].input_.m_pPointer->value_) { // 0x3f333333
		CMenuScreen__IsMenuButtonPressed__delay[slot] = 5;
	} else {
		CMenuScreen__IsMenuButtonPressed__delay[slot] = 10;
	}
	return true;
}

// 0x1e6bd8 CMenuScreen::WorkoutNextButton
bool CMenuScreen::WorkoutNextButton(EInputAction action, struct SGetMenuNavigationHelper &rsHelper) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bRotate;
	// size_t index;
	// int32 nIndex;
	if (m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->IsRotating()) return false;
	rsHelper.index = (int32)m_nSelectedButtonIndex;
	m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->GetNewIndex(action, rsHelper, false);
	int32 index = rsHelper.index;
	if (!(index >= 0 && index < (int32)m_menuElements.m_size)) return false;
	bool rotate = false;
	m_menuElements.m_array[index].m_pPointer->ResetElementsScale();
	if (m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->IsRotatoryItem()) {
		if (IsNextButtonRotatoryItem(action, rsHelper)) {
			uint8 rotateMode = m_ExpData.nRotateMode;
			if (rotateMode != 1) {
				rotate = true;
			} else if (!IsNextButtonDrawFlagOn(action, rsHelper)) {
				rotate = true;
			}
		}
	}
	m_bSkipSetActiveButton = false;
	if (rotate) {
		if (m_menuElements.m_array[rsHelper.index].m_pPointer->GetState() == 2) {
			int32 endIndex = GetEndOfListIndex(action, rsHelper, (uint32)rsHelper.index, m_ExpData.nRotateItems);
			if (endIndex == rsHelper.index) {
				m_bSkipSetActiveButton = true;
				return false;
			}
		}
		StartRotatingItems(action, rsHelper);
	}
	if ((rsHelper.actionWanted & 1) == 0) return true;
	if (rotate) {
		m_DisableChecks.eAction = action;
		m_DisableChecks.bRotatoryMode = true;
	} else {
		// skip over disabled buttons
		m_nButtonCount = 0;
		while (m_menuElements.m_array[rsHelper.index].m_pPointer->GetState() == 2) {
			uint32 count = m_nButtonCount;
			if ((uint32)m_menuElements.m_size < count) return false;
			m_nButtonCount = count + 1;
			m_menuElements.m_array[rsHelper.index].m_pPointer->GetNewIndex(action, rsHelper, false);
			index = rsHelper.index;
			if (!(index >= 0 && index < (int32)m_menuElements.m_size)) {
				rsHelper.actionWanted = rsHelper.actionWanted & 0xfffffffeu;
				return false;
			}
		}
	}
	if ((rsHelper.actionWanted & 1) == 0) return true;
	if (m_nSelectedButtonIndex != (uint32)rsHelper.index) {
		((IMenuSound *)_7hamster_g_aSingletons[ESingletonType_MenuSound])->PlaySample(EMenuSample_Move, false);
	}
	CAutoPtr_IUserCommand_int_ noSender;
	noSender.m_pPointer = nullptr;
	((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"reset_attractmode", noSender);
	return true;
}

// 0x1e6ef0 CMenuScreen::StartRotatingItems
void CMenuScreen::StartRotatingItems(EInputAction action, struct SGetMenuNavigationHelper &rsHelper) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGetMenuNavigationHelper tempHelper;
	// int nDir;
	// uint32 nCount;
	// uint32 nCurIndex;
	// bool bDrawFlagP;
	// bool bDrawFlagC;
	// float x;
	// float y;
	// EInputAction action;
	// int32 nReturn;
	// size_t index;
	struct SGetMenuNavigationHelper helper(rsHelper);
	int direction = 1;
	if (action == (EInputAction)8 || action == (EInputAction)6) direction = -1;
	uint32 remaining = m_ExpData.nRotateItems;
	helper.index = (int32)m_nSelectedButtonIndex;
	if (remaining == 0) return;
	remaining = remaining - 1;
	for (;;) {
		int32 current = helper.index;
		m_menuElements.m_array[current].m_pPointer->GetNewIndex(action, helper, true);
		if (helper.index < 0) {
			// wrapped off the list: inlined GetEndOfListIndex(action, helper, current, ...)
			struct SGetMenuNavigationHelper endHelper(helper);
			endHelper.index = current;
			int32 last;
			do {
				last = endHelper.index;
				m_menuElements.m_array[last].m_pPointer->GetNewIndex(action, endHelper, false);
			} while (endHelper.index != -1);
			helper.index = last;
		}
		bool nextDrawFlag = m_menuElements.m_array[helper.index].m_pPointer->GetRotatoryItemDrawFlag();
		MAreal xPos = 0.0f;
		MAreal yPos = 0.0f;
		m_menuElements.m_array[helper.index].m_pPointer->GetPosition(xPos, yPos);
		struct CMenuElement_Base *element = m_menuElements.m_array[current].m_pPointer;
		bool drawFlag = element->GetRotatoryItemDrawFlag();
		m_menuElements.m_array[current].m_pPointer->SetRotateData(xPos, yPos, direction, m_ExpData.nRotateStepsX, m_ExpData.nRotateStepsY);
		if (remaining != 0) {
			m_menuElements.m_array[current].m_pPointer->SetRotatoryItemDrawFlag(nextDrawFlag);
			m_menuElements.m_array[helper.index].m_pPointer->SetRotatoryItemDrawFlag(drawFlag);
		}
		if (remaining == 0) break;
		remaining = remaining - 1;
	}
}

// 0x1e71a8 CMenuScreen::AdvanceDisabledSelectedButton
void CMenuScreen::AdvanceDisabledSelectedButton(struct SGetMenuNavigationHelper &rsHelper) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 nIndex;
	int32 selected = (int32)m_nSelectedButtonIndex;
	if (!(selected >= 0 && selected < (int32)m_menuElements.m_size)) return;
	uint state = m_menuElements.m_array[selected].m_pPointer->GetState();
	if (state != 2) return;
	rsHelper.index = (int32)m_nSelectedButtonIndex;
	if (m_DisableChecks.bRotatoryMode) {
		if (WorkoutNextButton(m_DisableChecks.eAction, rsHelper)) {
			m_DisableChecks.bAutoDropback = false;
			m_DisableChecks.eAction = (EInputAction)6;
			m_DisableChecks.nCount = 0;
			m_DisableChecks.bRotatoryMode = false;
		}
		return;
	}
	if (GetNextButtonForDisableChecks(m_DisableChecks.eAction, rsHelper)) return;
	uint32 count = m_DisableChecks.nCount;
	if (count == 1) {
		m_DisableChecks.nCount = state;
		m_DisableChecks.eAction = (EInputAction)5;
	} else if (count == 0) {
		m_DisableChecks.nCount = 1;
		m_DisableChecks.eAction = (EInputAction)8;
	} else if (count == state) {
		m_DisableChecks.nCount = 3;
		m_DisableChecks.eAction = (EInputAction)7;
	} else {
		m_DisableChecks.nCount = 0;
		m_DisableChecks.bAutoDropback = true;
	}
}

// 0x1e72d0 CMenuScreen::GetNextButtonForDisableChecks
bool CMenuScreen::GetNextButtonForDisableChecks(EInputAction action, struct SGetMenuNavigationHelper &rsHelper) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 nIndex;
	// uint32 nCount;
	// size_t index;
	rsHelper.index = (int32)m_nSelectedButtonIndex;
	m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->GetNewIndex(action, rsHelper, false);
	int32 index = rsHelper.index;
	if (!(index >= 0 && index < (int32)m_menuElements.m_size)) return false;
	if ((rsHelper.actionWanted & 1) == 0) return true;
	uint32 steps = 0;
	// skip over disabled buttons, at most one full lap
	while (m_menuElements.m_array[rsHelper.index].m_pPointer->GetState() == 2) {
		index = rsHelper.index;
		steps++;
		m_menuElements.m_array[index].m_pPointer->GetNewIndex(action, rsHelper, false);
		index = rsHelper.index;
		if (!(index >= 0 && index < (int32)m_menuElements.m_size) || !(steps < (uint32)m_menuElements.m_size)) {
			rsHelper.actionWanted = rsHelper.actionWanted & 0xfffffffeu;
			return false;
		}
	}
	return true;
}

// 0x1e7438 CMenuScreen::ProcessMouse
bool CMenuScreen::ProcessMouse(struct SGetMenuNavigationHelper &rsHelper) {
	// locals in the PS2 build (incl. inlined callees):
	// bool anyAction;
	// uint i;
	// size_t index;
	// uint32 index;
	int event = (int)m_mouseData.mouseEvent;
	if (!(event < 11)) {
		if (event == 11) m_bAllowMouseSelect = true;
		return false;
	}
	if (!(event < 9)) {
		rsHelper.index = (int32)m_nSelectedButtonIndex;
		m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->GetMouseActions(m_mouseData.mouseEvent, rsHelper);
		rsHelper.mouseHelper.haveEvent = false;
		return true;
	}
	if (event != 0) return false;
	if ((uint32)m_menuElements.m_size == 0) return true;
	for (uint32 i = 0; i < (uint32)m_menuElements.m_size; i++) {
		if (!m_menuElements.m_array[i].m_pPointer->CheckHotspot(m_mouseData.xPos, m_mouseData.yPos)) continue;
		// inlined SetActiveButton(i)
		uint32 size = (uint32)m_menuElements.m_size;
		if (size != 0) {
			uint32 newIndex = 0;
			if (i < size) newIndex = i;
			m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->TurnOff();
			m_nSelectedButtonIndex = newIndex;
			m_menuElements.m_array[newIndex].m_pPointer->TurnOn();
		}
		m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->GetNewIndex((EInputAction)9, rsHelper, false);
		((IMenuSound *)_7hamster_g_aSingletons[ESingletonType_MenuSound])->PlaySample(EMenuSample_Accept, false);
		rsHelper.mouseHelper.haveEvent = false;
	}
	return true;
}

// 0x1e7620 CMenuScreen::CMenuScreen
CMenuScreen::CMenuScreen() {
	m_menuElements.m_size = 0;
	m_ExpData.nDefaultButtonIndex = 0;
	m_ExpData.bKeepOffStack = 0;
	m_ExpData.bClearStack = 0;
	m_ExpData.bDisableDropBack = 0;
	m_ExpData.nRotateItems = 0;
	m_ExpData.nRotateMode = 0;
	m_ExpData.nActivateEffectsFlag = 0;
	m_ExpData.nRotateStepsY = 1;
	m_ExpData.nRotateStepsX = 1;
	m_ExpData.nMaterialChunkIndex = -1;
	m_ExpData.nBackgroundTextureIndex = -1;
	sprintf(m_ExpData.strCancelMsg, "<NoAction>");
	sprintf(m_ExpData.strScreenTag, "NONE");
	sprintf(m_ExpData.strActivateMsg, "<NoAction>");
	m_bAllowMouseSelect = false;
	m_bSkipSetActiveButton = false;
	m_nSelectedButtonIndex = 0;
	m_nButtonCount = 0;
	ResetDisableChecksVars();
}

// 0x1e76d8 CMenuScreen::SetActiveButton
void CMenuScreen::SetActiveButton(uint32 index) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	uint32 size = (uint32)m_menuElements.m_size;
	if (size == 0) return;
	uint32 newIndex = 0;
	if (index < size) newIndex = index;
	m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->TurnOff();
	m_nSelectedButtonIndex = newIndex;
	m_menuElements.m_array[newIndex].m_pPointer->TurnOn();
}

// 0x1e7770 CMenuScreen::GetActiveButton
uint32 CMenuScreen::GetActiveButton() {
  return this->m_nSelectedButtonIndex;
}

// 0x1e7778 CMenuScreen::ResetElements
void CMenuScreen::ResetElements(bool bSkipActivateStage) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CMenuElement_Base_int_ *itElements;
	// size_t index;
	bool skip = false;
	if ((m_ExpData.nActivateEffectsFlag & 1) == 0) skip = bSkipActivateStage;
	uint32 count = (uint32)m_menuElements.m_size;
	for (uint32 i = 0; i != count; i++) {
		m_menuElements.m_array[i].m_pPointer->Reset(skip);
	}
}

// 0x1e7808 CMenuScreen::IsNextButtonRotatoryItem
bool CMenuScreen::IsNextButtonRotatoryItem(EInputAction action, struct SGetMenuNavigationHelper &rsHelper) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGetMenuNavigationHelper tempHelper;
	// int32 nIndex;
	struct SGetMenuNavigationHelper helper(rsHelper);
	helper.index = (int32)m_nSelectedButtonIndex;
	m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->GetNewIndex(action, helper, false);
	int32 index = helper.index;
	if (index >= 0 && index < (int32)m_menuElements.m_size) {
		return m_menuElements.m_array[index].m_pPointer->IsRotatoryItem() != false;
	}
	return false;
}

// 0x1e78f0 CMenuScreen::IsNextButtonDrawFlagOn
bool CMenuScreen::IsNextButtonDrawFlagOn(EInputAction action, struct SGetMenuNavigationHelper &rsHelper) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGetMenuNavigationHelper tempHelper;
	// int32 nIndex;
	struct SGetMenuNavigationHelper helper(rsHelper);
	helper.index = (int32)m_nSelectedButtonIndex;
	m_menuElements.m_array[m_nSelectedButtonIndex].m_pPointer->GetNewIndex(action, helper, false);
	int32 index = helper.index;
	if (index >= 0 && index < (int32)m_menuElements.m_size) {
		return m_menuElements.m_array[index].m_pPointer->GetRotatoryItemDrawFlag() != false;
	}
	return false;
}

// 0x1e79d8 CMenuScreen::GetEndOfListIndex
int32 CMenuScreen::GetEndOfListIndex(EInputAction action, struct SGetMenuNavigationHelper &rsHelper, uint32 nCurIndex, uint32 nTotalItems) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGetMenuNavigationHelper tempHelper;
	// int32 nReturn;
	struct SGetMenuNavigationHelper helper(rsHelper);
	helper.index = (int32)nCurIndex;
	int32 last;
	do {
		last = helper.index;
		m_menuElements.m_array[last].m_pPointer->GetNewIndex(action, helper, false);
	} while (helper.index != -1);
	return last;
}

// 0x1e7aa0 CMenuScreen::StopRotataryItemsMovement
void CMenuScreen::StopRotataryItemsMovement() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CMenuElement_Base_int_ *itElements;
	// size_t index;
	uint32 count = (uint32)m_menuElements.m_size;
	for (uint32 i = 0; i != count; i++) {
		m_menuElements.m_array[i].m_pPointer->StopRotating();
	}
}

// 0x1e7b18 CMenuScreen::ResetDisableChecksVars
void CMenuScreen::ResetDisableChecksVars() {
  (this->m_DisableChecks).bAutoDropback = false;
  (this->m_DisableChecks).eAction = EInputAction_Menu_Down;
  (this->m_DisableChecks).nCount = 0;
  (this->m_DisableChecks).bRotatoryMode = false;
  return;
}

