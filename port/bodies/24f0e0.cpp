	IVehicle *pIVar1;
	ICharacter *pIVar4;
	bool bVar5;
	bool bVar6;
	CAutoPtr_IHandling_int_ CVar7;
	EEnterExitVehicleReason EVar8;
	eAnimType *peVar9;
	long lVar10;
	eAnimType eVar11;
	int anims;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	float fStack_8c;

	fVar17 = 1.0f;
	fVar16 = 0.0f;
	fVar15 = 0.0f;
	fVar14 = 0.0f;
	anims = 0;
	pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
	MAm4 vehicleMatrix = pIVar1->GetMatrix();
	fStack_8c = AP_F4(vehicleMatrix.m_Matrix.col[0])[1];
	bVar5 = fStack_8c < 0.0f;
	pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
	CVar7 = (pIVar1)->GetHandling();
	lVar10 = ((CVar7.m_pPointer))->BikeGetState();
	bVar6 = false;
	if (lVar10 == 2) {
		if (vu0_sin(vu0_from_bits(0x3eb2b8c3)) < ABS(fStack_8c) || bIsUpsideDownBike) {
			bVar6 = true;
		}
	}
	if (bVar6) {
		if (this->m_data->m_door == EVehicleDoor_FrontLeft) {
			if ((bIsUpsideDownBike) || (!bVar5)) {
				eVar11 = eAnimType_BikeLeftPullup;
			}
			else {
				eVar11 = eAnimType_BikeLeftPushup;
			}
			this->m_animsArray[0] = eVar11;
			this->m_animEnterExitArrayIndex = 1;
			eVar11 = eAnimType_MountLeft;
		}
		else {
			if ((bIsUpsideDownBike) || (bVar5)) {
				eVar11 = eAnimType_BikeRightPullup;
			}
			else {
				eVar11 = eAnimType_BikeRightPushup;
			}
			this->m_animsArray[0] = eVar11;
			this->m_animEnterExitArrayIndex = 1;
			eVar11 = eAnimType_MountRight;
		}
		this->m_animsArray[1] = eVar11;
		anims = 2;
	}
	else {
		pIVar4 = (this->m_data->m_previousDriver).m_pPointer;
		if (pIVar4 != (ICharacter *)nullptr) {
			bVar6 = (pIVar4)->IsDead();
			EVar8 = eChangeVehicle_Purloin_DeadMansVehicle;
			if (!bVar6) {
				EVar8 = eChangeVehicle_Purloining;
			}
			this->m_eReason = EVar8;
			anims = 1;
			eVar11 = eAnimType_BikeHijackRight;
			if (this->m_data->m_door == EVehicleDoor_FrontLeft) {
				eVar11 = eAnimType_BikeHijackLeft;
			}
			this->m_animsArray[0] = eVar11;
		}
		if (this->m_data->m_door == EVehicleDoor_FrontLeft) {
			if (!bVar5) {
				peVar9 = this->m_animsArray + anims;
				anims = anims + 1;
				*peVar9 = eAnimType_BikeLeftPreMount;
			}
			this->m_animEnterExitArrayIndex = anims;
			eVar11 = eAnimType_MountLeft;
		}
		else {
			if (bVar5) {
				peVar9 = this->m_animsArray + anims;
				anims = anims + 1;
				*peVar9 = eAnimType_BikeRightPreMount;
			}
			this->m_animEnterExitArrayIndex = anims;
			eVar11 = eAnimType_MountRight;
		}
		this->m_animsArray[anims] = eVar11;
		anims = anims + 1;
	}
	this->m_animsArray[anims] = eAnimType_End;
	this->m_data->m_animPositionType = eCharPositionType_Driver;
	AP_F4(v4AnimationOffset.m_Vector)[0] = fVar14 - fVar14;
	AP_F4(v4AnimationOffset.m_Vector)[1] = fVar15 - fVar15;
	AP_F4(v4AnimationOffset.m_Vector)[2] = fVar16 - fVar16;
	AP_F4(v4AnimationOffset.m_Vector)[3] = fVar17 - fVar17;
	if ((uint)(this->m_animsArray[0] + ~eAnimType_Hijack) < 2) {
		this->SetupGetInUprightBike(v4AnimationOffset, this->m_animsArray[0]);
	}
	return;
