	// Hand-written from the asm (0x19d6e0).
	AIFelonySystemFelonyManagerClass *fm = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	CCharacter *c = this->m_piCharacter.m_pPointer;
	CAutoPtr_const_ICharacter_int_ ic = {(ICharacter *)c};
	if (c != nullptr && this->m_State.m_bAddToFelonyManager && fm->GetFelonIndex(ic) != -1) {
		ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->SetFelonyLevel(ic, fFelony, eFelonyType);
	}
	if (eFelonyType != 0) {
		this->m_State.m_fGoonFelony = fFelony;
	} else {
		this->m_State.m_fFelony = fFelony;
	}
