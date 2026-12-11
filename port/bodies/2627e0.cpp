	CharacterData *this_00;
	bool bVar1;
	float r;
	MAm4 m4TurnMatrix;
	MAm4 MStack_60;

	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
	this_00 = this->m_data;
	MStack_60 = this_00->m_m4Matrix * m4TurnMatrix;
	(this_00->m_m4Matrix) = MStack_60;
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		this->SetupForWalk(this->m_dashSpeed);
		if (this->m_data->m_eRoleInLife != eCharacterRole_Player) {
			r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
			this->m_walkSpeedMultiplier = ((r * 0.1f + r * 0.1f) - 0.1f) + 1.0f;
		}
		this->ConvertWalkSpeedToBlendsCoefsAndSetVel(0.0f);
		this->m_fullBodyMode = eOnFootFullBodyMode_WalkMode;
		this->m_overlayRequests = eOnFootOverlayRequests_WalkHold;
	}
	return;
