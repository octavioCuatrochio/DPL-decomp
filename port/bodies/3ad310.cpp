	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		sSFXAllocationRecord_void_ &record = UsedSFX.m_pNext[-1];
		CSfxExhaustSmoke *fx = static_cast<CSfxExhaustSmoke *>(*record.pClientPtr);
		if (fx != nullptr) {
			delete fx;
		}
		record.piClient.m_pPointer = nullptr;
		*record.pClientPtr = nullptr;
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxExhaustSmoke *fx = static_cast<CSfxExhaustSmoke *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
