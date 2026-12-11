	int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1;
	for (; index >= 0; index--) {
		sSFXAllocationRecord_void_ *record = &UsedSFX.m_Stack[index];
		if (record->pClientPtr == &ptr) {
			record->piClient.m_pPointer = nullptr;
			if (index < (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1) {
				// move the last record into the vacated slot
				*record = UsedSFX.m_pNext[-1];
			}
			UsedSFX.m_pNext[-1].piClient.m_pPointer = nullptr;
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
			break;
		}
	}
	*FreeSFX.m_pNext = ptr;
	FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
	ptr = nullptr;
