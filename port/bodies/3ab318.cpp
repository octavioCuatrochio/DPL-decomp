	for (size_t i = 0; i < num; i++) {
		CMenuElement_AdvTextbox *item = base + i;
		item->~CMenuElement_AdvTextbox();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
