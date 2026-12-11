	CMenuElement_AdvTextbox *base = (CMenuElement_AdvTextbox *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_AdvTextbox));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_AdvTextbox();
	}
	return base;
