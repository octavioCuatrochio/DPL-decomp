	int count = (int)(this->passengers.m_pNext - this->passengers.m_Stack);
	if (count != 0 && 0 < (int)max_) {
		int i = 0;
		do {
			pCharacters[i].m_pPointer = this->passengers.m_Stack[i].piChar.m_pPointer;
			i++;
		} while (i < count && i < (int)max_);
	}
	return (uint)count;
