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
