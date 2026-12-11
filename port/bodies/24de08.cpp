	eOnFootFullBodyMode eVar1;
	CCharacter *pCVar3;
	bool bVar4;
	CharacterData *pCVar5;
	CAutoPtr_IVehicle_int_ CVar6;
	eOnFootOverlayRequests eVar7;
	byte bVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;

	if (this->m_data == (CharacterData *)nullptr) {
		return;
	}
	if (this->m_character == (CCharacter *)nullptr) {
		return;
	}
	eVar1 = this->m_fullBodyMode;
	if ((eVar1 != eOnFootFullBodyMode_NULLMode) ||
		(bVar4 = false, this->m_overlayMode != eOnFootOverlayMode_NULLMode)) {
		bVar4 = true;
	}
	if (!bVar4) {
		return;
	}
	pCVar5 = this->m_data;
	bVar8 = 0;
	if (((pCVar5->m_animState).m_state != eAState_Dead) && (pCVar5->m_health == 0.0f)) {
		bVar8 = (g_ModeFlagTable[eVar1] ^ 1) & 1;
	}
	if (bVar8 == 0) {
		if (pCVar5->m_requestedHitByMeleeFromCharacter == (CCharacter *)nullptr) {
			pCVar5 = this->m_data;
		}
		else if (pCVar5->m_health == 0.0f) {
			pCVar5 = this->m_data;
		}
		else {
			if ((g_ModeFlagTable[eVar1] & 4U) == 0) {
				(this->m_character)->KillMissionAnimations();
				this->SetReceiveMeleeMode();
				eVar7 = this->m_overlayRequests;
				goto LAB_0024df90;
			}
			pCVar5 = this->m_data;
		}
		if (pCVar5->m_requestedArrested != false) {
			if ((g_ModeFlagTable[eVar1] & 0x10U) != 0) {
				eVar7 = this->m_overlayRequests;
				goto LAB_0024df90;
			}
			(this->m_character)->KillMissionAnimations();
			this->SetArrestedMode();
		}
		eVar7 = this->m_overlayRequests;
	}
	else {
		(this->m_character)->KillMissionAnimations();
		this->SetDeadMode();
		eVar7 = this->m_overlayRequests;
	}
	LAB_0024df90:
	if (eVar7 == eOnFootOverlayRequests_Aim) {
		this->m_overlayRequests = eOnFootOverlayRequests_None;
	}
	this->m_autoOverlaySlotBlendToOne = true;
	this->StepLeanIntoTurn();
	this->StepFullBodyMode();
	this->StepOverlayMode();
	this->StepAdditiveAnim();
	this->StepAutoOverlaySlotBlendToOne();
	this->HandleEvents();
	if (0 < this->m_isShootingTimer) {
		this->m_isShootingTimer = this->m_isShootingTimer + -1;
	}
	if (0 < this->m_isReloadingTimer) {
		this->m_isReloadingTimer = this->m_isReloadingTimer + -1;
	}
	if (0 < this->m_isBailingTumblingTimer) {
		this->m_isBailingTumblingTimer = this->m_isBailingTumblingTimer + -1;
	}
	if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
		if (g_PlayerFallTimer < 10) {
			g_PlayerFallTimer = g_PlayerFallTimer + 1;
		}
		if (g_PlayerMeleedTimer < 0x14) {
			g_PlayerMeleedTimer = g_PlayerMeleedTimer + 1;
		}
		pCVar3 = this->m_character;
	}
	else {
		pCVar3 = this->m_character;
	}
	CVar6 = pCVar3->GetEnteringVehicle();
	if (((CVar6.m_pPointer != (IVehicle *)nullptr) && (bVar4 = this->IsVehicleEntranceOrExit(), !bVar4)) &&
		((this->m_fullBodyMode != eOnFootFullBodyMode_IdleMode ||
			((0.3f <= this->m_desiredCurrentWalkSpeed ||
			(pCVar5 = this->m_data, fVar9 = AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[0],
			fVar10 = AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[1],
			fVar11 = AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[2],
			fVar12 = AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[3],
			9.9999994e-11f <= fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11 + fVar12 * fVar12)))))) {
		this->CancelVehicleEntranceOrExit();
	}
	return;
