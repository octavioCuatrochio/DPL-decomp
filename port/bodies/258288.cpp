	if (this->m_data->m_requestedShootWeapon == false) {
		return;
	}
	if (!this->m_character->ValidWeapon()) {
		return;
	}
	if (!this->m_data->m_realWeapon.CanShoot()) {
		return;
	}
	if (this->m_overlayIsBusyTimer != 0) {
		return;
	}
	MAv4 basePosition;
	MAv4 direction;
	if (((CTarget *)(this->m_data->m_p_target).m_pPointer)->IsValid()) {
		basePosition = this->m_character->GetShootPosition();
		AP_F4(basePosition.m_Vector)[3] = 1.0f;
		MAv4 targetPosition = ((CTarget *)(this->m_data->m_p_target).m_pPointer)->GetPosition();
		float *d = AP_F4(direction.m_Vector);
		for (int i = 0; i < 4; i++) {
			d[i] = AP_F4(targetPosition.m_Vector)[i] - AP_F4(basePosition.m_Vector)[i];
		}
		d[3] = 0.0f;
		// PS2: VU0 four-lane dot product, ((x + y) + z) + w
		float length = sqrtf(((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]);
		if (1e-05f < length) {
			float inv = 1.0f / length;
			for (int i = 0; i < 4; i++) {
				d[i] = d[i] * inv;
			}
		}
		else {
			// PS2 packs (1, 0, 0, 1) here
			d[0] = 1.0f;
			d[1] = 0.0f;
			d[2] = 0.0f;
			d[3] = 1.0f;
		}
	}
	else {
		eOnFootFullBodyMode mode = this->m_fullBodyMode;
		if (mode == eOnFootFullBodyMode_StrafeStandMode || mode == eOnFootFullBodyMode_StrafeMode ||
			mode == eOnFootFullBodyMode_CrouchBreathingMode || mode == eOnFootFullBodyMode_CrouchWalkMode) {
			direction = this->m_character->GetLineOfSight();
			AP_F4(direction.m_Vector)[3] = 0.0f;
		}
		else {
			// facing = m4Matrix * (0, 0, 1, 0)
			CharacterData *data = this->m_data;
			for (int i = 0; i < 4; i++) {
				AP_F4(direction.m_Vector)[i] =
					((AP_F4(data->m_m4Matrix.m_Matrix.col[0])[i] * 0.0f + AP_F4(data->m_m4Matrix.m_Matrix.col[1])[i] * 0.0f) +
					 AP_F4(data->m_m4Matrix.m_Matrix.col[2])[i] * 1.0f) + AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i] * 0.0f;
			}
		}
		basePosition = this->m_character->GetShootPosition();
		AP_F4(basePosition.m_Vector)[3] = 1.0f;
	}
	Ckillkillkill *killer = (Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]);
	if (this->m_data->m_requestedCheckTarget == false) {
		CAutoPtr_const_ICharacter_int_ ignore;
		ignore.m_pPointer = (ICharacter *)this->m_character;
		killer->FakeShoot(basePosition, direction, this->m_character->GetWeaponType(), ignore);
	}
	else {
		float inaccuracy = this->m_data->m_requestedAngularInaccuracy;
		if (inaccuracy == -1.0f) {
			inaccuracy = (this->m_character->GetSpeed() / this->m_dashSpeed) * 0.2f;
		}
		CAutoPtr_IWeapon_int_ weapon;
		weapon.m_pPointer = (IWeapon *)&this->m_data->m_realWeapon;
		CAutoPtr_ICharacter_int_ shooter;
		shooter.m_pPointer = (ICharacter *)this->m_character;
		CAutoPtr_const_BallisticsInfo_int_ ballistics;
		ballistics.m_pPointer = nullptr;
		killer->Shoot(basePosition, direction, weapon, shooter, inaccuracy, ballistics);
		this->m_data->m_realWeapon.Shoot();
	}
	CCharacterRendering *rendering = &this->m_data->m_CharacterRendering;
	MAv4 lineOfSight = this->m_character->GetLineOfSight();
	EWeapons weaponType = this->m_character->GetWeaponType();
	type__6_11361 gunType = this->m_character->GetWeaponGadget();
	ELodHint lod = this->m_data->m_lastDrawLod;
	bool firstPerson = (lod == ELodHint_DontDraw) || (lod == ELodHint_DrawShadowOnly);
	rendering->FireWeapon(this->m_data->m_m4Matrix, lineOfSight, EPropLocatorType_RightHand_1, weaponType, gunType,
						  firstPerson);
	float animLength = this->PlayAdditiveAnim(ShootAnimArray[this->m_character->GetWeaponType()]);
	this->m_isShootingTimer = (int)(animLength * 30.0f);
	eOnFootOverlayRequests request;
	if (this->m_data->m_realWeapon.GetAmmo() != 0 &&
		this->m_data->m_realWeapon.GetWeaponType() == eWeapon70_Shotgun) {
		request = eOnFootOverlayRequests_CockShotgunAfterShoot;
	}
	else if (this->m_data->m_realWeapon.GetWeaponType() == eWeapon00_Bullpup) {
		request = eOnFootOverlayRequests_CockShotgunAfterShoot;
	}
	else {
		request = eOnFootOverlayRequests_Aim;
	}
	this->m_overlayRequests = request;
