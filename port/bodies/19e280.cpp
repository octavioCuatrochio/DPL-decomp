	// Hand-written from the asm (0x19e280): clamp to [0, 1.5]; the player's character scales by the
	// player's maximum health.
	this->m_health = health;
	if (1.5f < health) {
		this->m_health = 1.5f;
	} else if (health < 0.0f) {
		this->m_health = 0.0f;
	}
	if (this->m_piCharacter.m_pPointer == nullptr) {
		return;
	}
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer((EPlayer)0);
	if (player->GetCharacter().m_pPointer == this->m_piCharacter.m_pPointer) {
		this->m_health = this->m_health * ((ILifePlayer *)player)->GetMaxHealth();
	}
	this->m_piCharacter.m_pPointer->SetHealth(this->m_health);
