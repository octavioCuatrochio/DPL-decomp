	if (piChar.m_pPointer == nullptr) {
		return false;
	}
	int count = (int)(this->passengers.m_pNext - this->passengers.m_Stack);
	int found = -1;
	for (int i = 0; i < count; i++) {
		if (this->passengers.m_Stack[i].piChar.m_pPointer == piChar.m_pPointer) {
			found = i;
			break;
		}
	}
	if (found == -1) {
		return false;
	}
	CVehicle__sPassengers__sPassenger *last = this->passengers.m_pNext;
	if (found < (int)(last - this->passengers.m_Stack) - 1) {
		this->passengers.m_Stack[found] = last[-1];
	}
	this->passengers.m_pNext[-1].piChar.m_pPointer = nullptr;
	this->passengers.m_pNext[-1].bCanBeDetached = false;
	this->passengers.m_pNext = this->passengers.m_pNext - 1;
	return true;
