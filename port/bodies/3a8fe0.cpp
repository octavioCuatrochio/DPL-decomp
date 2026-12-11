	CCollectableManager *object = new CCollectableManager();
	object->m_collectableObjects.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_collectableObjects;
	object->m_collectableObjects.m_allocator.m_num_freed = 0;
	object->m_collectableObjects.m_allocator.m_size = 0;
	object->m_collectableObjects.m_end.prev = &object->m_collectableObjects.m_end;
	object->m_collectableObjects.m_end.next = &object->m_collectableObjects.m_end;
	return object;
