	bool bVar4;
	uint32 hash_code;
	HAnimControl *id;
	AnimLib__Id aIStack_50 [8];

	switch(this->m_fullBodyMode) {
	case eOnFootFullBodyMode_EnterVehicleMode:
	case eOnFootFullBodyMode_EnterWalkMode:
	case eOnFootFullBodyMode_ExitVehicleMode:
	case eOnFootFullBodyMode_BikeCrashWaitLandMode:
	case eOnFootFullBodyMode_BikeDieMode:
	case eOnFootFullBodyMode_BikeHijackMode:
	case eOnFootFullBodyMode_BikeHijackWaitLandMode:
	case eOnFootFullBodyMode_BailMode:
	case eOnFootFullBodyMode_BailWaitLandMode:
	case eOnFootFullBodyMode_BailWaitTumbleMode:
	case eOnFootFullBodyMode_BailWaitGetUpMode:
		bVar4 = true;
		break;
	default:
		bVar4 = false;
	}
	if (bVar4) {
		bVar4 = this->EnterExitVehicleAbort(AP_VEC<MAv4>(relativeVel.m_Vector), false);
		if (!bVar4) {
			return;
		}
	}
	else {
		this->m_data->m_animDriveType = None;
	}
	const float *t = (const float *)phObjectTransform((PHbaseObj *)car);
	// local = transpose(rotation of t) * (position - t.col3), with w = 0
	CharacterData *data = this->m_data;
	float d[4];
	for (int i = 0; i < 4; i++) {
		d[i] = AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i] - t[12 + i];
	}
	d[3] = 0.0f;
	float localX = ((t[0] * d[0] + t[1] * d[1]) + t[2] * d[2]) + t[12] * d[3];
	float localZ = ((t[8] * d[0] + t[9] * d[1]) + t[10] * d[2]) + t[14] * d[3];
	float theta = 0.7853982f;
	if ((0.0f <= localX) != (0.0f < localZ)) {
		theta = -0.7853982f;
	}
	float v[4];
	for (int i = 0; i < 4; i++) {
		v[i] = AP_F4(relativeVel.m_Vector)[i];
	}
	v[1] = 0.0f;
	// PS2: vrsqrt Q = 1 / sqrt(dot), vmulq, then * 10
	float q = 1.0f / sqrtf(((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) + v[3] * v[3]);
	for (int i = 0; i < 4; i++) {
		v[i] = (v[i] * q) * 10.0f;
	}
	MAm4 m4TurnMatrix;
	m4TurnMatrix.setYRotation(theta);
	data = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_additionalVelocity.m_Vector)[i] =
			((AP_F4(m4TurnMatrix.m_Matrix.col[0])[i] * v[0] + AP_F4(m4TurnMatrix.m_Matrix.col[1])[i] * v[1]) +
			 AP_F4(m4TurnMatrix.m_Matrix.col[2])[i] * v[2]) + AP_F4(m4TurnMatrix.m_Matrix.col[3])[i] * v[3];
	}
	(this->m_character)->KillMissionAnimations();
	float r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
	data = this->m_data;
	eAnimType animType = HitByCarAnims[(int)(r * 1.5f)];
	hash_code = GetBestHashCode(data->m_characterAnimationType,data->m_skinGenericAnimType,
															data->m_animDriveType,data->m_weaponAnimType,
															data->m_animPositionType,animType,false);
	bVar4 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar4) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		data = this->m_data;
	}
	else {
		data = this->m_data;
	}
	id = (data->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_50)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
		(data->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
	bVar4 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	if (bVar4) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = animType;
	}
	for (int i = 0; i < 4; i++) {
		AP_F4(this->m_data->m_animLinearVelocity.m_Vector)[i] = 0.0f;
	}
	this->SetRotationFromAnim();
	this->m_flying = true;
	this->SetIdleOverlayMode();
	this->m_fullBodyMode = eOnFootFullBodyMode_HitByCarMode;
	return;
