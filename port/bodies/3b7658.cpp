	MovingObjectManagerClass *object = new MovingObjectManagerClass();
	object->m_elementList.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_elementList;
	object->m_elementList.m_allocator.m_num_freed = 0;
	object->m_elementList.m_allocator.m_size = 0;
	object->m_elementList.m_end.prev = &object->m_elementList.m_end;
	object->m_elementList.m_end.next = &object->m_elementList.m_end;
	return object;
