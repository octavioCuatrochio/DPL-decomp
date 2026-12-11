	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxDebrisSmoke *fx = static_cast<CSfxDebrisSmoke *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxDebrisSmoke *fx = static_cast<CSfxDebrisSmoke *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
