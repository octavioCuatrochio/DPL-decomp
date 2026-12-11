	if (((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->VehicleDoesNotMorphUntilBlownUp()) {
		return;
	}
	bool doCollision = false;
	if (updatecollision) {
		doCollision = !this->m_bRecordedVehicle;
	}
	float fmax[2] = {0.0f, 0.0f};
	float bmax[2] = {0.0f, 0.0f};
	auto isFront = [](SNewVehicleHierarchyPart *p) -> bool {
		if ((p->m_PartFlags & 0x400000) != 0) {
			return true;
		}
		if (p->m_eType != 1 && p->m_eType != 8) {
			return false;
		}
		switch (p->m_eSubType) {
		case 2: case 4: case 6: case 9: case 0xe: case 0x21: case 0x22: case 0x23: case 0x25:
		case 0x32: case 0x33: case 0x46: case 0x47: case 0x70:
			return true;
		default:
			return false;
		}
	};
	auto isBack = [](SNewVehicleHierarchyPart *p) -> bool {
		if ((p->m_PartFlags & 0x800000) != 0) {
			return true;
		}
		if (p->m_eType != 1 && p->m_eType != 8) {
			return false;
		}
		switch (p->m_eSubType) {
		case 5: case 10: case 0xb: case 0xc: case 0xd: case 0xf: case 0x24: case 0x27:
		case 0x2e: case 0x2f: case 0x30: case 0x31: case 0x36: case 0x37: case 0x38: case 0x39:
		case 0x4e: case 0x4f: case 0x71:
			return true;
		default:
			return false;
		}
	};
	if (this->m_pDSecs != nullptr) {
		for (int i = 0; i < this->m_NumDS; i++) {
			cDamageSection &ds = this->m_pDSecs->m_DSecs[i];
			SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pDPLUT[i];
			if (isFront(p)) {
				fmax[0] = (fmax[0] < ds.damage[0]) ? ds.damage[0] : fmax[0];
				fmax[1] = (fmax[1] < ds.damage[1]) ? ds.damage[1] : fmax[1];
			}
			if (isBack(p)) {
				bmax[0] = (bmax[0] < ds.damage[0]) ? ds.damage[0] : bmax[0];
				bmax[1] = (bmax[1] < ds.damage[1]) ? ds.damage[1] : bmax[1];
			}
		}
		for (int i = 0; i < this->m_NumDS; i++) {
			cDamageSection &ds = this->m_pDSecs->m_DSecs[i];
			SNewVehicleHierarchyPart *p = this->m_pParts + this->m_pDPLUT[i];
			if (isFront(p)) {
				ds.damage[0] = fmax[0];
				ds.damage[1] = fmax[1];
			}
			if (isBack(p)) {
				ds.damage[0] = bmax[0];
				ds.damage[1] = bmax[1];
			}
		}
	}
	if (!(0.0f < fabsf(fmax[0] - this->m_fCrumple[0][0]) || 0.0f < fabsf(fmax[1] - this->m_fCrumple[0][1]) ||
	      0.0f < fabsf(bmax[0] - this->m_fCrumple[1][0]) || 0.0f < fabsf(bmax[1] - this->m_fCrumple[1][1]))) {
		return;
	}
	uint8 longBox = this->m_LongBoxIndex;
	this->m_fCrumple[0][0] = fmax[0];
	this->m_fCrumple[0][1] = fmax[1];
	this->m_fCrumple[1][0] = bmax[0];
	this->m_fCrumple[1][1] = bmax[1];
	if (longBox == 0xff) {
		return;
	}
	if (!(this->m_pMCol != nullptr || fmax[0] != 0.0f || fmax[1] != 0.0f || bmax[0] != 0.0f || bmax[1] != 0.0f)) {
		return;
	}
	if (!this->GetMutableCollisionIfNecessary()) {
		return;
	}
	if (!doCollision || this->m_pLocalMCol != this->m_pMCol) {
		return;
	}
	PHprimitive *prim = phCMGetPrimitive(this->m_pLocalMCol->GetPhysicsModel(), (int)this->m_LongBoxIndex);
	MAv3 vec, vecori;
	phCMPrimitiveGetBox(prim, &vec);
	PHprimitive *primOri = phCMGetPrimitive(((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetCollisionModel(), (int)this->m_LongBoxIndex);
	phCMPrimitiveGetBox(primOri, &vecori);
	float oriPos[4];
	for (int i = 0; i < 4; i++) {
		oriPos[i] = AP_F4(((MAm4 *)phCMPrimitiveGetTransformPtr(primOri))->m_Matrix.col[3])[i];
	}
	float front = (fmax[0] + fmax[1]) * this->m_CrumpleZoneL[0] * 0.5f;
	float back = (bmax[0] + bmax[1]) * this->m_CrumpleZoneL[1] * 0.5f;
	float ori = AP_F4(vecori.m_Vector)[this->m_LongBoxZAxis];
	AP_F4(vec.m_Vector)[this->m_LongBoxZAxis] = ((ori + ori) - (front + back)) * 0.5f;
	phCMPrimitiveSetBox(prim, &vec);
	float *pos = AP_F4(((MAm4 *)phCMPrimitiveGetTransformPtr(prim))->m_Matrix.col[3]);
	pos[0] = oriPos[0];
	pos[1] = oriPos[1];
	pos[2] = oriPos[2] + (back - front) * 0.5f;
	pos[3] = oriPos[3];
