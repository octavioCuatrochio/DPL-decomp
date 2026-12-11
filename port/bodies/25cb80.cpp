	IVehicle *pIVar1;
	eCharPositionType positionType;
	Type__6_7852 TVar4;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	EFactoryType EVar5;
	CharacterData *pCVar6;
	MAv4 MVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;

	fVar8 = 0.0f;
	fVar9 = 0.0f;
	fVar10 = 0.0f;
	fVar11 = 0.0f;
	if (this->m_fullBodyMode - eOnFootFullBodyMode_BailFallMode < 3) {
		return;
	}
	pCVar6 = this->m_data;
	pIVar1 = (pCVar6->m_requestedVehicle).m_pPointer;
	if (pIVar1 == (IVehicle *)nullptr) goto LAB_0025cd78;
	fVar12 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0];
	fVar13 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1];
	fVar14 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2];
	fVar15 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3];
	if (9.9999994e-11f <= fVar12 * fVar12 + fVar13 * fVar13 + fVar14 * fVar14 + fVar15 * fVar15) {
		MVar7 = (pIVar1)->GetVelocity();
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar6->m_additionalVelocity).m_Vector)[i] = AP_F4(MVar7.m_Vector)[i] * 1.0f;
		}
		pCVar6 = this->m_data;
		if (0.0f <= AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1]) {
			pIVar1 = (pCVar6->m_vehicle).m_pPointer;
			this_00 = (pIVar1)->GetSpecification();
			EVar5 = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
			pCVar6 = this->m_data;
			if (EVar5 == EFactoryType_Bike_Handling) {
				AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1] = 0.0f;
				goto LAB_0025cc84;
			}
		}
		else {
			AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1] = 0.0f;
	LAB_0025cc84:
			pCVar6 = this->m_data;
		}
		fVar15 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1];
		fVar16 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2];
		fVar17 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3];
		fVar12 = AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1];
		fVar13 = AP_F4((pCVar6->m_additionalVelocity).m_Vector)[2];
		fVar14 = AP_F4((pCVar6->m_additionalVelocity).m_Vector)[3];
		AP_F4((pCVar6->m_additionalVelocity).m_Vector)[0] =
				AP_F4((pCVar6->m_additionalVelocity).m_Vector)[0] +
				AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0] * 30.0f;
		AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1] = fVar12 + fVar15 * 30.0f;
		AP_F4((pCVar6->m_additionalVelocity).m_Vector)[2] = fVar13 + fVar16 * 30.0f;
		AP_F4((pCVar6->m_additionalVelocity).m_Vector)[3] = fVar14 + fVar17 * 30.0f;
		pCVar6 = this->m_data;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0] = fVar8 - fVar8;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
		this->m_data->m_animLinearRotationY = 0.0f;
	}
	else {
		pCVar6->m_animLinearRotationY = 0.0f;
	}
	this->m_flying = true;
	if (this->m_data->m_enterExitReason == eChangeVehicle_Bail) {
		if (this->m_ignoreDoor == false) {
			this->EnterExitCloseDoor(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((this->m_data->m_requestedVehicle).m_pPointer)}, this->m_doorPart);
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
	}
	else {
		pCVar6 = this->m_data;
	}
	positionType = pCVar6->m_animPositionType;
	TVar4 = pCVar6->m_animDriveType;
	OnFootStateMachine::ExitVehicleDetach(pCVar6, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
	this->m_data->m_animPositionType = positionType;
	this->m_data->m_animDriveType = TVar4;
	pCVar6 = this->m_data;
	AP_F4((pCVar6->m_animatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
	AP_F4((pCVar6->m_animatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
	AP_F4((pCVar6->m_animatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
	AP_F4((pCVar6->m_animatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
	pCVar6 = this->m_data;
	AP_F4((pCVar6->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
	AP_F4((pCVar6->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
	AP_F4((pCVar6->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
	AP_F4((pCVar6->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
	this->m_requestedDoor = this->m_data->m_door;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->ForceMatrixUpright();
	LAB_0025cd78:
	this->m_fullBodyMode = eOnFootFullBodyMode_BailFallMode;
	return;
