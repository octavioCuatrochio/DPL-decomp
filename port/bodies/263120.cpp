	IWeapon *pIVar1;
	eOnFootFullBodyMode eVar3;
	CCharacter *pCVar4;
	bool bVar5;
	WeaponData *pWVar6;
	CharacterData *pCVar7;
	EWeapons EVar8;
	eAnimType eVar9;
	int iVar10;
	float duration;

	if ((g_ModeFlagTable[this->m_fullBodyMode] & 2U) != 0) {
		return false;
	}
	if ((this->m_data->m_requestedDrawWeapon).m_pPointer == (IWeapon *)nullptr) {
		pCVar7 = this->m_data;
	}
	else {
		if (this->m_data->m_embarkationState == EDriverEmbarkationState_OutOfVehicle) {
			this->m_character->CCharacter::InvalidateWeapon();
			pIVar1 = (this->m_data->m_requestedDrawWeapon).m_pPointer;
			(this->m_copyOfRequestedDrawWeapon).m_pPointer = pIVar1;
			pWVar6 = (pIVar1)->GetWeaponData()
			;
			this->m_data->m_weaponAnimType = pWVar6->m_eWeaponAnimType;
			if (this->m_data->m_weaponAnimType == eWeaponAnimType_None) {
				Pint("ERROR CheckForOverlayDrawReloadHolster weapon type none");
				pIVar1 = (this->m_copyOfRequestedDrawWeapon).m_pPointer;
			}
			else {
				pIVar1 = (this->m_copyOfRequestedDrawWeapon).m_pPointer;
			}
			EVar8 = (pIVar1)->GetWeaponType();
			if (EVar8 == eWeapon00_MiniGun) {
				eVar9 = eAnimType_DrawMinigun;
			}
			else {
				eVar9 = eAnimType_DrawGun;
			}
			goto LAB_002633e0;
		}
		pCVar7 = this->m_data;
	}
	if (pCVar7->m_requestedReloadWeapon == false) {
		pCVar7 = this->m_data;
	}
	else {
		bVar5 = this->m_character->CCharacter::ValidWeapon();
		if (bVar5) {
			bVar5 = ((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::CanReload();
			if (bVar5) {
				if (this->m_data->m_embarkationState == EDriverEmbarkationState_OutOfVehicle) {
					EVar8 = (this->m_character)->GetWeaponType();
					if ((EVar8 == eWeapon70_Shotgun) ||
						(EVar8 = (this->m_character)->GetWeaponType(), EVar8 == eWeapon00_Bullpup))
					{
						this->SetReloadShotGunOverlayMode(returnMode);
						return true;
					}
					eVar3 = this->m_fullBodyMode;
					iVar10 = 0;
					if (eVar3 == eOnFootFullBodyMode_CrouchMode) {
						iVar10 = 1;
					}
					else if (eVar3 == eOnFootFullBodyMode_CrouchStandMode) {
						iVar10 = 2;
					}
					else if (((eVar3 == eOnFootFullBodyMode_CrouchBreathingMode) ||
									(eVar3 == eOnFootFullBodyMode_CrouchWalkMode)) ||
									(eVar3 == eOnFootFullBodyMode_CrouchTurnMode)) {
						iVar10 = 3;
					}
					if (iVar10 == 0) {
						EVar8 = (this->m_character)->GetWeaponType();
						eVar9 = ReloadAnimArray[EVar8];
					}
					else {
						eVar9 = eAnimType_CrouchReload;
					}
					duration = this->PlayOverlayAnim(eVar9, true, true);
					iVar10 = (int)(duration * 30.0f);
					this->m_overlayIsBusyTimer = iVar10;
					if (longReloadBlendOut) {
						iVar10 = iVar10 + 3;
					}
					else {
						iVar10 = iVar10 + -3;
					}
					this->m_overlayIsBusyTimer = iVar10;
					((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::Reload();
					this->m_isReloadingTimer = this->m_overlayIsBusyTimer;
					return true;
				}
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
			}
		}
		else {
			pCVar7 = this->m_data;
		}
	}
	if (pCVar7->m_requestedHolsterWeapon == false) {
		if (pCVar7->m_allowShooting != false) {
			return false;
		}
		bVar5 = this->m_character->CCharacter::ValidWeapon();
		if (!bVar5) {
			return false;
		}
		pCVar4 = this->m_character;
	}
	else {
		pCVar4 = this->m_character;
	}
	EVar8 = (pCVar4)->GetWeaponType();
	if (EVar8 == eWeapon00_MiniGun) {
		eVar9 = eAnimType_HolsterMinigun;
	}
	else {
		eVar9 = eAnimType_HolsterGun;
	}
	LAB_002633e0:
	duration = this->PlayOverlayAnim(eVar9, true, true);
	this->m_overlayIsBusyTimer = (int)(duration * 30.0f);
	return true;
