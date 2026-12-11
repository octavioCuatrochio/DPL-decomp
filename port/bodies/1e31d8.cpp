	m_nNumEffects = nNumEffects;
	if (nNumEffects == 0) {
		m_pBaseEffectMem = nullptr;
		m_pEffectMem = nullptr;
		return false;
	}
	if (m_bLoadedToSuperRegion == false) {
		m_pEffectMem = (SMenuEffect *)operator_new___(nNumEffects * sizeof(SMenuEffect), (char *)"Z:\\Projects\\Driver4\\Menu\\MenuGui.cpp", 0x25c);
		m_pBaseEffectMem = m_pEffectMem;
	} else {
		if (_7hamster_g_aSingletons[0x4b] == nullptr) {
			m_pEffectMem = nullptr;
		} else if (((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferIsLocked()) {
			m_pEffectMem = (SMenuEffect *)((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SuperRegionBufferAlloc(m_nNumEffects * sizeof(SMenuEffect));
			m_pBaseEffectMem = m_pEffectMem;
			return m_pBaseEffectMem != nullptr;
		} else {
			m_pEffectMem = nullptr;
		}
		m_pBaseEffectMem = nullptr;
	}
	return m_pBaseEffectMem != nullptr;
