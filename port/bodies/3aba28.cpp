	CMenuElement_Progress *base = (CMenuElement_Progress *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Progress));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_Progress();
	}
	return base;
