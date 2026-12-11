	auto found = equal_range(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		auto &chars = node->value.second.m_enterExitCharacters.m_list;
		chars.m_allocator.m_next_free = reinterpret_cast<fixed_list_node_pointers *>(&chars.m_allocator.m_array[0]);
		chars.m_allocator.m_num_freed = 0;
		chars.m_allocator.m_size = 0;
		chars.m_end.prev = &chars.m_end;
		chars.m_end.next = &chars.m_end;
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
