	CMenuScreen *pCurScreen = m_ScreensList.m_array[m_nCurScreenIndex].m_pPointer;
	for (uint32 i = 0; i < m_ScreensList.m_size; i++) {
		CMenuScreen *pScreen = m_ScreensList.m_array[i].m_pPointer;
		if (strncasecmp(strName, pScreen->m_ExpData.strScreenTag, 7) != 0) {
			continue;
		}
		// Found: empty the screen index stack (pop_back until empty).
		for (int n = (int)m_ScreenIndexStackList.m_allocator.m_size - 1; n != -1; n--) {
			fixed_list_node_pointers *back = m_ScreenIndexStackList.m_end.prev;
			fixed_list_node_pointers *newBack = back->prev;
			back->prev = m_ScreenIndexStackList.m_allocator.m_next_free;
			m_ScreenIndexStackList.m_allocator.m_next_free = back;
			m_ScreenIndexStackList.m_allocator.m_num_freed = m_ScreenIndexStackList.m_allocator.m_num_freed + 1;
			m_ScreenIndexStackList.m_allocator.m_size = m_ScreenIndexStackList.m_allocator.m_size - 1;
			newBack->next = &m_ScreenIndexStackList.m_end;
			m_ScreenIndexStackList.m_end.prev = newBack;
		}
		if (m_bSpooling != false) {
			((CMenuScreenLoader *)(_7hamster_g_aSingletons[ESingletonType_MenuScreenLoader]))->UnloadMaterials(pCurScreen->m_ExpData.strScreenTag, false);
		}
		m_nCurScreenIndex = i;
		pScreen->ResetButtons(false, true, false);
		pScreen->ResetElements(false);
		pScreen->Activate(true);
		m_bSkipDropbackAfterSetScreen = true;
		return true;
	}
	return false;
