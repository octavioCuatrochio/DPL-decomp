	if (this->m_overlayIsBusyTimer != 0) {
		return false;
	}
	CharacterData *data = this->m_data;
	if (data->m_requestedMelee == false && doMeleeMessage) {
		return false;
	}
	CCharacter *target = data->m_requestedMeleeTarget;
	if (target == nullptr) {
		for (ECharacterRoles eRole = eCharacterRole_Player; (int)eRole <= 5; eRole = (ECharacterRoles)(eRole + eCharacterRole_Cop)) {
			fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &characters =
				((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->GetCharacters(eRole);
			for (size_t i = 0; i < characters.m_size; i++) {
				CCharacter *other = static_cast<CCharacter *>(characters.m_array[i].m_pPointer);
				if (other == this->m_character || !this->CharacterShouldReceiveMelee(other)) {
					continue;
				}
				if (doMeleeMessage) {
					other->CCharacter::MessageMelee(this->m_character);
					g_MeleeAttackedCharacter.m_pPointer = other;
					if (((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_BodySnatchers)) {
						this->m_bodySnatchersCheatCounter = 33.0f;
						(this->m_characterToTakeOver).m_pPointer = g_MeleeAttackedCharacter.m_pPointer;
					}
				}
				return true;
			}
		}
		return false;
	}
	if (!this->CharacterShouldReceiveMelee(target)) {
		return false;
	}
	if (doMeleeMessage) {
		this->m_data->m_requestedMeleeTarget->CCharacter::MessageMelee(this->m_character);
		g_MeleeAttackedCharacter.m_pPointer = this->m_data->m_requestedMeleeTarget;
	}
	return true;
