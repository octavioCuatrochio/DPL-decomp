	RI_HFILE fileHandle = fileOpen((char *)"Cities\\AIExport", 0);
	if (fileHandle != -1) {
		while (fileIsBusy(fileHandle)) {
		}
		unsigned int size = fileSize(fileHandle);
		while (fileIsBusy(fileHandle)) {
		}
		if (size != 0) {
			Driver4__Class *driver4 = (Driver4__Class *)(memalign_dbg(0x20, size, (char *)"z:/Projects/Driver4/Ai/Game/AIGame.cpp", 0x323));
			_Q22AI4Game_Driver4Ptr_HackAllocation = true;
			if (driver4 != nullptr) {
				fileRead(fileHandle, driver4, size);
				while (fileIsBusy(fileHandle)) {
				}
				_Q22AI4Game_Driver4Ptr = driver4;
				driver4->Driver4__Class::import((unsigned int)(uintptr_t)driver4);
				if (_Q22AI4Game_Driver4Ptr != nullptr) {
					AI__Game__debugAtlas(_Q22AI4Game_Driver4Ptr->m_AIAtlas);
					AI__Game__debugAtlas(_Q22AI4Game_Driver4Ptr->m_trainAIAtlas);
				}
				AI__Game__setTrainCivilianJourneyArray(_Q22AI4Game_Driver4Ptr->m_trainAIAtlas);
				AI__Game__GP__initialise(_Q22AI4Game_Driver4Ptr->m_AIAtlas);
			}
		}
		fileClose(fileHandle);
	}
	return;
