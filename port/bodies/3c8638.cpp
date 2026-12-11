	CTextStrings *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_TextStrings)) CTextStrings;
	node->m_handle = -1;
	node->m_pLangBuf = nullptr;
	node->m_pStrings = nullptr;
	node->m_bAllocated = false;
	node->m_uStringCount = 0;
	return node;
