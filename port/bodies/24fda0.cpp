	MAreal MVar1;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	int32 partID;
	EEnterExitVehicleReason EVar2;
	float fVar3;
	bool dummy;
	sOpenCarDoorInstruction holdOpen;

	if ((piVehicle.m_pPointer != (IVehicle *)nullptr) && (doorPart != PST_NONE)) {
		this_00 = ((piVehicle.m_pPointer))->GetSpecification();
		partID = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, doorPart);
		if (partID != -1) {
			fVar3 = ((piVehicle.m_pPointer))->GetDoorOpenPosition(partID, doorPart, dummy, (sDoorAnimationState *)nullptr);
			if ((fVar3 == 0.0f) && (fVar3 = 0.8f, bHintClosed)) {
				fVar3 = 0.0f;
			}
			MVar1 = 0.8f;
			if (fVar3 == 0.8f) {
				EVar2 = this->m_eReason;
			}
			else {
				((CVehicleSoundManager *)(_7hamster_g_aSingletons[0x5f]))->CVehicleSoundManager::OpenDoor(CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(piVehicle.m_pPointer)});
				holdOpen.data.time = 0.15f;
				if (this->m_data->m_enterExitReason != eChangeVehicle_Bail) {
					holdOpen.data.time = 0.3f;
				}
				holdOpen.data.isslidingdoor = 0;
				holdOpen.data.fForceNonPhysical = 0;
				holdOpen.data.fForcePhysical = 0;
				holdOpen.data.fBlendToPhysics = 0;
				holdOpen.data.fBlendFromPhysics = 0;
				holdOpen.msgid = eMsgOpenCarDoor;
				holdOpen.data.delay = -3.40282347e+38f;
				holdOpen.data.partID = doorPart;
				holdOpen.data.startangle = fVar3;
				holdOpen.data.endangle = MVar1;
				((piVehicle.m_pPointer))->SendVehicleMessage(*(IVehicleMessage *)&holdOpen);
				EVar2 = this->m_eReason;
			}
			if ((uint)(EVar2 + eChangeVehicle_Undef) < 2) {
				holdOpen.data.isslidingdoor = 0;
				holdOpen.data.fForceNonPhysical = 0;
				holdOpen.data.fForcePhysical = 0;
				holdOpen.data.fBlendToPhysics = 1;
				holdOpen.data.fBlendFromPhysics = 0;
				holdOpen.msgid = eMsgOpenCarDoor;
				holdOpen.data.delay = 0.3f;
				holdOpen.data.time = 1.5f;
				holdOpen.data.endangle = 0.8f;
				holdOpen.data.startangle = 0.8f;
				holdOpen.data.partID = doorPart;
				((piVehicle.m_pPointer))->SendVehicleMessage(*(IVehicleMessage *)&holdOpen);
			}
			else if (this->m_data->m_enterExitReason == eChangeVehicle_Bail) {
				holdOpen.data.delay = BITCAST(MAreal,BITCAST(uint,holdOpen.data.delay) & 0xffffff00);
				holdOpen.msgid = eMsgPanelNoLoose;
				holdOpen.data.partID = doorPart;
				((piVehicle.m_pPointer))->SendVehicleMessage(*(IVehicleMessage *)&holdOpen);
			}
		}
	}
	return;
