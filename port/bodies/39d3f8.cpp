	CState_Spooling *object = new CState_Spooling();
	object->m_impl.m_contStates.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_impl.m_contStates;
	object->m_impl.m_contStates.m_allocator.m_num_freed = 0;
	object->m_impl.m_contStates.m_allocator.m_size = 0;
	object->m_impl.m_contStates.m_end.prev = &object->m_impl.m_contStates.m_end;
	object->m_impl.m_contStates.m_end.next = &object->m_impl.m_contStates.m_end;
	return static_cast<IState *>(object);
