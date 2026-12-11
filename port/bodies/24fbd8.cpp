	bool bCloseDoor;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	int32 index;
	IVehicleDamagePart *pIVar2;
	eState doorDamageState;
	float fVar4;
	bool dummy;
	sOpenCarDoorInstruction close;

	if ((piVehicle.m_pPointer != (IVehicle *)nullptr) && (doorPart != PST_NONE)) {
		fVar4 = 0.8f;
		this_00 = ((piVehicle.m_pPointer))->GetSpecification();
		index = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, doorPart);
		if (index != -1) {
			bCloseDoor = true;
			pIVar2 = ((piVehicle.m_pPointer))->GetDamagePart(index);
			if (pIVar2 != (IVehicleDamagePart *)nullptr) {
				doorDamageState = (pIVar2)->GetState();
				if ((doorDamageState == eNormal) || (doorDamageState == eLoose)) {
					fVar4 = ((piVehicle.m_pPointer))->GetDoorOpenPosition(index, doorPart, dummy, (sDoorAnimationState *)nullptr);
					fVar4 = ABS(fVar4);
					if ((fVar4 == 0.0f) && (fVar4 = 0.8f, bHintClosed)) {
						fVar4 = 0.0f;
					}
				}
				else {
					bCloseDoor = false;
				}
			}
			if (bCloseDoor) {
				close.data.isslidingdoor = 0;
				close.data.fForceNonPhysical = 0;
				close.data.fForcePhysical = 0;
				close.data.fBlendToPhysics = 0;
				close.data.fBlendFromPhysics = 0;
				close.msgid = eMsgOpenCarDoor;
				close.data.delay = -3.40282347e+38f;
				close.data.time = 0.38f;
				close.data.endangle = 0.0f;
				close.data.partID = doorPart;
				close.data.startangle = fVar4;
				((piVehicle.m_pPointer))->SendVehicleMessage(*(IVehicleMessage *)&close);
			}
		}
	}
	return;
