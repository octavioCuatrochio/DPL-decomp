	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && (uintptr_t)static_cast<Node *>(lower)->value.first.m_pPointer < (uintptr_t)key.m_pPointer)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !((uintptr_t)key.m_pPointer < (uintptr_t)static_cast<Node *>(upper)->value.first.m_pPointer))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
