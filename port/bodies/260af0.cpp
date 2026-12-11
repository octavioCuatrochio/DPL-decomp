	void phLineCollision(PHengine *, PHLineCollisionParameters *, PHLineCollisionResult *, int, float, BPStaticOverlaps *, BPStaticOverlaps *, unsigned int);  // TODO: not declared in dpl.h (phLineCollision)
	IPlayer *pIVar1;
	CAutoPtr_IPlayerDriverBehaviour_int_ CVar2;
	CharacterData *pCVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult lineResult;

	fVar8 = 1.0f;
	fVar7 = 0.0f;
	fVar4 = 0.0f;
	fVar5 = 0.0f;
	g_SlideTimer = g_SlideTimer + 1;
	g_AverageSlideVel =
			g_AverageSlideVel * 0.5f +
			(g_PrevHeight - AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1]) * 0.5f;
	if ((g_AverageSlideVel < 0.0f) || (0xf0 < g_SlideTimer)) {
		pIVar1 = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
		CVar2 = (pIVar1)->GetDriverBehaviour();
		((CVar2.m_pPointer))->PlayerIsStuck();
		pCVar3 = this->m_data;
	}
	else {
		pCVar3 = this->m_data;
	}
	g_PrevHeight = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[1];
	lineParams.length = 40.0f;
	AP_F4(lineParams.point.m_Vector)[0] = fVar5 + AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[0];
	AP_F4(lineParams.point.m_Vector)[2] = fVar7 + AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[2];
	AP_F4(lineParams.direction.m_Vector)[0] = 0.0f;
	AP_F4(lineParams.point.m_Vector)[3] = fVar8 - fVar8;
	fVar5 = 0.0f;
	AP_F4(lineParams.point.m_Vector)[1] = fVar4 + AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[1] + 20.0f;
	lineParams.lineCheck = 0x1ff;
	AP_F4(lineParams.direction.m_Vector)[1] = -1.0f;
	AP_F4(lineParams.direction.m_Vector)[2] = 0.0f;
	lineParams.exclude = (PHobject *)nullptr;
	phLineCollision(g_physics_engine,&lineParams,&lineResult,1,0.0f,(BPStaticOverlaps *)nullptr,
									(BPStaticOverlaps *)nullptr,4);
	if (lineResult.result == 2) {
		fVar4 = lineResult.intercept - 20.0f;
		if (lineResult.intercept - 20.0f < -1.0f) {
			fVar4 = fVar5;
		}
		if (1.0f < fVar4) {
			fVar4 = 1.0f;
		}
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] =
				AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] - fVar4;
		pCVar3 = this->m_data;
		fVar5 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0];
		fVar4 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1];
		fVar7 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2];
		fVar6 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3];
		fVar5 = SQRT(fVar5 * fVar5 + fVar4 * fVar4 + fVar7 * fVar7 + fVar6 * fVar6) * 1.02f;
		if (10.0f < fVar5) {
			fVar5 = 10.0f;
		}
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[i] = AP_F4(lineResult.normal.m_Vector)[i] * fVar8;
		}
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0] = AP_F4(lineResult.normal.m_Vector)[0] * fVar8;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1] = AP_F4(lineResult.normal.m_Vector)[1] * fVar8;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2] = AP_F4(lineResult.normal.m_Vector)[2] * fVar8;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3] = fVar8 - fVar8;
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] =
				-AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1];
		pCVar3 = this->m_data;
		fVar4 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1];
		fVar7 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2];
		fVar8 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3];
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0] = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0] * fVar5;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1] = fVar4 * fVar5;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2] = fVar7 * fVar5;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3] = fVar8 * fVar5;
	}
	else {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] =
				AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] - 0.32666668f;
	}
	return;
