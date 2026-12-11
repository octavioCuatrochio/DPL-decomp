	if (this->m_bExploded != false) {
		return;
	}
	SVehicleManipulationPacket pkt;
	pkt.fThrust = rPacket.fThrust;
	pkt.fSteerValue = rPacket.fSteerValue;
	pkt.fBurnout = rPacket.fBurnout;
	pkt.fHornVolume = rPacket.fHornVolume;
	pkt.fLeanFB = rPacket.fLeanFB;
	pkt.bHandbrake = rPacket.bHandbrake;
	pkt.bNitro = rPacket.bNitro;
	pkt.bAction1 = rPacket.bAction1;
	pkt.bBrakeIsPressed = rPacket.bBrakeIsPressed;
	if (this->m_bForcedControl != false) {
		pkt.fThrust = this->m_ForcedInputs.fThrust;
		pkt.fSteerValue = this->m_ForcedInputs.fSteerValue;
		pkt.fBurnout = this->m_ForcedInputs.fBurnout;
		pkt.fHornVolume = this->m_ForcedInputs.fHornVolume;
		pkt.fLeanFB = this->m_ForcedInputs.fLeanFB;
		pkt.bHandbrake = this->m_ForcedInputs.bHandbrake;
		pkt.bNitro = this->m_ForcedInputs.bNitro;
		pkt.bAction1 = this->m_ForcedInputs.bAction1;
		pkt.bBrakeIsPressed = this->m_ForcedInputs.bBrakeIsPressed;
	}
	if (this->Hooked()) {
		if (pkt.fThrust < 0.0f) {
			pkt.fThrust = 0.0f;
		}
		pkt.bHandbrake = false;
	}
	this->m_HornVolume = pkt.fHornVolume;
	if (0.0f < this->m_AcceleratorDisabler && 0.0f < this->m_AcceleratorDisablerTime) {
		float scale = 1.0f - this->m_AcceleratorDisabler / this->m_AcceleratorDisablerTime;
		float scaledBurnout = pkt.fBurnout * scale;
		float scaledThrust = pkt.fThrust * scale;
		pkt.fBurnout = scaledBurnout < pkt.fBurnout ? scaledBurnout : pkt.fBurnout;
		pkt.fThrust = scaledThrust < pkt.fThrust ? scaledThrust : pkt.fThrust;
	}
	bool invincible = false;
	if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
		invincible = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_Invincibility);
	}
	if (!invincible) {
		bool indestructible = false;
		if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
			indestructible = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_IndestructableCars);
		}
		if (!indestructible) {
			bool zeroInputs = true;
			if (this->m_bDead == false) {
				this->QueryVehicleDamageInternal();
				if (this->m_bDead == false) {
					zeroInputs = false;
					CAutoPtr_ICharacter_int_ driver = this->GetDriver();
					if (driver.m_pPointer != nullptr) {
						driver = this->GetDriver();
						if (driver.m_pPointer != nullptr) {
							driver = this->GetDriver();
							if (driver.m_pPointer->IsDead()) {
								zeroInputs = this->m_bForcedControl == false;
							}
						}
					}
				}
			}
			if (zeroInputs) {
				this->m_HornVolume = 0.0f;
				pkt.fThrust = 0.0f;
				pkt.fSteerValue = 0.0f;
				pkt.fBurnout = 0.0f;
				pkt.fHornVolume = 0.0f;
				pkt.fLeanFB = 0.0f;
				pkt.bHandbrake = false;
				pkt.bNitro = false;
				pkt.bAction1 = false;
				pkt.bBrakeIsPressed = false;
			}
		}
	}
	if (((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleHasSirenLights()) {
		if (0.0f < pkt.fHornVolume && this->m_SirenState.debounce <= 0.0f) {
			this->m_SirenState.state = this->m_SirenState.state != true;
			this->ActivateLamp(PST_LSIRENLIGHT1, this->m_SirenState.state, false);
			this->ActivateLamp(PST_LSIRENLIGHT2, this->m_SirenState.state, false);
			this->ActivateLamp(PST_RSIRENLIGHT1, this->m_SirenState.state, false);
			this->ActivateLamp(PST_RSIRENLIGHT2, this->m_SirenState.state, false);
			this->m_SirenState.debounce = 1.0f;
		}
	}
	bool nitroOn = false;
	sCustomCar *customCar = this->m_pChav;
	if (customCar == nullptr) {
		pkt.bNitro = false;
	} else if ((customCar->KitParts >> 0xc & 1) == 0) {
		pkt.bNitro = false;
	} else if (0.0f < customCar->nitro) {
		nitroOn = pkt.bNitro;
	} else {
		pkt.bNitro = false;
	}
	this->m_bNitro = nitroOn;
	this->m_piHandling.m_pPointer->SendManipulationPacket(pkt);
