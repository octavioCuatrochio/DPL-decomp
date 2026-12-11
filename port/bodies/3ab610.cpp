	for (size_t i = 0; i < num; i++) {
		CMenuElement_Button *item = base + i;
		item->~CMenuElement_Button();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
