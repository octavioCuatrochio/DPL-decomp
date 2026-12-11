	int phCylinderCollisionWithWorld(PHengine *, MAv3 *, float, float, PHWorlCollisionResult *, ECollisionQuality, EPhysicsObjectTypes, BPStaticOverlaps *, BPStaticOverlaps *);  // TODO: not declared in dpl.h (phCylinderCollisionWithWorld)
	CharacterData *pCVar1;
	bool bVar2;
	long lVar3;
	PHWorlCollisionResult collisions;
	MAv3 pos;

	pCVar1 = this->m_data;
	if (pCVar1->m_eRoleInLife == eCharacterRole_Player) {
		AP_F4(pos.m_Vector)[0] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] + 0.0f;
		AP_F4(pos.m_Vector)[2] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] + 0.0f;
		AP_F4(pos.m_Vector)[1] = ground_info.m_floor_position + 1.05f;
		AP_F4(pos.m_Vector)[3] = 0.0f;
		lVar3 = phCylinderCollisionWithWorld(g_physics_engine,&pos,1.3f,0.4f,&collisions,eCheapCollision,ePHOTAll,
											(BPStaticOverlaps *)&this->m_character->m_BPStaticOverlaps,
											(BPStaticOverlaps *)nullptr);
		bVar2 = lVar3 == 0;
	}
	else {
		bVar2 = true;
	}
	return bVar2;
