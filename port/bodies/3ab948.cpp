	CMenuElement_Textbox *base = (CMenuElement_Textbox *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Textbox));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_Textbox();
	}
	return base;
