	uint32 events = (this->m_data->m_piAnimControl).m_pPointer->GetAnimationEvents();
	if (events == 0) {
		return;
	}
	if ((events & 2) != 0) {
		if (this->m_bSmashWindow == true) {
			SmashWindow(true);
		}
		CAutoPtr_IWeapon_int_ weapon;
		weapon.m_pPointer = (this->m_nextWeapon).m_pPointer;
		if (weapon.m_pPointer == nullptr) {
			if (this->m_overlayMode != eOverlayMode_SwapWeapon && this->m_overlayMode != eOverlayMode_ReloadWeapon) {
				this->m_character->InvalidateWeapon();
				(this->m_data->m_p_target).m_pPointer->Invalidate();
				this->m_data->m_weaponAnimType = eWeaponAnimType_None;
				this->m_data->m_weaponPropLocator = (uint32)_13CharacterData_s_idPropNone;
			}
		} else if (this->m_bReload == false) {
			this->m_character->CopyWeapon(weapon);
			if (this->m_character->ValidWeapon() && this->m_data->m_realWeapon.CanReload()) {
				this->m_data->m_realWeapon.Reload();
				if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
					MAv4 position = this->m_character->GetPosition();
					((CGunSoundManager *)(_7hamster_g_aSingletons[99]))->Reload(position, this->m_data->m_realWeapon.GetWeaponType());
				}
			}
			(this->m_nextWeapon).m_pPointer = nullptr;
		} else {
			this->m_data->m_realWeapon.Reload();
			this->m_bReload = false;
			(this->m_nextWeapon).m_pPointer = nullptr;
		}
	}
	if ((events & 8) != 0) {
		this->m_character->InvalidateWeapon();
		(this->m_data->m_p_target).m_pPointer->Invalidate();
	}
	if ((events & 0x2000000) != 0 && (this->m_nextWeapon).m_pPointer != nullptr) {
		if (this->m_bReload == true) {
			this->m_data->m_realWeapon.Reload();
			this->m_bReload = false;
		}
		(this->m_nextWeapon).m_pPointer = nullptr;
	}
