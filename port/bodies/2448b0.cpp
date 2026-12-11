	if ((uint)(this->m_overlayMode - eOverlayMode_AimWeapon) < 3) {
		if (this->m_data->m_overlayAnim.IsPlaying()) {
			MAv4 basePosition;
			MAv4 direction;
			if ((this->m_data->m_p_target).m_pPointer->IsValid()) {
				// shoot at the target
				basePosition = this->m_character->GetShootPosition();
				MAv4 targetPosition = (this->m_data->m_p_target).m_pPointer->GetPosition();
				float *base = AP_F4(basePosition.m_Vector);
				float *to = AP_F4(targetPosition.m_Vector);
				float delta[4];
				for (int i = 0; i < 4; i++) {
					delta[i] = to[i] - base[i];
				}
				float lengthSq = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] + delta[3] * delta[3];
				float inverseLength = 1.0f / sqrtf(lengthSq);
				for (int i = 0; i < 4; i++) {
					AP_F4(direction.m_Vector)[i] = delta[i] * inverseLength;
				}
			} else {
				// shoot along the line of sight
				direction = this->m_character->GetLineOfSight();
				basePosition = this->m_character->GetShootPosition();
			}
			Ckillkillkill *killer = (Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]);
			CAutoPtr_ICharacter_int_ shooter;
			shooter.m_pPointer = (ICharacter *)this->m_character;
			if (this->m_data->m_requestedCheckTarget == false) {
				CAutoPtr_const_ICharacter_int_ ignore;
				ignore.m_pPointer = (ICharacter *)this->m_character;
				killer->FakeShoot(basePosition, direction, this->m_character->GetWeaponType(), ignore);
			} else {
				CAutoPtr_IWeapon_int_ weapon;
				weapon.m_pPointer = (IWeapon *)&this->m_data->m_realWeapon;
				CAutoPtr_const_BallisticsInfo_int_ ballistics;
				ballistics.m_pPointer = nullptr;
				killer->Shoot(basePosition, direction, weapon, shooter, this->m_data->m_requestedAngularInaccuracy, ballistics);
				this->m_data->m_realWeapon.Shoot();
			}
			// shooting interrupts the breathing additive
			if (this->m_additiveMode[1] == eAdditiveMode_Breathe) {
				eAnimType breatheType;
				if (this->m_data->m_breatheAdditiveAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
					(this->m_data->m_piAnimControl).m_pPointer->StopAnimation(this->m_data->m_breatheAdditiveAnim);
					breatheType = eAnimType_None;
				} else {
					breatheType = eAnimType_Undef;
				}
				this->m_data->m_breatheAdditiveAnimType = breatheType;
				ResetAdditiveTimer();
				this->m_additiveMode[1] = eAdditiveMode_None;
			}
			CharacterData *data = this->m_data;
			if ((uint)(data->m_additiveAnimType + 2) < 2) {
				long recoilAnim;
				eCharPositionType position = data->m_animPositionType;
				if (position == eCharPositionType_Driver) {
					recoilAnim = data->m_realWeapon.IsAutomatic() ? 0xe2 : 0xe1;
				} else if (position < eCharPositionType_Driver) {
					recoilAnim = -1;
				} else {
					recoilAnim = -1;
					if (position < eCharPositionType_BackLeft) {
						recoilAnim = data->m_realWeapon.IsAutomatic() ? 0xe4 : 0xe3;
					}
				}
				if (recoilAnim != -1) {
					(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_additiveSlot, 1.0f);
					MAreal duration = PlayAdditiveAnim((eAnimType)recoilAnim, false, _17InCarStateMachine_s_additiveSlot, 1.0f, 0.0f);
					if (0.0f < duration) {
						ResetAdditiveTimer();
						this->m_bAdditiveTimerOn = true;
						this->m_fAdditiveTimerTarget = duration * 1.125f;
						this->m_data->m_additiveAnim.SetPlaybackSpeed(2.0f);
						this->m_additiveMode[0] = eAdditiveMode_Recoil;
					} else {
						this->m_additiveMode[0] = eAdditiveMode_None;
					}
				}
			}
			// muzzle flash and shell effects for the prop in hand
			data = this->m_data;
			if (data->m_weaponPropLocator != (uint32)_13CharacterData_s_idPropNone) {
				EPropLocatorType propLocator = EPropLocatorType_RightHand_1;
				MAm4 characterMatrix = this->m_character->GetMatrix();
				MAv4 lineOfSight = this->m_character->GetLineOfSight();
				if (this->m_data->m_weaponPropLocator == (uint32)_13CharacterData_s_idPropLeftHand) {
					propLocator = EPropLocatorType_LeftHand_1;
				}
				EWeapons weaponType = this->m_character->GetWeaponType();
				type__6_11361 gadget = this->m_character->GetWeaponGadget();
				ELodHint lod = this->m_data->m_lastDrawLod;
				bool firstPerson = lod == ELodHint_DontDraw || lod == ELodHint_DrawShadowOnly;
				data->m_CharacterRendering.FireWeapon(characterMatrix, lineOfSight, propLocator, weaponType, gadget, firstPerson);
			}
		}
	} else {
		eMode mode = this->m_mode;
		if (mode != eMode_HolsterWeapon && mode != eMode_DrawWeapon && mode != eMode_ReloadWeapon) {
			ResetOverlayTimer();
			if ((this->m_data->m_p_target).m_pPointer->IsValid()) {
				if (this->m_overlayMode != eOverlayMode_TargetWeapon) {
					AimWeapon();
					this->m_overlayMode = eOverlayMode_TargetWeapon;
				}
			} else {
				AimWeapon();
			}
		}
	}
