	if (piVehicle.m_pPointer != nullptr) {
		bool doorOutOfRange = (door < EVehicleDoor_FrontLeft) || (EVehicleDoor_SideBackRight < door);
		if (!doorOutOfRange) {
			MAreal doorPosition;
			ePartSubType doorPart;
			MAv4 enterPosition;
			CAutoPtr_const_IVehicle_int_ vehicle{piVehicle.m_pPointer};
			bool ignoreDoor = IgnoreDoorOpen(vehicle, door, doorPosition, doorPart, 0.5f);
			GetDoorAnimStartPosition(vehicle, door, !ignoreDoor, enterPosition);
			CAutoPtr_ICharacter_int_ other = this->m_character->GetCharacterByCollision(enterPosition, 1e-05f);
			return other.m_pPointer == nullptr;
		}
	}
	return true;
