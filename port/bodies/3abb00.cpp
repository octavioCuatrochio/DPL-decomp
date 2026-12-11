	CMenuElement_Checkbox *base = (CMenuElement_Checkbox *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Checkbox));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_Checkbox();
	}
	return base;
