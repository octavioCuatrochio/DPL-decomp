	int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// no free object: steal one that is no longer in use, else one owned by a lower-priority client
		int found = -1;
		for (int i = 0; i < count; i++) {
			CSfxExhaustSmoke *fx = static_cast<CSfxExhaustSmoke *>(*UsedSFX.m_Stack[i].pClientPtr);
			if (fx->uiUnavailable == 0 && fx->GetActiveParticleNumber() == 0) {
				found = i;
				break;
			}
		}
		if (found == -1 && piClient.m_pPointer != nullptr) {
			for (int i = 0; i < count; i++) {
				IObjectGetSFX *owner = UsedSFX.m_Stack[i].piClient.m_pPointer;
				if (owner != nullptr) {
					unsigned int ownerPriority = (unsigned int)owner->SFXRenderingPriority();
					unsigned int newPriority = (unsigned int)piClient.m_pPointer->SFXRenderingPriority();
					if (newPriority < ownerPriority) {
						found = i;
						break;
					}
				}
			}
		}
		if (found == -1) {
			ptr = nullptr;
			return;
		}
		sSFXAllocationRecord_void_ &record = UsedSFX.m_Stack[found];
		void **oldSlot = record.pClientPtr;
		record.piClient.m_pPointer = piClient.m_pPointer;
		ptr = *oldSlot;
		*record.pClientPtr = nullptr;
		record.pClientPtr = &ptr;
	} else {
		ptr = FreeSFX.m_pNext[-1];
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		sSFXAllocationRecord_void_ *record = UsedSFX.m_pNext;
		record->piClient.m_pPointer = piClient.m_pPointer;
		record->pClientPtr = &ptr;
		UsedSFX.m_pNext = record + 1;
	}
	CSfxExhaustSmoke *fx = static_cast<CSfxExhaustSmoke *>(ptr);
	fx->m_Smoke->Reset();
	fx->uiUnavailable = 0x78;
