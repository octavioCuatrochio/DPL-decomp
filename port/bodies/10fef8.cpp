	fixed_list_node_pointers *listEnd = &m_AIManagerCharacterList.m_end;
	fixed_list_node_pointers *found = listEnd;
	for (fixed_list_node_pointers *node = listEnd->next; node != listEnd && found == listEnd; node = node->next) {
		AIManagerCharacterClass &character = static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (character.AIManagerCharacterCharacterAutoPtr().m_pPointer == characterAutoPtr) {
			found = node;
		}
	}
	if (found != listEnd) {
		AIManagerCharacterDelete(static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(found)->value);
	}
