	for (int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1; index >= 0; index--) {
		CSfxBulletShell *fx = static_cast<CSfxBulletShell *>(UsedSFX.m_Stack[index]);
		if (fx->GetActiveParticleNumber() == 0) {
			// finished: hand it back to the free list and swap the last used entry into its place
			*FreeSFX.m_pNext = UsedSFX.m_Stack[index];
			FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
			UsedSFX.m_Stack[index] = UsedSFX.m_pNext[-1];
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
		}
	}
