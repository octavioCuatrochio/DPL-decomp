	void phLineCollision(PHengine *, PHLineCollisionParameters *, PHLineCollisionResult *, int, float, BPStaticOverlaps *, BPStaticOverlaps *, unsigned int);  // TODO: not declared in dpl.h (phLineCollision)
	CharacterData *pCVar1;
	bool bVar2;
	PHLineCollisionParameters params;
	PHLineCollisionResult lineResult;

	if (((this->m_data->m_eRoleInLife != eCharacterRole_Player) &&
			(this->m_data->m_embarkationState == EDriverEmbarkationState_OutOfVehicle)) &&
		(bVar2 = this->IsBallistic(), !bVar2)) {
		pCVar1 = this->m_data;
		AP_F4(params.point.m_Vector)[0] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0];
		AP_F4(params.point.m_Vector)[2] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2];
		AP_F4(params.point.m_Vector)[1] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] + 0.3f;
		AP_F4(params.direction.m_Vector)[0] = 0.0f;
		AP_F4(params.direction.m_Vector)[1] = -1.0f;
		params.length = 0.6f;
		params.lineCheck = 0x1ff;
		params.exclude = (PHobject *)nullptr;
		AP_F4(params.direction.m_Vector)[2] = 0.0f;
		phLineCollision(g_physics_engine,&params,&lineResult,1,0.0f,(BPStaticOverlaps *)nullptr,
										(BPStaticOverlaps *)nullptr,4);
		if (lineResult.result == 2) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] =
					AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] - (lineResult.intercept - 0.3f);
		}
	}
	return;
