	int phCylinderCollisionWithWorld(PHengine *, MAv3 *, float, float, PHWorlCollisionResult *, ECollisionQuality, EPhysicsObjectTypes, BPStaticOverlaps *, BPStaticOverlaps *);  // TODO: not declared in dpl.h (phCylinderCollisionWithWorld)
	CharacterData *pCVar1;
	float fVar2;
	int iVar3;
	int iVar4;
	int iVar5;
	int iVar6;
	long lVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	bool steep;
	float fStack_c0;
	float fStack_bc;
	float fStack_b8;
	float fStack_b4;
	PHWorlCollisionResult collisions;
	float totalHeight;
	MAv3 pos;

	fVar12 = 0.0f;
	fVar13 = 0.0f;
	fVar14 = 0.0f;
	fVar15 = 0.0f;
	pCVar1 = this->m_data;
	if (pCVar1->m_eRoleInLife == eCharacterRole_Player) {
		fVar2 = 1.0f;
		fVar8 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0];
		fVar9 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1];
		fVar10 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2];
		fVar11 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3];
		totalHeight = 0.0f;
		steep = false;
		iVar3 = this->CastMiniRay(totalHeight, steep, 1.0f, 0.0f);
		iVar4 = this->CastMiniRay(totalHeight, steep, -1.0f, 0.0f);
		iVar5 = this->CastMiniRay(totalHeight, steep, 0.0f, fVar2);
		iVar6 = this->CastMiniRay(totalHeight, steep, 0.0f, -1.0f);
		fVar2 = 0.1f;
		if (steep != false) {
			fVar2 = 0.5f;
		}
		if (iVar3 != 0) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[0] =
					AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[0] - fVar2;
		}
		if (iVar4 != 0) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[0] =
					AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[0] + fVar2;
		}
		if (iVar5 != 0) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[2] =
					AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[2] - fVar2;
		}
		if (iVar6 != 0) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[2] =
					AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[2] + fVar2;
		}
		iVar6 = iVar3 + iVar4 + iVar5 + iVar6;
		if (iVar6 != 0) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = totalHeight / (float)iVar6;
		}
		pCVar1 = this->m_data;
		fStack_b4 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3];
		fStack_c0 = fVar12 + AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0];
		fStack_bc = fVar13 + AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1];
		fStack_b8 = fVar14 + AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2];
		AP_F4(pos.m_Vector)[3] = fVar15 - fVar15;
		AP_F4(pos.m_Vector)[1] = fStack_bc + 1.05f;
		AP_F4(pos.m_Vector)[0] = fStack_c0;
		AP_F4(pos.m_Vector)[2] = fStack_b8;
		lVar7 = phCylinderCollisionWithWorld(g_physics_engine,&pos,1.3f,0.4f,&collisions,eCheapCollision,ePHOTAll,
											(BPStaticOverlaps *)&this->m_character->m_BPStaticOverlaps,
											(BPStaticOverlaps *)nullptr);
		if (lVar7 != 0) {
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] = fVar8;
			AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] = fVar9;
			AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] = fVar10;
			AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3] = fVar11;
		}
	}
	return;
