	for (size_t i = 0; i < num; i++) {
		CMenuElement_Movie *item = base + i;
		item->~CMenuElement_Movie();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
