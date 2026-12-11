	bool bVar1;
	CharacterData *pCVar2;
	uint32 uVar3;

	bVar1 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar1) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
		this->m_data->m_overlayAnimType = eAnimType_None;
		pCVar2 = this->m_data;
	}
	else {
		pCVar2 = this->m_data;
	}
	if (pCVar2->m_eRoleInLife != eCharacterRole_Player) {
		this->m_character->CCharacter::InvalidateWeapon();
		this->m_data->m_weaponAnimType = eWeaponAnimType_None;
		uVar3 = _13CharacterData_s_idPropNone.m_hashedName;
		this->m_data->m_weaponPropLocator = uVar3;
	}
	this->m_overlayMode = eOnFootOverlayMode_DeadMode;
	return;
