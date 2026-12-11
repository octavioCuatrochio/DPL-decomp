	// Hand-written from the asm (0x19d5a8).
	AIFelonySystemFelonyManagerClass *fm = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	CCharacter *c = this->m_piCharacter.m_pPointer;
	CAutoPtr_const_ICharacter_int_ ic = {(ICharacter *)c};
	if (c != nullptr && fm->GetFelonIndex(ic) == -1) {
		CAutoPtr_const_CCharacter_int_ cc = {this->m_piCharacter.m_pPointer};
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->AddFelonySuspect(cc, 0.0f, 0.0f, 0, 0, false);
		ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->SetFelonyLevel(ic, this->m_State.m_fFelony, (AIFelonySystemPatrolCarTypeEnum)0);
	}
	this->m_State.m_bAddToFelonyManager = true;
