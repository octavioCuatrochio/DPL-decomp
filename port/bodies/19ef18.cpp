	// Hand-written from the asm (0x19ef18).
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c == nullptr) {
		return this->m_SpoolHandler.GetMatrix();
	}
	return c->GetMovingObject().m_pPointer->GetMatrix();
