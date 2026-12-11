	if (door < EVehicleDoor_FrontLeft) {
		return false;
	}
	CAutoPtr_ICharacter_int_ occupant =
		((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->FindEnterExitCharacterInVehicle(this->m_data->m_vehicle, door);
	if (occupant.m_pPointer == nullptr) {
		if (this->m_overlayMode < eOverlayMode_Mission) {
			SetCloseDoorMode(false);
		}
		return true;
	}
	return (CCharacter *)occupant.m_pPointer == this->m_character;
