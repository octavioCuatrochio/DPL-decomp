	// The PS2 constructor also initialises the virtual-base chunk receiver ("RMDL" id) and the vtables;
	// on PC those are set up by the compiler.
	m_ScreensList.m_size = 0;
	m_ScreenIndexStackList.m_allocator.m_num_freed = 0;
	m_ScreenIndexStackList.m_allocator.m_size = 0;
	m_nCurScreenIndex = 0;
	m_ScreenIndexStackList.m_allocator.m_next_free = (fixed_list_node_pointers *)&m_ScreenIndexStackList.m_allocator.m_array[0];
	fixed_list_node_pointers *end = &m_ScreenIndexStackList.m_end;
	end->prev = end;
	end->next = end;
	this->ClearVariables();
