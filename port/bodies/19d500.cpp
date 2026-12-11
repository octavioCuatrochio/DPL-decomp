	// Hand-written from the asm (0x19d500).
	AIFelonySystemFelonyManagerClass *fm = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	CCharacter *c = this->m_piCharacter.m_pPointer;
	CAutoPtr_const_ICharacter_int_ ic = {(ICharacter *)c};
	if (c == nullptr || fm->GetFelonIndex(ic) == -1) {
		return 0.0f;
	}
	ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
	if (eFelonyType == 0) {
		return ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetCopFelonyLevel(ic);
	}
	return ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetGoonFelonyLevel(ic);
