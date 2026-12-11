	eOnFootFullBodyMode eVar1;
	bool bVar3;
	char cVar4;
	bool bVar5;
	bool bVar6;
	CharacterData *pCVar7;
	float fVar8;
	float fVar9;
	float fVar11;
	CCharacter *pCVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	MAm4 m4TurnMatrix;
	MAm4 MStack_70;

	this->m_data->m_groundMaterial = ground_info.m_material;
	this->m_data->m_standingOnVehicle = false;
	this->m_data->m_floorObject = (PHobject *)nullptr;
	pCVar7 = this->m_data;
	if (ground_info.m_ground_found == false) {
		fVar13 = 0.0f;
		fVar8 = 1.0f;
		fVar9 = 0.0f;
		fVar11 = 0.0f;
	}
	else {
		fVar13 = AP_F4((ground_info.m_floor_normal).m_Vector)[0];
		fVar8 = AP_F4((ground_info.m_floor_normal).m_Vector)[1];
		fVar9 = AP_F4((ground_info.m_floor_normal).m_Vector)[2];
		fVar11 = AP_F4((ground_info.m_floor_normal).m_Vector)[3];
	}
	AP_F4((pCVar7->m_groundNormal).m_Vector)[0] = fVar13;
	AP_F4((pCVar7->m_groundNormal).m_Vector)[1] = fVar8;
	AP_F4((pCVar7->m_groundNormal).m_Vector)[2] = fVar9;
	AP_F4((pCVar7->m_groundNormal).m_Vector)[3] = fVar11;
	bVar3 = this->IsBailing();
	if (bVar3) {
		cVar4 = ground_info.m_ground_found;
	LAB_0025f4d0:
		if (cVar4 == '\x01') {
			if (vu0_cos(vu0_from_bits(0x3fbde44f)) < ABS(AP_F4((this->m_data->m_groundNormal).m_Vector)[1])) {
				cVar4 = ground_info.m_ground_found;
			}
			else if (ground_info.m_floor_object == (PHobject *)nullptr) {
				eVar1 = this->m_fullBodyMode;
				bVar3 = false;
				if ((eVar1 != eOnFootFullBodyMode_BailWaitLandMode) &&
					(eVar1 != eOnFootFullBodyMode_BailFallMode)) {
					bVar3 = eVar1 != eOnFootFullBodyMode_BailWaitTumbleMode;
				}
				if (bVar3) {
					this->SetBailVerticalMode(ground_info.m_relative_velocity, true);
					return;
				}
				cVar4 = ground_info.m_ground_found;
			}
			else {
				cVar4 = ground_info.m_ground_found;
			}
		}
		else {
			cVar4 = ground_info.m_ground_found;
		}
	}
	else {
		bVar3 = this->IsTumbling();
		if (bVar3) {
			cVar4 = ground_info.m_ground_found;
			goto LAB_0025f4d0;
		}
		cVar4 = ground_info.m_ground_found;
	}
	bVar3 = false;
	if (cVar4 != '\0') {
		bVar3 = ground_info.m_floor_position < AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] - 0.7f;
	}
	bVar6 = ground_info.m_ground_found;
	bVar5 = this->IsBailing();
	if ((bVar5) && (this->m_data->m_eRoleInLife == eCharacterRole_Player)) {
		this->m_groundFound = bVar6;
	}
	else {
		bVar6 = this->PlayerDontWalkOffEdgeOfWorld(ground_info);
		if (bVar6) {
			return;
		}
		bVar6 = ground_info.m_ground_found;
		this->PlayerFallingCheckGround(ground_info);
		this->m_groundFound = bVar6;
	}
	if (ground_info.m_ground_found == false) {
		if (this->m_flying == false) {
			bVar6 = this->ReallyWantToFall(ground_info);
			if (!bVar6) {
				this->PushPlayerOffLedge();
				return;
			}
			if (this->m_fullBodyMode - eOnFootFullBodyMode_HitByCarMode < 2) {
				this->m_flying = true;
			}
			if ((g_ModeFlagTable[this->m_fullBodyMode] & 8U) == 0) {
				bVar6 = (this->m_character)->IsStandingOnMissionTruck();
				if (bVar6) {
					return;
				}
				if ((this->m_data->m_eRoleInLife != eCharacterRole_Player) ||
					(bVar6 = false, 9 < g_PlayerFallTimer)) {
					bVar6 = true;
				}
				if (bVar6) {
					this->SetVerticalFallMode(bVar3, true);
					return;
				}
				return;
			}
			bVar3 = this->IsTumbling();
			if ((!bVar3) && (bVar3 = this->IsBailing(), !bVar3)) {
				return;
			}
			fVar13 = -3.40282347e+38f;
			this->m_flying = true;
		}
		else {
			bVar3 = this->IsTumbling();
			if (!bVar3) {
				return;
			}
			fVar13 = -3.40282347e+38f;
		}
		this->m_groundHeight = fVar13;
		return;
	}
	this->m_groundHeight = ground_info.m_floor_position;
	if (this->m_flying == false) {
		this->m_data->m_floorObject = ground_info.m_floor_object;
		((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->JumpOnCarCallBack(CAutoPtr_const_ICharacter_int_{(ICharacter *)this->m_character}, ground_info.m_floor_object);
		fVar13 = AP_F4((ground_info.m_floor_velocity).m_Vector)[0];
		fVar8 = AP_F4((ground_info.m_floor_velocity).m_Vector)[1];
		fVar9 = AP_F4((ground_info.m_floor_velocity).m_Vector)[2];
		fVar11 = AP_F4((ground_info.m_floor_velocity).m_Vector)[3];
		if (9.9999994e-11f <= fVar13 * fVar13 + fVar8 * fVar8 + fVar9 * fVar9 + fVar11 * fVar11) {
			pCVar7 = this->m_data;
			fVar15 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1];
			fVar14 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2];
			fVar16 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3];
			AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0] =
					AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0] + fVar13 * 0.033333335f * 0.7f;
			AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] = fVar15 + fVar8 * 0.033333335f * 0.7f;
			AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2] = fVar14 + fVar9 * 0.033333335f * 0.7f;
			AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3] = fVar16 + fVar11 * 0.033333335f * 0.7f;
			bVar3 = this->IsTumbling();
			this->m_data->m_standingOnVehicle = !bVar3;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		if (AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] == ground_info.m_floor_position) {
			pCVar12 = this->m_character;
		}
		else {
			bVar3 = this->OkayToSnapToGround(ground_info);
			if (bVar3) {
				AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = ground_info.m_floor_position;
				pCVar12 = this->m_character;
			}
			else {
				pCVar12 = this->m_character;
			}
		}
		bVar3 = pCVar12->IsDead();
		if (bVar3) {
			if (this->m_data->m_floorObject == (PHobject *)nullptr) {
				if ((this->m_fullBodyMode == eOnFootFullBodyMode_DeadFinnishedMode) ||
					(this->m_fullBodyMode == eOnFootFullBodyMode_HitByCar2Mode)) {
					this->m_data->m_deadLyingOnGround = true;
					fVar13 = AP_F4((ground_info.m_floor_ang_velocity).m_Vector)[1];
				}
				else {
					fVar13 = AP_F4((ground_info.m_floor_ang_velocity).m_Vector)[1];
				}
			}
			else {
				fVar13 = AP_F4((ground_info.m_floor_ang_velocity).m_Vector)[1];
			}
		}
		else {
			fVar13 = AP_F4((ground_info.m_floor_ang_velocity).m_Vector)[1];
		}
		if ((1e-05f < fVar13) || (fVar13 < -1e-05f)) {
			bVar3 = this->IsTumbling();
			this->m_data->m_standingOnVehicle = !bVar3;
			((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(AP_F4((ground_info.m_floor_ang_velocity).m_Vector)[1] * 0.033333335f);
			pCVar7 = this->m_data;
			MStack_70 = pCVar7->m_m4Matrix * m4TurnMatrix;
			(pCVar7->m_m4Matrix) = MStack_70;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		if (pCVar7->m_eRoleInLife != eCharacterRole_Player) {
			return;
		}
		if (pCVar7->m_floorObject != (PHobject *)nullptr) {
			return;
		}
		if (0.712f <= AP_F4((pCVar7->m_groundNormal).m_Vector)[1]) {
			return;
		}
		if ((g_ModeFlagTable[this->m_fullBodyMode] & 8U) != 0) {
			return;
		}
		bVar3 = false;
		if (this->m_fullBodyMode != eOnFootFullBodyMode_SlideMode) {
			bVar3 = this->IsBigSlope(ground_info.m_floor_normal);
		}
		if (bVar3 == false) {
			return;
		}
		this->SetSlideMode();
		return;
	}
	pCVar7 = this->m_data;
	fVar13 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1];
	if (ground_info.m_floor_position < AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] + fVar13 * 0.033333335f
		) {
		return;
	}
	if (((fVar13 < -15.0f) && (pCVar7->m_eRoleInLife == eCharacterRole_Player)) &&
		(ground_info.m_water_intercept < ground_info.m_floor_position)) {
		this->m_character->CCharacter::SubtractDamage((-fVar13 - 15.0f) * 0.2f, true);
	}
	bVar3 = this->IsBailing();
	if (bVar3) {
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = ground_info.m_floor_position;
		fVar13 = -3.40282347e+38f;
		fVar8 = AP_F4((ground_info.m_floor_velocity).m_Vector)[0];
		fVar9 = AP_F4((ground_info.m_floor_velocity).m_Vector)[1];
		fVar11 = AP_F4((ground_info.m_floor_velocity).m_Vector)[2];
		fVar15 = AP_F4((ground_info.m_floor_velocity).m_Vector)[3];
		if (9.9999994e-11f <= fVar8 * fVar8 + fVar9 * fVar9 + fVar11 * fVar11 + fVar15 * fVar15) {
			this->m_data->m_floorObject = (PHobject *)nullptr;
			this->m_flying = true;
			this->m_groundHeight = fVar13;
			cVar4 = this->m_flying;
			goto LAB_0025f7a8;
		}
		this->m_data->m_floorObject = ground_info.m_floor_object;
		this->m_flying = false;
		pCVar12 = this->m_character;
	}
	else {
		this->m_data->m_floorObject = ground_info.m_floor_object;
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = ground_info.m_floor_position;
		this->IsTumbling();
		this->m_flying = false;
		pCVar12 = this->m_character;
	}
	((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->JumpOnCarCallBack(CAutoPtr_const_ICharacter_int_{(ICharacter *)pCVar12}, ground_info.m_floor_object);
	cVar4 = this->m_flying;
	LAB_0025f7a8:
	if (cVar4 == '\0') {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
	}
	return;
