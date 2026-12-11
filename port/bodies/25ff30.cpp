	int phCylinderCollisionWithWorld(PHengine *, MAv3 *, float, float, PHWorlCollisionResult *, ECollisionQuality, EPhysicsObjectTypes, BPStaticOverlaps *, BPStaticOverlaps *);  // TODO: not declared in dpl.h (phCylinderCollisionWithWorld)
	CharacterData *pCVar1;
	bool bVar2;
	long lVar3;
	PHWorlCollisionResult collisions;
	MAv3 pos;

	pCVar1 = this->m_data;
	AP_F4(pos.m_Vector)[0] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] + 0.0f;
	AP_F4(pos.m_Vector)[2] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] + 0.0f;
	AP_F4(pos.m_Vector)[3] = 0.0f;
	AP_F4(pos.m_Vector)[1] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] + 0.0f + 0.14f;
	lVar3 = phCylinderCollisionWithWorld(g_physics_engine,&pos,0.3f,0.4f,&collisions,eCheapCollision,ePHOTAll,
										(BPStaticOverlaps *)&this->m_character->m_BPStaticOverlaps,
										(BPStaticOverlaps *)nullptr);
	bVar2 = this->IsBailing();
	if (!bVar2) {
		bVar2 = this->IsTumbling();
		if (!bVar2) {
			return lVar3 == 0;
		}
	}
	return lVar3 == 0 || collisions.collisionStatic == (static_inst__Instance *)nullptr;
