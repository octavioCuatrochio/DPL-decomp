	for (int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1; index >= 0; index--) {
		CSfxBulletImpact *fx = static_cast<CSfxBulletImpact *>(UsedSFX.m_Stack[index]);
		if (!fx->m_bRunning) {
			// finished: hand it back to the free list and swap the last used entry into its place
			*FreeSFX.m_pNext = UsedSFX.m_Stack[index];
			FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
			UsedSFX.m_Stack[index] = UsedSFX.m_pNext[-1];
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
		}
	}
