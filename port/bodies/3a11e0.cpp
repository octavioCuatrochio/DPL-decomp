	CLifeSystemCommentLog *object = new CLifeSystemCommentLog();
	object->m_MissionComments.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_MissionComments;
	object->m_MissionComments.m_allocator.m_num_freed = 0;
	object->m_MissionComments.m_allocator.m_size = 0;
	object->m_MissionComments.m_end.prev = &object->m_MissionComments.m_end;
	object->m_MissionComments.m_end.next = &object->m_MissionComments.m_end;
	return object;
