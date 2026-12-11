	for (size_t i = 0; i < num; i++) {
		CMenuElement_Checkbox *item = base + i;
		item->~CMenuElement_Checkbox();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
