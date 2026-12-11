	IGetMatrix *p;
	CharacterData *pCVar3;
	bool bVar4;
	uint32 uVar5;
	CAutoPtr_IVehicle_int_ piVehicle;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	MAm4 mat;
	MAv4 pos;

	fVar11 = 1.0f;
	fVar10 = 0.0f;
	fVar9 = 0.0f;
	fVar8 = 0.0f;
	p = (this->m_data->m_piAttachMatrix).m_pPointer;
	piVehicle.m_pPointer = (IVehicle *)(p + -1);
	if (p == (IGetMatrix *)nullptr) {
		piVehicle.m_pPointer = (IVehicle *)nullptr;
	}
	this->m_character->CCharacter::SetEnteringVehicle(piVehicle, this->m_data->m_door);
	this->m_character->CCharacter::SetVehicle(piVehicle);
	(this->m_character)->NotifyObservers(ENotification_StartedAttemptingToGetOut, this->m_data->m_door, EDetails_None);
	(this->m_character)->NotifyObservers(ENotification_StartedGettingOut, this->m_data->m_door, EDetails_None);
	(this->m_character)->NotifyObservers(ENotification_OutOfVehicle, this->m_data->m_door, EDetails_None);
	this->m_character->CCharacter::ReleaseVehicle(true);
	this->m_character->CCharacter::ReleaseEnteringVehicle(true);
	this->m_data->m_onMissionTruck = false;
	mat = this->m_data->m_piAttachMatrix.m_pPointer->GetMatrix();
	pCVar3 = this->m_data;
	AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[0] = fVar8 - AP_F4(mat.m_Matrix.col[2])[0];
	AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[1] = fVar9 - AP_F4(mat.m_Matrix.col[2])[1];
	AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[2] = fVar10 - AP_F4(mat.m_Matrix.col[2])[2];
	AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[3] = (fVar11 - AP_F4(mat.m_Matrix.col[2])[3]) - fVar11;
	this->ForceMatrixUpright();
	(this->m_data->m_piAttachMatrix).m_pPointer = (IGetMatrix *)nullptr;
	pCVar3 = this->m_data;
	AP_F4((pCVar3->m_v4AttachOffset).m_Vector)[0] = fVar8 - fVar8;
	AP_F4((pCVar3->m_v4AttachOffset).m_Vector)[1] = fVar9 - fVar9;
	AP_F4((pCVar3->m_v4AttachOffset).m_Vector)[2] = fVar10 - fVar10;
	AP_F4((pCVar3->m_v4AttachOffset).m_Vector)[3] = fVar11 - fVar11;
	pCVar3 = this->m_data;
	fVar7 = AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[3];
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[0] = fVar8 + 0.0f;
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[1] = fVar9 + 0.0f;
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[2] = fVar10 + 0.0f;
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[3] = fVar7;
	pCVar3 = this->m_data;
	fVar7 = AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[1];
	fVar6 = AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[2];
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[0] = AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[0];
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[1] = fVar7;
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[2] = fVar6;
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[3] = fVar11 * 0.0f;
	pCVar3 = this->m_data;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar8 - fVar8;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
	this->m_data->m_animLinearRotationY = 0.0f;
	if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
		this->m_character->CCharacter::InvalidateWeapon();
		this->m_data->m_weaponAnimType = eWeaponAnimType_None;
		uVar5 = _13CharacterData_s_idPropNone.m_hashedName;
		this->m_data->m_weaponPropLocator = uVar5;
		((CTarget *)((this->m_data->m_p_target).m_pPointer))->CTarget::Invalidate();
		this->SetIdleOverlayMode();
		pCVar3 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4(pos.m_Vector)[i] = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[i];
		}
		bVar4 = FindSafeTeleportPosition(pos);
		if (bVar4) {
			pCVar3 = this->m_data;
			for (int i = 0; i < 4; i++) {
				AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[i] = AP_F4(pos.m_Vector)[i];
			}
			this->SetIdleMode(false);
		}
		pCVar3 = this->m_data;
		AP_F4(pos.m_Vector)[0] = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[0];
		AP_F4(pos.m_Vector)[2] = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[2];
		AP_F4(pos.m_Vector)[3] = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[3];
		AP_F4(pos.m_Vector)[1] = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[1] + 3.0f;
		bVar4 = FindSafeTeleportPosition(pos);
		if (bVar4) {
			pCVar3 = this->m_data;
			for (int i = 0; i < 4; i++) {
				AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[i] = AP_F4(pos.m_Vector)[i];
			}
			this->SetIdleMode(false);
		}
	}
	else {
		this->SetupForWalk(this->m_runSpeed);
		this->m_timer0 = 0xf;
		this->m_fullBodyMode = eOnFootFullBodyMode_ExitMissionTruckWalkMode;
		this->m_desiredCurrentWalkSpeed = this->m_runSpeed;
	}
	return;
