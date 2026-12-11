	ICharacter *pIVar1;
	bool bVar3;
	EEnterExitVehicleReason EVar4;
	EVehicleDoor EVar5;
	eAnimType *peVar6;
	ulong uVar7;
	CharacterData *pCVar8;
	uint uVar9;
	int iVar10;
	eAnimType *peVar11;

	bVar3 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer}, this->m_data->m_door, this->m_doorPosition, this->m_doorPart, 0.5f);
	pCVar8 = this->m_data;
	this->m_ignoreDoor = bVar3;
	EVar5 = pCVar8->m_door;
	if (EVar5 == EVehicleDoor_FrontRight) {
		pCVar8->m_animPositionType = eCharPositionType_FrontRight;
		goto LAB_0024f720;
	}
	if (EVar5 < EVehicleDoor_MiddleLeft) {
		if (EVar5 == EVehicleDoor_FrontLeft) {
			pCVar8->m_animPositionType = eCharPositionType_Driver;
			goto LAB_0024f720;
		}
		pCVar8 = this->m_data;
	}
	else {
		if (EVar5 == EVehicleDoor_BackLeft) {
			pCVar8->m_animPositionType = eCharPositionType_BackLeft;
			goto LAB_0024f720;
		}
		if (EVar5 == EVehicleDoor_BackRight) {
			pCVar8->m_animPositionType = eCharPositionType_BackRight;
			goto LAB_0024f720;
		}
		pCVar8 = this->m_data;
	}
	pCVar8->m_animPositionType = eCharPositionType_Driver;
	LAB_0024f720:
	pIVar1 = (this->m_data->m_previousDriver).m_pPointer;
	if (pIVar1 == (ICharacter *)nullptr) {
		this->m_eReason = eChangeVehicle_OnOwnAccord;
		if (this->m_ignoreDoor == false) {
			this->m_animsArray[0] = eAnimType_OpenDoor;
			this->m_animEnterExitArrayIndex = 1;
			this->m_animsArray[1] = eAnimType_Enter;
			iVar10 = 3;
			this->m_animsArray[2] = eAnimType_End;
		}
		else {
			this->m_animEnterExitArrayIndex = 0;
			this->m_animsArray[0] = eAnimType_Enter;
			this->m_animsArray[1] = eAnimType_End;
			iVar10 = 2;
		}
	}
	else {
		bVar3 = (pIVar1)->IsDead();
		EVar4 = eChangeVehicle_Purloin_DeadMansVehicle;
		if (!bVar3) {
			EVar4 = eChangeVehicle_Purloining;
		}
		this->m_eReason = EVar4;
		bVar3 = this->m_ignoreDoor == false;
		peVar11 = this->m_animsArray;
		if (bVar3) {
			*peVar11 = eAnimType_OpenDoor;
		}
		uVar9 = (uint)bVar3;
		pCVar8 = this->m_data;
		pIVar1 = (pCVar8->m_previousDriver).m_pPointer;
		EVar5 = (pIVar1)->GetVehicleDoor();
		if (pCVar8->m_door == EVar5) {
			peVar6 = peVar11 + uVar9;
			uVar9 = uVar9 + 1;
			*peVar6 = eAnimType_Hijack;
			this->m_animEnterExitArrayIndex = uVar9;
		}
		else {
			this->m_animEnterExitArrayIndex = uVar9;
		}
		peVar11[uVar9] = eAnimType_Enter;
		iVar10 = uVar9 + 2;
		peVar11[uVar9 + 1] = eAnimType_End;
	}
	pCVar8 = this->m_data;
	if ((pCVar8->m_animPositionType == eCharPositionType_FrontRight) &&
		(pCVar8->m_willEnter.m_drive != 0))
	{
		this->m_animsArray[iVar10 - 1] = eAnimType_Shuffle;
		this->m_animsArray[iVar10] = eAnimType_End;
	}
	return;
