	CAutoPtr_PedestrianClass_int_ none;
	none.m_pPointer = nullptr;
	if (m_tPedestrian.m_size == 0x20) {
		// full: make room by deleting the least significant pedestrian
		MAreal score;
		CAutoPtr_PedestrianClass_int_ toDelete = GetLeastSignificantPedestrian(true, score);
		if (toDelete.m_pPointer == nullptr) {
			return none;
		}
		if (!requestDeletion(toDelete)) {
			return none;
		}
	}
	ECharacterRoles role = pInCharacter.m_pPointer->GetRole();
	if (role != eCharacterRole_Civilian && role != eCharacterRole_Cop) {
		return none;
	}
	PedestrianClass *pedestrian = (PedestrianClass *)hamster__CreateObject(EFactoryType_AIPedestrian);
	if (pedestrian == nullptr) {
		return none;
	}
	ePedestrianPersonality personality;
	if (role == eCharacterRole_Cop) {
		personality = ePEDESTRIAN_PERSONALITY_COPPA;
	} else {
		ECharacterType characterType = pInCharacter.m_pPointer->GetCharacterType();
		uint32 categoryFlags = ((CCharacterCategoryManager *)_7hamster_g_aSingletons[0x72])->GetCharacterCategoryFlags(characterType);
		personality = (categoryFlags & 8) != 0 ? ePEDESTRIAN_PERSONALITY_AGRESSIVE : ePEDESTRIAN_PERSONALITY_NONE;
	}
	if (pPavementSegment.m_pPointer == nullptr) {
		CAutoPtr_const_PavementPiece_int_ noPavement;
		noPavement.m_pPointer = nullptr;
		pedestrian->initialise(pInCharacter, noPavement, pInAIRoadPavemetLane, rInLaneParameter, bInDirectionWith, rInTrackOffset, childOf, personality, ePEDESTRIAN_ACTION_NONE);
	} else {
		pedestrian->initialise(pInCharacter, pPavementSegment, nullptr, rInLaneParameter, bInDirectionWith, rInTrackOffset, childOf, personality, ePEDESTRIAN_ACTION_NONE);
	}
	if (m_tPedestrian.m_size < 0x20) {
		m_tPedestrian.m_array[m_tPedestrian.m_size].m_pPointer = pedestrian;
		m_tPedestrian.m_size = m_tPedestrian.m_size + 1;
	} else {
		// look for a free slot
		size_t slot = 0;
		while (slot < m_tPedestrian.m_size && m_tPedestrian.m_array[slot].m_pPointer != nullptr) {
			slot++;
		}
		if (slot == m_tPedestrian.m_size) {
			void_hamster__SHamsterDelete deleter;
			deleter(pedestrian);
			return none;
		}
		m_tPedestrian.m_array[slot].m_pPointer = pedestrian;
	}
	CAutoPtr_PedestrianClass_int_ created;
	created.m_pPointer = pedestrian;
	return created;
