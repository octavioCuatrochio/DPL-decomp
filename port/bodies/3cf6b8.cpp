	CVSCTManager *object = new CVSCTManager();
	object->m_lModules.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_lModules;
	object->m_lModules.m_allocator.m_num_freed = 0;
	object->m_lModules.m_allocator.m_size = 0;
	object->m_lModules.m_end.prev = &object->m_lModules.m_end;
	object->m_lModules.m_end.next = &object->m_lModules.m_end;
	object->m_eModuleType = (EFactoryType)0x132;
	object->m_eSpoolType = (ESpoolType)2;
	return object;
