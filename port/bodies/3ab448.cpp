	for (size_t i = 0; i < num; i++) {
		CMenuElement_Listbox *item = base + i;
		item->~CMenuElement_Listbox();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
