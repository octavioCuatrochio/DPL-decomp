// STATUS: PORTED intended: PC sizes (Get*Memory / PlacementConstructObjects<T>: element sizes and super-region offsets are PC sizeof); note: ctor with in-charge 0 differs only through the tester's vptr pre-construction of the virtual base
// note (regression 2026-12-11): GetScreenMemory/GetIconMemory/GetTextMemory/GetButtonMemory/GetMovieMemory/GetProgressMemory/GetListboxMemory/GetAdvTextboxMemory and the CMenuGui ctor (m_nChunkID vbase) FAIL only by the PC sizeof stride / in-charge artefact described above
// bucket: auto   PS2 file: Projects/Driver4/Menu/MenuGui.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/MenuGui.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1e2450 CMenuGui::ClearVariables
void CMenuGui::ClearVariables() {
  this->m_fFrameTime = 0.0f;
  this->m_nContainerId = '=';
  this->m_bLoadedToSuperRegion = false;
  this->m_bSpooling = false;
  this->m_bSkipDropbackAfterSetScreen = false;
  this->m_nCurScreenIndex = 0;
  this->m_nNextScreenIndex = 0;
  this->m_eActionAfterDeactivate = eActionAfterDeactivate_None;
  this->m_nNumScreens2 = 0;
  this->m_nNumScreens = 0;
  this->m_nNumIcons2 = 0;
  this->m_nNumIcons = 0;
  this->m_nNumTextBoxes2 = 0;
  this->m_nNumTextBoxes = 0;
  this->m_nNumButtons2 = 0;
  this->m_nNumButtons = 0;
  this->m_nNumMovies2 = 0;
  this->m_nNumMovies = 0;
  this->m_nNumProgressBars2 = 0;
  this->m_nNumProgressBars = 0;
  this->m_nNumListboxes2 = 0;
  this->m_nNumListboxes = 0;
  this->m_nNumCheckboxes2 = 0;
  this->m_nNumCheckboxes = 0;
  this->m_nNumAdvTextBoxes2 = 0;
  this->m_nNumAdvTextBoxes = 0;
  this->m_pBaseScreenMem = nullptr;
  this->m_pScreenMem = nullptr;
  this->m_pBaseIconMem = nullptr;
  this->m_pIconMem = nullptr;
  this->m_pBaseTextMem = nullptr;
  this->m_pTextMem = nullptr;
  this->m_pBaseButtonMem = nullptr;
  this->m_pButtonMem = nullptr;
  this->m_nNumEffects = 0;
  this->m_pBaseMovieMem = nullptr;
  this->m_pMovieMem = nullptr;
  this->m_pBaseProgressMem = nullptr;
  this->m_pProgressMem = nullptr;
  this->m_pBaseListboxMem = nullptr;
  this->m_pListboxMem = nullptr;
  this->m_pBaseCheckboxMem = nullptr;
  this->m_pCheckboxMem = nullptr;
  this->m_pBaseAdvTextboxMem = nullptr;
  this->m_pAdvTextboxMem = nullptr;
  this->m_pBaseEffectMem = nullptr;
  this->m_pEffectMem = nullptr;
  return;
}

// 0x1e2518 CMenuGui::CMenuGui
CMenuGui::CMenuGui(int unused0) {
	// The PS2 constructor also initialises the virtual-base chunk receiver ("RMDL" id) and the vtables;
	// on PC those are set up by the compiler. In-charge only (asm 0x1e2524): the virtual base's chunk id.
	// asm: the virtual base is set up when __in_chrg ($5) != 0; unused0 ($6) is never read. Built most-derived only (PC callers and the PS2 ones): always in charge.
	this->CChunkDataReceiver::m_nChunkID = 0x4c444d52;
	m_ScreensList.m_size = 0;
	m_ScreenIndexStackList.m_allocator.m_num_freed = 0;
	m_ScreenIndexStackList.m_allocator.m_size = 0;
	m_nCurScreenIndex = 0;
	m_ScreenIndexStackList.m_allocator.m_next_free = (fixed_list_node_pointers *)&m_ScreenIndexStackList.m_allocator.m_array[0];
	fixed_list_node_pointers *end = &m_ScreenIndexStackList.m_end;
	end->prev = end;
	end->next = end;
	this->ClearVariables();
}

// 0x1e25a8 CMenuGui::~CMenuGui
CMenuGui::~CMenuGui() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// size_t size;
  bool bVar1;
  size_t sVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *prev2;
  int iVar5;
  
  sVar2 = (this->m_ScreenIndexStackList).m_allocator.m_size;

  iVar5 = sVar2 - 1;

  if (iVar5 != -1) {
    do {
      pfVar3 = (this->m_ScreenIndexStackList).m_end.prev;
      iVar5 = iVar5 + -1;
      prev2 = pfVar3->prev;
      pfVar3->prev = (this->m_ScreenIndexStackList).m_allocator.m_next_free;
      (this->m_ScreenIndexStackList).m_allocator.m_next_free = pfVar3;
      sVar2 = (this->m_ScreenIndexStackList).m_allocator.m_size;
      (this->m_ScreenIndexStackList).m_allocator.m_num_freed =
           (this->m_ScreenIndexStackList).m_allocator.m_num_freed + 1;
      (this->m_ScreenIndexStackList).m_allocator.m_size = sVar2 - 1;
      prev2->next = &(this->m_ScreenIndexStackList).m_end;
      (this->m_ScreenIndexStackList).m_end.prev = prev2;
    } while (iVar5 != -1);
  }
  this->ReleaseAllMemory();
  this->ClearVariables();
  sVar2 = (this->m_ScreensList).m_size;
  if (sVar2 != 0) {
    iVar5 = sVar2 - 2;
    do {
      bVar1 = iVar5 != -1;
      iVar5 = iVar5 + -1;
    } while (bVar1);
  }

  return;
}

