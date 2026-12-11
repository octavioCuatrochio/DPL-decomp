	eCharPositionType type;
	eCharPositionType positionTypeByRequestedDoor;
	EVehicleDoor EVar2;
	MAq MVar3;
	CharacterData *pCVar4;
	uint8_t auVar5 [12];
	uint64_t uVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	MAm4 m4AttachOrientation;
	MAm4 m4DefaultOrientation;
	MAm4 MStack_60;

	fVar10 = 1.0f;
	fVar9 = 0.0f;
	fVar8 = 0.0f;
	fVar7 = 0.0f;
	this->m_animsArray[1] = eAnimType_End;
	this->m_animsArray[0] = eAnimType_Escape;
	this->m_animEnterExitArrayIndex = 0;
	this->m_requestedDoor = this->m_data->m_door;
	positionTypeByRequestedDoor = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
	type = this->m_data->m_animPositionType;
	if (positionTypeByRequestedDoor == type) {
		pCVar4 = this->m_data;
	}
	else {
		EVar2 = CharacterData::VehicleAnimationPositionToDoor(type);
		this->m_data->m_door = EVar2;
		this->m_data->m_animPositionType = positionTypeByRequestedDoor;
		pCVar4 = this->m_data;
	}
	this->m_ignoreDoor = true;
	pCVar4->m_animLinearRotationY = 0.0f;
	pCVar4 = this->m_data;
	AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
	AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
	AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
	AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
	pCVar4 = this->m_data;
	AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
	AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
	AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
	AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
	pCVar4 = this->m_data;
	AP_F4(m4AttachOrientation.m_Matrix.col[3])[0] = fVar7 - fVar7;
	AP_F4(m4AttachOrientation.m_Matrix.col[3])[1] = fVar8 - fVar8;
	AP_F4(m4AttachOrientation.m_Matrix.col[3])[2] = fVar9 - fVar9;
	AP_F4(m4AttachOrientation.m_Matrix.col[3])[3] = fVar10 * fVar10;
	for (int i = 0; i < 4; i++) {
		AP_F4(m4AttachOrientation.m_Matrix.col[2])[i] = AP_F4((pCVar4->m_requestedTargetHeading).m_Vector)[i];
	}
	m4DefaultOrientation = this->m_character->GetMatrixByUpWithHeading(m4AttachOrientation, AP_VEC<MAv4ref>(*&(pCVar4->m_requestedTargetUp).m_Vector));
	m4AttachOrientation = m4DefaultOrientation;
	if (1.1920929e-07f < ABS(g_fOnSideCarRotYDegrees)) {
		((MAm4 *)(&m4DefaultOrientation))->MAm4::setYRotation(g_fOnSideCarRotYDegrees * 0.017453294f);
	}
	else {
		AP_LNSET<4,4>(auVar5, fVar9);
		AP_LNSET<0,4>(auVar5, fVar8);
		AP_LNSET<8,4>(auVar5, fVar10);
		AP_F4(m4DefaultOrientation.m_Matrix.col[2])[3] = fVar7;
		AP_F4(m4DefaultOrientation.m_Matrix.col[2])[0] = fVar8;
		AP_F4(m4DefaultOrientation.m_Matrix.col[2])[1] = fVar9;
		AP_F4(m4DefaultOrientation.m_Matrix.col[2])[2] = fVar10;
		AP_F4(m4DefaultOrientation.m_Matrix.col[3])[0] = fVar7 * fVar7;
		AP_F4(m4DefaultOrientation.m_Matrix.col[3])[1] = fVar8 * fVar8;
		AP_F4(m4DefaultOrientation.m_Matrix.col[3])[2] = fVar9 * fVar9;
		AP_F4(m4DefaultOrientation.m_Matrix.col[3])[3] = fVar10 * fVar10;
		uVar6 = AP_LN<4,8>(auVar5);
		AP_F4(m4DefaultOrientation.m_Matrix.col[1])[3] = fVar8;
		AP_F4(m4DefaultOrientation.m_Matrix.col[1])[0] = fVar9;
		AP_F4(m4DefaultOrientation.m_Matrix.col[1])[1] = BITCAST(float,(int)((ulong)uVar6 >> 0x20));
		AP_F4(m4DefaultOrientation.m_Matrix.col[1])[2] = fVar7;
		AP_F4(m4DefaultOrientation.m_Matrix.col[0])[2] = fVar8;
		AP_F4(m4DefaultOrientation.m_Matrix.col[0])[0] = fVar10;
		AP_F4(m4DefaultOrientation.m_Matrix.col[0])[1] = fVar7;
		AP_F4(m4DefaultOrientation.m_Matrix.col[0])[3] = fVar9;
		AP_F4(MStack_60.m_Matrix.col[3])[2] = fVar8;
		AP_F4(MStack_60.m_Matrix.col[3])[0] = fVar10;
		AP_F4(MStack_60.m_Matrix.col[3])[1] = fVar7;
		AP_F4(MStack_60.m_Matrix.col[3])[3] = fVar9;
		for (int i = 0; i < 4; i++) {
			AP_F4(MStack_60.m_Matrix.col[0])[i] = AP_F4(m4DefaultOrientation.m_Matrix.col[3])[i];
		}
		MStack_60.m_Matrix.col[1] = m4DefaultOrientation.m_Matrix.col[2];
		MStack_60.m_Matrix.col[2] = m4DefaultOrientation.m_Matrix.col[1];
	}
	MStack_60 = m4AttachOrientation * m4DefaultOrientation;
	m4AttachOrientation = MStack_60;
	pCVar4 = this->m_data;
	fVar7 = AP_F4((pCVar4->m_requestedTargetCentre).m_Vector)[1];
	fVar8 = AP_F4((pCVar4->m_requestedTargetCentre).m_Vector)[2];
	fVar9 = AP_F4((pCVar4->m_requestedTargetCentre).m_Vector)[3];
	AP_F4((pCVar4->m_v4AttachOffset).m_Vector)[0] = AP_F4((pCVar4->m_requestedTargetCentre).m_Vector)[0];
	AP_F4((pCVar4->m_v4AttachOffset).m_Vector)[1] = fVar7;
	AP_F4((pCVar4->m_v4AttachOffset).m_Vector)[2] = fVar8;
	AP_F4((pCVar4->m_v4AttachOffset).m_Vector)[3] = fVar9;
	pCVar4 = this->m_data;
	MVar3 = MAq::construct(m4AttachOrientation);
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar4->m_qAttachOffset).m_Quaternion)[i] = AP_F4(MVar3.m_Quaternion)[i];
	}
	return;
