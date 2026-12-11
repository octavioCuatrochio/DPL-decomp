	bool bVar1;
	IVehicle *pIVar2;
	CharacterData *pCVar4;
	EEnterExitVehicleReason EVar5;
	bool bVar7;
	eCharPositionType eVar8;
	EVehicleDoor EVar9;
	eAnimType eVar10;
	eAnimType *peVar11;
	uint uVar12;
	int iVar13;
	MAreal MVar14;
	float doorPosition;
	ePartSubType doorPosition__s4;

	pIVar2 = (this->m_data->m_vehicle).m_pPointer;
	MVar14 = (pIVar2)->GetSpeed();
	if (_13CharacterData_s_fMinExitVehicleToBailSpeed <= ABS(MVar14)) {
		this->m_data->m_enterExitReason = eChangeVehicle_Bail;
		EVar9 = CharacterData::VehicleAnimationPositionToDoor(this->m_data->m_animPositionType);
		this->m_data->m_door = EVar9;
		this->m_requestedDoor = EVar9;
		bVar7 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},this->m_data->m_door,
													this->m_doorPosition, this->m_doorPart,0.4f);
		this->m_ignoreDoor = bVar7;
		this->m_animsArray[0] = eAnimType_End;
		return;
	}
	this->m_requestedDoor = this->m_data->m_door;
	eVar8 = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
	pCVar4 = this->m_data;
	if (pCVar4->m_animPositionType == eVar8) {
		bVar7 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{pCVar4->m_requestedVehicle.m_pPointer},pCVar4->m_door,
													this->m_doorPosition, this->m_doorPart,0.4f);
		this->m_ignoreDoor = bVar7;
	}
	else {
		EVar9 = CharacterData::VehicleAnimationPositionToDoor(pCVar4->m_animPositionType);
		this->m_data->m_door = EVar9;
		this->m_ignoreDoor = true;
		bVar7 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},this->m_requestedDoor, doorPosition, doorPosition__s4,0.4f);
	}
	EVar5 = this->m_data->m_enterExitReason;
	if (EVar5 == eChangeVehicle_OnOwnAccord) {
		bVar1 = this->m_requestedDoor != this->m_data->m_door;
		peVar11 = this->m_animsArray;
		if (bVar1) {
			*peVar11 = eAnimType_Shuffle;
		}
		uVar12 = (uint)bVar1;
		if (this->m_data->m_animDriveType != Truck) {
			this->m_animEnterExitArrayIndex = uVar12;
		}
		peVar11[uVar12] = eAnimType_Exit;
		if (this->m_data->m_animDriveType == Truck) {
			this->m_animEnterExitArrayIndex = uVar12 + 1;
		}
		if (bVar7 == false) {
			eVar10 = eAnimType_ExitCloseDoor;
		}
		else {
			eVar10 = eAnimType_ExitNoDoor;
		}
		iVar13 = uVar12 + 2;
		peVar11[uVar12 + 1] = eVar10;
	}
	else {
		if (EVar5 != eChangeVehicle_ForcedExit) {
			iVar13 = 0;
			goto LAB_0025a1b8;
		}
		bVar7 = (this->m_character)->IsDead();
		if (bVar7) {
			this->m_animEnterExitArrayIndex = 0;
			this->m_animsArray[0] = eAnimType_ShovedDead;
			iVar13 = 1;
		}
		else {
			this->m_animsArray[0] = eAnimType_ShovedStart;
			this->m_animEnterExitArrayIndex = 2;
			this->m_animsArray[3] = eAnimType_GetUp;
			this->m_animsArray[1] = eAnimType_ShovedPulled;
			iVar13 = 4;
			this->m_animsArray[2] = eAnimType_ShovedPushed;
		}
	}
	LAB_0025a1b8:
	this->m_animsArray[iVar13] = eAnimType_End;
	return;
