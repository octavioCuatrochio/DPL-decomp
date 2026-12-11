	PedestrianClass *pedestrian = pPedestrian.m_pPointer;
	if (pedestrian == nullptr) {
		return false;
	}
	CAutoPtr_CCharacter_int_ character;
	character.m_pPointer = pedestrian->m_pCCharacter.m_pPointer;
	if (character.m_pPointer == nullptr) {
		return false;
	}
	uint8 childOf = pedestrian->m_childOf;
	if (!unregisterCharacter(character)) {
		return false;
	}
	if (childOf != 0) {
		ICharacter *characterToRemove = character.m_pPointer;
		AIManagerCharacterDelete(characterToRemove);
	}
	CAutoPtr_const_ICharacter_int_ toDelete;
	toDelete.m_pPointer = character.m_pPointer;
	((CCharacterManager *)_7hamster_g_aSingletons[0x71])->DeleteObject(toDelete);
	return true;
