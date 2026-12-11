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
