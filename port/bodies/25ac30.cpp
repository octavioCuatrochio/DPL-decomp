	CharacterData *pCVar1;
	eCharPositionType type;
	float fVar2;
	float fVar3;
	float fVar4;
	eCharPositionType positionTypeByRequestedDoor;
	EVehicleDoor EVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	MAm4 MStack_60;

	fVar10 = 1.0f;
	fVar9 = 0.0f;
	fVar8 = 0.0f;
	fVar7 = 0.0f;
	AP_F4((m.m_Matrix).col[2])[0] = 0.0f;
	AP_F4((m.m_Matrix).col[2])[1] = 0.0f;
	AP_F4((m.m_Matrix).col[2])[2] = 1.0f;
	AP_F4((m.m_Matrix).col[2])[3] = 0.0f;
	AP_F4((m.m_Matrix).col[3])[0] = 0.0f;
	AP_F4((m.m_Matrix).col[3])[1] = 0.0f;
	AP_F4((m.m_Matrix).col[3])[2] = 0.0f;
	AP_F4((m.m_Matrix).col[3])[3] = 1.0f;
	AP_F4((m.m_Matrix).col[0])[0] = 1.0f;
	AP_F4((m.m_Matrix).col[0])[1] = 0.0f;
	AP_F4((m.m_Matrix).col[0])[2] = 0.0f;
	AP_F4((m.m_Matrix).col[0])[3] = 0.0f;
	AP_F4((m.m_Matrix).col[1])[0] = 0.0f;
	AP_F4((m.m_Matrix).col[1])[1] = 1.0f;
	AP_F4((m.m_Matrix).col[1])[2] = 0.0f;
	AP_F4((m.m_Matrix).col[1])[3] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[0])[0] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[0])[1] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[0])[2] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[0])[3] = 1.0f;
	pCVar1 = this->m_data;
	AP_F4(MStack_60.m_Matrix.col[1])[0] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[1])[1] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[1])[2] = 1.0f;
	AP_F4(MStack_60.m_Matrix.col[1])[3] = 0.0f;
	fVar2 = AP_F4((pCVar1->m_requestedTargetHeading).m_Vector)[1];
	fVar3 = AP_F4((pCVar1->m_requestedTargetHeading).m_Vector)[2];
	fVar4 = AP_F4((pCVar1->m_requestedTargetHeading).m_Vector)[3];
	AP_F4(MStack_60.m_Matrix.col[2])[0] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[2])[1] = 1.0f;
	AP_F4(MStack_60.m_Matrix.col[2])[2] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[2])[3] = 0.0f;
	AP_F4((m.m_Matrix).col[2])[0] = AP_F4((pCVar1->m_requestedTargetHeading).m_Vector)[0];
	AP_F4((m.m_Matrix).col[2])[1] = fVar2;
	AP_F4((m.m_Matrix).col[2])[2] = fVar3;
	AP_F4((m.m_Matrix).col[2])[3] = fVar4;
	AP_F4(MStack_60.m_Matrix.col[3])[0] = 1.0f;
	AP_F4(MStack_60.m_Matrix.col[3])[1] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[3])[2] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[3])[3] = 0.0f;
	MStack_60 = this->m_character->GetMatrixByUpWithHeading(m, AP_VEC<MAv4ref>(*&(this->m_data->m_requestedTargetUp).m_Vector));
	for (int i = 0; i < 4; i++) {
		AP_F4((m.m_Matrix).col[3])[i] = AP_F4(MStack_60.m_Matrix.col[3])[i];
	}
	for (int i = 0; i < 4; i++) {
		AP_F4((m.m_Matrix).col[0])[i] = AP_F4(MStack_60.m_Matrix.col[0])[i];
	}
	for (int i = 0; i < 4; i++) {
		AP_F4((m.m_Matrix).col[1])[i] = AP_F4(MStack_60.m_Matrix.col[1])[i];
	}
	for (int i = 0; i < 4; i++) {
		AP_F4((m.m_Matrix).col[2])[i] = AP_F4(MStack_60.m_Matrix.col[2])[i];
	}
	pCVar1 = this->m_data;
	fVar2 = AP_F4((pCVar1->m_requestedTargetCentre).m_Vector)[1];
	fVar3 = AP_F4((pCVar1->m_requestedTargetCentre).m_Vector)[2];
	fVar4 = AP_F4((pCVar1->m_requestedTargetCentre).m_Vector)[3];
	AP_F4((m.m_Matrix).col[3])[0] = AP_F4((pCVar1->m_requestedTargetCentre).m_Vector)[0];
	AP_F4((m.m_Matrix).col[3])[1] = fVar2;
	AP_F4((m.m_Matrix).col[3])[2] = fVar3;
	AP_F4((m.m_Matrix).col[3])[3] = fVar4;
	this->m_data->m_animLinearRotationY = 0.0f;
	pCVar1 = this->m_data;
	AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
	AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
	AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
	AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
	pCVar1 = this->m_data;
	AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
	AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
	AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
	AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
	this->m_animEnterExitArrayIndex = -1;
	this->m_animsArray[0] = eAnimType_GetUpBack;
	this->m_animsArray[1] = eAnimType_End;
	this->m_requestedDoor = this->m_data->m_door;
	positionTypeByRequestedDoor = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
	type = this->m_data->m_animPositionType;
	if (positionTypeByRequestedDoor == type) {
		this->m_ignoreDoor = false;
	}
	else {
		EVar6 = CharacterData::VehicleAnimationPositionToDoor(type);
		this->m_data->m_door = EVar6;
		this->m_data->m_animPositionType = positionTypeByRequestedDoor;
		this->m_ignoreDoor = false;
	}
	return eAnimType_GetUpBack;
