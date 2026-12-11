	void phLineCollision(PHengine *, PHLineCollisionParameters *, PHLineCollisionResult *, int, float, BPStaticOverlaps *, BPStaticOverlaps *, unsigned int);  // TODO: not declared in dpl.h (phLineCollision)
	CharacterData *pCVar1;
	int iVar2;
	float fVar3;
	PHLineCollisionParameters params;
	PHLineCollisionResult lineResult;

	pCVar1 = this->m_data;
	AP_F4(params.point.m_Vector)[0] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] + xOffset * 0.4f;
	fVar3 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] + 0.14f;
	AP_F4(params.point.m_Vector)[2] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] + zOffset * 0.4f;
	AP_F4(params.direction.m_Vector)[0] = 0.0f;
	params.lineCheck = 0x1ff;
	AP_F4(params.direction.m_Vector)[1] = -1.0f;
	params.length = 0.3f;
	params.exclude = (PHobject *)nullptr;
	AP_F4(params.direction.m_Vector)[2] = 0.0f;
	AP_F4(params.point.m_Vector)[1] = fVar3;
	phLineCollision(g_physics_engine,&params,&lineResult,1,0.0f,(BPStaticOverlaps *)nullptr,
									(BPStaticOverlaps *)nullptr,4);
	iVar2 = 0;
	if (lineResult.result == 2) {
		if (AP_F4(lineResult.normal.m_Vector)[1] < 0.712f) {
			steep = true;
		}
		iVar2 = 1;
		totalHeight = totalHeight + (fVar3 - lineResult.intercept);
	}
	return iVar2;
