	// Hand-written from the asm (0x19e350; jump table 0x432a50).
	if (this->m_piCharacter.m_pPointer != nullptr) {
		return AI__Character__Speed__enumToFloat(AICharacterSpeed, *this->m_piCharacter.m_pPointer);
	}
	switch ((uint32)AICharacterSpeed) {
	case 1: return this->strafeSpeed();
	case 2: return this->walkSpeed();
	case 3: return this->runSpeed();
	case 4: return this->dashSpeed();
	default: return 0.0f;
	}
