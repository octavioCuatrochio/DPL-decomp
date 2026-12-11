	CMenuElement_Button *base = (CMenuElement_Button *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Button));
	for (size_t i = 0; i < num; i++) {
		CMenuElement_Button *item = new ((void *)(base + i)) CMenuElement_Button();
		item->m_buttonStates.m_size = 0;
		sprintf(item->m_ExtraData.strMouseWheelUpMsg, "<NoAction>");
		sprintf(item->m_ExtraData.strMouseWheelDownMsg, "<NoAction>");
	}
	return base;
