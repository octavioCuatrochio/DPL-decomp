	// Hand-written from the asm (0x2feb18): index of the smallest age (the last one on ties).
	uint n = (uint)(this->list.m_pNext - this->list.m_Stack);
	if (!((int)n > 0)) {
		return 0xffffffff;
	}
	float best = 3.4028235e38f;   // .rodata 0x44d0c8 = FLT_MAX
	uint result = 0;
	for (uint i = 0; i < n; i++) {
		if (this->list.m_Stack[i].age <= best) {
			best = this->list.m_Stack[i].age;
			result = i;
		}
	}
	return result;
