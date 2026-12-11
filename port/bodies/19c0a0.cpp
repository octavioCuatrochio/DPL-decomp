	// Hand-written from the asm (0x19c0a0).
	CLifeInstance_Character *p = pMICharacter.m_pPointer;
	if (p == nullptr) {
		return;
	}
	this->m_fVulnerability = p->GetArmour();
	this->m_fFelony = p->GetFelony((AIFelonySystemPatrolCarTypeEnum)0);
	this->m_fGoonFelony = p->GetFelony((AIFelonySystemPatrolCarTypeEnum)1);
	this->m_position = p->GetPosition();
	this->m_matrix = p->GetMatrix();
