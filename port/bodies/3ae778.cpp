	CSfxDebrisGlass *fx;
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// nothing free: reuse the last pooled object that has finished
		int found = -1;
		int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
		for (int i = 0; i < count; i++) {
			fx = static_cast<CSfxDebrisGlass *>(UsedSFX.m_Stack[i]);
			if (!fx->m_bRunning) {
				found = i;
			}
		}
		if (found == -1) {
			return nullptr;
		}
		fx = static_cast<CSfxDebrisGlass *>(UsedSFX.m_Stack[found]);
	} else {
		fx = static_cast<CSfxDebrisGlass *>(FreeSFX.m_pNext[-1]);
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		*UsedSFX.m_pNext = fx;
		UsedSFX.m_pNext = UsedSFX.m_pNext + 1;
	}
	fx->m_Debris->Reset();
	fx->m_bRunning = false;
	fx->m_iFrameCounter = 0;
	return fx;
