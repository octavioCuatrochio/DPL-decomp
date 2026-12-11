	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
