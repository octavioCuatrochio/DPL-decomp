	// Hand-written from the asm (0x19f840).
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c != nullptr) {
		return c->GetTargettablePosition();
	}
	return this->GetPosition();   // own IGetPosition::GetPosition() (vtable slot 3 of the +0xc base)
