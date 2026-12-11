	if (m_data.m_eRoleInLife == eCharacterRole_Player) {
		IPlayer *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayer(EPlayer1);
		CAutoPtr_IPlayerDriverBehaviour_int_ driverBehaviour = player->GetDriverBehaviour();
		if (driverBehaviour.m_pPointer->IsFreeAiming()) {
			float sf = ((float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - m_data.m_fLastStepTime) * 29.999998f;
			const float *current = AP_F4(_10CCharacter_Static_vecPlayerLOSCurrent.m_Vector);
			const float *previous = AP_F4(_10CCharacter_Static_vecPlayerLOSPrevious.m_Vector);
			if (0.0f <= current[0] * previous[0] + current[1] * previous[1] + current[2] * previous[2]) {
				MAv4 lineOfSight;
				for (int lane = 0; lane < 4; lane++) {
					AP_F4(lineOfSight.m_Vector)[lane] = (previous[lane] * 1.0f - previous[lane] * sf) + current[lane] * sf;
				}
				return lineOfSight;
			}
			return _10CCharacter_Static_vecPlayerLOSCurrent;
		}
	}
	return m_data.m_cLineOfSight.GetLineOfSightInterp();
