	sCVehicleCreationData base;
	sCVehicleCreationDamage damage;
	sCVehicleCreationBullets bullets;
	damage.version = 3;
	damage.size = 0x28;
	bullets.version = 2;
	bullets.size = 0x18;
	base.version = 7;
	base.size = 0x1c;
	base.isblownup = 0;
	base.useRGBtint = 0;
	base.tint = 0;
	base.hasbullets = 0;
	base.hasdamage = 0;
	base.pad16 = 0;
	base.RGBtint[0] = 1.0f;
	base.isoft = 1.0f;
	base.dbar = 0.0f;
	base.bdbar = 0.0f;
	base.RGBtint[2] = 1.0f;
	base.RGBtint[1] = 1.0f;
	damage.pad16 = 0;
	damage.damage[1][1] = 0.0f;
	damage.damage[1][0] = 0.0f;
	damage.damage[0][1] = 0.0f;
	damage.damage[0][0] = 0.0f;
	damage.shotwheel = 0;
	damage.detachwheel = 0;
	damage.detach = 0;
	damage.cdamage = 0.0f;
	damage.window[1] = 0;
	damage.window[0] = 0;
	bullets.pad16 = 0;
	for (int i = 19; i >= 0; i--) {
		bullets.holes[i] = 0;
	}
	base.Fill(this, damage, bullets);
	bool hasDamage = base.hasdamage != 0;
	bool hasBullets = base.hasbullets != 0;
	base.useRGBtint = (this->m_TintIdx == -1) ? 1 : 0;
	base.RGBtint[0] = AP_F4(this->m_Tint.m_Vector)[0];
	base.RGBtint[1] = AP_F4(this->m_Tint.m_Vector)[1];
	base.RGBtint[2] = AP_F4(this->m_Tint.m_Vector)[2];
	base.tint = (this->m_TintIdx != -1) ? ((uint)(uint8_t)this->m_TintIdx & 0xf) : 0;
	base.isoft = this->m_ISoft;
	base.dbar = this->m_IDBar;
	base.bdbar = this->m_BDBar;
	/* pData is a serialised blob: base, then the optional damage and bullet sections */
	uint8_t *out = (uint8_t *)pData;
	memcpy(out, &base, 0x1c);
	out += 0x1c;
	if (hasDamage) {
		memcpy(out, &damage, 0x28);
		out += 0x28;
	}
	if (hasBullets) {
		memcpy(out, &bullets, 0x18);
	}
