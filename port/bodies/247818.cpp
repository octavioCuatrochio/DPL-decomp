	if (this->m_overlayMode == eOverlayMode_Shunt) {
		return;
	}
	if (fAnimSpeed <= -3.4028235e38f) {
		return;
	}
	eAnimType anim;
	if (bAiming) {
		if (fAnimSpeed <= 0.0f) {
			if (fAnimSpeed < 0.0f) {
				PlayOverlayAnim(eAnimType_AimShuntRear, false, 0.2f, -fAnimSpeed, 0.0f);
			}
			this->m_overlayMode = eOverlayMode_Shunt;
			ResetOverlayTimer();
			return;
		}
		anim = eAnimType_AimShunt;
	} else {
		anim = eAnimType_Shunt;
		if (fAnimSpeed <= 0.0f) {
			if (0.0f <= fAnimSpeed) {
				this->m_overlayMode = eOverlayMode_Shunt;
				ResetOverlayTimer();
				return;
			}
			fAnimSpeed = -fAnimSpeed;
			anim = eAnimType_ShuntRear;
		}
	}
	PlayOverlayAnim(anim, false, 0.2f, fAnimSpeed, 0.0f);
	this->m_overlayMode = eOverlayMode_Shunt;
	ResetOverlayTimer();
