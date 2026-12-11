	// Hand-written from the asm (0x19d790): the manager gets cop felony + amount; the cached cop
	// felony is adjusted and clamped to [0, 1] whatever eFelonyType is.
	AIFelonySystemFelonyManagerClass *fm = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	CCharacter *c = this->m_piCharacter.m_pPointer;
	CAutoPtr_const_ICharacter_int_ ic = {(ICharacter *)c};
	if (c != nullptr && this->m_State.m_bAddToFelonyManager) {
		if (fm->GetFelonIndex(ic) != -1) {
			ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
			float cur = ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetCopFelonyLevel(ic);
			ic.m_pPointer = (ICharacter *)this->m_piCharacter.m_pPointer;
			((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->SetFelonyLevel(ic, cur + fAmount, eFelonyType);
		} else {
			CAutoPtr_const_CCharacter_int_ cc = {this->m_piCharacter.m_pPointer};
			((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->AddFelonySuspect(cc, fAmount, 0.0f, 0, 0, false);
		}
	}
	float f = this->m_State.m_fFelony + fAmount;
	this->m_State.m_fFelony = f;
	if (1.0f < f) {
		this->m_State.m_fFelony = 1.0f;
	}
	if (this->m_State.m_fFelony < 0.0f) {
		this->m_State.m_fFelony = 0.0f;
	}
