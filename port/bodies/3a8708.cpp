	LifeAcquirableVehicleManagerClass *object = new LifeAcquirableVehicleManagerClass();
	object->m_lVehicles.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_lVehicles;
	object->m_lVehicles.m_allocator.m_num_freed = 0;
	object->m_lVehicles.m_allocator.m_size = 0;
	object->m_lVehicles.m_end.prev = &object->m_lVehicles.m_end;
	object->m_lVehicles.m_end.next = &object->m_lVehicles.m_end;
	return object;
