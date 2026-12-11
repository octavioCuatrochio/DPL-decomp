	switch(this->m_fullBodyMode) {
	case eOnFootFullBodyMode_IdleMode:
		this->IdleMode();
		break;
	case eOnFootFullBodyMode_DeadStartMode:
		this->DeadStartMode();
		break;
	case eOnFootFullBodyMode_DeadEndMode:
		this->DeadEndMode();
		break;
	case eOnFootFullBodyMode_DeadFinnishedMode:
		this->DeadFinnishedMode();
		break;
	case eOnFootFullBodyMode_WalkMode:
		this->WalkMode();
		break;
	case eOnFootFullBodyMode_CrouchMode:
		this->CrouchMode();
		break;
	case eOnFootFullBodyMode_CrouchBreathingMode:
		this->CrouchBreathingMode();
		break;
	case eOnFootFullBodyMode_CrouchStandMode:
		this->CrouchStandMode();
		break;
	case eOnFootFullBodyMode_CrouchWalkMode:
		this->CrouchWalkMode();
		break;
	case eOnFootFullBodyMode_CrouchTurnMode:
		this->CrouchTurnMode();
		break;
	case eOnFootFullBodyMode_StrafeStandMode:
		this->StrafeStandMode();
		break;
	case eOnFootFullBodyMode_StrafeMode:
		this->StrafeMode();
		break;
	case eOnFootFullBodyMode_EnterVehicleMode:
		this->EnterVehicleMode();
		break;
	case eOnFootFullBodyMode_EnterWalkMode:
		this->EnterWalkMode();
		break;
	case eOnFootFullBodyMode_DrawWeaponMode:
		this->DrawWeaponMode();
		break;
	case eOnFootFullBodyMode_HolsterWeaponMode:
		this->HolsterWeaponMode();
		break;
	case eOnFootFullBodyMode_ExitVehicleMode:
		this->ExitVehicleMode();
		break;
	case eOnFootFullBodyMode_BikeCrashWaitLandMode:
		this->BikeCrashWaitLandMode();
		break;
	case eOnFootFullBodyMode_BikeDieMode:
		this->BikeDieMode();
		break;
	case eOnFootFullBodyMode_BikeHijackMode:
		this->BikeHijackMode();
		break;
	case eOnFootFullBodyMode_BikeHijackWaitLandMode:
		this->BikeHijackWaitLandMode();
		break;
	case eOnFootFullBodyMode_BailMode:
		this->BailMode();
		break;
	case eOnFootFullBodyMode_BailFallMode:
		this->BailFallMode();
		break;
	case eOnFootFullBodyMode_BailWaitLandMode:
		this->BailWaitLandMode();
		break;
	case eOnFootFullBodyMode_BailWaitTumbleMode:
		this->BailWaitTumbleMode();
		break;
	case eOnFootFullBodyMode_BailWaitGetUpMode:
		this->BailWaitGetUpMode();
		break;
	case eOnFootFullBodyMode_VerticalFallWaitLandMode:
		this->VerticalFallWaitLandMode();
		break;
	case eOnFootFullBodyMode_VerticalFallGetUpMode:
		this->VerticalFallGetUpMode();
		break;
	case eOnFootFullBodyMode_SlideMode:
		this->SlideMode();
		break;
	case eOnFootFullBodyMode_HitByCarMode:
		this->HitByCarMode();
		break;
	case eOnFootFullBodyMode_HitByCar2Mode:
		this->HitByCar2Mode();
		break;
	case eOnFootFullBodyMode_HitByCarGetUpMode:
		this->HitByCarGetUpMode();
		break;
	case eOnFootFullBodyMode_MeleeMode:
		this->MeleeMode();
		break;
	case eOnFootFullBodyMode_ReceiveMeleeMode:
		this->ReceiveMeleeMode();
		break;
	case eOnFootFullBodyMode_ReceiveMeleeStayDownMode:
		this->ReceiveMeleeStayDownMode();
		break;
	case eOnFootFullBodyMode_ReceiveMeleeGetUpMode:
		this->ReceiveMeleeGetUpMode();
		break;
	case eOnFootFullBodyMode_GetOutWayMode:
		this->GetOutWayMode();
		break;
	case eOnFootFullBodyMode_ArrestedMode:
		this->ArrestedMode();
		break;
	case eOnFootFullBodyMode_PlayMissionAnimationMode:
		this->PlayMissionAnimationMode();
		break;
	case eOnFootFullBodyMode_ExitMissionTruckMode:
		this->ExitMissionTruckMode();
		break;
	case eOnFootFullBodyMode_ExitMissionTruck2Mode:
		this->ExitMissionTruck2Mode();
		break;
	case eOnFootFullBodyMode_ExitMissionTruckWalkMode:
		this->ExitMissionTruckWalkMode();
		break;
	case eOnFootFullBodyMode_DryOffMode:
		this->DryOffMode();
		break;
	default:
		Pint("Unknown full body mode %d");
	case eOnFootFullBodyMode_NULLMode:
	}
	return;
