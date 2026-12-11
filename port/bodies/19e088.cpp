	// Hand-written from the asm (0x19e088): a copy of the live character's weapon state
	// (accuracy counter reset), or of the stored weapon when there is no character.
	// The PS2 inlines CWeapon's copy (vtable + fields); r is the single NRVO return.
	CWeapon r = this->m_weapon;
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c != nullptr) {
		IWeapon *w = c->GetWeapon__c().m_pPointer;
		WeaponData *data = w->GetWeaponData();
		uint32 total = w->totalAmmo();
		uint32 ammo = w->GetAmmo();
		bool infinite = w->HasInfinteAmmo();
		int32 fire = w->fireCounter();
		r.m_weaponData = data;
		r.m_totalAmmo = total;
		r.m_ammo = ammo;
		r.m_bInfiniteClips = infinite;
		r.m_fireCounter = fire;
		r.m_accuracyCounter = 0;
	}
	return r;
