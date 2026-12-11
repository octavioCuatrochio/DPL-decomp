	float fVar2;
	float fVar3;
	float fVar4;
	bool bVar5;
	IPlayer *piPlayer;
	CAutoPtr_IPlayerDriverBehaviour_int_ CVar7;
	CAutoPtr_CCharacter_int_ CVar8;
	CharacterData *pCVar9;
	fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ *pfVar10;
	MAv4 MVar11;
	fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ *pfVar12;
	fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ *pfVar13;
	ECharacterRoles eRole;
	bVar5 = (this->m_character)->IsStandingOnMissionTruck();
	if ((((!bVar5) && (this->m_data->m_requestedShootWeapon != false)) &&
			(bVar5 = this->m_character->CCharacter::ValidWeapon(), bVar5)) &&
		(this->m_overlayIsBusyTimer == 0)) {
		bVar5 = ((CTarget *)((this->m_data->m_p_target).m_pPointer))->CTarget::IsValid();
		if (bVar5) {
			pCVar9 = this->m_data;
			if (((pCVar9->m_p_target).m_pPointer)->m_eType == ETarget_Position) {
				piPlayer = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
				CVar7 = (piPlayer)->GetDriverBehaviour();
				CVar8.m_pPointer = static_cast<CCharacter *>(CVar7.m_pPointer->GetCharacter().m_pPointer);
				bVar5 = this->CharacterShouldReceiveMelee(CVar8.m_pPointer);
				if (bVar5) {
					((CCharacter *)(CVar8.m_pPointer))->CCharacter::MessageMelee(this->m_character);
					g_MeleeAttackedCharacter.m_pPointer = CVar8.m_pPointer;
					return true;
				}
				pCVar9 = this->m_data;
			}
			MVar11 = ((CTarget *)((pCVar9->m_p_target).m_pPointer))->CTarget::GetPosition();
			pCVar9 = this->m_data;
			fVar2 = AP_F4(MVar11.m_Vector)[0] - AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[0];
			fVar3 = AP_F4(MVar11.m_Vector)[2] - AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[2];
			fVar4 = AP_F4(MVar11.m_Vector)[3] - AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[3];
			if (1.1f < SQRT(fVar2 * fVar2 + 0.0f + fVar3 * fVar3 + fVar4 * fVar4)) {
				return false;
			}
		}
		for (eRole = eCharacterRole_Player; (int)eRole < 6; eRole = (ECharacterRoles)(eRole + eCharacterRole_Cop)) {
			fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &characters =
				((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetCharacters(eRole);
			for (size_t i = 0; i < characters.m_size; i++) {
				CVar8.m_pPointer = static_cast<CCharacter *>(characters.m_array[i].m_pPointer);
				if ((CVar8.m_pPointer != this->m_character) &&
					this->CharacterShouldReceiveMelee(CVar8.m_pPointer)) {
					CVar8.m_pPointer->CCharacter::MessageMelee(this->m_character);
					g_MeleeAttackedCharacter.m_pPointer = CVar8.m_pPointer;
					if (((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_BodySnatchers)) {
						this->m_bodySnatchersCheatCounter = 33.0f;
						(this->m_characterToTakeOver).m_pPointer = g_MeleeAttackedCharacter.m_pPointer;
					}
					return true;
				}
			}
		}
	}
	return false;
