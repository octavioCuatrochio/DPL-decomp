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
