	// Ghidra's 'trans' is the 7th parameter (unused6 in the skeleton).
	struct MAm4 &partTrans = unused6;
	if (this->m_pNetworkWrapper != nullptr && this->m_pNetworkWrapper->m_role == eSlave) {
		return;
	}
	if (0.0f < pDSec->nocollidetimer) {
		return;
	}
	PHcollisionModel *model = (PHcollisionModel *)(intptr_t)phGetModel((MMmodelList *)this->m_pModels, (uint)currentPart.m_PhysicsModelRef);
	if (model == nullptr) {
		return;
	}
	if (phCMGetCount(model) < 1) {
		return;
	}
	PHprimitive *prim = phCMGetPrimitive(model, 0);
	bool forced = false;
	if ((currentPart.m_PartFlags & 0x8000000) != 0 && 17.25f <= impulseL) {
		forced = true;
	}
	float px = 0.0f, py = 0.0f, pz = 0.0f, pw = 0.0f;
	if (pDSec->pPhys == nullptr) {
		MAm4 PTI;
		PTI.invertRotateTranslate(pLPD->m_PhysTrans);
		MAm4 m = PTI * *(MAm4 *)phCMPrimitiveGetTransformPtr(prim);
		px = px + AP_F4(m.m_Matrix.col[3])[0];
		py = py + AP_F4(m.m_Matrix.col[3])[1];
		pz = pz + AP_F4(m.m_Matrix.col[3])[2];
	}
	else {
		px = px + AP_F4(partTrans.m_Matrix.col[3])[0];
		py = py + AP_F4(partTrans.m_Matrix.col[3])[1];
		pz = pz + AP_F4(partTrans.m_Matrix.col[3])[2];
	}
	float *cp = AP_F4(colpoint.m_Vector);
	MAv3 panelpos;
	float *pp = AP_F4(panelpos.m_Vector);
	pp[0] = px - cp[0];
	pp[1] = py - cp[1];
	pp[2] = pz - cp[2];
	pp[3] = (pw - pw) - cp[3];
	const IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
	if ((spec->m_Bounds[0] * 0.75f < fabsf(pp[0]) || spec->m_Bounds[2] * 0.675f < fabsf(pp[2])) && !forced) {
		return;
	}
	float *in = AP_F4(impulseN.m_Vector);
	if (5e-06f <= fabsf(in[0])) {
		pp[0] = pp[0] / (fabsf(in[0]) * 0.75f + 1.0f);
		pp[3] = 0.0f;
	}
	float nz = in[2];
	if (5e-06f <= fabsf(nz)) {
		pp[2] = pp[2] / ((fabsf(nz) + fabsf(nz)) + 1.0f);
		pp[3] = 0.0f;
	}
	MAv3 vec;
	phCMPrimitiveGetBox(prim, &vec);
	float *bx = AP_F4(vec.m_Vector);
	float outerR = sqrtf((bx[0] * bx[0] + bx[1] * bx[1]) + bx[2] * bx[2]) *
	               BITCAST(float, this->m_pParams->m_TweakVals[0x8a].data) * 1.5f;
	float distSq = (pp[0] * pp[0] + pp[1] * pp[1]) + pp[2] * pp[2];
	if (outerR * outerR < distSq && !forced) {
		return;
	}
	pDSec->nocollidetimer = 0.25f;
	int grill = this->m_piSpecification.m_pPointer->m_GrillDPID;
	bool useGrill = false;
	if (grill != -1 && (ushort)this->m_pDSecs->m_DSecs[grill].state < 4) {
		ushort sub = currentPart.m_eSubType;
		if (currentPart.m_eType == 1 && (sub == 2 || sub == 0x21 || sub == 0x22 || sub == 0x25)) {
			useGrill = true;
		}
	}
	float sft = BITCAST(float, this->m_pParams->m_TweakVals[0x8b].data) * this->m_ISoft;
	cDamageSection *pDS = useGrill ? &this->m_pDSecs->m_DSecs[this->m_piSpecification.m_pPointer->m_GrillDPID] : pDSec;
	float dmg = pDSec->Damage(pDS, impulseL, sqrtf(distSq), outerR, lr, sft, maincarcollision, true, this->m_IDBar, this);
	if (!maincarcollision) {
		return;
	}
	if (!nVehicleHackyWorkAroundAnnoyances__IsIndestructible(this)) {
		if (0.75f < pDSec->damage[0] + pDSec->damage[1] && pDSec->window.state == eState__700_30901__eNormal) {
			pDSec->SetWindowState(eFrosty, this, false);
		}
		if (1.0f < pDSec->damage[0] + pDSec->damage[1] && pDSec->window.state == eFrosty) {
			pDSec->SetWindowState(eSmashed, this, false);
		}
	}
	ushort type = currentPart.m_eType;
	ushort sub = currentPart.m_eSubType;
	float frag = BITCAST(float, this->m_pParams->m_TweakVals[0x25].data) * this->m_IFrag;
	if (type == 1 && sub == 0x70) {
		frag = frag * 0.5f;
	}
	if (forced) {
		pDSec->DSstatechange(eDetached, this, partTrans, true, nullptr, false);
		return;
	}
	if ((1.0f - frag) * 0.09375f <= dmg && (1.0f - frag) * 1.5f < pDSec->Cdamage3) {
		bool detach;
		if (type == 2) {
			detach = false;
		}
		else if (type == 1 && (uint)(sub - 0x3d) <= 4) {
			detach = false;
		}
		else if (type == 1 && (sub == 0x3a || sub == 0x3b || sub == 0x3c || sub == 0x57 || sub == 0x59 || sub == 0x58)) {
			detach = false;
		}
		else if ((currentPart.m_PartFlags & 2) != 0) {
			detach = true;
		}
		else if (type == 1) {
			switch (sub) {
			case 1: case 2: case 4: case 5: case 6: case 7:
			case 0x1f: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24:
			case 0x28: case 0x29:
			case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x39:
				detach = true;
				break;
			default:
				detach = false;
				break;
			}
		}
		else {
			detach = false;
		}
		if (detach) {
			pDSec->DSstatechange(eDetached, this, partTrans, true, nullptr, false);
			return;
		}
	}
	bool big = type == 1 && ((0x1f <= sub && sub <= 0x39) || sub == 1);
	if (big) {
		if (dmg < 0.1875f) {
			return;
		}
	}
	else if (dmg < 0.09375f) {
		return;
	}
	bool loose;
	if (type == 2) {
		loose = false;
	}
	else if (type == 1 && (uint)(sub - 0x3a) < 8) {
		loose = false;
	}
	else if (type == 1 && (sub == 0x57 || sub == 0x59 || sub == 0x58 || sub == 0x2d || sub == 0x54 || sub == 0x55)) {
		loose = false;
	}
	else if ((currentPart.m_PartFlags & 0x3f0000) == 0 || (currentPart.m_PartFlags & 1) == 0) {
		if (type != 1) {
			loose = false;
		}
		else if ((uint)(sub - 4) < 2) {
			loose = true;
		}
		else if (sub == 0x1f || sub == 0x34 || sub == 0x36 || sub == 0x38 || sub == 0x20 || sub == 0x35 ||
		         sub == 0x37 || sub == 0x39 || sub == 0x23 || sub == 0x24) {
			loose = true;
		}
		else {
			loose = false;
		}
	}
	else {
		loose = true;
	}
	if (loose) {
		pDSec->DSstatechange(eLoose, this, partTrans, true, nullptr, false);
	}
