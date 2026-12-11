	for (size_t i = 0; i < num; i++) {
		CMenuElement_Progress *item = base + i;
		item->~CMenuElement_Progress();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
