	// Rewritten from the asm (0x2ef408).
	if (collisionFrameInfo->object[0].materialIndex == 0x1a) {
		return;
	}
	bool auth = true;
	if (this->m_pNetworkWrapper != nullptr) {
		auth = this->m_pNetworkWrapper->m_role != eSlave;
	}
	bool isTank = false;
	if (this->m_PhysicsState == eInfiniteMass) {
		isTank = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetVehicleClass() == eVehicleType_Tank;
	}
	bool playerDriven = false;
	if (this->GetDriver().m_pPointer != nullptr) {
		if (this->GetDriver().m_pPointer->GetRole() == eCharacterRole_Player) {
			playerDriven = auth;
		}
	}
	if (playerDriven) {
		float *imp = AP_F4(impulse->m_Vector);
		float hit = sqrtf((imp[0] * imp[0] + imp[1] * imp[1]) + imp[2] * imp[2]) / BITCAST(float, this->m_pParams->m_TweakVals[0].data);
		if (10.0f < hit) {
			float dmg = hit * 0.022222223f;
			if (1.0f < dmg) {
				dmg = 1.0f;
			}
			dmg = dmg * 0.05f;
			this->GetDriver().m_pPointer->TakeImpactDamageWhileInVehicle(dmg, CAutoPtr_IVehicle_int_{(IVehicle *)this});
			CVehicle__sPassengers *ps = &this->m_Passengers;
			for (int i = 0; i < (int)(ps->passengers.m_pNext - ps->passengers.m_Stack); i++) {
				ICharacter *c = ps->passengers.m_Stack[i].piChar.m_pPointer;
				if (c != nullptr) {
					c->TakeImpactDamageWhileInVehicle(dmg, CAutoPtr_IVehicle_int_{(IVehicle *)this});
				}
			}
		}
	}
	bool doparticles = true;
	MAm4 m4VehicleMatrix, m4VehicleInverse;
	this->GetVehicleMatrix(m4VehicleMatrix, m4VehicleInverse);
	bool collidedmaincar = true;
	MAreal impulseL;
	MAv3 worldimpN, worldcol;
	if (!this->GetCollisionValues(object, collidedObject, collisionFrameInfo, impulse, isTank, impulseL, worldimpN, worldcol, collidedmaincar) &&
	    ((collisionFrameInfo->flags ^ 1) & 1) != 0) {
		return;
	}
	if (!this->GetDamageSectionHolderIfNecessary()) {
		return;
	}
	float *mz = AP_F4(m4VehicleMatrix.m_Matrix.col[2]);
	float *wi = AP_F4(worldimpN.m_Vector);
	float *wc = AP_F4(worldcol.m_Vector);
	int mat1 = collisionFrameInfo->object[1].materialIndex;
	if ((mat1 == 9 || mat1 == 0x16) && 5.0f < impulseL) {
		float d = (wi[0] * mz[0] + wi[1] * mz[1]) + wi[2] * mz[2];
		if (d < -0.966f && this->m_PhysicsPri != eVehicleControlScripted && this->m_AcceleratorDisablerTime <= 0.0f) {
			float v = impulseL * 0.075f;
			this->m_AcceleratorDisablerTime = v;
			this->m_AcceleratorDisabler = v;
		}
	}
	if (auth && 1.0f <= this->CVehicle::QueryVehicleDamageInternal() &&
	    75.0f <= (impulseL * this->m_ISoft) * BITCAST(float, this->m_pParams->m_TweakVals[0x8b].data) &&
	    this->m_EngineDamage.nocollidetime <= 0.0f) {
		this->CriticalStrike(false);
		this->m_EngineDamage.nocollidetime = 0.25f;
	}
	auto mulInv = [&](const float *v, float w, float *out) {
		for (int r = 0; r < 4; r++) {
			out[r] = ((AP_F4(m4VehicleInverse.m_Matrix.col[0])[r] * v[0] + AP_F4(m4VehicleInverse.m_Matrix.col[1])[r] * v[1]) + AP_F4(m4VehicleInverse.m_Matrix.col[2])[r] * v[2]) + AP_F4(m4VehicleInverse.m_Matrix.col[3])[r] * w;
		}
	};
	MAv3 colpoint;
	float *cp = AP_F4(colpoint.m_Vector);
	mulInv(wc, 1.0f, cp);
	cp[3] = 0.0f;
	if (collidedmaincar) {
		MAv4 c4;
		for (int r = 0; r < 4; r++) {
			AP_F4(c4.m_Vector)[r] = cp[r];
		}
		AP_F4(c4.m_Vector)[3] = 0.0f;
		this->WheelDetachFromImpact(m4VehicleMatrix, c4, impulseL);
	}
	float idbar = this->m_IDBar;
	if ((collisionFrameInfo->flags & 1) != 0 && auth) {
		float l = (cp[0] * cp[0] + cp[1] * cp[1]) + cp[2] * cp[2];
		if (!(l < 9.9999994e-11f)) {
			float k = 1.0f / sqrtf(l);
			for (int r = 0; r < 4; r++) {
				cp[r] = cp[r] * k;
			}
		}
		IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
		float bx = (cp[0] * spec->m_Bounds[0]) * 0.5f;
		float by = (cp[1] * spec->m_Bounds[1]) * 0.5f;
		float bz = (cp[2] * spec->m_Bounds[2]) * 0.5f;
		cp[0] = bx;
		cp[1] = by;
		cp[2] = bz;
		cp[3] = 0.0f;
		impulseL = impulseL * 8.0f;
		CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		bool cheat = this->m_PhysicsPri == eVehicleControlHighestPlayer && profile->IsCheatActive(eCheat_Invincibility);
		if (!cheat) {
			cheat = this->m_PhysicsPri == eVehicleControlHighestPlayer && profile->IsCheatActive(eCheat_IndestructableCars);
			if (!cheat) {
				idbar = idbar + (BITCAST(float, this->m_pParams->m_TweakVals[0x8b].data) * (this->m_ISoft * 0.25f)) * this->m_ESoft;
				idbar = (idbar < 1.0f) ? idbar : 1.0f;
				idbar = (0.0f < idbar) ? idbar : 0.0f;
			}
		}
	}
	MAreal lr = this->GetLRPosition(colpoint);
	MAv3 impulseN;
	float *in = AP_F4(impulseN.m_Vector);
	{
		for (int r = 0; r < 4; r++) {
			float col3 = (r == 3) ? 1.0f : 0.0f;
			in[r] = ((AP_F4(m4VehicleInverse.m_Matrix.col[0])[r] * wi[0] + AP_F4(m4VehicleInverse.m_Matrix.col[1])[r] * wi[1]) + AP_F4(m4VehicleInverse.m_Matrix.col[2])[r] * wi[2]) + col3 * 1.0f;
		}
		in[3] = 0.0f;
	}
	{
		float z = cp[2] / this->m_piSpecification.m_pPointer->m_Bounds[2];
		float f = 1.0f - fabsf(z + z);
		f = (f < 1.0f) ? f : 1.0f;
		f = (0.0f < f) ? f : 0.0f;
		impulseL = impulseL * (fabsf(f * in[0]) + 1.0f);
	}
	if (isTank && impulseL < 5.75f) {
		return;
	}
	MAm4 currenttransform;
	for (int c = 0; c < 4; c++) {
		for (int r = 0; r < 4; r++) {
			AP_F4(currenttransform.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
		}
	}
	MAm4 PTI;
	SNewVehicleHierarchyPart *first = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	SNewVehicleHierarchyPart *last = first + first->m_nskip;
	auto nextPart = [](SNewVehicleHierarchyPart *p) -> SNewVehicleHierarchyPart * {
		uint step = 1;
		if ((p->m_ChildTypes & 1) == 0) {
			step = p->m_nskip;
		}
		return p + step;
	};
	if (!collidedmaincar && first->m_DamagePartRef < this->m_NumDS) {
		SNewVehicleHierarchyPart *cur = first;
		while (true) {
			cDamageSection *ds = (cur->m_DamagePartRef == -1) ? nullptr : &this->m_pDSecs->m_DSecs[cur->m_DamagePartRef];
			SNewVehicleHierarchyPart *nxt;
			if (ds == nullptr) {
				nxt = nextPart(cur);
			}
			else {
				uint state = (ushort)ds->state;
				if (4 <= state) {
					nxt = cur + cur->m_nskip;
				}
				else if ((PHbaseObj *)ds->pPhys == object && 3 <= state) {
					bool b8 = cur->m_eType == 1 && (uint)cur->m_eSubType - 0x23 < 2;
					doparticles = !b8;
					if (ds->nocollidetimer <= 0.0f && auth) {
						float imp = impulseL;
						if (!b8 && 0.7853982f <= fabsf(phObjectGetJointPos(ds->pPhys))) {
							imp = imp * 7500.0f;
						}
						ds->Damage(ds, imp, 1.0f, 1.0f, 0.5f, BITCAST(float, this->m_pParams->m_TweakVals[0x8b].data) * this->m_ISoft, true, false, this->m_IDBar, this);
						float frag = BITCAST(float, this->m_pParams->m_TweakVals[0x25].data) * this->m_IFrag;
						if (cur->m_eType == 1 && cur->m_eSubType == 0x70) {
							frag = frag * 0.5f;
						}
						if ((1.0f - frag) * 1.5f < ds->Cdamage) {
							PTI = m4VehicleInverse * *(MAm4 *)phObjectTransform((PHbaseObj *)ds->pPhys);
							ds->DSstatechange(eDetached, this, PTI, true, nullptr, false);
						}
						break;
					}
					nxt = nextPart(cur);
				}
				else {
					nxt = nextPart(cur);
				}
			}
			if (!(nxt < last)) {
				break;
			}
			cur = nxt;
			if (!(cur->m_DamagePartRef < this->m_NumDS)) {
				break;
			}
		}
	}
	if (auth) {
		SNewVehicleHierarchyPart *cur = first;
		if (cur->m_DamagePartRef < this->m_NumDS) {
			while (true) {
				int ref = cur->m_DamagePartRef;
				cDamageSection *ds = (ref == -1) ? nullptr : &this->m_pDSecs->m_DSecs[ref];
				SNewVehicleHierarchyDamagingPart *lpd = (ref == -1) ? nullptr : &this->m_pDParts[ref];
				SNewVehicleHierarchyPart *nxt;
				if (ds == nullptr) {
					nxt = nextPart(cur);
				}
				else {
					uint state = (ushort)ds->state;
					if (4 <= state) {
						nxt = cur + cur->m_nskip;
					}
					else if (3 <= state && ds->pPhys != nullptr) {
						PTI = m4VehicleInverse * *(MAm4 *)phObjectTransform((PHbaseObj *)ds->pPhys);
						this->PanelCollide(*cur, ds, lpd, impulseL, impulseN, lr, PTI, m4VehicleMatrix, colpoint, collidedmaincar);
						nxt = cur + cur->m_nskip;
					}
					else {
						PTI.invertRotateTranslate(lpd->m_PhysTrans);
						this->PanelCollide(*cur, ds, lpd, impulseL, impulseN, lr, currenttransform, m4VehicleMatrix, colpoint, collidedmaincar);
						nxt = nextPart(cur);
					}
				}
				if (!(nxt < last)) {
					break;
				}
				cur = nxt;
				if (!(cur->m_DamagePartRef < this->m_NumDS)) {
					break;
				}
			}
		}
		this->UpdateCrumpleZones(true);
		this->DoDecalMorphing(m4VehicleMatrix);
	}
	if ((collisionFrameInfo->flags & 1) != 0 && auth) {
		this->m_IDBar = idbar;
	}
	if (!doparticles) {
		return;
	}
	if (0 < this->m_bDamageFXEmbargo) {
		return;
	}
	if (((collisionFrameInfo->flags ^ 1) & 1) == 0) {
		return;
	}
	float *tint = AP_F4(this->m_Tint.m_Vector);
	float colour[4] = {tint[0] * 0.75f + 0.125f, tint[1] * 0.75f + 0.125f, tint[2] * 0.75f + 0.1625f, tint[3] * 0.75f + 1.0f};
	PHobject *phys = this->m_piHandling.m_pPointer->GetPhysicsObject();
	MAv3 cv, cav;
	phObjectGetVelocity(phys, &cv);
	phObjectGetAngularVelocity(phys, &cav);
	float *c3 = AP_F4(m4VehicleMatrix.m_Matrix.col[3]);
	CISFXServer *sfx = (CISFXServer *)this->m_piSFXServer.m_pPointer;
	CVSfxDebris *debris = sfx->GetDebrisFX();
	if (debris != nullptr) {
		float *cvel = AP_F4(this->m_CacheVel.m_Vector);
		float d[3];
		for (int r = 0; r < 3; r++) {
			d[r] = (0.0f - in[r]) + cvel[r];
		}
		float l = (d[0] * d[0] + d[1] * d[1]) + d[2] * d[2];
		float speed = (l < 9.9999994e-11f) ? 0.0f : sqrtf(l);
		if (0.0f < speed) {
			float k = 1.0f / speed;
			for (int r = 0; r < 3; r++) {
				d[r] = d[r] * k;
			}
		}
		debris->SetDebrisColor(colour[0], colour[1], colour[2]);
		debris->SetDebrisAmount(collidedmaincar ? 1.0f : 0.125f);
		debris->SetDebrisVelocity(speed * 0.4f);
		debris->Booom(wc[0], wc[1], wc[2], d[0], d[1], d[2]);
	}
	CVSfxDebrisSmoke *smoke = sfx->GetDebrisSmokeFX();
	if (smoke != nullptr) {
		smoke->SetVelocity(1.2f);
		smoke->Booom(wc[0], wc[1], wc[2]);
	}
	if (!((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->VehicleCanHave3DCollisionDebris()) {
		return;
	}
	CSfx3dDebris *d3 = sfx->Get3dDebrisFX();
	if (d3 != nullptr) {
		d3->m_fColorR = colour[0] * 0.75f;
		d3->m_fColorG = colour[1] * 0.75f;
		d3->m_fColorB = colour[2] * 0.75f;
		float *cvel = AP_F4(this->m_CacheVel.m_Vector);
		float dv[3] = {0.0f, 0.0f, 0.0f};
		float l = (cvel[0] * cvel[0] + cvel[1] * cvel[1]) + cvel[2] * cvel[2];
		if (!(l < 9.9999994e-11f)) {
			float k = 1.0f / sqrtf(l);
			for (int r = 0; r < 3; r++) {
				dv[r] = cvel[r] * k;
			}
		}
		float amt = (impulseL < 25.0f) ? impulseL * 0.06f : impulseL * 0.04f;
		if (amt < 0.0f) {
			amt = 0.0f;
		}
		if (1.0f < amt) {
			amt = 1.0f;
		}
		d3->SpawnDebris(wc[0], wc[1], wc[2], dv[0], dv[1], dv[2], amt * 0.014f, (int)(amt * 20.0f) + 5, true);
	}
	float *ca = AP_F4(cav.m_Vector);
	float la = (ca[0] * ca[0] + ca[1] * ca[1]) + ca[2] * ca[2];
	if (la < 9.9999994e-11f) {
		return;
	}
	float k = 1.0f / sqrtf(la);
	float *c1 = AP_F4(m4VehicleMatrix.m_Matrix.col[1]);
	float dd = ((ca[0] * k) * c1[0] + (ca[1] * k) * c1[1]) + (ca[2] * k) * c1[2];
	if (!(fabsf(dd) <= 0.94f)) {
		return;
	}
	if (d3 == nullptr) {
		return;
	}
	float r[3] = {wc[0] - c3[0], wc[1] - c3[1], wc[2] - c3[2]};
	float *v = AP_F4(cv.m_Vector);
	// vopmula/vopmsub: r x cav
	float kick[3];
	kick[0] = (r[1] * ca[2] - ca[1] * r[2]) + v[0];
	kick[1] = (r[2] * ca[0] - ca[2] * r[0]) + v[1];
	kick[2] = (r[0] * ca[1] - ca[0] * r[1]) + v[2];
	if (kick[1] < 0.0f && wc[1] < c3[1]) {
		kick[1] = -kick[1];
	}
	d3->SpawnDebris(wc[0], wc[1], wc[2], kick[0] * 0.125f, kick[1] * 0.125f, kick[2] * 0.125f, 0.015f, 2, true);
