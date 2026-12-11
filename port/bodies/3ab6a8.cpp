	for (size_t i = 0; i < num; i++) {
		CMenuElement_Textbox *item = base + i;
		item->~CMenuElement_Textbox();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
