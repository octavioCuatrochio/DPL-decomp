	if (EVehicleDoor_Undef < eCharDoor) {
		int count = (int)(this->passengers.m_pNext - this->passengers.m_Stack);
		for (int i = 0; i < count; i++) {
			ICharacter *character = this->passengers.m_Stack[i].piChar.m_pPointer;
			if (character != nullptr && character->GetVehicleDoor() == eCharDoor) {
				return i;
			}
		}
	}
	return -1;
