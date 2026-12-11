	CharacterData *pCVar1;
	float fVar2;
	bool bReverse;
	MAreal MVar4;
	MAv4 MVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	MAv4 startSeat;
	MAv4 endSeat;
	MAv4 shuffleOffset;

	fVar11 = 1.0f;
	fVar10 = 0.0f;
	fVar9 = 0.0f;
	fVar8 = 0.0f;
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
	}
	if ((shuffleAnimType < eAnimType_Bind) || (bReverse = false, eAnimType_Idle < shuffleAnimType)) {
		bReverse = true;
	}
	if (!bReverse) {
		pCVar1 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4(shuffleOffset.m_Vector)[i] = 0.0f;
		}
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[i] = 0.0f;
		}
		this->m_data->m_bAnimLinearIsWorld = false;
		pCVar1 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[i] = 0.0f;
		}
		GetSeatedOffset(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},startDoor, startSeat);
		GetSeatedOffset(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},endDoor, endSeat);
		pCVar1 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar1->m_requestedOffset).m_Vector)[i] = AP_F4(endSeat.m_Vector)[i];
		}
		if ((uint)shuffleAnimType < 0xec) {
			MVar5 = CharacterData::GetAnimationRootTranslation(this->m_data,shuffleAnimType,EVehicleDoor_Undef);
			AP_LNSET<0,12>(shuffleOffset.m_Vector, AP_LN<0,12>(MVar5.m_Vector));
			AP_F4(shuffleOffset.m_Vector)[3] = fVar11 - fVar11;
			if (!bShuffleIsRightToLeft) {
				AP_F4(shuffleOffset.m_Vector)[1] = AP_F4(MVar5.m_Vector)[1] * -1.0f;
				AP_F4(shuffleOffset.m_Vector)[0] = AP_F4(MVar5.m_Vector)[0] * -1.0f;
				AP_F4(shuffleOffset.m_Vector)[2] = AP_F4(MVar5.m_Vector)[2] * -1.0f;
				AP_F4(shuffleOffset.m_Vector)[3] = (fVar11 - fVar11) * -1.0f;
			}
		}
		MVar4 = -3.40282347e+38f;
		if (startDoor != EVehicleDoor_FrontRight || endDoor != EVehicleDoor_FrontLeft) {
			AP_F4(shuffleOffset.m_Vector)[1] = AP_F4(shuffleOffset.m_Vector)[1] * -1.0f;
			AP_F4(shuffleOffset.m_Vector)[0] = AP_F4(shuffleOffset.m_Vector)[0] * -1.0f;
			AP_F4(shuffleOffset.m_Vector)[2] = AP_F4(shuffleOffset.m_Vector)[2] * -1.0f;
			AP_F4(shuffleOffset.m_Vector)[3] = AP_F4(shuffleOffset.m_Vector)[3] * -1.0f;
		}
		fVar6 = AP_F4(endSeat.m_Vector)[0] - (AP_F4(startSeat.m_Vector)[0] + AP_F4(shuffleOffset.m_Vector)[0]);
		fVar7 = AP_F4(endSeat.m_Vector)[1] - (AP_F4(startSeat.m_Vector)[1] + AP_F4(shuffleOffset.m_Vector)[1]);
		fVar2 = AP_F4(endSeat.m_Vector)[2] - (AP_F4(startSeat.m_Vector)[2] + AP_F4(shuffleOffset.m_Vector)[2]);
		AP_F4(v4AnimationOffset.m_Vector)[0] = fVar6;
		AP_F4(v4AnimationOffset.m_Vector)[1] = fVar7;
		AP_F4(v4AnimationOffset.m_Vector)[2] = fVar2;
		AP_F4(v4AnimationOffset.m_Vector)[3] =
				AP_F4(endSeat.m_Vector)[3] - (AP_F4(startSeat.m_Vector)[3] + AP_F4(shuffleOffset.m_Vector)[3]);
		AP_F4(v4AnimationOffset.m_Vector)[0] = fVar6;
		AP_F4(v4AnimationOffset.m_Vector)[1] = fVar7;
		AP_F4(v4AnimationOffset.m_Vector)[2] = fVar2;
		AP_F4(v4AnimationOffset.m_Vector)[3] = fVar11 - fVar11;
		pCVar1 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[i] = AP_F4(startSeat.m_Vector)[i] - AP_F4(endSeat.m_Vector)[i];
		}
		pCVar1 = this->m_data;
		fVar6 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
		fVar7 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
		AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
		AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] = fVar6;
		AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] = fVar7;
		AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
		pCVar1 = this->m_data;
		fVar6 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
		fVar7 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
		fVar2 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3];
		AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[0] = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
		AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar6;
		AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar7;
		AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar2;
		this->m_data->m_bAnimateRootInWorld = false;
		this->m_data->m_animLinearRotationY = 0.0f;
		this->m_data->m_fRootTimer = 0.0f;
		this->m_data->m_fRootDuration = MVar4;
		pCVar1 = this->m_data;
		AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0] = fVar8 * fVar8;
		AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1] = fVar9 * fVar9;
		AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2] = fVar10 * fVar10;
		AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3] = fVar11 * fVar11;
		pCVar1 = this->m_data;
		fVar6 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1];
		fVar7 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2];
		fVar2 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3];
		AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0];
		AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[1] = fVar6;
		AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[2] = fVar7;
		AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[3] = fVar2;
		pCVar1 = this->m_data;
		AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[0] = fVar8 * fVar8;
		AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[1] = fVar9 * fVar9;
		AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[2] = fVar10 * fVar10;
		AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[3] = fVar11 * fVar11;
		pCVar1 = this->m_data;
		fVar8 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[1];
		fVar9 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[2];
		fVar10 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[3];
		AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[0];
		AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[1] = fVar8;
		AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[2] = fVar9;
		AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[3] = fVar10;
	}
	return;
