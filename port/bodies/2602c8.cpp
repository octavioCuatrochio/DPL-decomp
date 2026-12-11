	void phLineCollision(PHengine *, PHLineCollisionParameters *, PHLineCollisionResult *, int, float, BPStaticOverlaps *, BPStaticOverlaps *, unsigned int);  // TODO: not declared in dpl.h (phLineCollision)
	CharacterData *pCVar1;
	float fVar2;
	bool bVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult lineResult;

	fVar4 = AP_F4(floorNormal.m_Vector)[0];
	fVar5 = AP_F4(floorNormal.m_Vector)[2];
	fVar6 = SQRT(fVar4 * fVar4 + 0.0f + fVar5 * fVar5 +
							AP_F4(floorNormal.m_Vector)[3] * AP_F4(floorNormal.m_Vector)[3]);
	bVar3 = false;
	if (1e-05f <= fVar6) {
		fVar6 = 1.0f / fVar6;
		fVar2 = 10.0f;
		lineParams.length = 100.0f;
		pCVar1 = this->m_data;
		AP_F4(lineParams.direction.m_Vector)[0] = 0.0f;
		AP_F4(lineParams.point.m_Vector)[0] =
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] + fVar4 * fVar6 * 10.0f + 0.0f;
		AP_F4(lineParams.point.m_Vector)[1] =
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] + fVar6 * 0.0f * 10.0f + 0.0f;
		AP_F4(lineParams.point.m_Vector)[2] =
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] + fVar5 * fVar6 * 10.0f + 0.0f;
		lineParams.lineCheck = 0x1ff;
		AP_F4(lineParams.point.m_Vector)[3] = 0.0f;
		AP_F4(lineParams.direction.m_Vector)[1] = -1.0f;
		AP_F4(lineParams.direction.m_Vector)[2] = 0.0f;
		lineParams.exclude = (PHobject *)nullptr;
		phLineCollision(g_physics_engine,&lineParams,&lineResult,1,0.0f,(BPStaticOverlaps *)nullptr,
										(BPStaticOverlaps *)nullptr,4);
		if (lineResult.result == 2) {
			if (fVar2 < lineResult.intercept) {
				bVar3 = true;
				if (0.712f <= AP_F4(lineResult.normal.m_Vector)[1]) {
					bVar3 = false;
				}
			}
			else {
				bVar3 = true;
				if (lineResult.water_intercept == -1.0f) {
					bVar3 = false;
				}
			}
		}
		else {
			bVar3 = false;
		}
	}
	return bVar3;
