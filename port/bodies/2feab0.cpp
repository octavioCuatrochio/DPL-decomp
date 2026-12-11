	// Hand-written from the asm (0x2feab0).
	uint n = (uint)(this->list.m_pNext - this->list.m_Stack);
	for (uint i = 0; i < n; i++) {
		if (incoming == this->list.m_Stack[i].incoming) {
			return i;
		}
	}
	return 0xffffffff;
