	if (bufferPtr == nullptr) {
		AI__Game__importDriver4();
	} else {
		_Q22AI4Game_Driver4Ptr = (struct Driver4__Class *)(bufferPtr);
		_Q22AI4Game_Driver4Ptr->Driver4__Class::import((unsigned int)(uintptr_t)bufferPtr);
		if (_Q22AI4Game_Driver4Ptr != nullptr) {
			AI__Game__debugAtlas(_Q22AI4Game_Driver4Ptr->m_AIAtlas);
			AI__Game__debugAtlas(_Q22AI4Game_Driver4Ptr->m_trainAIAtlas);
		}
		AI__Game__setTrainCivilianJourneyArray(_Q22AI4Game_Driver4Ptr->m_trainAIAtlas);
		AI__Game__GP__initialise(_Q22AI4Game_Driver4Ptr->m_AIAtlas);
	}
	_Q22AI4Game_Driver4Ptr_HackAllocation = false;
	return;
