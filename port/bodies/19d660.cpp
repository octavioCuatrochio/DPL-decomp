	// Hand-written from the asm (0x19d660).
	AIFelonySystemFelonyManagerClass *fm = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	CCharacter *c = this->m_piCharacter.m_pPointer;
	CAutoPtr_const_ICharacter_int_ ic = {(ICharacter *)c};
	if (c != nullptr && fm->GetFelonIndex(ic) != -1) {
		ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->RemoveFelonySuspect(ic);
	}
	this->m_State.m_bAddToFelonyManager = false;
