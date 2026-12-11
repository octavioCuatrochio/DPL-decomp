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
