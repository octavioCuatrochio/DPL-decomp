	// Hand-written from the asm (0x19f280).
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c == nullptr) {
		return AI__Move__position(gameStepIndex, this->m_initialGameStepIndex, this->m_initialPosition, this->m_positionChangePerGameStep);
	}
	MAm4 m = c->GetMatrix();
	MAv4 r;
	r.m_Vector = m.m_Matrix.col[3];
	return r;
