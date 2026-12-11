	if (pCCharacter.m_pPointer == nullptr) {
		return false;
	}
	ECharacterRoles role = pCCharacter.m_pPointer->GetRole();
	if (role != eCharacterRole_Civilian && role != eCharacterRole_Cop) {
		return false;
	}
	// already registered?
	for (uint slot = 0; slot < 0x20; slot++) {
		if (m_pCCharacterLODPedestrians[slot].m_pPointer == pCCharacter.m_pPointer) {
			return true;
		}
	}
	// take the first free slot
	for (uint slot = 0; slot < 0x20; slot++) {
		if (m_pCCharacterLODPedestrians[slot].m_pPointer == nullptr) {
			m_pCCharacterLODPedestrians[slot].m_pPointer = pCCharacter.m_pPointer;
			return true;
		}
	}
	return false;
