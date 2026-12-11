	CDependencyList *list = new (hamster__cage_detail__AllocateCageSlot(ECageType_DependencyList)) CDependencyList;
	// inlined TObjectList (fuz::fixed_list) constructor: empty list, all nodes free
	list->m_objects.m_allocator.m_next_free = &list->m_objects.m_allocator.m_array[0].pointers;
	list->m_objects.m_end.prev = &list->m_objects.m_end;
	list->m_objects.m_allocator.m_num_freed = 0;
	list->m_objects.m_allocator.m_size = 0;
	list->m_objects.m_end.next = &list->m_objects.m_end;
	list->m_bAwaitingCreation = false;
	return list;
