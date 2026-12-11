	auto found = equal_range(val.first);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	decltype(insert(val)) result;
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		Node *node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		::new (&node->value) decltype(node->value)(val);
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
		result.first.debug.ptr = node;
		result.second = false;
	} else {
		Node *existing = static_cast<Node *>(found.first.debug.ptr);
		existing->value.second.m_fileChunker = val.second.m_fileChunker;
		existing->value.second.m_piChunkBuffer = val.second.m_piChunkBuffer;
		existing->value.second.m_piMenuGui = val.second.m_piMenuGui;
		existing->value.second.m_piViewer = val.second.m_piViewer;
		existing->value.second.m_textID = val.second.m_textID;
		existing->value.second.m_bLoading = val.second.m_bLoading;
		memcpy(existing->value.second.m_szMenuFilename, val.second.m_szMenuFilename, sizeof existing->value.second.m_szMenuFilename);
		result.first.debug.ptr = existing;
		result.second = true;
	}
	return result;
