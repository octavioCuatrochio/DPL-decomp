	ICharacter *pIVar2;
	Type__6_7852 TVar3;
	bool bVar4;
	CAutoPtr_IVehicle_int_ CVar5;
	CharacterData *pCVar6;
	EVehicleDoor EVar7;
	CAutoPtr_ICharacter_int_ CVar8;
	bool bVar9;

	if ((events & 0x1fffe00) == 0) {
		return;
	}
	if ((((((events & 0x1fe00) != 0) && ((events & 0x200) != 0)) &&
			(bVar4 = this->m_character->CCharacter::ValidWeapon(), bVar4)) &&
			((this->m_fullBodyMode == eOnFootFullBodyMode_EnterVehicleMode &&
			(CVar5 = this->m_character->GetEnteringVehicle(),
			CVar5.m_pPointer != (IVehicle *)nullptr)))) && (this->m_overlayIsBusyTimer < 1)) {
		this->m_data->m_requestedHolsterWeapon = true;
		this->CheckForOverlayDrawReloadHolster(this->m_overlayMode, true);
	}
	if ((events & 0x1fe0000) == 0) {
		return;
	}
	if ((events & 0xaa0000) == 0) goto LAB_00250298;
	pCVar6 = this->m_data;
	bVar9 = true;
	bVar4 = true;
	if ((pCVar6->m_previousDriver).m_pPointer == (ICharacter *)nullptr) {
		if (pCVar6->m_fullBodyAnimType == eAnimType_Shuffle) {
			CVar5 = this->m_character->GetEnteringVehicle();
			EVar7 = this->m_character->GetRequestedVehicleDoor();
			CVar8 = this->m_character->GetCharacterAtDoor(CVar5, EVar7);
			(pCVar6->m_previousDriver).m_pPointer = CVar8.m_pPointer;
			if (this->m_doorPart == PST_NONE) {
				CVar5 = this->m_character->GetEnteringVehicle();
				EVar7 = this->m_character->GetRequestedVehicleDoor();
				bVar4 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{CVar5.m_pPointer},EVar7,
															this->m_doorPosition, this->m_doorPart,0.5f);
				this->m_ignoreDoor = bVar4;
				goto LAB_002501bc;
			}
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
	}
	else {
	LAB_002501bc:
		bVar9 = bVar4;
		pCVar6 = this->m_data;
	}
	pIVar2 = (pCVar6->m_previousDriver).m_pPointer;
	if (((pIVar2 != (ICharacter *)nullptr) &&
			(bVar4 = pIVar2->IsDead(),
			!bVar4)) &&
		((((events & 0x20000) != 0 &&
			((((TVar3 = this->m_data->m_animDriveType, TVar3 == Generic || (TVar3 == Chopper)) ||
				(TVar3 == Motocross)) || (TVar3 == SportsBike)))) ||
			(((((events & 0x80000) != 0 && (this->m_data->m_animDriveType == SportsCar)) ||
				(((events & 0x200000) != 0 && (this->m_data->m_animDriveType == FWD)))) ||
			(((events & 0x800000) != 0 && (this->m_data->m_animDriveType == Truck)))))))) {
		this->KickOutPreviousDriver((bool)(bVar9 ^ 1));
		return;
	}
	LAB_00250298:
	if ((events & 0x1540000) != 0) {
		pCVar6 = this->m_data;
		if ((pCVar6->m_previousDriver).m_pPointer == (ICharacter *)nullptr) {
			if (pCVar6->m_fullBodyAnimType == eAnimType_Shuffle) {
				CVar5 = this->m_character->GetEnteringVehicle();
				EVar7 = this->m_character->GetRequestedVehicleDoor();
				CVar8 = this->m_character->GetCharacterAtDoor(CVar5, EVar7);
				(pCVar6->m_previousDriver).m_pPointer = CVar8.m_pPointer;
				if (this->m_doorPart == PST_NONE) {
					CVar5 = this->m_character->GetEnteringVehicle();
					EVar7 = this->m_character->GetRequestedVehicleDoor();
					bVar4 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{CVar5.m_pPointer},EVar7,
																this->m_doorPosition, this->m_doorPart,0.5f);
					this->m_ignoreDoor = bVar4;
					pCVar6 = this->m_data;
				}
				else {
					pCVar6 = this->m_data;
				}
			}
			else {
				pCVar6 = this->m_data;
			}
		}
		else {
			pCVar6 = this->m_data;
		}
		pIVar2 = (pCVar6->m_previousDriver).m_pPointer;
		if ((pIVar2 != (ICharacter *)nullptr) &&
			(bVar4 = pIVar2->IsDead(),
			bVar4)) {
			if ((((events & 0x40000) == 0) || (this->m_data->m_animDriveType != Generic)) &&
				((((events & 0x100000) == 0 || (this->m_data->m_animDriveType != SportsCar)) &&
					(((events & 0x400000) == 0 || (this->m_data->m_animDriveType != FWD)))))) {
				if (((events & 0x1000000) != 0) && (this->m_data->m_animDriveType == Truck)) {
					this->KickOutPreviousDriver(false);
				}
			}
			else {
				this->KickOutPreviousDriver(false);
			}
		}
	}
	return;
