	CLifeSystem *object = new CLifeSystem();
	for (int i = 0; i < 3; i++) {
		object->m_populationDensity[i].m_overrideDensity = 1.0f;
		object->m_populationDensity[i].m_density = 1.0f;
	}
	object->m_vehicleExclusionList.m_allocator.m_next_free = (fixed_list_node_pointers *)&object->m_vehicleExclusionList;
	object->m_vehicleExclusionList.m_allocator.m_num_freed = 0;
	object->m_vehicleExclusionList.m_allocator.m_size = 0;
	object->m_vehicleExclusionList.m_end.prev = &object->m_vehicleExclusionList.m_end;
	object->m_vehicleExclusionList.m_end.next = &object->m_vehicleExclusionList.m_end;
	return object;
