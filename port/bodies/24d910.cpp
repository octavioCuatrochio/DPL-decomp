	bool bVar3;
	EWeapons EVar4;
	eWeaponAnimType eVar5;
	uint32 uVar6;
	CharacterData *pCVar7;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;

	fVar9 = -3.40282347e+38f;
	this->m_character = character;
	this->m_flying = false;
	(this->m_copyOfRequestedDrawWeapon).m_pPointer = (IWeapon *)nullptr;
	this->m_overlayIsBusyTimer = 0;
	this->m_isShootingTimer = 0;
	this->m_isReloadingTimer = 0;
	this->m_isBailingTumblingTimer = -2;
	this->m_data = data;
	this->m_groundHeight = fVar9;
	fVar9 = this->GetAnimSpeed(eAnimType_Walk);
	this->m_walkSpeed = fVar9;
	fVar9 = this->GetAnimSpeed(eAnimType_Run);
	this->m_runSpeed = fVar9;
	fVar9 = this->GetAnimSpeed(eAnimType_Dash);
	this->m_dashSpeed = fVar9;
	fVar9 = this->GetAnimSpeed(eAnimType_AimOneStart);
	this->m_strafeSpeed = fVar9;
	this->m_overlayRequests = eOnFootOverlayRequests_Idle;
	this->m_additiveTimer = 0;
	this->m_lastHitAnimIndexPlayed = -1;
	this->m_data->m_standingOnVehicle = false;
	this->m_requestedDoor = EVehicleDoor_Undef;
	this->m_walkSpeedMultiplier = 1.0f;
	this->m_animsArray[0] = eAnimType_End;
	this->m_animEnterExitArrayIndex = -1;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->m_eReason = eChangeVehicle_Undef;
	this->m_filteredAmountOfLean = 0.0f;
	this->m_animArrayIndex = 0;
	this->m_groundFound = false;
	this->m_bEnterExitIsBike = false;
	if (this->m_data->m_embarkationState == EDriverEmbarkationState_OutOfVehicle) {
		bVar3 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
		if (bVar3) {
			EVar4 = (this->m_character)->GetWeaponType();
			eVar5 = ((CWeaponsStore *)(_7hamster_g_aSingletons[0x6a]))->GetAnimType(EVar4);
			this->m_data->m_weaponAnimType = eVar5;
			if (this->m_data->m_weaponAnimType == eWeaponAnimType_None) {
				Pint("ERROR Initialise weapon type none");
			}
			uVar6 = _13CharacterData_s_idPropRightHand.m_hashedName;
			this->m_data->m_weaponPropLocator = uVar6;
		}
		pCVar7 = this->m_data;
		if (pCVar7->m_onMissionTruck == false) {
			if (pCVar7->m_fullBodyAnimType != eAnimType_DryOff) {
				if (pCVar7->m_crouchRequested == false) {
					fVar9 = AP_F4((pCVar7->m_requestedWalkVelocity).m_Vector)[0];
					fVar10 = AP_F4((pCVar7->m_requestedWalkVelocity).m_Vector)[1];
					fVar11 = AP_F4((pCVar7->m_requestedWalkVelocity).m_Vector)[2];
					fVar12 = AP_F4((pCVar7->m_requestedWalkVelocity).m_Vector)[3];
					fVar9 = SQRT(fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11 + fVar12 * fVar12);
					if (0.3f < fVar9) {
						if ((pCVar7->m_useStrafing == false) ||
							(bVar3 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon(), !bVar3)) {
							this->SetWalkMode(fVar9, false);
							pCVar7 = this->m_data;
						}
						else {
							this->SetStrafeMode(false);
							pCVar7 = this->m_data;
						}
					}
					else {
						this->SetIdleMode(false);
						pCVar7 = this->m_data;
					}
				}
				else {
					this->PlayFullBodyAnim(eAnimType_CrouchBreathing, true);
					this->SetMode(eOnFootFullBodyMode_CrouchBreathingMode);
					pCVar7 = this->m_data;
				}
				((CCharacterRendering *)(&pCVar7->m_CharacterRendering))->CCharacterRendering::Initialise(pCVar7->m_characterType, pCVar7->m_piAnimControl);
				this->SetIdleOverlayMode();
				return;
			}
			this->SetDryOffMode();
			pCVar7 = this->m_data;
		}
		else {
			this->InitialiseToBackOfTruck();
			this->SetIdleMode(false);
			this->SetIdleOverlayMode();
			pCVar7 = this->m_data;
		}
		((CCharacterRendering *)(&pCVar7->m_CharacterRendering))->CCharacterRendering::Initialise(pCVar7->m_characterType, pCVar7->m_piAnimControl);
	}
	else {
		this->m_overlayMode = eOnFootOverlayMode_NULLMode;
		this->m_fullBodyMode = eOnFootFullBodyMode_NULLMode;
	}
	return;
