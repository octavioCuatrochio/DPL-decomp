	IVehicle *pIVar1;
	MAreal MVar3;
	bool bVar4;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	int32 iVar5;
	sOpenCarDoorInstruction holdOpen;
	float doorPosition;
	ePartSubType doorPart;

	doorPart = PST_NONE;
	bVar4 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer}, door, doorPosition, doorPart, 0.5f);
	if ((!bVar4) &&
		(pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer, pIVar1 != (IVehicle *)nullptr)) {
		this_00 = (pIVar1)->GetSpecification();
		iVar5 = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, doorPart);
		if (iVar5 != -1) {
			MVar3 = 0.8f;
			if (doorPosition != 0.8f) {
				((CVehicleSoundManager *)(_7hamster_g_aSingletons[0x5f]))->CVehicleSoundManager::OpenDoor(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer});
				holdOpen.msgid = eMsgOpenCarDoor;
				holdOpen.data.isslidingdoor = 0;
				holdOpen.data.fForceNonPhysical = 0;
				holdOpen.data.fForcePhysical = 0;
				holdOpen.data.fBlendToPhysics = 1;
				holdOpen.data.fBlendFromPhysics = 0;
				holdOpen.data.partID = doorPart;
				holdOpen.data.delay = -3.40282347e+38f;
				holdOpen.data.time = 0.3f;
				holdOpen.data.startangle = doorPosition;
				pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
				holdOpen.data.endangle = MVar3;
				(pIVar1)->SendVehicleMessage(*(IVehicleMessage *)&holdOpen);
			}
			holdOpen.data.isslidingdoor = 0;
			holdOpen.data.fForceNonPhysical = 0;
			holdOpen.data.fForcePhysical = 0;
			holdOpen.data.fBlendToPhysics = 1;
			holdOpen.data.fBlendFromPhysics = 0;
			holdOpen.data.partID = doorPart;
			holdOpen.data.delay = 0.3f;
			holdOpen.data.time = 1.5f;
			holdOpen.msgid = eMsgOpenCarDoor;
			pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
			holdOpen.data.startangle = MVar3;
			holdOpen.data.endangle = MVar3;
			(pIVar1)->SendVehicleMessage(*(IVehicleMessage *)&holdOpen);
		}
	}
	return;