// 0x1e26d0 CMenuGui::ReleaseAllMemory
void CMenuGui::ReleaseAllMemory() {
	if (m_bLoadedToSuperRegion == false) {
		// Heap path: destroy the elements in reverse order, then free the block (count header included).
		auto releaseArray = [](auto *&pBase) {
			if (pBase != nullptr) {
				uint32 *header = (uint32 *)pBase - 4;
				for (uint32 i = *header; i != 0; i--) {
					using T = typename std::remove_pointer<typename std::remove_reference<decltype(pBase)>::type>::type;
					pBase[i - 1].~T();
				}
				__builtin_vec_delete(header);
				pBase = nullptr;
			}
		};
		releaseArray(m_pBaseAdvTextboxMem);
		releaseArray(m_pBaseCheckboxMem);
		releaseArray(m_pBaseListboxMem);
		releaseArray(m_pBaseProgressMem);
		releaseArray(m_pBaseMovieMem);
		releaseArray(m_pBaseButtonMem);
		releaseArray(m_pBaseTextMem);
		releaseArray(m_pBaseIconMem);
		releaseArray(m_pBaseScreenMem);
	}
	else if (_7hamster_g_aSingletons[0x4b] != nullptr &&
	         ((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferIsLocked()) {
		if (m_pBaseAdvTextboxMem != nullptr) {
			void_PlacementDeleteObjects_CMenuElement_AdvTextbox_(m_pBaseAdvTextboxMem, m_nNumAdvTextBoxes2);
			m_pBaseAdvTextboxMem = nullptr;
		}
		if (m_pBaseCheckboxMem != nullptr) {
			void_PlacementDeleteObjects_CMenuElement_Checkbox_(m_pBaseCheckboxMem, m_nNumCheckboxes2);
			m_pBaseCheckboxMem = nullptr;
		}
		if (m_pBaseListboxMem != nullptr) {
			void_PlacementDeleteObjects_CMenuElement_Listbox_(m_pBaseListboxMem, m_nNumListboxes2);
			m_pBaseListboxMem = nullptr;
		}
		if (m_pBaseProgressMem != nullptr) {
			void_PlacementDeleteObjects_CMenuElement_Progress_(m_pBaseProgressMem, m_nNumProgressBars2);
			m_pBaseProgressMem = nullptr;
		}
		if (m_pBaseMovieMem != nullptr) {
			void_PlacementDeleteObjects_CMenuElement_Movie_(m_pBaseMovieMem, m_nNumMovies2);
			m_pBaseMovieMem = nullptr;
		}
		if (m_pBaseButtonMem != nullptr) {
			void_PlacementDeleteObjects_CMenuElement_Button_(m_pBaseButtonMem, m_nNumButtons2);
			m_pBaseButtonMem = nullptr;
		}
		if (m_pBaseTextMem != nullptr) {
			void_PlacementDeleteObjects_CMenuElement_Textbox_(m_pBaseTextMem, m_nNumTextBoxes2);
			m_pBaseTextMem = nullptr;
		}
		if (m_pBaseIconMem != nullptr) {
			void_PlacementDeleteObjects_CMenuElement_Icon_(m_pBaseIconMem, m_nNumIcons2);
			m_pBaseIconMem = nullptr;
		}
		if (m_pBaseScreenMem != nullptr) {
			void_PlacementDeleteObjects_CMenuScreen_(m_pBaseScreenMem, m_nNumScreens2);
			m_pBaseScreenMem = nullptr;
		}
		this->ReleaseMemoryForEffectsExpData();
	}
	this->ReleaseMemoryForEffectsExpData();
}

// 0x1e2b98 CMenuGui::AllocateMemoryForElements
void CMenuGui::AllocateMemoryForElements() {
	if (m_bLoadedToSuperRegion == false) {
		// Heap path: each array carries a 16-byte header holding its element count, like the PS2 operator new[].
		auto allocArray = [](uint32 count, int line, auto *typeTag) {
			using T = typename std::remove_pointer<decltype(typeTag)>::type;
			uint32 *raw = (uint32 *)operator_new___(count * sizeof(T) + 16, (char *)"z:/Projects/Driver4/Menu/MenuGui.cpp", line);
			*raw = count;
			T *array = (T *)(raw + 4);
			for (uint32 i = 0; i < count; i++) {
				new ((void *)(array + i)) T();
			}
			return array;
		};
		m_pScreenMem = allocArray(m_nNumScreens, 0x235, (CMenuScreen *)nullptr);
		m_pBaseScreenMem = m_pScreenMem;
		m_pIconMem = allocArray(m_nNumIcons, 0x236, (CMenuElement_Icon *)nullptr);
		m_pBaseIconMem = m_pIconMem;
		m_pTextMem = allocArray(m_nNumTextBoxes, 0x237, (CMenuElement_Textbox *)nullptr);
		m_pBaseTextMem = m_pTextMem;
		m_pButtonMem = allocArray(m_nNumButtons, 0x238, (CMenuElement_Button *)nullptr);
		for (uint32 i = 0; i < m_nNumButtons; i++) {
			m_pButtonMem[i].m_buttonStates.m_size = 0;
			sprintf(m_pButtonMem[i].m_ExtraData.strMouseWheelUpMsg, "<NoAction>");
			sprintf(m_pButtonMem[i].m_ExtraData.strMouseWheelDownMsg, "<NoAction>");
		}
		m_pBaseButtonMem = m_pButtonMem;
		m_pMovieMem = allocArray(m_nNumMovies, 0x239, (CMenuElement_Movie *)nullptr);
		m_pBaseMovieMem = m_pMovieMem;
		m_pProgressMem = allocArray(m_nNumProgressBars, 0x23a, (CMenuElement_Progress *)nullptr);
		m_pBaseProgressMem = m_pProgressMem;
		m_pListboxMem = allocArray(m_nNumListboxes, 0x23b, (CMenuElement_Listbox *)nullptr);
		m_pBaseListboxMem = m_pListboxMem;
		m_pCheckboxMem = allocArray(m_nNumCheckboxes, 0x23c, (CMenuElement_Checkbox *)nullptr);
		m_pBaseCheckboxMem = m_pCheckboxMem;
		m_pAdvTextboxMem = allocArray(m_nNumAdvTextBoxes, 0x23d, (CMenuElement_AdvTextbox *)nullptr);
		m_pBaseAdvTextboxMem = m_pAdvTextboxMem;
	}
	else if (_7hamster_g_aSingletons[0x4b] != nullptr &&
	         ((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferIsLocked()) {
		// Super-region path: placement-construct each array in the locked buffer.
		if (m_nNumScreens == 0) {
			m_pScreenMem = nullptr;
			m_pBaseScreenMem = nullptr;
		} else {
			m_pBaseScreenMem = CMenuScreen___PlacementConstructObjects_CMenuScreen_(m_nNumScreens);
			m_pScreenMem = m_pBaseScreenMem;
		}
		if (m_nNumIcons == 0) {
			m_pIconMem = nullptr;
			m_pBaseIconMem = nullptr;
		} else {
			m_pBaseIconMem = CMenuElement_Icon___PlacementConstructObjects_CMenuElement_Icon_(m_nNumIcons);
			m_pIconMem = m_pBaseIconMem;
		}
		if (m_nNumTextBoxes == 0) {
			m_pTextMem = nullptr;
			m_pBaseTextMem = nullptr;
		} else {
			m_pBaseTextMem = CMenuElement_Textbox___PlacementConstructObjects_CMenuElement_Textbox_(m_nNumTextBoxes);
			m_pTextMem = m_pBaseTextMem;
		}
		if (m_nNumButtons == 0) {
			m_pButtonMem = nullptr;
			m_pBaseButtonMem = nullptr;
		} else {
			m_pBaseButtonMem = CMenuElement_Button___PlacementConstructObjects_CMenuElement_Button_(m_nNumButtons);
			m_pButtonMem = m_pBaseButtonMem;
		}
		if (m_nNumMovies == 0) {
			m_pMovieMem = nullptr;
			m_pBaseMovieMem = nullptr;
		} else {
			m_pBaseMovieMem = CMenuElement_Movie___PlacementConstructObjects_CMenuElement_Movie_(m_nNumMovies);
			m_pMovieMem = m_pBaseMovieMem;
		}
		if (m_nNumProgressBars == 0) {
			m_pProgressMem = nullptr;
			m_pBaseProgressMem = nullptr;
		} else {
			m_pBaseProgressMem = CMenuElement_Progress___PlacementConstructObjects_CMenuElement_Progress_(m_nNumProgressBars);
			m_pProgressMem = m_pBaseProgressMem;
		}
		if (m_nNumListboxes == 0) {
			m_pListboxMem = nullptr;
			m_pBaseListboxMem = nullptr;
		} else {
			m_pBaseListboxMem = CMenuElement_Listbox___PlacementConstructObjects_CMenuElement_Listbox_(m_nNumListboxes);
			m_pListboxMem = m_pBaseListboxMem;
		}
		if (m_nNumCheckboxes == 0) {
			m_pCheckboxMem = nullptr;
			m_pBaseCheckboxMem = nullptr;
		} else {
			m_pBaseCheckboxMem = CMenuElement_Checkbox___PlacementConstructObjects_CMenuElement_Checkbox_(m_nNumCheckboxes);
			m_pCheckboxMem = m_pBaseCheckboxMem;
		}
		if (m_nNumAdvTextBoxes == 0) {
			m_pBaseAdvTextboxMem = nullptr;
			m_pAdvTextboxMem = nullptr;
		} else {
			m_pBaseAdvTextboxMem = CMenuElement_AdvTextbox___PlacementConstructObjects_CMenuElement_AdvTextbox_(m_nNumAdvTextBoxes);
			m_pAdvTextboxMem = m_pBaseAdvTextboxMem;
		}
	}
}

// 0x1e31d8 CMenuGui::AllocateMemoryForEffectsExpData
bool CMenuGui::AllocateMemoryForEffectsExpData(uint32 nNumEffects) {
	m_nNumEffects = nNumEffects;
	if (nNumEffects == 0) {
		m_pBaseEffectMem = nullptr;
		m_pEffectMem = nullptr;
		return false;
	}
	if (m_bLoadedToSuperRegion == false) {
		m_pEffectMem = (SMenuEffect *)operator_new___(nNumEffects * sizeof(SMenuEffect), (char *)"z:/Projects/Driver4/Menu/MenuGui.cpp", 0x25c);
		m_pBaseEffectMem = m_pEffectMem;
	} else {
		if (_7hamster_g_aSingletons[0x4b] == nullptr) {
			m_pEffectMem = nullptr;
		} else if (((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferIsLocked()) {
			m_pEffectMem = (SMenuEffect *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(m_nNumEffects * sizeof(SMenuEffect));
			m_pBaseEffectMem = m_pEffectMem;
			return m_pBaseEffectMem != nullptr;
		} else {
			m_pEffectMem = nullptr;
		}
		m_pBaseEffectMem = nullptr;
	}
	return m_pBaseEffectMem != nullptr;
}

// 0x1e32a0 CMenuGui::SetScreen
bool CMenuGui::SetScreen(char *strName) {
	CMenuScreen *pCurScreen = m_ScreensList.m_array[m_nCurScreenIndex].m_pPointer;
	for (uint32 i = 0; i < m_ScreensList.m_size; i++) {
		CMenuScreen *pScreen = m_ScreensList.m_array[i].m_pPointer;
		if (strncasecmp(strName, pScreen->m_ExpData.strScreenTag, 7) != 0) {
			continue;
		}
		// Found: empty the screen index stack (pop_back until empty).
		for (int n = (int)m_ScreenIndexStackList.m_allocator.m_size - 1; n != -1; n--) {
			fixed_list_node_pointers *back = m_ScreenIndexStackList.m_end.prev;
			fixed_list_node_pointers *newBack = back->prev;
			back->prev = m_ScreenIndexStackList.m_allocator.m_next_free;
			m_ScreenIndexStackList.m_allocator.m_next_free = back;
			m_ScreenIndexStackList.m_allocator.m_num_freed = m_ScreenIndexStackList.m_allocator.m_num_freed + 1;
			m_ScreenIndexStackList.m_allocator.m_size = m_ScreenIndexStackList.m_allocator.m_size - 1;
			newBack->next = &m_ScreenIndexStackList.m_end;
			m_ScreenIndexStackList.m_end.prev = newBack;
		}
		if (m_bSpooling != false) {
			((CMenuScreenLoader *)(_7hamster_g_aSingletons[ESingletonType_MenuScreenLoader]))->UnloadMaterials(pCurScreen->m_ExpData.strScreenTag, false);
		}
		m_nCurScreenIndex = i;
		pScreen->ResetButtons(false, true, false);
		pScreen->ResetElements(false);
		pScreen->Activate(true);
		m_bSkipDropbackAfterSetScreen = true;
		return true;
	}
	return false;
}

// 0x1e3428 CMenuGui::AddScreenToStack
void CMenuGui::AddScreenToStack(uint32 scrIndex, bool bSkipDeactivateEffects) {
	typedef fixed_node_unsigned_int_fuz__fixed_list_node_pointers_ StackNode;
	auto &stack = m_ScreenIndexStackList;
	auto popBack = [&stack]() {
		fixed_list_node_pointers *back = stack.m_end.prev;
		fixed_list_node_pointers *newBack = back->prev;
		back->prev = stack.m_allocator.m_next_free;
		stack.m_allocator.m_next_free = back;
		stack.m_allocator.m_num_freed = stack.m_allocator.m_num_freed + 1;
		stack.m_allocator.m_size = stack.m_allocator.m_size - 1;
		newBack->next = &stack.m_end;
		stack.m_end.prev = newBack;
	};
	uint32 curIndex = m_nCurScreenIndex;
	CMenuScreen *pCurScreen = m_ScreensList.m_array[curIndex].m_pPointer;
	if (pCurScreen->m_ExpData.bKeepOffStack == 0) {
		// push_back(curIndex): take a node from the free list, or the next unused cell.
		StackNode *node = (StackNode *)stack.m_allocator.m_next_free;
		if (stack.m_allocator.m_num_freed == 0) {
			node->value = curIndex;
			stack.m_allocator.m_next_free = (fixed_list_node_pointers *)(node + 1);
		} else {
			fixed_list_node_pointers *nextFree = stack.m_allocator.m_next_free->prev;
			node->value = curIndex;
			stack.m_allocator.m_next_free = nextFree;
			stack.m_allocator.m_num_freed = stack.m_allocator.m_num_freed - 1;
		}
		fixed_list_node_pointers *back = stack.m_end.prev;
		stack.m_allocator.m_size = stack.m_allocator.m_size + 1;
		node->prev = back;
		node->next = &stack.m_end;
		stack.m_end.prev->next = node;
		stack.m_end.prev = node;
	} else {
		StackNode *back = (StackNode *)stack.m_end.prev;
		if (back->value != curIndex) {
			popBack();
		}
	}
	if (bSkipDeactivateEffects) {
		uint8 activateEffectsFlag = pCurScreen->m_ExpData.nActivateEffectsFlag;
		pCurScreen->DeActivate(true);
		bool bSkipActivateStage = ((activateEffectsFlag >> 2) & 1) ^ 1;
		m_nCurScreenIndex = scrIndex;
		CMenuScreen *pScreen = m_ScreensList.m_array[scrIndex].m_pPointer;
		pScreen->ResetButtons(bSkipActivateStage, true, false);
		pScreen->ResetElements(bSkipActivateStage);
		pScreen->Activate(true);
		if (pScreen->m_ExpData.bClearStack != 0) {
			for (int n = (int)stack.m_allocator.m_size - 1; n != -1; n--) {
				popBack();
			}
		}
	} else {
		pCurScreen->DeActivate(false);
		m_nNextScreenIndex = scrIndex;
		m_eActionAfterDeactivate = eActionAfterDeactivate_AddScreen;
	}
}

// 0x1e3600 CMenuGui::DropBack
void CMenuGui::DropBack(bool bSkipDeactivateEffects) {
	typedef fixed_node_unsigned_int_fuz__fixed_list_node_pointers_ StackNode;
	CMenuScreen *pCurScreen = m_ScreensList.m_array[m_nCurScreenIndex].m_pPointer;
	if (pCurScreen->m_ExpData.bDisableDropBack == 0 && m_ScreenIndexStackList.m_allocator.m_size != 0) {
		if (bSkipDeactivateEffects) {
			uint8 activateEffectsFlag = pCurScreen->m_ExpData.nActivateEffectsFlag;
			pCurScreen->DeActivate(true);
			bool bSkipActivateStage = ((activateEffectsFlag >> 1) & 1) ^ 1;
			// pop_back, remembering the screen index stored in the removed node
			fixed_list_node_pointers *back = m_ScreenIndexStackList.m_end.prev;
			fixed_list_node_pointers *newBack = back->prev;
			back->prev = m_ScreenIndexStackList.m_allocator.m_next_free;
			uint32 prevScreenIndex = ((StackNode *)back)->value;
			m_ScreenIndexStackList.m_allocator.m_next_free = back;
			m_ScreenIndexStackList.m_allocator.m_num_freed = m_ScreenIndexStackList.m_allocator.m_num_freed + 1;
			m_ScreenIndexStackList.m_allocator.m_size = m_ScreenIndexStackList.m_allocator.m_size - 1;
			newBack->next = &m_ScreenIndexStackList.m_end;
			m_ScreenIndexStackList.m_end.prev = newBack;
			m_nCurScreenIndex = prevScreenIndex;
			CMenuScreen *pScreen = m_ScreensList.m_array[prevScreenIndex].m_pPointer;
			pScreen->ResetButtons(bSkipActivateStage, false, false);
			pScreen->ResetElements(bSkipActivateStage);
			pScreen->Activate(false);
		} else {
			pCurScreen->DeActivate(false);
			m_eActionAfterDeactivate = eActionAfterDeactivate_DropBack;
		}
	}
}

// 0x1e3710 CMenuGui::Step
void CMenuGui::Step(struct SGetMenuNavigationHelper &rNavHelper) {
	CMenuScreen *pScreen = m_ScreensList.m_array[m_nCurScreenIndex].m_pPointer;
	m_fFrameTime = m_fFrameTime + 0.008333334f;
	if (m_bSpooling != false) {
		CMenuScreenLoader *pLoader = (CMenuScreenLoader *)(_7hamster_g_aSingletons[ESingletonType_MenuScreenLoader]);
		m_nContainerId = pLoader->GetContainerID();
		if (!pLoader->IsMaterialsLoaded(pScreen->m_ExpData.strScreenTag)) {
			return;
		}
	}
	if (0 < (int)m_eActionAfterDeactivate) {
		this->DeactivateStageStep();
		return;
	}
	rNavHelper.mouseHelper = m_mouseHelper;
	pScreen->Step(rNavHelper);
	if ((rNavHelper.actionWanted & 1) != 0 && g_bMenuGone == false && pScreen->m_bSkipSetActiveButton == false) {
		pScreen->SetActiveButton(rNavHelper.index);
	}
	if ((rNavHelper.actionWanted & 4) != 0 && g_bMenuGone == false) {
		CAutoPtr_IUserCommand_int_ noSender;
		noSender.m_pPointer = nullptr;
		((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand(rNavHelper.message, noSender);
	}
	if ((rNavHelper.actionWanted & 2) != 0 && g_bMenuGone == false) {
		this->AddScreenToStack(rNavHelper.index, false);
	}
	if ((rNavHelper.actionWanted & 8) == 0) {
		m_bSkipDropbackAfterSetScreen = false;
	} else {
		if (m_bSkipDropbackAfterSetScreen == false && g_bMenuGone == false && pScreen->m_ExpData.bDisableDropBack == 0) {
			if (m_ScreenIndexStackList.m_allocator.m_size == 0) {
				CAutoPtr_IUserCommand_int_ noSender;
				noSender.m_pPointer = nullptr;
				((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"exitmenu", noSender);
			} else {
				pScreen->DeActivate(false);
				m_eActionAfterDeactivate = eActionAfterDeactivate_DropBack;
			}
		}
		m_bSkipDropbackAfterSetScreen = false;
	}
	g_bMenuGone = false;
	m_mouseHelper.haveEvent = false;
}

// 0x1e3928 CMenuGui::DeactivateStageStep
bool CMenuGui::DeactivateStageStep() {
	typedef fixed_node_unsigned_int_fuz__fixed_list_node_pointers_ StackNode;
	auto &stack = m_ScreenIndexStackList;
	CMenuScreen *pScreen = m_ScreensList.m_array[m_nCurScreenIndex].m_pPointer;
	if (!pScreen->IsAllDeactivateEffectsFinished()) {
		((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->SetScreenDeactivating(true);
		return false;
	}
	((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->SetScreenDeactivating(false);
	if (m_eActionAfterDeactivate == eActionAfterDeactivate_AddScreen) {
		uint8 activateEffectsFlag = pScreen->m_ExpData.nActivateEffectsFlag;
		m_nCurScreenIndex = m_nNextScreenIndex;
		pScreen = m_ScreensList.m_array[m_nNextScreenIndex].m_pPointer;
		bool bSkipActivateStage = ((activateEffectsFlag >> 2) & 1) ^ 1;
		pScreen->ResetButtons(bSkipActivateStage, true, false);
		pScreen->ResetElements(bSkipActivateStage);
		pScreen->Activate(true);
		if (pScreen->m_ExpData.bClearStack != 0) {
			for (int n = (int)stack.m_allocator.m_size - 1; n != -1; n--) {
				fixed_list_node_pointers *back = stack.m_end.prev;
				fixed_list_node_pointers *newBack = back->prev;
				back->prev = stack.m_allocator.m_next_free;
				stack.m_allocator.m_next_free = back;
				stack.m_allocator.m_num_freed = stack.m_allocator.m_num_freed + 1;
				stack.m_allocator.m_size = stack.m_allocator.m_size - 1;
				newBack->next = &stack.m_end;
				stack.m_end.prev = newBack;
			}
		}
	} else {
		if (m_eActionAfterDeactivate != eActionAfterDeactivate_DropBack) {
			m_eActionAfterDeactivate = eActionAfterDeactivate_None;
			return true;
		}
		// DropBack: pop the stack and return to the screen that was stored on it.
		uint8 activateEffectsFlag = pScreen->m_ExpData.nActivateEffectsFlag;
		fixed_list_node_pointers *back = stack.m_end.prev;
		fixed_list_node_pointers *newBack = back->prev;
		back->prev = stack.m_allocator.m_next_free;
		uint32 prevScreenIndex = ((StackNode *)back)->value;
		bool bSkipActivateStage = ((activateEffectsFlag >> 1) & 1) ^ 1;
		stack.m_allocator.m_next_free = back;
		stack.m_allocator.m_num_freed = stack.m_allocator.m_num_freed + 1;
		stack.m_allocator.m_size = stack.m_allocator.m_size - 1;
		newBack->next = &stack.m_end;
		stack.m_end.prev = newBack;
		m_nCurScreenIndex = prevScreenIndex;
		pScreen = m_ScreensList.m_array[prevScreenIndex].m_pPointer;
		pScreen->ResetButtons(bSkipActivateStage, false, false);
		pScreen->ResetElements(bSkipActivateStage);
		pScreen->Activate(false);
	}
	m_eActionAfterDeactivate = eActionAfterDeactivate_None;
	return true;
}

// 0x1e3b38 CMenuGui::RegisterData
void CMenuGui::RegisterData(uint32 containerID, struct CFileChunker *pChunker, uint32 nChunk) {
	char *pChunkData;
	SMenuProjectExpData m_ProjExpData;
	SMenuDataSizes dataSizes;
	m_nContainerId = (uint8)containerID;
	pChunkData = (char *)pChunker->GetChunkData(nChunk);
	ReadMenuData(&m_ProjExpData, 8, pChunkData);
	if (this->AllocateMemoryForEffectsExpData(m_ProjExpData.nEffects)) {
		ReadMenuData(m_pEffectMem, m_ProjExpData.nEffects * sizeof(SMenuEffect), pChunkData);
	}
	ReadMenuData(&dataSizes, 0x2c, pChunkData);
	char *pHold = pChunkData;
	m_nNumScreens = m_ProjExpData.nNumScreens;
	m_nCurScreenIndex = m_ProjExpData.nDefaultScrIndex;
	m_bSpooling = (m_ProjExpData.bSpooling == 1);
	m_nNumMovies = 0;
	m_nNumButtons = 0;
	m_nNumTextBoxes = 0;
	m_nNumIcons = 0;
	m_nNumAdvTextBoxes = 0;
	m_nNumCheckboxes = 0;
	m_nNumListboxes = 0;
	m_nNumProgressBars = 0;
	// First pass: count the elements of every type.
	if (m_ProjExpData.nNumScreens != 0) {
		uint32 sc = 0;
		do {
			sc++;
			this->ParseDataFile(pChunkData, &dataSizes);
		} while (sc < m_nNumScreens);
	}
	m_pScreenMem = nullptr;
	m_pIconMem = nullptr;
	m_pTextMem = nullptr;
	m_pButtonMem = nullptr;
	m_pMovieMem = nullptr;
	m_pProgressMem = nullptr;
	m_pListboxMem = nullptr;
	m_pCheckboxMem = nullptr;
	m_pAdvTextboxMem = nullptr;
	m_nNumTextBoxes2 = m_nNumTextBoxes;
	m_nNumScreens2 = m_nNumScreens;
	m_nNumIcons2 = m_nNumIcons;
	m_nNumButtons2 = m_nNumButtons;
	m_nNumMovies2 = m_nNumMovies;
	m_nNumProgressBars2 = m_nNumProgressBars;
	m_nNumListboxes2 = m_nNumListboxes;
	m_nNumCheckboxes2 = m_nNumCheckboxes;
	m_nNumAdvTextBoxes2 = m_nNumAdvTextBoxes;
	this->AllocateMemoryForElements();
	// Second pass: serialise every screen (and its elements) into the allocated memory.
	pChunkData = pHold;
	if (m_ProjExpData.nNumScreens != 0) {
		uint32 scrCounter = 0;
		do {
			scrCounter++;
			CMenuScreen *pScreen = this->GetScreenMemory();
			pScreen->Serialise(pChunkData, &dataSizes, this);
			pScreen->m_bSpoolMode = m_bSpooling;
			m_ScreensList.m_array[m_ScreensList.m_size].m_pPointer = pScreen;
			m_ScreensList.m_size = m_ScreensList.m_size + 1;
		} while (scrCounter < m_ProjExpData.nNumScreens);
	}
}

// 0x1e3d48 CMenuGui::ParseDataFile
void CMenuGui::ParseDataFile(char *&pBuffer, struct SMenuDataSizes *pDataSizes) {
	SMenuScreenExpData screenData;
	uint8 elementCode;
	uint32 numContainers;
	uint32 numElements;
	screenData.nRotateStepsY = 1;
	screenData.nMaterialChunkIndex = -1;
	screenData.nBackgroundTextureIndex = -1;
	screenData.nDefaultButtonIndex = 0;
	screenData.bKeepOffStack = 0;
	screenData.bClearStack = 0;
	screenData.bDisableDropBack = 0;
	screenData.nRotateItems = 0;
	screenData.nRotateStepsX = 1;
	screenData.nRotateMode = 0;
	screenData.nActivateEffectsFlag = 0;
	sprintf(screenData.strCancelMsg, "<NoAction>");
	sprintf(screenData.strScreenTag, "NONE");
	sprintf(screenData.strActivateMsg, "<NoAction>");
	numContainers = 0;
	elementCode = 0;
	ReadMenuData(&screenData, pDataSizes->nScreen, sizeof(SMenuScreenExpData), pBuffer);
	ReadMenuData(&numContainers, 4, pBuffer);
	for (uint32 i = 0; i < numContainers; i++) {
		numElements = 0;
		ReadMenuData(&numElements, 4, pBuffer);
		for (uint32 elementCnt = 0; elementCnt < numElements; elementCnt++) {
			elementCode = 0;
			ReadMenuData(&elementCode, 1, pBuffer);
			switch (elementCode) {
			case 1:
				pBuffer += pDataSizes->nBaseElement;
				pBuffer += pDataSizes->nIconElement;
				m_nNumIcons = m_nNumIcons + 1;
				break;
			case 2:
				pBuffer += pDataSizes->nBaseElement;
				pBuffer += pDataSizes->nTextElement;
				m_nNumTextBoxes = m_nNumTextBoxes + 1;
				break;
			case 3:
				this->ParseButtonData(pBuffer, pDataSizes);
				m_nNumButtons = m_nNumButtons + 1;
				break;
			case 4:
				pBuffer += pDataSizes->nBaseElement;
				m_nNumMovies = m_nNumMovies + 1;
				break;
			case 5:
				pBuffer += pDataSizes->nBaseElement;
				pBuffer += pDataSizes->nProgressElement;
				m_nNumProgressBars = m_nNumProgressBars + 1;
				break;
			case 6:
				pBuffer += pDataSizes->nBaseElement;
				pBuffer += pDataSizes->nListboxElement;
				m_nNumListboxes = m_nNumListboxes + 1;
				break;
			case 7:
				pBuffer += pDataSizes->nBaseElement;
				pBuffer += pDataSizes->nCheckboxElement;
				m_nNumCheckboxes = m_nNumCheckboxes + 1;
				break;
			case 8:
				pBuffer += pDataSizes->nBaseElement;
				pBuffer += pDataSizes->nAdvTextboxElement;
				m_nNumAdvTextBoxes = m_nNumAdvTextBoxes + 1;
				break;
			}
		}
	}
}

// 0x1e4008 CMenuGui::ParseButtonData
void CMenuGui::ParseButtonData(char *&pBuffer, struct SMenuDataSizes *pDataSizes) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMenuBaseExpData baseData;
	// uint32 numContainers;
	// uint8 elementCode;
	// uint32 i;
	// uint32 numElements;
	// uint32 elementCnt;
	auto *pBuffer__p = &pBuffer;
  char *pcVar1;
  uint32 uVar2;
  uint uVar3;
  uint uVar4;
  SMenuBaseExpData baseData;
  uint8 elementCode;
  uint32 numContainers;
  uint32 numElements;
  
  uVar4 = 0;
  numContainers = 0;
  elementCode = '\0';
  ReadMenuData(&baseData, pDataSizes->nBaseElement, 0x30, *pBuffer__p);
  ReadMenuData(&numContainers, 4, *pBuffer__p);
  if (numContainers == 0) {
    uVar2 = pDataSizes->nButtonElement;
  }
  else {
    do {
      numElements = 0;
      ReadMenuData(&numElements, 4, *pBuffer__p);
      uVar4 = uVar4 + 1;
      uVar3 = 0;
      if (numElements != 0) {
        do {
          elementCode = '\0';
          ReadMenuData(&elementCode, 1, *pBuffer__p);
          switch(elementCode) {
          case '\x01':
            uVar2 = pDataSizes->nBaseElement;
            pcVar1 = *pBuffer__p;
            *pBuffer__p = pcVar1 + uVar2;
            *pBuffer__p = pcVar1 + uVar2 + pDataSizes->nIconElement;
            this->m_nNumIcons = this->m_nNumIcons + 1;
            break;
          case '\x02':
            uVar2 = pDataSizes->nBaseElement;
            pcVar1 = *pBuffer__p;
            *pBuffer__p = pcVar1 + uVar2;
            *pBuffer__p = pcVar1 + uVar2 + pDataSizes->nTextElement;
            this->m_nNumTextBoxes = this->m_nNumTextBoxes + 1;
            break;
          case '\x04':
            *pBuffer__p = *pBuffer__p + pDataSizes->nMovieElement;
            this->m_nNumMovies = this->m_nNumMovies + 1;
            break;
          case '\x05':
            uVar2 = pDataSizes->nBaseElement;
            pcVar1 = *pBuffer__p;
            *pBuffer__p = pcVar1 + uVar2;
            *pBuffer__p = pcVar1 + uVar2 + pDataSizes->nProgressElement;
            this->m_nNumProgressBars = this->m_nNumProgressBars + 1;
            break;
          case '\x06':
            uVar2 = pDataSizes->nBaseElement;
            pcVar1 = *pBuffer__p;
            *pBuffer__p = pcVar1 + uVar2;
            *pBuffer__p = pcVar1 + uVar2 + pDataSizes->nListboxElement;
            this->m_nNumListboxes = this->m_nNumListboxes + 1;
            break;
          case '\a':
            uVar2 = pDataSizes->nBaseElement;
            pcVar1 = *pBuffer__p;
            *pBuffer__p = pcVar1 + uVar2;
            *pBuffer__p = pcVar1 + uVar2 + pDataSizes->nCheckboxElement;
            this->m_nNumCheckboxes = this->m_nNumCheckboxes + 1;
            break;
          case '\b':
            uVar2 = pDataSizes->nBaseElement;
            pcVar1 = *pBuffer__p;
            *pBuffer__p = pcVar1 + uVar2;
            *pBuffer__p = pcVar1 + uVar2 + pDataSizes->nAdvTextboxElement;
            this->m_nNumAdvTextBoxes = this->m_nNumAdvTextBoxes + 1;
          }
          uVar3 = uVar3 + 1;
        } while (uVar3 < numElements);
      }
    } while (uVar4 < numContainers);
    uVar2 = pDataSizes->nButtonElement;
  }
  *pBuffer__p = *pBuffer__p + uVar2;
  return;
}

// 0x1e4280 CMenuGui::ReleaseMemoryForEffectsExpData
void CMenuGui::ReleaseMemoryForEffectsExpData() {
  SMenuEffect *p;
  
                    /* end of inlined section */
  p = this->m_pBaseEffectMem;
  if (p != nullptr) {
    if (this->m_bLoadedToSuperRegion == false) {
      __builtin_vec_delete(p);
      this->m_nNumEffects = 0;
    }
    else {
      ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferFree(p);
      this->m_nNumEffects = 0;
    }
    this->m_pBaseEffectMem = nullptr;
  }
  return;
}

// 0x1e42e0 CMenuGui::SetLoadedToSuperRegionFlag
void CMenuGui::SetLoadedToSuperRegionFlag(bool bFlag) {
  this->m_bLoadedToSuperRegion = bFlag;
  return;
}

// 0x1e42e8 CMenuGui::GetScreenTag
char *CMenuGui::GetScreenTag() {
	return m_ScreensList.m_array[m_nCurScreenIndex].m_pPointer->m_ExpData.strScreenTag;
}

// 0x1e4300 CMenuGui::GetScreenStackDepth
uint32 CMenuGui::GetScreenStackDepth() {
  return (this->m_ScreenIndexStackList).m_allocator.m_size;
}

// 0x1e4308 CMenuGui::GetFrameTime
MAreal CMenuGui::GetFrameTime() {
  return this->m_fFrameTime;
}

// 0x1e4310 CMenuGui::GetScreenMemory
struct CMenuScreen *CMenuGui::GetScreenMemory() {
  CMenuScreen *pScreenMem;
  
  pScreenMem = this->m_pScreenMem;
  this->m_pScreenMem = pScreenMem + 1;
  this->m_nNumScreens = this->m_nNumScreens - 1;
  return pScreenMem;
}

// 0x1e4330 CMenuGui::GetIconMemory
struct CMenuElement_Icon *CMenuGui::GetIconMemory() {
  CMenuElement_Icon *pIconMem;
  
  pIconMem = this->m_pIconMem;
  this->m_pIconMem = pIconMem + 1;
  this->m_nNumIcons = this->m_nNumIcons - 1;
  return pIconMem;
}

// 0x1e4350 CMenuGui::GetTextMemory
struct CMenuElement_Textbox *CMenuGui::GetTextMemory() {
  CMenuElement_Textbox *pTextMem;
  
  pTextMem = this->m_pTextMem;
  this->m_pTextMem = pTextMem + 1;
  this->m_nNumTextBoxes = this->m_nNumTextBoxes - 1;
  return pTextMem;
}

// 0x1e4370 CMenuGui::GetButtonMemory
struct CMenuElement_Button *CMenuGui::GetButtonMemory() {
  CMenuElement_Button *pButtonMem;
  
  pButtonMem = this->m_pButtonMem;
  this->m_pButtonMem = pButtonMem + 1;
  this->m_nNumButtons = this->m_nNumButtons - 1;
  return pButtonMem;
}

// 0x1e4390 CMenuGui::GetMovieMemory
struct CMenuElement_Movie *CMenuGui::GetMovieMemory() {
  CMenuElement_Movie *pMovieMem;
  
  pMovieMem = this->m_pMovieMem;
  this->m_pMovieMem = pMovieMem + 1;
  this->m_nNumMovies = this->m_nNumMovies - 1;
  return pMovieMem;
}

// 0x1e43b0 CMenuGui::GetProgressMemory
struct CMenuElement_Progress *CMenuGui::GetProgressMemory() {
  CMenuElement_Progress *pProgressMem;
  
  pProgressMem = this->m_pProgressMem;
  this->m_pProgressMem = pProgressMem + 1;
  this->m_nNumProgressBars = this->m_nNumProgressBars - 1;
  return pProgressMem;
}

// 0x1e43d0 CMenuGui::GetListboxMemory
struct CMenuElement_Listbox *CMenuGui::GetListboxMemory() {
  CMenuElement_Listbox *pListboxMem;
  
  pListboxMem = this->m_pListboxMem;
  this->m_pListboxMem = pListboxMem + 1;
  this->m_nNumListboxes = this->m_nNumListboxes - 1;
  return pListboxMem;
}

// 0x1e43f0 CMenuGui::GetCheckboxMemory
struct CMenuElement_Checkbox *CMenuGui::GetCheckboxMemory() {
  CMenuElement_Checkbox *pCheckboxMem;
  
  pCheckboxMem = this->m_pCheckboxMem;
  this->m_pCheckboxMem = pCheckboxMem + 1;
  this->m_nNumCheckboxes = this->m_nNumCheckboxes - 1;
  return pCheckboxMem;
}

// 0x1e4410 CMenuGui::GetAdvTextboxMemory
struct CMenuElement_AdvTextbox *CMenuGui::GetAdvTextboxMemory() {
  CMenuElement_AdvTextbox *pAdvTextboxMem;
  
  pAdvTextboxMem = this->m_pAdvTextboxMem;
  this->m_pAdvTextboxMem = pAdvTextboxMem + 1;
  this->m_nNumAdvTextBoxes = this->m_nNumAdvTextBoxes - 1;
  return pAdvTextboxMem;
}

// 0x1e4430 CMenuGui::GetEffectMemory
struct SMenuEffect *CMenuGui::GetEffectMemory(int32 nIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMenuEffect *pBase;
	// int32 i;
  SMenuEffect *pBase;
  
  pBase = this->m_pBaseEffectMem;
  if (0 < nIndex) {
    do {
      nIndex = nIndex + -1;
      pBase = pBase + 1;
    } while (nIndex != 0);
  }
  return pBase;
}

// 0x1e4458 CMenuGui::SetDefaults
void CMenuGui::SetDefaults() {
	CMenuScreen *pScreen = m_ScreensList.m_array[m_nCurScreenIndex].m_pPointer;
	pScreen->ResetButtons(false, true, false);
	pScreen->ResetElements(false);
	pScreen->Activate(true);
}

// 0x1e44b0 CMenuGui::DrawScreens
void CMenuGui::DrawScreens(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  ((CMenuScreen *)((CMenuScreen *)(((this->m_ScreensList).m_array[this->m_nCurScreenIndex]).m_pPointer)))->CMenuScreen::Draw(piViewport, this->m_nContainerId);
  this->DrawMouse(piViewport);
  return;
}

// 0x1e4500 CMenuGui::AddScreen
bool CMenuGui::AddScreen(char *scrName, bool bSkipDeactivateEffects) {
	for (uint32 scrIndex = 0; scrIndex < m_ScreensList.m_size; scrIndex++) {
		if (strncasecmp(scrName, m_ScreensList.m_array[scrIndex].m_pPointer->m_ExpData.strScreenTag, 7) == 0) {
			this->AddScreenToStack(scrIndex, bSkipDeactivateEffects);
			return true;
		}
	}
	return false;
}

// 0x1e45a0 CMenuGui::SetActiveButton
void CMenuGui::SetActiveButton(uint32 index) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  ((CMenuScreen *)((CMenuScreen *)(((this->m_ScreensList).m_array[this->m_nCurScreenIndex]).m_pPointer)))->CMenuScreen::SetActiveButton(index);
  return;
}

// 0x1e45c8 CMenuGui::GetActiveButton
uint32 CMenuGui::GetActiveButton() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  uint32 index;
  
  index = ((CMenuScreen *)((CMenuScreen *)(((this->m_ScreensList).m_array[this->m_nCurScreenIndex]).m_pPointer)))->CMenuScreen::GetActiveButton();
  return index;
}

// 0x1e45f0 CMenuGui::MouseEvent
void CMenuGui::MouseEvent(EMouseEvent mouseEvent, int unused1, struct CAutoPtr_IViewport_int_ unused2, MAreal x, MAreal y) {
	m_mouseHelper.yPos = y;
	m_mouseHelper.haveEvent = true;
	m_mouseHelper.mouseEvent = mouseEvent;
	m_mouseHelper.xPos = x;
}

// 0x1e4608 CMenuGui::DrawMouse
void CMenuGui::DrawMouse(struct CAutoPtr_IViewport_int_ piViewport) {
  return;
}

// 0x1e4610 CMenuGui::RegisterData
void CMenuGui::RegisterData(struct CFileChunker *unused0, unsigned int unused1) {
  return;
}

// 0x1e4618 CMenuGui::UnRegisterData
void CMenuGui::UnRegisterData() {
  this->ReleaseAllMemory();
  return;
}

// 0x1e4638 CMenuGui::ResetScreen
void CMenuGui::ResetScreen() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  ((CMenuScreen *)((CMenuScreen *)(((this->m_ScreensList).m_array[this->m_nCurScreenIndex]).m_pPointer)))->CMenuScreen::ResetButtons(true, false, true);
  ((CMenuScreen *)((CMenuScreen *)(((this->m_ScreensList).m_array[this->m_nCurScreenIndex]).m_pPointer)))->CMenuScreen::ResetElements(true);
  return;
}

// 0x3ab240 CMenuElement_Button * PlacementConstructObjects<CMenuElement_Button>
struct CMenuElement_Button *CMenuElement_Button___PlacementConstructObjects_CMenuElement_Button_(size_t num) {
	CMenuElement_Button *base = (CMenuElement_Button *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Button));
	for (size_t i = 0; i < num; i++) {
		CMenuElement_Button *item = new ((void *)(base + i)) CMenuElement_Button();
		item->m_buttonStates.m_size = 0;
		sprintf(item->m_ExtraData.strMouseWheelUpMsg, "<NoAction>");
		sprintf(item->m_ExtraData.strMouseWheelDownMsg, "<NoAction>");
	}
	return base;
}

// 0x3ab318 void PlacementDeleteObjects<CMenuElement_AdvTextbox>
void void_PlacementDeleteObjects_CMenuElement_AdvTextbox_(struct CMenuElement_AdvTextbox *base, size_t num) {
	for (size_t i = 0; i < num; i++) {
		CMenuElement_AdvTextbox *item = base + i;
		item->~CMenuElement_AdvTextbox();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
}

// 0x3ab3b0 void PlacementDeleteObjects<CMenuElement_Checkbox>
void void_PlacementDeleteObjects_CMenuElement_Checkbox_(struct CMenuElement_Checkbox *base, size_t num) {
	for (size_t i = 0; i < num; i++) {
		CMenuElement_Checkbox *item = base + i;
		item->~CMenuElement_Checkbox();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
}

// 0x3ab448 void PlacementDeleteObjects<CMenuElement_Listbox>
void void_PlacementDeleteObjects_CMenuElement_Listbox_(struct CMenuElement_Listbox *base, size_t num) {
	for (size_t i = 0; i < num; i++) {
		CMenuElement_Listbox *item = base + i;
		item->~CMenuElement_Listbox();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
}

// 0x3ab4e0 void PlacementDeleteObjects<CMenuElement_Progress>
void void_PlacementDeleteObjects_CMenuElement_Progress_(struct CMenuElement_Progress *base, size_t num) {
	for (size_t i = 0; i < num; i++) {
		CMenuElement_Progress *item = base + i;
		item->~CMenuElement_Progress();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
}

// 0x3ab578 void PlacementDeleteObjects<CMenuElement_Movie>
void void_PlacementDeleteObjects_CMenuElement_Movie_(struct CMenuElement_Movie *base, size_t num) {
	for (size_t i = 0; i < num; i++) {
		CMenuElement_Movie *item = base + i;
		item->~CMenuElement_Movie();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
}

// 0x3ab610 void PlacementDeleteObjects<CMenuElement_Button>
void void_PlacementDeleteObjects_CMenuElement_Button_(struct CMenuElement_Button *base, size_t num) {
	for (size_t i = 0; i < num; i++) {
		CMenuElement_Button *item = base + i;
		item->~CMenuElement_Button();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
}

// 0x3ab6a8 void PlacementDeleteObjects<CMenuElement_Textbox>
void void_PlacementDeleteObjects_CMenuElement_Textbox_(struct CMenuElement_Textbox *base, size_t num) {
	for (size_t i = 0; i < num; i++) {
		CMenuElement_Textbox *item = base + i;
		item->~CMenuElement_Textbox();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
}

// 0x3ab740 void PlacementDeleteObjects<CMenuElement_Icon>
void void_PlacementDeleteObjects_CMenuElement_Icon_(struct CMenuElement_Icon *base, size_t num) {
	for (size_t i = 0; i < num; i++) {
		CMenuElement_Icon *item = base + i;
		item->~CMenuElement_Icon();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
}

// 0x3ab7d8 void PlacementDeleteObjects<CMenuScreen>
void void_PlacementDeleteObjects_CMenuScreen_(struct CMenuScreen *base, size_t num) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CMenuScreen *item;
	// size_t i;
	// size_t size;
  bool bVar1;
  size_t sVar2;
  int iVar3;
  CMenuScreen *item;
  size_t sVar5;
  
  sVar5 = 0;
  item = base;
  if (num != 0) {
    do {
      sVar2 = (item->m_menuElements).m_size;
      sVar5 = sVar5 + 1;
      if (sVar2 != 0) {
        iVar3 = sVar2 - 2;
        do {
          bVar1 = iVar3 != -1;
          iVar3 = iVar3 + -1;
        } while (bVar1);
      }
      item = item + 1;
    } while (sVar5 != num);
  }
  ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
  return;
}

// 0x3ab858 CMenuScreen * PlacementConstructObjects<CMenuScreen>
struct CMenuScreen *CMenuScreen___PlacementConstructObjects_CMenuScreen_(size_t num) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CMenuScreen *base;
	// size_t i;
	// void *place;
  CMenuScreen *base;
  CMenuScreen *this_;
  size_t i;
  
  i = 0;
  base = (CMenuScreen *)(((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SpoolManager::SuperRegionBufferAlloc(num * sizeof(CMenuScreen)));   // PS2 0x18c each
  if (num != 0) {
    this_ = base;
    do {
      i = i + 1;
      new ((void *)(this_)) CMenuScreen();
      this_ = this_ + 1;
    } while (i != num);
  }
  return base;
}

// 0x3ab8d8 CMenuElement_Icon * PlacementConstructObjects<CMenuElement_Icon>
struct CMenuElement_Icon *CMenuElement_Icon___PlacementConstructObjects_CMenuElement_Icon_(size_t num) {
	CMenuElement_Icon *base = (CMenuElement_Icon *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Icon));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_Icon();
	}
	return base;
}

// 0x3ab948 CMenuElement_Textbox * PlacementConstructObjects<CMenuElement_Textbox>
struct CMenuElement_Textbox *CMenuElement_Textbox___PlacementConstructObjects_CMenuElement_Textbox_(size_t num) {
	CMenuElement_Textbox *base = (CMenuElement_Textbox *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Textbox));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_Textbox();
	}
	return base;
}

// 0x3ab9b8 CMenuElement_Movie * PlacementConstructObjects<CMenuElement_Movie>
struct CMenuElement_Movie *CMenuElement_Movie___PlacementConstructObjects_CMenuElement_Movie_(size_t num) {
	CMenuElement_Movie *base = (CMenuElement_Movie *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Movie));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_Movie();
	}
	return base;
}

// 0x3aba28 CMenuElement_Progress * PlacementConstructObjects<CMenuElement_Progress>
struct CMenuElement_Progress *CMenuElement_Progress___PlacementConstructObjects_CMenuElement_Progress_(size_t num) {
	CMenuElement_Progress *base = (CMenuElement_Progress *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Progress));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_Progress();
	}
	return base;
}

// 0x3aba90 CMenuElement_Listbox * PlacementConstructObjects<CMenuElement_Listbox>
struct CMenuElement_Listbox *CMenuElement_Listbox___PlacementConstructObjects_CMenuElement_Listbox_(size_t num) {
	CMenuElement_Listbox *base = (CMenuElement_Listbox *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Listbox));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_Listbox();
	}
	return base;
}

// 0x3abb00 CMenuElement_Checkbox * PlacementConstructObjects<CMenuElement_Checkbox>
struct CMenuElement_Checkbox *CMenuElement_Checkbox___PlacementConstructObjects_CMenuElement_Checkbox_(size_t num) {
	CMenuElement_Checkbox *base = (CMenuElement_Checkbox *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Checkbox));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_Checkbox();
	}
	return base;
}

// 0x3abb70 CMenuElement_AdvTextbox * PlacementConstructObjects<CMenuElement_AdvTextbox>
struct CMenuElement_AdvTextbox *CMenuElement_AdvTextbox___PlacementConstructObjects_CMenuElement_AdvTextbox_(size_t num) {
	CMenuElement_AdvTextbox *base = (CMenuElement_AdvTextbox *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_AdvTextbox));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_AdvTextbox();
	}
	return base;
}

