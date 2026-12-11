	eOnFootFullBodyMode eVar2;
	bool bVar3;
	CAutoPtr_const_IWeapon_int_ CVar4;

	if (this->m_data->m_embarkationState != EDriverEmbarkationState_OutOfVehicle) {
		return true;
	}
	bVar3 = (this->m_character)->IsDead();
	if (((!bVar3) &&
			(CVar4 = (this->m_character)->GetWeapon(), CVar4.m_pPointer == (IWeapon *)nullptr))
		&& (this->m_data->m_floorObject == (PHobject *)nullptr)) {
		eVar2 = this->m_fullBodyMode;
		if (((((eVar2 == eOnFootFullBodyMode_BailFallMode) ||
					(eVar2 == eOnFootFullBodyMode_BikeCrashWaitLandMode)) ||
				((eVar2 == eOnFootFullBodyMode_BailMode ||
					((eVar2 == eOnFootFullBodyMode_BailWaitLandMode ||
					(eVar2 == eOnFootFullBodyMode_BailWaitTumbleMode)))))) ||
				(eVar2 == eOnFootFullBodyMode_BikeHijackMode)) ||
			((((eVar2 == eOnFootFullBodyMode_BikeHijackWaitLandMode ||
					(eVar2 == eOnFootFullBodyMode_HitByCarMode)) ||
				(eVar2 == eOnFootFullBodyMode_HitByCar2Mode)) ||
				((eVar2 == eOnFootFullBodyMode_VerticalFallWaitLandMode ||
				(bVar3 = false, eVar2 == eOnFootFullBodyMode_SlideMode)))))) {
			bVar3 = true;
		}
		if ((!bVar3) && (bVar3 = false, this->m_data->m_stepDidCollisionCount == '\0'))
		goto LAB_00261c54;
	}
	bVar3 = true;
	LAB_00261c54:
	if (bVar3) {
		bVar3 = true;
	}
	else {
		bVar3 = (bool)(((byte)(g_ModeFlagTable[this->m_fullBodyMode] >> 6) ^ 1) & 1);
	}
	return bVar3;
