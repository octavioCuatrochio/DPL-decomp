	bool foundAndRemoved = false;
	for (uint slot = 0; slot < 0x20; slot++) {
		if (m_pCCharacterLODPedestrians[slot].m_pPointer != nullptr && pInCharacter.m_pPointer == m_pCCharacterLODPedestrians[slot].m_pPointer) {
			m_pCCharacterLODPedestrians[slot].m_pPointer = nullptr;
			foundAndRemoved = true;
		}
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr || pedestrian->m_pCCharacter.m_pPointer != pInCharacter.m_pPointer) {
			continue;
		}
		if (pedestrian->m_childOf == 0) {
			((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->Notify_Deletion(pedestrian, ETarget_Pedestrian);
		}
		if (pPreviousTargetedPedestrian.m_pPointer == pedestrian) {
			pPreviousTargetedPedestrian.m_pPointer = nullptr;
		}
		residentAreaGetSingleton()->residentAreaRemoveResidentAreaDependant(pedestrian, this);
		for (uint slot = 0; slot < 3; slot++) {
			PedestrianClass *playing = m_pPedestriansPlayingAudioArray[slot].m_pPointer;
			if (playing != nullptr && playing->m_pCCharacter.m_pPointer == pInCharacter.m_pPointer) {
				m_pPedestriansPlayingAudioArray[slot].m_pPointer = nullptr;
			}
		}
		pedestrian->release();
		void_hamster__SHamsterDelete deleter;
		deleter(pedestrian);
		m_tPedestrian.m_array[index].m_pPointer = nullptr;
		return true;
	}
	return foundAndRemoved;
