	if (this->m_overlayMode == eOverlayMode_CloseDoor) {
		return;
	}
	if (this->m_bCloseDoorOn == false) {
		ResetDoorTimer();
	}
	CAutoPtr_IVehicle_int_ vehicle = this->m_character->GetVehicle();
	if (vehicle.m_pPointer != nullptr) {
		vehicle = this->m_character->GetVehicle();
		CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle.m_pPointer->GetSpecification();
		tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
		tVSCTEntry *entry = ((CVSCTManager *)(_7hamster_g_aSingletons[0xc3]))->GetVSCTEntry(vehicleType);
		if (entry != nullptr && strncasecmp((const char *)entry->textName, "negotiator", 0x11) == 0) {
			CancelDrawWeapon();
			return;
		}
	}
	IWeapon *requested = (this->m_data->m_requestedDrawWeapon).m_pPointer;
	if (requested != nullptr) {
		(this->m_nextWeapon).m_pPointer = requested;
	}
	if (this->m_data->m_animDriveType == None) {
		(this->m_nextWeapon).m_pPointer = nullptr;
	}
	if ((this->m_nextWeapon).m_pPointer == nullptr) {
		CancelDrawWeapon();
		return;
	}
	LockDoor();
	this->m_data->m_weaponAnimType = eWeaponAnimType_1Handed;
	AnimLib__Id *propId = &_13CharacterData_s_idPropNone;
	if ((this->m_data->m_vehicle).m_pPointer != nullptr) {
		eCharPositionType position = this->m_data->m_animPositionType;
		if (position == eCharPositionType_Driver) {
			propId = &_13CharacterData_s_idPropLeftHand;
		} else if (eCharPositionType_GenericPosition < position && position < eCharPositionType_BackLeft) {
			propId = &_13CharacterData_s_idPropRightHand;
		}
	}
	this->m_data->m_weaponPropLocator = (uint32)(*propId);
	PlayFullBodyAnim(eAnimType_DrawGun, false);
	this->m_overlayMode = eOverlayMode_None;
	this->m_mode = eMode_DrawWeapon;
	ResetOverlayTimer();
	this->m_bSmashWindow = true;
