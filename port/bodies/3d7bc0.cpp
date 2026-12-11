	if (addme.piChar.m_pPointer == nullptr) {
		return false;
	}
	CVehicle__sPassengers__sPassenger *next = this->passengers.m_pNext;
	uint count = (uint)(next - this->passengers.m_Stack);
	if (count < 6) {
		int found = -1;
		for (int i = 0; i < (int)count; i++) {
			if (this->passengers.m_Stack[i].piChar.m_pPointer == addme.piChar.m_pPointer) {
				found = i;
				break;
			}
		}
		if (found == -1) {
			*next = addme;
			this->passengers.m_pNext = next + 1;
			return true;
		}
	}
	return false;
