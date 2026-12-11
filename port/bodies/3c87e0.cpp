	CLoop *ptr = static_cast<CLoop *>(_7hamster_g_aSingletons[eSingletonType]);
	ECageType eCage = hamster__FindCageSlot(ptr);
	// ~head(): unlink the intrusive time-frame list head from its ring
	link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *head = &ptr->m_timeframes;
	if (eCage == ECageType_End) {
		if (ptr != nullptr) {
			head->m_prev->m_next = head->m_next;
			head->m_next->m_prev = head->m_prev;
			head->m_next = head;
			head->m_prev = head;
			delete ptr;
		}
	} else {
		head->m_prev->m_next = head->m_next;
		head->m_next->m_prev = head->m_prev;
		head->m_next = head;
		head->m_prev = head;
		hamster__cage_detail__FreeCageSlot(eCage, ptr);
	}
	_7hamster_g_aSingletons[eSingletonType] = 0;
