	CMenuElement_Movie *base = (CMenuElement_Movie *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(num * sizeof(CMenuElement_Movie));
	for (size_t i = 0; i < num; i++) {
		new ((void *)(base + i)) CMenuElement_Movie();
	}
	return base;
