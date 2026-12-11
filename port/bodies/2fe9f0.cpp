	// Hand-written from the asm (0x2fe9f0). The element count is re-read every iteration.
	for (uint i = 0; i < (uint)(this->list.m_pNext - this->list.m_Stack); i++) {
		this->list.m_Stack[i].age = this->list.m_Stack[i].age + time;
	}
