	if ((this->m_data->m_vehicle).m_pPointer == nullptr) {
		return;
	}
	CCharacterManager *characterManager = (CCharacterManager *)(_7hamster_g_aSingletons[0x71]);
	EVehicleDoor ignoredDoor = EVehicleDoor_Undef;
	if (bIgnoreSeatDoor) {
		ignoredDoor = this->m_data->m_door;
	}
	EVehicleDoor driverDoor = CharacterData::VehicleAnimationPositionToDoor(eCharPositionType_Driver);
	if (!bIgnoreSeatDoor) {
		if (ignoredDoor == EVehicleDoor_Undef) {
			EVehicleDoor currentDoor = this->m_data->m_door;
			if ((currentDoor == driverDoor || currentDoor == EVehicleDoor_FrontRight) &&
			    this->m_overlayMode < eOverlayMode_Mission) {
				CAutoPtr_ICharacter_int_ occupant =
					characterManager->FindEnterExitCharacterInVehicle(this->m_data->m_vehicle, driverDoor);
				if (occupant.m_pPointer == nullptr) {
					SetCloseDoorMode(false);
					ignoredDoor = this->m_data->m_door;
				}
			}
		}
	}
	if (this->m_data->m_door != driverDoor) {
		driverDoor = EVehicleDoor_Undef;
	}
	eCharPositionType type = eCharPositionType_Driver;
	do {
		EVehicleDoor door = CharacterData::VehicleAnimationPositionToDoor(type);
		bool consider = false;
		if (door > EVehicleDoor_None && door != ignoredDoor) {
			consider = door != driverDoor;
		}
		if (consider) {
			CAutoPtr_ICharacter_int_ occupant =
				characterManager->FindEnterExitCharacterInVehicle(this->m_data->m_vehicle, door);
			if (occupant.m_pPointer == nullptr) {
				IVehicle *vehicle = (this->m_data->m_vehicle).m_pPointer;
				CAutoPtr_ICharacter_int_ seated;
				if (door == EVehicleDoor_FrontLeft) {
					seated = vehicle->GetDriver();
				} else if (door < EVehicleDoor_FrontLeft || EVehicleDoor_MiddleRight < door) {
					seated = vehicle->GetDriver();
				} else {
					seated = vehicle->GetPassenger(door);
				}
				if (seated.m_pPointer == nullptr) {
					ePartSubType partSubType;
					if (type == eCharPositionType_FrontRight) {
						partSubType = PST_FRDOOR;
					} else if (eCharPositionType_FrontRight < type) {
						partSubType = PST_BLDOOR;
						if (type != eCharPositionType_RearLeft) {
							partSubType = PST_NONE;
							if (type == eCharPositionType_RearRight) {
								partSubType = PST_BRDOOR;
							}
						}
					} else {
						partSubType = PST_NONE;
						if (type == eCharPositionType_Driver) {
							partSubType = PST_FLDOOR;
						}
					}
					vehicle = (this->m_data->m_vehicle).m_pPointer;
					CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle->GetSpecification();
					int32 index = ((CVehicleSpecification *)spec.m_pPointer)->GetDamagingPartIndex(PT_PANEL, partSubType);
					if (index != -1) {
						eState state = eNormal;
						vehicle = (this->m_data->m_vehicle).m_pPointer;
						IVehicleDamagePart *damagePart = vehicle->GetDamagePart(index);
						if (damagePart != nullptr) {
							state = damagePart->GetState();
						}
						if (state == eNormal || state == eLoose || (bIgnoreDoorState && state != eDetached)) {
							bool isHeld = false;
							sDoorAnimationState doorAnimationState;
							vehicle = (this->m_data->m_vehicle).m_pPointer;
							float openPosition = vehicle->GetDoorOpenPosition(index, partSubType, isHeld, &doorAnimationState);
							if (damagePart != nullptr) {
								state = damagePart->GetState();
							}
							if ((state == eNormal || state == eLoose) && openPosition != 0.0f) {
								float closeTime = bIgnoreSeatDoor ? 0.6f : 0.4f;
								if (closeTime < doorAnimationState.timeleft || doorAnimationState.endangle != 0.0f ||
								    doorAnimationState.duration == 0.0f) {
									sOpenCarDoorInstruction closeDoor;
									closeDoor.msgid = eMsgOpenCarDoor;
									closeDoor.data.isslidingdoor = 0;
									closeDoor.data.fForceNonPhysical = 0;
									closeDoor.data.fForcePhysical = 0;
									closeDoor.data.fBlendToPhysics = 0;
									closeDoor.data.fBlendFromPhysics = 0;
									closeDoor.data.endangle = 0.0f;
									closeDoor.data.partID = partSubType;
									closeDoor.data.delay = -3.4028235e38f;
									closeDoor.data.time = closeTime;
									closeDoor.data.startangle = openPosition;
									(this->m_data->m_vehicle).m_pPointer->SendVehicleMessage(closeDoor);
								}
							}
						}
					}
				}
			}
		}
		type = (eCharPositionType)(type + eCharPositionType_Driver);
	} while (type <= eCharPositionType_FrontRight);
