	CharacterData *pCVar1;
	IVehicle *pIVar2;
	bool bVar4;
	ulong uVar5;
	MAq MVar6;
	MAv4 MVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	MAv4ref vUp;
	MAreal MVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	MAv4ref MVar17;
	float fVar18;
	float fVar19;
	float fVar20;
	float fVar21;
	MAm4 startM;
	MAm4 endM;
	MAm4 vehicleInvM;
	MAm4 MStack_c0;
	MAv4 seatedOffset;
	MAv4 followAnimationOffset;

	fVar21 = 1.0f;
	fVar20 = 0.0f;
	fVar19 = 0.0f;
	fVar18 = 0.0f;
	fVar8 = AP_F4(endPos.m_Vector)[0];
	fVar9 = AP_F4(endPos.m_Vector)[1];
	fVar10 = AP_F4(endPos.m_Vector)[2];
	fVar11 = AP_F4(endPos.m_Vector)[3];
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
	}
	if ((animType < eAnimType_Bind) || (bVar4 = false, eAnimType_Idle < animType)) {
		bVar4 = true;
	}
	if (!bVar4) {
		pCVar1 = this->m_data;
		fVar13 = AP_F4((pCVar1->m_requestedUp).m_Vector)[0];
		fVar14 = AP_F4((pCVar1->m_requestedUp).m_Vector)[1];
		fVar15 = AP_F4((pCVar1->m_requestedUp).m_Vector)[2];
		fVar16 = AP_F4((pCVar1->m_requestedUp).m_Vector)[3];
		if (1.0f - (fVar13 * fVar13 + fVar14 * fVar14 + fVar15 * fVar15 + fVar16 * fVar16) < 1e-05f) {
			for (int i = 0; i < 4; i++) {
				AP_F4(startM.m_Matrix.col[2])[i] = AP_F4((pCVar1->m_requestedHeading).m_Vector)[i];
			}
			if (1e-05f <= 1.0f - (AP_F4(startM.m_Matrix.col[2])[0] * AP_F4(startM.m_Matrix.col[2])[0] +
													AP_F4(startM.m_Matrix.col[2])[1] * AP_F4(startM.m_Matrix.col[2])[1] +
													AP_F4(startM.m_Matrix.col[2])[2] * AP_F4(startM.m_Matrix.col[2])[2] +
												AP_F4(startM.m_Matrix.col[2])[3] * AP_F4(startM.m_Matrix.col[2])[3])) {
				for (int i = 0; i < 4; i++) {
					AP_F4(startM.m_Matrix.col[2])[i] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[i];
				}
			}
			vehicleInvM = this->m_character->GetMatrixByUpWithHeading(startM, AP_VEC<MAv4ref>(*&(this->m_data->m_requestedUp).m_Vector));
			for (int i = 0; i < 4; i++) {
				AP_F4(startM.m_Matrix.col[1])[i] = AP_F4(vehicleInvM.m_Matrix.col[1])[i];
			}
			for (int i = 0; i < 4; i++) {
				AP_F4(startM.m_Matrix.col[2])[i] = AP_F4(vehicleInvM.m_Matrix.col[2])[i];
			}
			for (int i = 0; i < 4; i++) {
				AP_F4(startM.m_Matrix.col[0])[i] = AP_F4(vehicleInvM.m_Matrix.col[0])[i];
			}
			pCVar1 = this->m_data;
			for (int i = 0; i < 4; i++) {
				AP_F4(startM.m_Matrix.col[3])[i] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[i];
			}
		}
		else {
			startM = (pCVar1->m_m4Matrix);
		}
		pCVar1 = this->m_data;
		MVar17.m_Vector = *&(pCVar1->m_requestedTargetUp).m_Vector;
		uVar5 = SUB168(ZEXT416(0x3f800000),0) << 0x20;
		AP_F4(vUp.m_Vector)[2] = 0.0f;
		AP_F4(vUp.m_Vector)[3] = 0.0f;
		AP_F4(vUp.m_Vector)[0] = BITCAST(float,(int)uVar5);
		AP_F4(vUp.m_Vector)[1] = BITCAST(float,(int)(uVar5 >> 0x20));
		if (1e-05f < AP_F4(MVar17.m_Vector)[0] * AP_F4(MVar17.m_Vector)[0] + AP_F4(MVar17.m_Vector)[1] * AP_F4(MVar17.m_Vector)[1] +
								AP_F4(MVar17.m_Vector)[2] * AP_F4(MVar17.m_Vector)[2] + AP_F4(MVar17.m_Vector)[3] * AP_F4(MVar17.m_Vector)[3]) {
			vUp.m_Vector = MVar17.m_Vector;
		}
		for (int i = 0; i < 4; i++) {
			AP_F4(endM.m_Matrix.col[2])[i] = AP_F4((pCVar1->m_requestedTargetHeading).m_Vector)[i];
		}
		if (1e-05f <= 1.0f - (AP_F4(endM.m_Matrix.col[2])[0] * AP_F4(endM.m_Matrix.col[2])[0] +
												AP_F4(endM.m_Matrix.col[2])[1] * AP_F4(endM.m_Matrix.col[2])[1] +
												AP_F4(endM.m_Matrix.col[2])[2] * AP_F4(endM.m_Matrix.col[2])[2] +
											AP_F4(endM.m_Matrix.col[2])[3] * AP_F4(endM.m_Matrix.col[2])[3])) {
			for (int i = 0; i < 4; i++) {
				AP_F4(endM.m_Matrix.col[2])[i] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[i];
			}
		}
		vehicleInvM = this->m_character->GetMatrixByUpWithHeading(endM, vUp);
		endM = vehicleInvM;
		pIVar2 = (this->m_data->m_requestedVehicle).m_pPointer;
		MStack_c0 = pIVar2->GetMatrix();
		((MAm4 *)(&vehicleInvM))->MAm4::invertRotateTranslate(MStack_c0);
		MStack_c0 = vehicleInvM * startM;
		startM = MStack_c0;
		if (1e-05f < fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11) {
			AP_F4(endM.m_Matrix.col[3])[0] = fVar8;
			AP_F4(endM.m_Matrix.col[3])[1] = fVar9;
			AP_F4(endM.m_Matrix.col[3])[2] = fVar10;
			AP_F4(endM.m_Matrix.col[3])[3] = fVar11;
			MStack_c0 = vehicleInvM * endM;
			endM = MStack_c0;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[3] = fVar21 - fVar21;
			this->m_data->m_bAnimLinearIsWorld = false;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar21 - fVar21;
			if (bFollow) {
				AP_F4(followAnimationOffset.m_Vector)[1] = fVar19 - fVar19;
				AP_F4(followAnimationOffset.m_Vector)[0] = fVar18 - fVar18;
				AP_F4(followAnimationOffset.m_Vector)[2] = fVar20 - fVar20;
				AP_F4(followAnimationOffset.m_Vector)[3] = fVar21 - fVar21;
				if ((uint)offsetAnimType < 0xec) {
					MVar7 = CharacterData::GetAnimationRootTranslation(this->m_data,offsetAnimType,EVehicleDoor_Undef);
					AP_LNSET<0,12>(followAnimationOffset.m_Vector, AP_LN<0,12>(MVar7.m_Vector));
					AP_F4(followAnimationOffset.m_Vector)[3] = fVar21 - fVar21;
				}
				for (int i = 0; i < 4; i++) {
					AP_F4(endM.m_Matrix.col[3])[i] = AP_F4(endM.m_Matrix.col[3])[i] - AP_F4(followAnimationOffset.m_Vector)[i];
				}
				pCVar1 = this->m_data;
				for (int i = 0; i < 4; i++) {
					AP_F4((pCVar1->m_requestedOffset).m_Vector)[i] = AP_F4(endM.m_Matrix.col[3])[i];
				}
				GetSeatedOffset(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},door, seatedOffset);
				MVar7 = CharacterData::GetAnimationRootTranslation(this->m_data,animType,EVehicleDoor_Undef)
				;
				fVar8 = AP_F4(endM.m_Matrix.col[3])[0] - (AP_F4(seatedOffset.m_Vector)[0] + AP_F4(MVar7.m_Vector)[0]);
				fVar9 = AP_F4(endM.m_Matrix.col[3])[1] - (AP_F4(seatedOffset.m_Vector)[1] + AP_F4(MVar7.m_Vector)[1]);
				fVar10 = AP_F4(endM.m_Matrix.col[3])[2] - (AP_F4(seatedOffset.m_Vector)[2] + AP_F4(MVar7.m_Vector)[2]);
				AP_F4(v4AnimationOffset.m_Vector)[0] = fVar8;
				AP_F4(v4AnimationOffset.m_Vector)[1] = fVar9;
				AP_F4(v4AnimationOffset.m_Vector)[2] = fVar10;
				AP_F4(v4AnimationOffset.m_Vector)[3] =
						AP_F4(endM.m_Matrix.col[3])[3] - (AP_F4(seatedOffset.m_Vector)[3] + AP_F4(MVar7.m_Vector)[3]);
				AP_F4(v4AnimationOffset.m_Vector)[0] = fVar8;
				AP_F4(v4AnimationOffset.m_Vector)[1] = fVar9;
				AP_F4(v4AnimationOffset.m_Vector)[2] = fVar10;
				AP_F4(v4AnimationOffset.m_Vector)[3] = fVar21 - fVar21;
				pCVar1 = this->m_data;
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] =
						AP_F4(seatedOffset.m_Vector)[0] - AP_F4(endM.m_Matrix.col[3])[0];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] =
						AP_F4(seatedOffset.m_Vector)[1] - AP_F4(endM.m_Matrix.col[3])[1];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] =
						AP_F4(seatedOffset.m_Vector)[2] - AP_F4(endM.m_Matrix.col[3])[2];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] =
						AP_F4(seatedOffset.m_Vector)[3] - AP_F4(endM.m_Matrix.col[3])[3];
			}
			else {
				pCVar1 = this->m_data;
				for (int i = 0; i < 4; i++) {
					AP_F4((pCVar1->m_requestedOffset).m_Vector)[i] = AP_F4(MStack_c0.m_Matrix.col[3])[i];
				}
				MVar7 = CharacterData::GetAnimationRootTranslation(this->m_data,animType,EVehicleDoor_Undef)
				;
				fVar8 = fVar21 * fVar21;
				fVar13 = AP_F4(MVar7.m_Vector)[0];
				fVar14 = AP_F4(MVar7.m_Vector)[1];
				fVar15 = AP_F4(MVar7.m_Vector)[2];
				fVar9 = AP_F4(endM.m_Matrix.col[3])[0] -
								(AP_F4(startM.m_Matrix.col[0])[0] * fVar13 + AP_F4(startM.m_Matrix.col[1])[0] * fVar14 +
								AP_F4(startM.m_Matrix.col[2])[0] * fVar15 + AP_F4(startM.m_Matrix.col[3])[0] * fVar8);
				fVar10 = AP_F4(endM.m_Matrix.col[3])[1] -
								(AP_F4(startM.m_Matrix.col[0])[1] * fVar13 + AP_F4(startM.m_Matrix.col[1])[1] * fVar14 +
									AP_F4(startM.m_Matrix.col[2])[1] * fVar15 + AP_F4(startM.m_Matrix.col[3])[1] * fVar8);
				fVar11 = AP_F4(endM.m_Matrix.col[3])[2] -
								(AP_F4(startM.m_Matrix.col[0])[2] * fVar13 + AP_F4(startM.m_Matrix.col[1])[2] * fVar14 +
									AP_F4(startM.m_Matrix.col[2])[2] * fVar15 + AP_F4(startM.m_Matrix.col[3])[2] * fVar8);
				AP_F4(v4AnimationOffset.m_Vector)[0] = fVar9;
				AP_F4(v4AnimationOffset.m_Vector)[1] = fVar10;
				AP_F4(v4AnimationOffset.m_Vector)[2] = fVar11;
				AP_F4(v4AnimationOffset.m_Vector)[3] =
						AP_F4(endM.m_Matrix.col[3])[3] -
						(AP_F4(startM.m_Matrix.col[0])[3] * fVar13 + AP_F4(startM.m_Matrix.col[1])[3] * fVar14 +
							AP_F4(startM.m_Matrix.col[2])[3] * fVar15 + AP_F4(startM.m_Matrix.col[3])[3] * fVar8);
				AP_F4(v4AnimationOffset.m_Vector)[0] = fVar9;
				AP_F4(v4AnimationOffset.m_Vector)[1] = fVar10;
				AP_F4(v4AnimationOffset.m_Vector)[2] = fVar11;
				AP_F4(v4AnimationOffset.m_Vector)[3] = fVar21 - fVar21;
				pCVar1 = this->m_data;
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] =
						AP_F4(startM.m_Matrix.col[3])[0] - AP_F4(endM.m_Matrix.col[3])[0];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] =
						AP_F4(startM.m_Matrix.col[3])[1] - AP_F4(endM.m_Matrix.col[3])[1];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] =
						AP_F4(startM.m_Matrix.col[3])[2] - AP_F4(endM.m_Matrix.col[3])[2];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] =
						AP_F4(startM.m_Matrix.col[3])[3] - AP_F4(endM.m_Matrix.col[3])[3];
			}
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
			fVar9 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] = fVar8;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] = fVar9;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] = fVar21 - fVar21;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
			fVar9 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
			fVar10 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3];
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[0] =
					AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8;
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9;
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_requestedUp).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_requestedUp).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_requestedUp).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_requestedUp).m_Vector)[3] = fVar21 - fVar21;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_requestedHeading).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_requestedHeading).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_requestedHeading).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_requestedHeading).m_Vector)[3] = fVar21 - fVar21;
			this->m_data->m_bAnimateRootInWorld = false;
			this->m_data->m_animLinearRotationY = 0.0f;
			pCVar1 = this->m_data;
			MVar6 = MAq::construct(startM);
			for (int i = 0; i < 4; i++) {
				AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[i] = AP_F4(MVar6.m_Quaternion)[i];
			}
			pCVar1 = this->m_data;
			MVar6 = MAq::construct(endM);
			for (int i = 0; i < 4; i++) {
				AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[i] = AP_F4(MVar6.m_Quaternion)[i];
			}
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[1];
			fVar9 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[2];
			fVar10 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[3];
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[0];
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1] = fVar8;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2] = fVar9;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3] = fVar10;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1];
			fVar9 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2];
			fVar10 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3];
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0];
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[1] = fVar8;
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[2] = fVar9;
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[3] = fVar10;
			this->m_data->m_fRootTimer = 0.0f;
			MVar12 = CharacterData::GetAnimationDuration(this->m_data,animType,EVehicleDoor_Undef);
			this->m_data->m_fRootDuration = MVar12;
			if (this->m_data->m_fRootDuration < 0.0f) {
				this->m_data->m_fRootDuration = 0.033333335f;
			}
		}
		else {
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[3] = fVar21 - fVar21;
			this->m_data->m_bAnimLinearIsWorld = false;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar21 - fVar21;
			MVar7 = CharacterData::GetAnimationRootTranslation(this->m_data,animType,EVehicleDoor_Undef);
			MVar12 = -3.40282347e+38f;
			pCVar1 = this->m_data;
			fVar8 = AP_F4(startM.m_Matrix.col[3])[0] + AP_F4(MVar7.m_Vector)[0];
			fVar9 = AP_F4(startM.m_Matrix.col[3])[1] + AP_F4(MVar7.m_Vector)[1];
			fVar10 = AP_F4(startM.m_Matrix.col[3])[2] + AP_F4(MVar7.m_Vector)[2];
			fVar11 = AP_F4(startM.m_Matrix.col[3])[3] + AP_F4(MVar7.m_Vector)[3];
			AP_F4((pCVar1->m_requestedOffset).m_Vector)[0] = fVar8;
			AP_F4((pCVar1->m_requestedOffset).m_Vector)[1] = fVar9;
			AP_F4((pCVar1->m_requestedOffset).m_Vector)[2] = fVar10;
			AP_F4((pCVar1->m_requestedOffset).m_Vector)[3] = fVar11;
			AP_F4(v4AnimationOffset.m_Vector)[0] = fVar18 - fVar18;
			AP_F4(v4AnimationOffset.m_Vector)[1] = fVar19 - fVar19;
			AP_F4(v4AnimationOffset.m_Vector)[2] = fVar20 - fVar20;
			AP_F4(v4AnimationOffset.m_Vector)[3] = fVar21 - fVar21;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] = AP_F4(startM.m_Matrix.col[3])[0] - fVar8;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] = AP_F4(startM.m_Matrix.col[3])[1] - fVar9;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] = AP_F4(startM.m_Matrix.col[3])[2] - fVar10;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] = AP_F4(startM.m_Matrix.col[3])[3] - fVar11;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
			fVar9 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] = fVar8;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] = fVar9;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] = fVar21 - fVar21;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
			fVar9 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
			fVar10 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3];
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[0] =
					AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8;
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9;
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10;
			this->m_data->m_bAnimateRootInWorld = false;
			this->m_data->m_animLinearRotationY = 0.0f;
			this->m_data->m_fRootTimer = 0.0f;
			this->m_data->m_fRootDuration = MVar12;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0] = fVar18 * fVar18;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1] = fVar19 * fVar19;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2] = fVar20 * fVar20;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3] = fVar21 * fVar21;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1];
			fVar9 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2];
			fVar10 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3];
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0];
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[1] = fVar8;
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[2] = fVar9;
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[3] = fVar10;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[0] = fVar18 * fVar18;
			AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[1] = fVar19 * fVar19;
			AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[2] = fVar20 * fVar20;
			AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[3] = fVar21 * fVar21;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[1];
			fVar9 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[2];
			fVar10 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[3];
			AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[0];
			AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[1] = fVar8;
			AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[2] = fVar9;
			AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[3] = fVar10;
		}
	}
	return;
