	switch(this->m_overlayMode) {
	case eOnFootOverlayMode_IdleMode:
		this->IdleOverlayMode();
		break;
	case eOnFootOverlayMode_CrouchHoldMode:
		this->CrouchHoldOverlayMode();
		break;
	case eOnFootOverlayMode_CrouchAimMode:
		this->CrouchAimOverlayMode();
		break;
	case eOnFootOverlayMode_CrouchWalkAimMode:
		this->CrouchWalkAimOverlayMode();
		break;
	case eOnFootOverlayMode_WalkHoldMode:
		this->WalkHoldOverlayMode();
		break;
	case eOnFootOverlayMode_WalkAimMode:
		this->WalkAimOverlayMode();
		break;
	case eOnFootOverlayMode_StationaryVerticalAimMode:
		this->StationaryVerticalAimOverlayMode();
		break;
	case eOnFootOverlayMode_StrafeVerticalAimMode:
		this->StrafeVerticalAimOverlayMode();
		break;
	case eOnFootOverlayMode_ReloadShotGunMode:
		this->ReloadShotGunOverlayMode();
		break;
	case eOnFootOverlayMode_CockShotGunMode:
		this->CockShotGunOverlayMode();
		break;
	case eOnFootOverlayMode_CockShotGunAfterShootMode:
		this->CockShotGunAfterShootOverlayMode();
		break;
	case eOnFootOverlayMode_CockShotGunAfterShoot2Mode:
		this->CockShotGunAfterShootOverlay2Mode();
		break;
	case eOnFootOverlayMode_IdleAnimationMode:
		this->IdleAnimationOverlayMode();
		break;
	case eOnFootOverlayMode_DeadMode:
		this->DeadOverlayMode();
		break;
	default:
		Pint("Unknown overlay mode %d");
	case eOnFootOverlayMode_NULLMode:
	}
	return;
