	StaticInstanceManager *object = new StaticInstanceManager();
	object->m_region.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_region;
	object->m_region.m_allocator.m_num_freed = 0;
	object->m_region.m_allocator.m_size = 0;
	object->m_region.m_end.prev = &object->m_region.m_end;
	object->m_region.m_end.next = &object->m_region.m_end;
	object->m_spooling_config.Clear();
	return object;
