	for (size_t i = 0; i < num; i++) {
		CMenuElement_Icon *item = base + i;
		item->~CMenuElement_Icon();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
