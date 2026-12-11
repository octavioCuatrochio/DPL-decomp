	CDataManager *object = new CDataManager();
	object->m_lifeEvents.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_lifeEvents;
	object->m_lifeEvents.m_allocator.m_num_freed = 0;
	object->m_lifeEvents.m_allocator.m_size = 0;
	object->m_lifeEvents.m_end.prev = &object->m_lifeEvents.m_end;
	object->m_lifeEvents.m_end.next = &object->m_lifeEvents.m_end;
	return static_cast<IDataManager *>(object);
