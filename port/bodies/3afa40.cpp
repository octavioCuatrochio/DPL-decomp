	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxGunSmoke *fx = static_cast<CSfxGunSmoke *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxGunSmoke *fx = static_cast<CSfxGunSmoke *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
