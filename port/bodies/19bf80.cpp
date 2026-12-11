	// Hand-written from the asm (0x19bf80). (The felony levels are pushed twice when the character is
	// in the felony manager, as on the PS2.)
	CLifeInstance_Character *p = pMICharacter.m_pPointer;
	if (p == nullptr) {
		return;
	}
	p->DoNotUseIdleAnims(this->m_bDoNotUseIdleAnims);
	if (this->m_bAddToFelonyManager) {
		p->AddToFelonyManager();
		p->SetFelony(this->m_fFelony, (AIFelonySystemPatrolCarTypeEnum)0);
		p->SetFelony(this->m_fGoonFelony, (AIFelonySystemPatrolCarTypeEnum)1);
	} else {
		p->RemoveFromFelonyManager();
	}
	p->SetArmour(this->m_fVulnerability);
	p->SetFelony(this->m_fFelony, (AIFelonySystemPatrolCarTypeEnum)0);
	p->SetFelony(this->m_fGoonFelony, (AIFelonySystemPatrolCarTypeEnum)1);
