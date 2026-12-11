	// Rewritten from the asm/Ghidra (0x2f4ef8): m1/m2 are identities with col3 set (Ghidra read vf0 as 0).
	MAm4 m4VehicleMatrix = this->GetMatrix();
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	auto identity = [](MAm4 &m) {
		for (int c = 0; c < 4; c++) {
			for (int r = 0; r < 4; r++) {
				AP_F4(m.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
			}
		}
	};
	sVisitNode *node = this->m_pPanelsVL;
	if (node->part == 0xffffffffu) {
		return false;
	}
	do {
		SNewVehicleHierarchyPart *part = parts + node->part;
		if (part->m_eType == 1 && part->m_eSubType == (uint)stype && part->m_MovingPartRef != -1) {
			if (this->m_pDSecs != nullptr && 3 < (ushort)this->m_pDSecs->m_DSecs[part->m_DamagePartRef].state) {
				return false;
			}
			SNewVehicleHierarchyMovingPart *mp = &this->m_pHMParts[part->m_MovingPartRef];
			PHcollisionModel *model = (PHcollisionModel *)(intptr_t)phGetModel((MMmodelList *)this->m_pModels, (uint)part->m_PhysicsModelRef);
			if (model != nullptr && 0 < phCMGetCount(model)) {
				PHprimitive *prim = phCMGetPrimitive(model, 0);
				if (prim != nullptr) {
					MAm4 phystransI;
					phystransI.invertRotateTranslate(this->m_pDParts[part->m_DamagePartRef].m_PhysTrans);
					float *ra = AP_F4(mp->m_RotationAxis.m_Vector);
					float ax[4] = {0.0f + ra[0], 0.0f + ra[1], 0.0f + ra[2], 0.0f};
					float inv = 1.0f / sqrtf((ax[0] * ax[0] + ax[1] * ax[1]) + ax[2] * ax[2]);
					for (int i = 0; i < 4; i++) {
						ax[i] = ax[i] * inv;
					}
					float h = atposition * 1.5707964f * 0.5f;
					float s = vu0_sin(h);
					float c = vu0_cos(h);
					MAq q;
					AP_F4(q.m_Quaternion)[0] = ax[0] * s;
					AP_F4(q.m_Quaternion)[1] = ax[1] * s;
					AP_F4(q.m_Quaternion)[2] = ax[2] * s;
					AP_F4(q.m_Quaternion)[3] = 1.0f * c;
					MAv3 zero;
					for (int i = 0; i < 4; i++) {
						AP_F4(zero.m_Vector)[i] = 0.0f;
					}
					MAm4 partM;
					partM.initFromQandV3(q, zero);
					MAm4 m1, m2;
					identity(m1);
					identity(m2);
					float *rp = AP_F4(mp->m_RotationPos.m_Vector);
					for (int i = 0; i < 4; i++) {
						AP_F4(m1.m_Matrix.col[3])[i] = rp[i];
					}
					for (int i = 0; i < 3; i++) {
						AP_F4(m2.m_Matrix.col[3])[i] = 0.0f - rp[i];
					}
					AP_F4(m2.m_Matrix.col[3])[3] = 1.0f;
					MAm4 a = partM * m2;
					MAm4 b = m1 * a;
					MAm4 local = b * phystransI;
					MAm4 world = m4VehicleMatrix * local;
					PHbaseObj *ignoreme[21];
					ignoreme[0] = (PHbaseObj *)this->m_piHandling.m_pPointer->GetPhysicsObject();
					int count = 1;
					int remaining = 0x14;
					if (this->m_pDSecs != nullptr && 0 < this->m_NumDS) {
						int i = 0;
						while (true) {
							PHobject *phys = this->m_pDSecs->m_DSecs[i].GetPhysics();
							if (phys != nullptr) {
								ignoreme[count] = (PHbaseObj *)phys;
								count = count + 1;
								remaining = remaining - 1;
							}
							i = i + 1;
							if (this->m_NumDS <= i || remaining == 0) {
								break;
							}
						}
					}
					PHWorlCollisionResult result;
					return phBoxPrimitiveCollisionWithWorld(g_physics_engine, &world, ignoreme, count, prim, &result, 1) != 0;
				}
			}
		}
		node = node + 1;
	} while (node->part != 0xffffffffu);
	return false;
