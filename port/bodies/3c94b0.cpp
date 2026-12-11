	CTaskManager *object = new CTaskManager();
	object->m_tasks._M_c.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_tasks._M_c;
	object->m_tasks._M_c.m_allocator.m_num_freed = 0;
	object->m_tasks._M_c.m_allocator.m_size = 0;
	object->m_tasks._M_c.m_end.prev = &object->m_tasks._M_c.m_end;
	object->m_tasks._M_c.m_end.next = &object->m_tasks._M_c.m_end;
	return static_cast<ITaskManager *>(object);
