	int hash;
	HAnimControl *id;
	bool bVar2;
	CharacterData *pCVar3;
	eWeaponAnimType eVar4;
	uint32 hash_code;
	eAnimType eVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	HAnimInstance aHStack_50 [2];
	AnimLib__Id aIStack_40 [4];

	if (this->m_data->m_requestedExitVehicle == false) {
		pCVar3 = this->m_data;
	}
	else {
		if (this->m_data->m_onMissionTruck != false) {
			this->SetExitMissionTruckMode();
			return;
		}
		pCVar3 = this->m_data;
	}
	if (pCVar3->m_useStrafing == false) {
		this->SetIdleMode(false);
		return;
	}
	bVar2 = this->m_character->CCharacter::ValidWeapon();
	if (bVar2) {
		if (this->m_data->m_requestedHolsterWeapon == false) {
			if (this->m_data->m_allowShooting != false) goto LAB_0025490c;
			hash = this->m_overlayIsBusyTimer;
		}
		else {
			hash = this->m_overlayIsBusyTimer;
		}
		if (hash != 0) goto LAB_0025490c;
	LAB_0025492c:
		this->SetHolsterWeaponMode();
	}
	else {
	LAB_0025490c:
		bVar2 = this->IsHolstering();
		if (bVar2) {
			bVar2 = this->m_character->CCharacter::ValidWeapon();
			if (bVar2) goto LAB_0025492c;
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		if (pCVar3->m_requestedEnterVehicle == false) {
			if (pCVar3->m_crouchRequested == false) {
				bVar2 = this->CheckToDoMeleeAttack();
				if ((bVar2) || (bVar2 = this->CheckMeleeRequested(true), bVar2)) {
					this->SetMeleeMode();
				}
				else {
					this->CheckShootWeapon();
					pCVar3 = this->m_data;
					fVar6 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[0];
					fVar7 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[1];
					fVar8 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[2];
					fVar9 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[3];
					if (0.3f < SQRT(fVar6 * fVar6 + fVar7 * fVar7 + fVar8 * fVar8 + fVar9 * fVar9)) {
						if (pCVar3->m_onMissionTruck == false) {
							if (pCVar3->m_useStrafing == false) {
								eVar4 = this->m_idleWeaponAnimType;
							}
							else {
								bVar2 = this->m_character->CCharacter::ValidWeapon();
								if (bVar2) {
									this->SetStrafeMode(true);
									return;
								}
								pCVar3 = this->m_data;
								eVar4 = this->m_idleWeaponAnimType;
							}
						}
						else {
							eVar4 = this->m_idleWeaponAnimType;
						}
					}
					else {
						eVar4 = this->m_idleWeaponAnimType;
					}
					if (eVar4 != pCVar3->m_weaponAnimType) {
						hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,
																				pCVar3->m_skinGenericAnimType,pCVar3->m_animDriveType,
																				pCVar3->m_weaponAnimType,pCVar3->m_animPositionType,
																				eAnimType_GunOutBreathing,false);
						bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()
						;
						if (bVar2) {
							((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
							this->m_data->m_fullBodyAnimType = eAnimType_None;
							pCVar3 = this->m_data;
						}
						else {
							pCVar3 = this->m_data;
						}
						id = (pCVar3->m_piAnimControl).m_pPointer;
						new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
						{
							HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
							(pCVar3->m_fullBodyAnim).operator=(playedAnim);
						}
						((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
						bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
						eVar5 = eAnimType_Undef;
						if (bVar2) {
							pCVar3 = this->m_data;
						}
						else {
							pCVar3 = this->m_data;
							eVar5 = eAnimType_GunOutBreathing;
						}
						pCVar3->m_fullBodyAnimType = eVar5;
						this->m_idleWeaponAnimType = this->m_data->m_weaponAnimType;
					}
					this->FaceTarget();
					this->SetPitchToTarget();
					this->m_overlayRequests = eOnFootOverlayRequests_StationaryVerticalAim;
				}
			}
			else {
				this->SetCrouchMode();
			}
		}
		else {
			this->SetEnterVehicleMode();
		}
	}
	return;
