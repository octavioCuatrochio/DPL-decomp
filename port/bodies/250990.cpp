	CAutoPtr_IWeapon_int_ weapon;
	IVehicle *pIVar1;
	bool bVar2;
	uint32 events;
	WeaponData *pWVar3;
	uint32 uVar4;
	CAutoPtr_IHandling_int_ CVar5;
	long lVar6;
	eOnFootFullBodyMode eVar7;

	events = ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::GetAnimationEvents();
	if (events == 0) {
		return;
	}
	if (((events & 2) != 0) &&
		(weapon.m_pPointer = (this->m_copyOfRequestedDrawWeapon).m_pPointer,
		weapon.m_pPointer != (IWeapon *)nullptr)) {
		this->m_character->CCharacter::CopyWeapon(weapon);
		pWVar3 = ((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::GetWeaponData();
		this->m_data->m_weaponAnimType = pWVar3->m_eWeaponAnimType;
		uVar4 = _13CharacterData_s_idPropRightHand.m_hashedName;
		this->m_data->m_weaponPropLocator = uVar4;
		this->m_currentSector = eVerticalAimType_None;
		(this->m_copyOfRequestedDrawWeapon).m_pPointer = (IWeapon *)nullptr;
	}
	if (((events & 8) != 0) && (bVar2 = this->IsHolstering(), bVar2)) {
		this->m_character->CCharacter::InvalidateWeapon();
		this->m_data->m_weaponAnimType = eWeaponAnimType_None;
		uVar4 = _13CharacterData_s_idPropNone.m_hashedName;
		this->m_data->m_weaponPropLocator = uVar4;
		((CTarget *)((this->m_data->m_p_target).m_pPointer))->CTarget::Invalidate();
	}
	if (((events & 1) != 0) &&
		(pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer, pIVar1 != (IVehicle *)nullptr)) {
		CVar5 = (pIVar1)->GetHandling();
		lVar6 = ((CVar5.m_pPointer))->BikeGetState();
		if (lVar6 == 8) {
			this->CloseDoor(CAutoPtr_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer}, this->m_doorPart, false);
		}
		else {
			this->HandleBikeCloseDoorEvent();
		}
	}
	if (((events & 0x40) != 0) &&
		(pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer, pIVar1 != (IVehicle *)nullptr)) {
		CVar5 = (pIVar1)->GetHandling();
		lVar6 = ((CVar5.m_pPointer))->BikeGetState();
		if (lVar6 == 8) {
			this->OpenDoor(CAutoPtr_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer}, this->m_doorPart, true);
		}
		else {
			this->HandleBikeOpenDoorEvent();
		}
	}
	if ((events & 0x10) != 0) {
		bVar2 = this->IsOnFloor();
		if (bVar2) {
			eVar7 = this->m_fullBodyMode;
			if (eVar7 == eOnFootFullBodyMode_EnterVehicleMode) {
				this->m_animEnterExitArrayIndex = -1;
				eVar7 = this->m_fullBodyMode;
			}
	LAB_00250b84:
			if (eVar7 != eOnFootFullBodyMode_ExitVehicleMode) goto LAB_00250b9c;
		}
		else {
			eVar7 = this->m_fullBodyMode;
			if (eVar7 != eOnFootFullBodyMode_EnterVehicleMode) goto LAB_00250b84;
		}
		this->m_animEnterExitArrayIndex = -1;
	}
	LAB_00250b9c:
	if ((events & 0x80) == 0) goto LAB_00250bf0;
	bVar2 = this->IsOnFloor();
	if (bVar2) {
		eVar7 = this->m_fullBodyMode;
		if (eVar7 == eOnFootFullBodyMode_EnterVehicleMode) {
			this->m_animEnterExitArrayIndex = -1;
			eVar7 = this->m_fullBodyMode;
		}
	LAB_00250bd8:
		if (eVar7 != eOnFootFullBodyMode_ExitVehicleMode) goto LAB_00250bf0;
	}
	else {
		eVar7 = this->m_fullBodyMode;
		if (eVar7 != eOnFootFullBodyMode_EnterVehicleMode) goto LAB_00250bd8;
	}
	this->m_animEnterExitArrayIndex = -1;
	LAB_00250bf0:
	this->HandleVehicleEvents(events);
	return;
