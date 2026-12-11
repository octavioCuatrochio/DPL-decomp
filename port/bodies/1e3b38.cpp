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
