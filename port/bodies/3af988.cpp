	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxExplosion *fx = static_cast<CSfxExplosion *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxExplosion *fx = static_cast<CSfxExplosion *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
