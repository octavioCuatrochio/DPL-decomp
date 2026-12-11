	CAutoPtr_IVehicle_int_ piVehicle;
	eCharPositionType positionType;
	Type__6_7852 TVar2;
	CharacterData *pCVar3;
	CCharacter *pCVar4;
	float fVar5;
	MAreal MVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	MAv4 animVel;

	fVar11 = 1.0f;
	fVar10 = 0.0f;
	fVar9 = 0.0f;
	fVar8 = 0.0f;
	pCVar3 = this->m_data;
	AP_F4(animVel.m_Vector)[1] =
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1] +
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] * 30.0f;
	AP_F4(animVel.m_Vector)[0] =
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0] +
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] * 30.0f;
	AP_F4(animVel.m_Vector)[2] =
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2] +
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] * 30.0f;
	AP_F4(animVel.m_Vector)[3] =
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3] +
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] * 30.0f;
	if (9.9999994e-11f <=
			AP_F4(vel.m_Vector)[0] * AP_F4(vel.m_Vector)[0] + AP_F4(vel.m_Vector)[1] * AP_F4(vel.m_Vector)[1] +
			AP_F4(vel.m_Vector)[2] * AP_F4(vel.m_Vector)[2] + AP_F4(vel.m_Vector)[3] * AP_F4(vel.m_Vector)[3]) {
		animVel.m_Vector = vel.m_Vector;
	}
	if (!bBounce) {
		pCVar4 = this->m_character;
		goto LAB_0025d084;
	}
	if (9.9999994e-11f <=
			AP_F4(animVel.m_Vector)[0] * AP_F4(animVel.m_Vector)[0] + AP_F4(animVel.m_Vector)[1] * AP_F4(animVel.m_Vector)[1] +
			AP_F4(animVel.m_Vector)[2] * AP_F4(animVel.m_Vector)[2] + AP_F4(animVel.m_Vector)[3] * AP_F4(animVel.m_Vector)[3]) {
		pCVar3 = this->m_data;
		fVar5 = AP_F4(animVel.m_Vector)[0] * AP_F4((pCVar3->m_groundNormal).m_Vector)[0] +
						AP_F4(animVel.m_Vector)[1] * AP_F4((pCVar3->m_groundNormal).m_Vector)[1] +
						AP_F4(animVel.m_Vector)[2] * AP_F4((pCVar3->m_groundNormal).m_Vector)[2] +
						AP_F4(animVel.m_Vector)[3] * AP_F4((pCVar3->m_groundNormal).m_Vector)[3];
	}
	else {
		fVar5 = -12.0f;
	}
	if (fVar5 < 1e-05f) {
		if (-12.0f < fVar5) {
			fVar5 = -12.0f;
		}
		pCVar3 = this->m_data;
		fVar5 = fVar5 + fVar5;
		AP_F4(animVel.m_Vector)[1] = AP_F4(animVel.m_Vector)[1] - AP_F4((pCVar3->m_groundNormal).m_Vector)[1] * fVar5;
		AP_F4(animVel.m_Vector)[0] = AP_F4(animVel.m_Vector)[0] - AP_F4((pCVar3->m_groundNormal).m_Vector)[0] * fVar5;
		AP_F4(animVel.m_Vector)[2] = AP_F4(animVel.m_Vector)[2] - AP_F4((pCVar3->m_groundNormal).m_Vector)[2] * fVar5;
		AP_F4(animVel.m_Vector)[3] = AP_F4(animVel.m_Vector)[3] - AP_F4((pCVar3->m_groundNormal).m_Vector)[3] * fVar5;
	}
	else {
		if (1e-05f < fVar5) {
			if (12.0f <= fVar5) goto LAB_0025d080;
			fVar5 = 12.0f / fVar5;
		}
		else {
			pCVar3 = this->m_data;
			fVar5 = 12.0f;
			for (int i = 0; i < 4; i++) {
				AP_F4(animVel.m_Vector)[i] = AP_F4((pCVar3->m_groundNormal).m_Vector)[i];
			}
		}
		AP_F4(animVel.m_Vector)[1] = AP_F4(animVel.m_Vector)[1] * fVar5;
		AP_F4(animVel.m_Vector)[0] = AP_F4(animVel.m_Vector)[0] * fVar5;
		AP_F4(animVel.m_Vector)[2] = AP_F4(animVel.m_Vector)[2] * fVar5;
		AP_F4(animVel.m_Vector)[3] = AP_F4(animVel.m_Vector)[3] * fVar5;
	}
	LAB_0025d080:
	pCVar4 = this->m_character;
	LAB_0025d084:
	MVar6 = (pCVar4)->GetMinimumExitVehicleToBailSpeed();
	if (MVar6 * MVar6 <
			AP_F4(animVel.m_Vector)[0] * AP_F4(animVel.m_Vector)[0] + AP_F4(animVel.m_Vector)[1] * AP_F4(animVel.m_Vector)[1] +
			AP_F4(animVel.m_Vector)[2] * AP_F4(animVel.m_Vector)[2] + AP_F4(animVel.m_Vector)[3] * AP_F4(animVel.m_Vector)[3]) {
		fVar7 = fVar11 / SQRT(AP_F4(animVel.m_Vector)[0] * AP_F4(animVel.m_Vector)[0] +
													AP_F4(animVel.m_Vector)[1] * AP_F4(animVel.m_Vector)[1] +
													AP_F4(animVel.m_Vector)[2] * AP_F4(animVel.m_Vector)[2] +
													AP_F4(animVel.m_Vector)[3] * AP_F4(animVel.m_Vector)[3]);
		fVar5 = AP_F4(animVel.m_Vector)[1] * fVar7 * MVar6;
		AP_F4(animVel.m_Vector)[1] = fVar5;
		AP_F4(animVel.m_Vector)[0] = AP_F4(animVel.m_Vector)[0] * fVar7 * MVar6;
		AP_F4(animVel.m_Vector)[2] = AP_F4(animVel.m_Vector)[2] * fVar7 * MVar6;
		AP_F4(animVel.m_Vector)[3] = AP_F4(animVel.m_Vector)[3] * fVar7 * MVar6;
	}
	else {
		fVar5 = AP_F4(animVel.m_Vector)[1];
	}
	if (fVar5 < -14.535f) {
		AP_F4(animVel.m_Vector)[1] = -14.535f;
	}
	pCVar3 = this->m_data;
	piVehicle.m_pPointer = (pCVar3->m_requestedVehicle).m_pPointer;
	if (piVehicle.m_pPointer == (IVehicle *)nullptr) {
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
		pCVar3 = this->m_data;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
		this->m_data->m_door = EVehicleDoor_None;
		this->m_requestedDoor = EVehicleDoor_Undef;
		pCVar3 = this->m_data;
	}
	else {
		if (pCVar3->m_enterExitReason == eChangeVehicle_Bail) {
			if (this->m_ignoreDoor == false) {
				this->EnterExitCloseDoor(piVehicle, this->m_doorPart);
				pCVar3 = this->m_data;
			}
			else {
				pCVar3 = this->m_data;
			}
		}
		else {
			pCVar3 = this->m_data;
		}
		positionType = pCVar3->m_animPositionType;
		TVar2 = pCVar3->m_animDriveType;
		OnFootStateMachine::ExitVehicleDetach(pCVar3, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
		this->m_data->m_animPositionType = positionType;
		this->m_data->m_animDriveType = TVar2;
		pCVar3 = this->m_data;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
		pCVar3 = this->m_data;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
		this->m_requestedDoor = EVehicleDoor_Undef;
		this->m_data->m_door = EVehicleDoor_None;
		this->m_doorPart = PST_NONE;
		this->m_doorPosition = 0.0f;
		this->m_ignoreDoor = true;
		this->ForceMatrixUpright();
		pCVar3 = this->m_data;
	}
	fVar5 = -3.40282347e+38f;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar8 - fVar8;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
	pCVar3 = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[i] = AP_F4(animVel.m_Vector)[i];
	}
	this->m_data->m_animLinearRotationY = 0.0f;
	this->m_flying = true;
	this->m_groundHeight = fVar5;
	this->SetBailFallMode();
	return;
