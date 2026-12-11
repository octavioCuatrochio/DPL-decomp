	// Hand-written from the asm (0x19c650). Feature 2 (head) is 0.45 above the position.
	MAv4 p;
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c != nullptr) {
		p = c->GetPosition();
	} else {
		MAm4 m = this->m_SpoolHandler.GetMatrix();
		p.m_Vector = m.m_Matrix.col[3];
	}
	if ((int)eFeature == 2) {
		AP_F4(p.m_Vector)[1] = AP_F4(p.m_Vector)[1] + 0.45f;
	}
	return p;
