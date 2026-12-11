	// Rewritten from the asm (0x2e43b0).
	if (this->m_pMParts == nullptr) {
		return;
	}
	bool changing = changingtransforms;
	auto identity = [](MAm4 &m) {
		for (int c = 0; c < 4; c++) {
			for (int r = 0; r < 4; r++) {
				AP_F4(m.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
			}
		}
	};
	// broken-off / physical panels: follow their physics objects
	if (this->m_pDSecs != nullptr) {
		for (uint i = 0; i < (uint)this->m_pHierarchy->m_uiNumDamagingParts; i++) {
			cDamageSection *ds = &this->m_pDSecs->m_DSecs[i];
			SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pDPLUT[i];
			if (2 <= (ushort)ds->state && ds->pPhys != nullptr && p->m_MovingPartRef != -1) {
				sMovingPart *mp = &this->m_pMParts->m_MParts[p->m_MovingPartRef];
				changing = true;
				MAm4 t = *(MAm4 *)phObjectTransform((PHbaseObj *)ds->pPhys) * this->m_pDParts[i].m_PhysTrans;
				mp->data.m_trans = t;
				mp->data.m_bOverride = true;
				mp->data.m_bIdentity = false;
			}
		}
	}
	// animating doors
	CVehicle__sAnimatingPanelManager *opener = this->m_pDoorOpener;
	if (opener != nullptr && 0 < opener->ndoors) {
		changing = true;
		for (uint i = 0; i < (uint)this->m_pHierarchy->m_uiNumMovingParts; i++) {
			SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pMPLUT[i];
			if (p->m_eType != 1) {
				continue;
			}
			opener = this->m_pDoorOpener;
			sMovingPart *mp = &this->m_pMParts->m_MParts[i];
			int found = -1;
			for (int d = 0; d < opener->ndoors; d++) {
				if ((uint)p->m_eSubType == (uint)opener->doors[d].params.partID && opener->doors[d].params.delay == 0.0f) {
					found = d;
					break;
				}
			}
			if (found == -1) {
				continue;
			}
			CVehicle__sAnimatingPanel *door = &opener->doors[found];
			float f = 1.0f - door->params.time * door->ootimefull;
			MAm4 t = LinearInterpolate(door->from, door->to, f, 1, 2);
			mp->data.m_trans = t;
			mp->data.m_bIdentity = false;
			mp->data.m_bOverride = false;
			if (this->m_pDSecs != nullptr) {
				int dsi = p->m_DamagePartRef;
				if (dsi < 1) {
					continue;
				}
				cDamageSection *ds = &this->m_pDSecs->m_DSecs[dsi];
				if (ds->pPhys != nullptr && (ushort)ds->state == 3 && this->m_pMulti != nullptr) {
					phObjectSetJointPos(ds->pPhys, ((1.0f - f) * door->params.startangle + f * door->params.endangle) * 1.5707964f + -0.7853982f);
				}
			}
		}
	}
	auto crumpled = [this]() -> bool {
		return !(this->m_fCrumple[0][0] <= 1e-05f) || !(this->m_fCrumple[0][1] <= 1e-05f) ||
		       !(this->m_fCrumple[1][0] <= 1e-05f) || !(this->m_fCrumple[1][1] <= 1e-05f);
	};
	if (!changing) {
		if (this->m_pDSecs != nullptr && crumpled()) {
			return;
		}
		this->ReleaseCollisionShape();
		return;
	}
	// settle closed panels / reset destroyed ones
	for (uint i = 0; i < (uint)this->m_pHierarchy->m_uiNumMovingParts; i++) {
		sMovingPart *mp = &this->m_pMParts->m_MParts[i];
		if (mp->data.m_bIdentity) {
			continue;
		}
		SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pMPLUT[i];
		if (p->m_eType != 1) {
			continue;
		}
		int dsi = p->m_DamagePartRef;
		if (dsi >= 0 && this->m_pDSecs != nullptr) {
			uint state = (ushort)this->m_pDSecs->m_DSecs[dsi].state;
			if (1 <= state) {
				if (state < 4) {
					continue;
				}
				identity(mp->data.m_trans);
				identity(mp->data.m_prtrans);
				mp->data.m_bIdentity = true;
				mp->data.m_bOverride = false;
				mp->data.m_bLastIdentity = true;
				mp->data.m_bMiss1Store = false;
				mp->data.m_bLastOverride = false;
				continue;
			}
		}
		MAm4 &t = mp->data.m_trans;
		if (0.99f < AP_F4(t.m_Matrix.col[0])[0] && 0.99f < AP_F4(t.m_Matrix.col[1])[1] && 0.99f < AP_F4(t.m_Matrix.col[2])[2]) {
			float *c3 = AP_F4(t.m_Matrix.col[3]);
			if ((c3[0] * c3[0] + c3[1] * c3[1]) + c3[2] * c3[2] < 1.0000001e-06f) {
				bool wasIdentity = mp->data.m_bLastIdentity;
				mp->data.m_bIdentity = true;
				if (!wasIdentity) {
					this->m_LastPanelClosed = (ePartSubType)p->m_eSubType;
				}
			}
		}
	}
	if (!this->GetMutableCollisionIfNecessary()) {
		return;
	}
	bool havedonereset = false;
	for (uint i = 0; i < (uint)this->m_pHierarchy->m_uiNumMovingParts; i++) {
		SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pMPLUT[i];
		if (p->m_eType != 1 || p->m_DamagePartRef == -1) {
			continue;
		}
		sMovingPart *mp = &this->m_pMParts->m_MParts[i];
		if (mp->data.m_bIdentity || mp->data.m_bOverride) {
			continue;
		}
		if (this->m_pDSecs != nullptr) {
			cDamageSection *ds = &this->m_pDSecs->m_DSecs[p->m_DamagePartRef];
			if (ds->pPhys != nullptr || 4 <= (ushort)ds->state) {
				continue;
			}
		}
		uint sub = p->m_eSubType;
		if (sub == 0x3a || sub == 0x3c || sub == 0x3b) {
			continue;
		}
		if (!havedonereset) {
			havedonereset = true;
			this->m_pMCol->ResetExtraPrims();
		}
		MAv4 vel, avel;
		for (int r = 0; r < 4; r++) {
			AP_F4(vel.m_Vector)[r] = 0.0f;
			AP_F4(avel.m_Vector)[r] = 0.0f;
		}
		CVehicle__sAnimatingPanelManager *op = this->m_pDoorOpener;
		if (op != nullptr && 0 < op->ndoors) {
			for (int d = 0; d < op->ndoors; d++) {
				if (sub == (uint)op->doors[d].params.partID && op->doors[d].params.delay == 0.0f) {
					avel = op->doors[d].avel;
					vel = op->doors[d].vel;
					break;
				}
			}
		}
		PHcollisionModel *model = (PHcollisionModel *)(intptr_t)phGetModel((MMmodelList *)this->m_pModels, (int)p->m_PhysicsModelRef);
		if (model == nullptr) {
			continue;
		}
		uint count = (uint)phCMGetCount(model);
		if (count == 0) {
			continue;
		}
		MAm4 phystrans;
		phystrans.invertRotateTranslate(this->m_pDParts[p->m_DamagePartRef].m_PhysTrans);
		MAm4 partM;
		this->GetFlattenedPartTransform((int32)this->m_pMPLUT[i], partM);
		MAm4 m = partM * phystrans;
		for (uint j = (count != 1) ? 1u : 0u; j < count; j++) {
			PHprimitive *prim = phCMGetPrimitive(model, (int)j);
			if (prim != nullptr) {
				this->m_pMCol->AddPrimitive(prim, m, vel, avel);
			}
		}
	}
	if (havedonereset) {
		this->m_pMCol->Update(this->m_piHandling.m_pPointer->GetPhysicsObject());
		return;
	}
	if (this->m_pDSecs != nullptr && crumpled()) {
		this->m_pMCol->ResetExtraPrims();
		return;
	}
	this->ReleaseCollisionShape();
