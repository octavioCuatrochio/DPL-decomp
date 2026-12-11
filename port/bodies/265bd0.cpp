	CharacterData *pCVar1;
	bool bVar2;
	float fVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	MAm4 m4TurnMatrix;
	MAm4 MStack_60;

	fVar3 = 0.0f;
	fVar4 = 0.0f;
	fVar5 = 0.0f;
	fVar6 = 0.0f;
	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
	pCVar1 = this->m_data;
	MStack_60 = pCVar1->m_m4Matrix * m4TurnMatrix;
	(pCVar1->m_m4Matrix) = MStack_60;
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar2) {
		pCVar1 = this->m_data;
		this->m_isBailingTumblingTimer = -2;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = fVar3 - fVar3;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar4 - fVar4;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar5 - fVar5;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar6 - fVar6;
		this->m_data->m_animLinearRotationY = 0.0f;
		this->ForceMatrixUpright();
		(this->m_data->m_animState).m_condition = eACond_Default;
		(this->m_data->m_animState).m_state = eAState_Default;
		this->SetIdleMode(false);
		this->SetIdleOverlayMode();
	}
	return;
