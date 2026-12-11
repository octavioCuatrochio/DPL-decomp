	char cVar1;
	short sVar2;
	IWeapon *pIVar3;
	eOnFootOverlayMode eVar5;
	CCharacter *pCVar6;
	unsigned __int128 auVar9;
	uint64_t uVar10;
	void *pvVar11;
	unsigned __int128 auVar12;
	bool bodySnatchersCheatEnabled;
	CharacterData *pCVar14;
	WeaponData *pWVar15;
	int iVar16;
	ICharacter *pIVar17;
	ECharacterType EVar18;
	ECharacterType EVar19;
	eAnimCondition eCondition;
	ECharacterRoles eRole;
	CAutoPtr_IWeapon_int_ weapon;
	uint32_t uVar20;
	float r;
	MAreal fHeading;
	MAreal health;
	__vtbl_ptr_type *ap_Stack_100 [4];
	CAutoPtr_IModelContainer_int_ CStack_f0;
	link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *plStack_ec;
	link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *plStack_e8;
	a4 aStack_e4;
	a4 aStack_e0;
	a4 aaStack_dc [3];
	uint8_t auStack_d0 [64];
	MAv4 MStack_90;
	MAv4 characterVelocity;

	auVar12 = (unsigned __int128)0x0;
	this->m_overlayRequests = eOnFootOverlayRequests_Idle;
	bodySnatchersCheatEnabled = this->m_character->CCharacter::ShouldPlayNewMissionAnimations();
	if (bodySnatchersCheatEnabled) {
		this->SetIdleOverlayMode();
		this->m_data->m_animLinearRotationY = 0.0f;
		this->m_fullBodyMode = eOnFootFullBodyMode_PlayMissionAnimationMode;
		this->PlayMissionAnimationMode();
		return;
	}
	pCVar14 = this->m_data;
	if (pCVar14->m_requestedExitVehicle == false) {
		cVar1 = pCVar14->m_useStrafing;
	}
	else {
		if (pCVar14->m_onMissionTruck != false) {
			this->SetExitMissionTruckMode();
			return;
		}
		cVar1 = pCVar14->m_useStrafing;
	}
	if (cVar1 == '\0') {
		pCVar14 = this->m_data;
	}
	else {
		bodySnatchersCheatEnabled = this->m_character->CCharacter::ValidWeapon();
		if (bodySnatchersCheatEnabled) {
			this->SetStrafeStandMode();
			return;
		}
		pCVar14 = this->m_data;
	}
	if ((((pCVar14->m_requestedDrawWeapon).m_pPointer != (IWeapon *)nullptr) &&
			(this->m_overlayIsBusyTimer == 0)) &&
		((bodySnatchersCheatEnabled = this->m_character->CCharacter::ValidWeapon(), !bodySnatchersCheatEnabled ||
			(pIVar3 = (this->m_data->m_requestedDrawWeapon).m_pPointer, pWVar15 = pIVar3->GetWeaponData(),
			pWVar15->m_eWeaponAnimType != this->m_data->m_weaponAnimType)))) {
		this->SetDrawWeaponMode();
		return;
	}
	bodySnatchersCheatEnabled = this->m_character->CCharacter::ValidWeapon();
	pCVar14 = this->m_data;
	if (bodySnatchersCheatEnabled) {
		if (pCVar14->m_requestedHolsterWeapon != false) {
			iVar16 = this->m_overlayIsBusyTimer;
	LAB_0025273c:
			if (iVar16 == 0) {
				this->SetHolsterWeaponMode();
				return;
			}
			pCVar14 = this->m_data;
			goto LAB_00252754;
		}
		if (pCVar14->m_allowShooting == false) {
			iVar16 = this->m_overlayIsBusyTimer;
			goto LAB_0025273c;
		}
		cVar1 = pCVar14->m_requestedEnterVehicle;
	}
	else {
	LAB_00252754:
		cVar1 = pCVar14->m_requestedEnterVehicle;
	}
	if (cVar1 != '\0') {
		this->SetEnterVehicleMode();
		return;
	}
	if (pCVar14->m_crouchRequested != false) {
		this->SetCrouchMode();
		return;
	}
	if ((pCVar14->m_requestedGetOutOfTheWayLeft != false) ||
		(pCVar14->m_requestedGetOutOfTheWayRight != false)) {
		this->SetGetOutWayMode();
		return;
	}
	bodySnatchersCheatEnabled = this->CheckToDoMeleeAttack();
	if (bodySnatchersCheatEnabled) {
		eVar5 = this->m_overlayMode;
	LAB_002527d4:
		if (eVar5 == eOnFootOverlayMode_IdleAnimationMode) {
			this->SetIdleOverlayMode();
		}
		this->SetMeleeMode();
		return;
	}
	bodySnatchersCheatEnabled = this->CheckMeleeRequested(true);
	if (bodySnatchersCheatEnabled) {
		eVar5 = this->m_overlayMode;
		goto LAB_002527d4;
	}
	this->CheckShootWeapon();
	bodySnatchersCheatEnabled = this->CheckForMovement();
	if (bodySnatchersCheatEnabled) {
		return;
	}
	if (this->m_idleWeaponAnimType != this->m_data->m_weaponAnimType) {
		this->SetIdleMode(false);
		return;
	}
	if (0 < this->m_timer0) {
		this->m_timer0 = this->m_timer0 + -1;
	}
	if (this->m_timer0 == 0) {
		r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
		this->m_timer0 = (int)(r * 150.0f) + 0x1c2;
		if (this->m_data->m_weaponAnimType != eWeaponAnimType_None) {
			this->m_timer0 = (int)(r * 150.0f) + 0x2ee;
		}
		if ((((this->m_additiveTimer == 0) && (this->m_overlayIsBusyTimer == 0)) &&
				(this->m_data->m_requestedShootWeapon == false)) &&
			((bodySnatchersCheatEnabled = (&this->m_data->m_overlayAnim)->__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i(),
				bodySnatchersCheatEnabled || (bodySnatchersCheatEnabled = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::IsFinished(), bodySnatchersCheatEnabled)))) {
			this->m_overlayRequests = eOnFootOverlayRequests_IdleAnimation;
		}
	}
	static PARTICLE_EFFECT_HANDLE bodySnatchersParticleEffect = {nullptr, 0};
	if (!((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->IsCheatActive(eCheat_BodySnatchers)) {
		return;
	}
	r = this->m_bodySnatchersCheatCounter;
	if (r == 30.0f) {
		ICharacter *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayerCharacter();
		CCharacter *target = (this->m_characterToTakeOver).m_pPointer;
		bool takeOver = true;
		if (player->GetCharacterType() == target->GetCharacterType() &&
			this->m_data->m_materialSubstance == (this->m_characterToTakeOver.m_pPointer->m_data).m_materialSubstance) {
			takeOver = false;
		}
		if (takeOver) {
			ECharacterType oldCharacterType = player->GetCharacterType();
			MAv4 characterVelocity = player->GetVelocity();
			((CCharacterCategoryManager *)(_7hamster_g_aSingletons[0x72]))->InstanceCreated(this->m_characterToTakeOver.m_pPointer->GetCharacterType());
			MAv4 position = player->GetPosition();
			MAreal heading = player->GetHeading();
			ECharacterType newType = this->m_characterToTakeOver.m_pPointer->GetCharacterType();
			eAnimCondition condition = player->GetAnimationCondition();
			ECharacterRoles role = player->GetRole();
			bool strafe = player->IsStrafing();
			CAutoPtr_IWeapon_int_ weapon = player->GetWeapon__c();
			float health = player->GetHealth();
			player->Reset(position, heading, newType, (EnumAnimCondition)condition, role, &characterVelocity, strafe, weapon,
						  (MAv4 *)nullptr, CAutoPtr_ICharacter_int_{}, false, health, false);
			(static_cast<CCharacter *>(player)->m_data).m_materialSubstance =
				(this->m_characterToTakeOver.m_pPointer->m_data).m_materialSubstance;
			((CCharacterCategoryManager *)(_7hamster_g_aSingletons[0x72]))->InstanceDestroyed(oldCharacterType);
			{
				wipe__fade_from_colour wipe;
				AP_SET4(wipe.m_colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
				wipe.m_duration = 0.2f;
				wipe.m_bAdditive = true;
				((CWipeManager *)_7hamster_g_aSingletons[0xa0])->AddWipe(wipe, EAddWipe_Replace, true);
			}
			MAm4 playerMatrix = player->GetMatrix();
			bodySnatchersParticleEffect =
				((CParticleEffectManager *)(_7hamster_g_aSingletons[0x7a]))->AddOneShotParticleEffect((Type)0x168d0aa6, playerMatrix);
			((CGunSoundManager *)(_7hamster_g_aSingletons[99]))->Gunshot(player->GetPosition(), eWeapon70_Grenade);
		}
		r = this->m_bodySnatchersCheatCounter;
		(this->m_characterToTakeOver).m_pPointer = (CCharacter *)nullptr;
		this->m_bodySnatchersCheatCounter = r - 1.0f;
		return;
	}
	if (r == 1.0f) {
		bool alive = false;
		if (bodySnatchersParticleEffect.m_pEffect != (CParticleEffectInstance *)nullptr) {
			alive = bodySnatchersParticleEffect.m_pEffect->GetIssueNum() == bodySnatchersParticleEffect.m_uiEffectIssueNum;
		}
		if (alive) {
			((CParticleEffectManager *)(_7hamster_g_aSingletons[0x7a]))->EndParticleEffect(bodySnatchersParticleEffect);
		}
		this->m_bodySnatchersCheatCounter = 0.0f;
		return;
	}
	if (1.0f < r) {
		this->m_bodySnatchersCheatCounter = r - 1.0f;
	}
