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
