	this->passengers.m_pNext = this->passengers.m_Stack;
	for (int i = 0; i < 6; i++) {
		this->passengers.m_Stack[i].piChar.m_pPointer = nullptr;
		this->passengers.m_Stack[i].bCanBeDetached = false;
	}
