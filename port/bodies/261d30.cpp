	CharacterData *pCVar1;
	float fVar2;
	float fVar3;
	float fVar4;
	float fVar5;
	EDriverEmbarkationState EVar6;
	MAv4 MVar7;

	if ((g_ModeFlagTable[(other->m_data).m_onFootStateMachine.m_fullBodyMode] & 4U) == 0) {
		if ((other->m_data).m_health <= 0.0f) {
			return false;
		}
		EVar6 = (other)->GetEmbarkationState();
		if (EVar6 != EDriverEmbarkationState_OutOfVehicle) {
			return false;
		}
		MVar7 = (other)->GetPosition();
		pCVar1 = this->m_data;
		fVar2 = AP_F4(MVar7.m_Vector)[0] - AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0];
		fVar3 = AP_F4(MVar7.m_Vector)[1] - AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1];
		fVar4 = AP_F4(MVar7.m_Vector)[2] - AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2];
		fVar5 = AP_F4(MVar7.m_Vector)[3] - AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3];
		if (AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[0] * fVar2 +
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[1] * fVar3 +
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[2] * fVar4 +
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[3] * fVar5 < 0.0f) {
			return false;
		}
		if (SQRT(fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5) <= 1.1f) {
			if ((other->m_data).m_eRoleInLife != eCharacterRole_Player) {
				return true;
			}
			if (g_PlayerMeleedTimer < 0x14) {
				return false;
			}
			return true;
		}
	}
	return false;
