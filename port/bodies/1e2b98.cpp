	if (m_bLoadedToSuperRegion == false) {
		// Heap path: each array carries a 16-byte header holding its element count, like the PS2 operator new[].
		auto allocArray = [](uint32 count, int line, auto *typeTag) {
			using T = typename std::remove_pointer<decltype(typeTag)>::type;
			uint32 *raw = (uint32 *)operator_new___(count * sizeof(T) + 16, (char *)"Z:\\Projects\\Driver4\\Menu\\MenuGui.cpp", line);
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
