	if (!m_bAllowPlayingAudio) {
		return;
	}
	float now = (float)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame * 0.008333334f;
	if (!(m_rParrallelAudioTime < now)) {
		return;
	}
	CCharacterSoundManager *soundManager = (CCharacterSoundManager *)_7hamster_g_aSingletons[ESingletonType_CharacterSoundManager];
	CAutoPtr_const_IMovingObject_int_ pedestrianCharacter;
	pedestrianCharacter.m_pPointer = pPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
	if (soundManager->IsCharacterPlayingSound(pedestrianCharacter)) {
		return;
	}
	// find a free slot among the pedestrians currently allowed to play sounds
	bool foundSlot = false;
	uint index = 0;
	do {
		PedestrianClass *playing = m_pPedestriansPlayingAudioArray[index].m_pPointer;
		if (playing == nullptr) {
			foundSlot = true;
			break;
		}
		CAutoPtr_const_IMovingObject_int_ playingCharacter;
		playingCharacter.m_pPointer = playing->m_pCCharacter.m_pPointer;
		bool slotFree = false;
		if (!soundManager->IsCharacterPlayingSound(playingCharacter)) {
			slotFree = m_rSequentialAudioTime[index] < now;
		}
		if (slotFree) {
			foundSlot = true;
			break;
		}
		index++;
	} while (index < 3);
	if (foundSlot) {
		m_pPedestriansPlayingAudioArray[index].m_pPointer = pPedestrian.m_pPointer;
		CAutoPtr_const_CCharacter_int_ pedestrianCCharacter;
		pedestrianCCharacter.m_pPointer = pPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
		soundManager->PlayCharacterSound(pedestrianCCharacter, category);
		m_rSequentialAudioTime[index] = now + 2.0f;
		m_rParrallelAudioTime = now + 0.5f;
	}
