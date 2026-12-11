	eAnimType eVar2;
	void *this_00;
	unsigned __int128 auVar3;
	bool bVar4;
	CharacterData *pCVar5;
	MAv4 MVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;

	fVar7 = 0.0f;
	fVar8 = 0.0f;
	fVar9 = 0.0f;
	fVar10 = 0.0f;
	auVar3 = (unsigned __int128)0x0;
	if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
		g_PlayerFallTimer = 0;
	}
	this->ApplyFrictionAndGravityToVel(1.0f);
	if (this->m_flying == false) {
		((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::EnableTimerUpdates();
		pCVar5 = this->m_data;
		if ((this->m_groundFound == false) || (AP_F4((pCVar5->m_groundNormal).m_Vector)[1] <= 0.8f)) {
			AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[3] = fVar10 - fVar10;
			pCVar5 = this->m_data;
		}
		else {
			this->SetVelocityFromAnim(true, true);
			pCVar5 = this->m_data;
		}
		AP_F4((pCVar5->m_additionalVelocity).m_Vector)[0] = fVar7 - fVar7;
		AP_F4((pCVar5->m_additionalVelocity).m_Vector)[1] = fVar8 - fVar8;
		AP_F4((pCVar5->m_additionalVelocity).m_Vector)[2] = fVar9 - fVar9;
		AP_F4((pCVar5->m_additionalVelocity).m_Vector)[3] = fVar10 - fVar10;
		bVar4 = (this->m_character)->IsDead();
		if (bVar4) {
			eVar2 = this->m_data->m_fullBodyAnimType;
			if ((uint)(eVar2 + ~eAnimType_GetUp) < 2) {
				this->SetDeadMode();
			}
			else if ((((eVar2 == DeathEndAnims[0]) || (eVar2 == DeathEndAnims[1])) ||
							(eVar2 == DeathEndAnims[2])) ||
							(((eVar2 == DeathEndAnims[3] || (eVar2 == DeathEndAnims[4])) ||
							(eVar2 == DeathEndAnims[5])))) {
				this->SetDeadOverlayMode();
				(this->m_data->m_animState).m_state = eAState_Dead;
				(this->m_data->m_animState).m_condition = eACond_Frozen;
				pCVar5 = this->m_data;
				AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
				AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[1] = fVar8 - fVar8;
				AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[2] = fVar9 - fVar9;
				AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[3] = fVar10 - fVar10;
				this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
			}
			else {
				this->SetDeadMode();
			}
		}
		else {
			this->m_fullBodyMode = eOnFootFullBodyMode_VerticalFallGetUpMode;
			this_00 = _7hamster_g_aSingletons[0x60];
			MVar6 = (this->m_character)->GetPosition();
			((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Fell(MVar6);
		}
	}
	return;
