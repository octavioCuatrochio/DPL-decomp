	if (pVehicle->m_pDSecs != nullptr) {
		float totalDamage[2] = {0.0f, 0.0f};
		float totalCdamage = 0.0f;
		for (int i = 0; i < pVehicle->m_NumDS; i++) {
			cDamageSection &dsec = pVehicle->m_pDSecs->m_DSecs[i];
			if ((ushort)dsec.state < 4) {
				totalDamage[0] = totalDamage[0] + dsec.damage[0];
				totalDamage[1] = totalDamage[1] + dsec.damage[1];
				totalCdamage = totalCdamage + dsec.Cdamage;
			} else {
				totalDamage[0] = totalDamage[0] + 1.0f;
				totalDamage[1] = totalDamage[1] + 1.0f;
				totalCdamage = totalCdamage + (1.0f < dsec.Cdamage ? dsec.Cdamage : 1.0f);
				if (i < 0x20) {
					this->detach = this->detach | (1u << (i & 0x1f));
				}
			}
			if (i < 0x20) {
				unsigned char windowState = (unsigned char)dsec.window.state;
				if (windowState == 1) {
					this->window[0] = this->window[0] | (1u << (i & 0x1f));
				} else if (windowState == 2) {
					this->window[1] = this->window[1] | (1u << (i & 0x1f));
				}
			}
		}
		float average0 = totalDamage[0] / (float)pVehicle->m_NumDS;
		float average1 = totalDamage[1] / (float)pVehicle->m_NumDS;
		this->damage[0][0] = pVehicle->m_fCrumple[0][0] < average0 ? average0 : pVehicle->m_fCrumple[0][0];
		this->damage[0][1] = pVehicle->m_fCrumple[0][1] < average1 ? average1 : pVehicle->m_fCrumple[0][1];
		this->damage[1][0] = pVehicle->m_fCrumple[1][0] < average0 ? average0 : pVehicle->m_fCrumple[1][0];
		this->cdamage = totalCdamage;
		this->damage[1][1] = pVehicle->m_fCrumple[1][1] < average1 ? average1 : pVehicle->m_fCrumple[1][1];
	}
	for (uint wheel = 0; wheel < 8; wheel++) {
		if (pVehicle->m_damagewheels.damagewheel[wheel].bOff != false) {
			this->detachwheel = this->detachwheel | (uint16)(1 << (wheel & 0x1f));
		}
		if (pVehicle->m_damagewheels.damagewheel[wheel].bShot != false) {
			this->shotwheel = this->shotwheel | (uint16)(1 << (wheel & 0x1f));
		}
	}
	return 0.125f <= this->damage[0][0] || 0.125f <= this->damage[0][1] || 0.125f <= this->damage[1][0] ||
	       0.125f <= this->damage[1][1] || this->detach != 0 || (this->detachwheel | this->shotwheel) != 0 ||
	       0.03125f <= this->cdamage || this->window[0] != 0 || this->window[1] != 0;
