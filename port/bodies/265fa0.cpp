	CharacterData *pCVar1;
	bool bVar2;
	float fVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	MAm4 m4TurnMatrix;
	MAm4 MStack_60;

	fVar4 = 0.0f;
	fVar5 = 0.0f;
	fVar6 = 0.0f;
	fVar7 = 0.0f;
	pCVar1 = this->m_data;
	if (pCVar1->m_eRoleInLife == eCharacterRole_Player) {
		g_PlayerMeleedTimer = 0;
		fVar3 = pCVar1->m_animLinearRotationY;
	}
	else {
		fVar3 = pCVar1->m_animLinearRotationY;
	}
	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(fVar3 * 0.033333335f);
	pCVar1 = this->m_data;
	MStack_60 = pCVar1->m_m4Matrix * m4TurnMatrix;
	(pCVar1->m_m4Matrix) = MStack_60;
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar2) {
		pCVar1 = this->m_data;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = fVar4 - fVar4;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar5 - fVar5;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar6 - fVar6;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar7 - fVar7;
		if (this->m_data->m_fullBodyAnimType == eAnimType_PushedAway) {
			this->SetIdleMode(false);
		}
		else {
			this->m_fullBodyMode = eOnFootFullBodyMode_ReceiveMeleeStayDownMode;
			this->m_timer0 = 0x96;
		}
	}
	return;
