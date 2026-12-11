	CCollisionWatchList *object = new CCollisionWatchList();
	object->m_watchTargets.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_watchTargets;
	object->m_watchTargets.m_allocator.m_num_freed = 0;
	object->m_watchTargets.m_allocator.m_size = 0;
	object->m_watchTargets.m_end.prev = &object->m_watchTargets.m_end;
	object->m_watchTargets.m_end.next = &object->m_watchTargets.m_end;
	return object;
