	// Hand-written from the asm (0x2f28e8). The 3rd parameter (unused2) is the hit distance (dpl.h's
	// IVehicle::RegisterBulletHit names it `distance`; the asm compares it with 30.0).
	// VU0 matrix * vector: ACC = c0*x, += c1*y, += c2*z, result = ACC + c3*w (same accumulation order).
	auto mulv = [](MAm4 &m, const float v[4], float out[4]) {
		const float *c0 = AP_F4(m.m_Matrix.col[0]), *c1 = AP_F4(m.m_Matrix.col[1]);
		const float *c2 = AP_F4(m.m_Matrix.col[2]), *c3 = AP_F4(m.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			out[k] = c0[k] * v[0] + c1[k] * v[1] + c2[k] * v[2] + c3[k] * v[3];
		}
	};
	auto blockedByArmour = [this]() -> bool {
		if (this->m_bIsBulletProof) {
			return true;
		}
		return this->m_pChav != nullptr && ((this->m_pChav->KitParts >> 0xe) & 1) != 0;
	};
	float distance = unused2;
	bool bOnGlass = false;
	bool bFoundAny = false;
	if (this->m_pBullets == nullptr) {
		return !blockedByArmour();
	}
	bool bwheelshot = false;
	this->StepFlattenHierarchy();
	MAm4 *matstack[64];   // cFixedStack<MAm4 *, 8> on the PS2 (no overflow check there either)
	matstack[0] = nullptr;
	MAm4 **pNext = &matstack[1];
	MAm4 *midtrans = this->m_pMParts != nullptr ? this->m_pMParts->m_FlatHierarchy : nullptr;
	MAm4 m4VehicleMatrix = this->m_piQueryHandling.m_pPointer->GetMatrix();
	this->CorrectVehicleOrigin(m4VehicleMatrix);
	MAm4 m4VehicleInverse;
	m4VehicleInverse.invertRotateTranslate(m4VehicleMatrix);
	float *ori = AP_F4(colpoint_ori.m_Vector);
	{
		const float *cp = AP_F4(contactpos.m_Vector);
		float v[4] = {cp[0], cp[1], cp[2], 1.0f};
		mulv(m4VehicleInverse, v, ori);
		ori[3] = 0.0f;
	}

	// ---- tyres ----
	bool invincible = this->m_bInvincibleTyres ||
		(this->m_pChav != nullptr && ((this->m_pChav->KitParts >> 0xd) & 1) != 0);
	if (!invincible && distance <= 30.0f && this->m_piSpecification.m_pPointer->m_damagewheelpart != -1) {
		for (uint32 i = 0; i < 8; i++) {
			IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
			if (spec->m_bWheelIsValid[i] == 0 || this->m_damagewheels.damagewheel[i].bShot ||
			    this->m_damagewheels.damagewheel[i].bOff) {
				continue;
			}
			MAv4 rh;
			if (this->m_pParams == nullptr) {
				rh = spec->m_RideHeight[i];
			} else {
				rh = CVehicleSpecification::GetRideheightAdjust((eWheelIndex)i, spec->m_htype, this->m_pParams);
			}
			const float *wp = AP_F4(spec->m_WheelPositions[i].m_Vector);
			const float *r = AP_F4(rh.m_Vector);
			float p[4] = {wp[0] + r[0], wp[1] + r[1], wp[2] + r[2], 1.0f};
			float q[4];
			mulv(m4VehicleMatrix, p, q);
			const float *cp = AP_F4(contactpos.m_Vector);
			float d[4] = {q[0] - cp[0], q[1] - cp[1], q[2] - cp[2], q[3] - cp[3]};
			float d2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3];
			float radius = this->m_piSpecification.m_pPointer->m_WheelRadii[i];
			if (d2 < radius * radius) {
				bwheelshot = true;
				this->m_damagewheels.damagewheel[i].bShot = true;
				this->m_damagewheels.bTouched = true;
				phObjectWakeUp((PHbaseObj *)this->m_piHandling.m_pPointer->GetPhysicsObject());
			}
		}
	}
	if (bwheelshot) {
		return false;
	}

	// ---- bullet holes ----
	if (this->m_pBulletHoleMgr == nullptr) {
		this->GetBulletHolder();
	}
	if (this->m_pBulletHoleMgr == nullptr) {
		return !blockedByArmour();
	}
	float minDist = 10000.0f;
	this->GetDamageSectionHolderIfNecessary();
	float minDist2 = minDist;
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	sVisitNode *walker = this->m_pPanelsVL;
	unsigned int *traversalLUT = this->m_piSpecification.m_pPointer->m_TraversalLUT;
	bool bHitEngine = false;
	uint32 minI = 0xffffffff;
	uint32 minP = 0;
	cDamageSection *pminDSec = nullptr;
	cBulletDataReader reader;
	reader.m_pHeader = this->m_pBullets;
	reader.m_pBullets = nullptr;
	reader.FindBullets();
	uint32 minI2 = 0xffffffff;
	cDamageSection *pminDSec2 = nullptr;
	sCosmeticInfo *engine = &this->m_piSpecification.m_pPointer->m_Engine;
	MAm4 MPI;
	for (; walker->part != 0xffffffff; walker++) {
		SNewVehicleHierarchyPart *part = &parts[walker->part];
		if (this->m_pMParts != nullptr) {
			if (part->m_MovingPartRef != -1) {
				*pNext++ = midtrans + part->m_MovingPartRef;
			}
			if (part->m_DamagePartRef == -1 || !(part->m_DamagePartRef < this->m_NumDS)) {
				pNext -= walker->pop;
				continue;
			}
		}
		int16 dref = part->m_DamagePartRef;
		cDamageSection *ds = (this->m_pDSecs != nullptr && dref != -1) ? &this->m_pDSecs->m_DSecs[dref] : nullptr;
		SNewVehicleHierarchyDamagingPart *dpart = dref != -1 ? &this->m_pDParts[dref] : nullptr;
		bool fp = false;
		float colpoint[4] = {ori[0], ori[1], ori[2], ori[3]};
		if (ds != nullptr) {
			fp = !((uint16)ds->state < 4);
		}
		MAm4 *top = pNext[-1];
		if (top != nullptr && !fp) {
			MPI.invertRotateTranslate(*top);
			float v[4] = {ori[0], ori[1], ori[2], 1.0f};
			mulv(MPI, v, colpoint);
			colpoint[3] = 0.0f;
		}
		PHcollisionModel *model = (PHcollisionModel *)(intptr_t)phGetModel((MMmodelList *)this->m_pModels, (int)(uint16)part->m_PhysicsModelRef);
		if (model != nullptr && phCMGetCount(model) > 0) {
			PHprimitive *prim = phCMGetPrimitive(model, 0);
			float diff[4];
			if (ds == nullptr || ds->pPhys == nullptr) {
				MPI.invertRotateTranslate(dpart->m_PhysTrans);
				MAm4 *T = (MAm4 *)phCMPrimitiveGetTransformPtr(prim);
				MAm4 M = MPI.operator*(*T);
				const float *c3 = AP_F4(M.m_Matrix.col[3]);
				diff[0] = c3[0] - colpoint[0];
				diff[1] = c3[1] - colpoint[1];
				diff[2] = c3[2] - colpoint[2];
				diff[3] = 0.0f - colpoint[3];
			} else {
				const float *pp = phObjectPosition((PHbaseObj *)ds->pPhys);
				float v[4] = {pp[0], pp[1], pp[2], 1.0f};
				float w[4];
				mulv(m4VehicleInverse, v, w);
				diff[0] = w[0] - colpoint[0];
				diff[1] = w[1] - colpoint[1];
				diff[2] = w[2] - colpoint[2];
				diff[3] = 0.0f - colpoint[3];
			}
			MAv3 vec;
			phCMPrimitiveGetBox(prim, &vec);
			const float *bx = AP_F4(vec.m_Vector);
			float radius = __builtin_sqrtf(bx[0] * bx[0] + bx[1] * bx[1] + bx[2] * bx[2]);
			float d2 = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
			if (dref == engine->DPID && dref != -1 && d2 <= radius * radius * 1.5625f) {
				bHitEngine = true;
			}
			if (d2 <= radius * radius * 2.25f) {
				uint32 p = traversalLUT[dref];
				uint32 *hdr = reader.m_pHeader;
				if (p < hdr[1]) {
					uint32 start = hdr[p + 2];
					auto count = [&]() -> uint32 {
						return p + 1 < hdr[1] ? hdr[p + 3] - hdr[p + 2] : hdr[0] - hdr[p + 2];
					};
					if (count() != 0) {
						SBullet *bullet = reader.m_pBullets + hdr[p + 2];
						for (uint32 i = 0; i < count(); i++, bullet++) {
							MAv4 c = bullet->CleanPos();
							const float *cc = AP_F4(c.m_Vector);
							float dx = cc[0] - colpoint[0], dy = cc[1] - colpoint[1], dz = cc[2] - colpoint[2];
							float bd2 = dx * dx + dy * dy + dz * dz;
							if (bd2 < minDist && bd2 < 0.140625f) {
								bFoundAny = true;
								uint32 idx = start + i;
								if (this->m_pBulletHoleMgr->m_BulletHoleBkt[idx] == 0xff) {
									minDist = bd2;
									minI = idx;
									minP = p;
									pminDSec = ds;
								} else if (bd2 < minDist2) {
									minI2 = idx;
									minDist2 = bd2;
									pminDSec2 = ds;
								}
								bOnGlass = bullet->m_bIsOnGlass != 0 || fp;
							}
						}
					}
				}
			}
		}
		if (this->m_pMParts != nullptr) {
			pNext -= walker->pop;
		}
	}

	// ---- engine ----
	if (bHitEngine) {
		const float *ep = AP_F4(engine->pos.m_Vector);
		float dx = ori[0] - ep[0], dy = ori[1] - ep[1], dz = ori[2] - ep[2];
		if (4.0f < dx * dx + dy * dy + dz * dz) {
			bHitEngine = false;
		}
		if (bHitEngine && this->GetDamageSectionHolderIfNecessary()) {
			cDamageSection &eds = this->m_pDSecs->m_DSecs[engine->DPID];
			if (eds.Bdamage < 1.0f) {
				eds.Bdamage = eds.Bdamage + 0.083333336f;
			}
		}
	}
	bool cheat = false;
	if (this->m_PhysicsPri == 1) {
		cheat = ((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->CProfileSettings::IsCheatActive(eCheat_Invincibility);
	}
	if (!cheat) {
		cheat = false;
		if (this->m_PhysicsPri == 1) {
			cheat = ((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->CProfileSettings::IsCheatActive(eCheat_IndestructableCars);
		}
		if (!cheat) {
			float immunity = 1.0f;
			uint32 pri = (uint32)this->m_PhysicsPri;
			if (pri < 3 && pri != 0) {
				immunity = GetPlayerVehicleBulletImmunity();
			}
			float bp = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->VehicleBulletproofness();
			float bar = this->m_BDBar + bp * (this->m_BSoft * 0.033333335f) * immunity;
			bar = bar < 1.0f ? bar : 1.0f;   // min.s
			bar = bar > 0.0f ? bar : 0.0f;   // max.s
			this->m_BDBar = bar;
		}
	}
	if (1.0f <= this->CVehicle::QueryVehicleDamageInternal()) {
		this->CriticalStrike(true);
	}
	CSfxBulletImpact *impact = nullptr;
	CSfxSparks *sparks = nullptr;
	if (!(this->m_bDamageFXEmbargo > 0)) {
		impact = ((CISFXServer *)this->m_piSFXServer.m_pPointer)->GetBulletImpactFX();
		sparks = ((CISFXServer *)this->m_piSFXServer.m_pPointer)->GetSparksFX();
	}
	const float *cp = AP_F4(contactpos.m_Vector);
	const float *cn = AP_F4(contactnorm.m_Vector);
	if (minI != 0xffffffff) {
		SBullet *bullet = &reader.m_pBullets[minI];
		bOnGlass = bullet->m_bIsOnGlass != 0;
		if (pminDSec != nullptr) {
			pminDSec->Bdamage = pminDSec->Bdamage + 0.083333336f;
		}
		gpBulletedVehicle = this;
		this->m_pBulletHoleMgr->AddBulletHole((int)minI, (int)minP, pminDSec, reader, this->m_RenderingPri, impact, m4VehicleMatrix, this);
		gpBulletedVehicle = nullptr;
		sLampInfo *lamps = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetLampInfo();
		for (int k = 0; k < 20; k++) {
			if (!lamps[k].info.ispresent) {
				continue;
			}
			MAv4 c = bullet->CleanPos();
			const float *cc = AP_F4(c.m_Vector);
			const float *lp = AP_F4(lamps[k].info.pos.m_Vector);
			float dx = cc[0] - lp[0], dy = cc[1] - lp[1], dz = cc[2] - lp[2];
			if (dx * dx + dy * dy + dz * dz <= 0.0225f) {
				if (!this->m_Lamps[k].bBroke) {
					this->m_Lamps[k].SmashIt(this, lamps[k].type);
				}
				this->m_Lamps[k].bBroke = true;
			}
		}
	} else {
		if (minI2 != 0xffffffff) {
			if (pminDSec2 != nullptr) {
				pminDSec2->Bdamage = pminDSec2->Bdamage + 0.083333336f;
			}
			if (reader.m_pBullets[minI2].m_bIsOnGlass != 0 && pminDSec2 != nullptr) {
				sDamageWindow &win = pminDSec2->window;
				if (win.hits < 3) {
					win.hits = win.hits + 1;
				}
				if (!(win.hits < 2) && (uint8)win.state == 0) {
					pminDSec2->SetWindowState(eFrosty, this, false);
				}
				if (!(win.hits < 3) && (uint8)win.state < 2) {
					pminDSec2->SetWindowState(eSmashed, this, false);
				}
			}
		}
		if (impact != nullptr || sparks != nullptr) {
			bool boom = false;
			bool doSparks = true;
			if (impact != nullptr) {
				impact->SetImpactColor(CSFXBULLETIMPACT_TRANSPARENT_WHITE);
			}
			if (minI2 != 0xffffffff) {
				boom = true;
				if (pminDSec2 != nullptr && reader.m_pBullets[minI2].m_bIsOnGlass != 0) {
					doSparks = false;
					if (!((uint8)pminDSec2->window.state < 2)) {
						boom = false;
					}
				}
			}
			if (boom) {
				if (impact != nullptr) {
					impact->Booom(cp[0], cp[1], cp[2], cn[0], cn[1], cn[2]);
				}
				if (sparks != nullptr && doSparks) {
					sparks->Booom(cp[0], cp[1], cp[2], cn[0], cn[1], cn[2], 1.0f);
				}
			}
		}
	}

	// ---- panel knocked loose / off ----
	cDamageSection *pd = minI != 0xffffffff ? pminDSec : (minI2 != 0xffffffff ? pminDSec2 : nullptr);
	if (pd != nullptr && 0.25f < pd->GetBulletDamage()) {
		uint32 dsid = (uint32)(pd - this->m_pDSecs->m_DSecs);
		SNewVehicleHierarchyPart &dp = this->m_pParts[this->m_pDPLUT[dsid]];
		bool isDoor = dp.m_eType == 1 && (uint16)(dp.m_eSubType - 0x23) < 2;
		if (isDoor) {
			eDSstate target = (eDSstate)0;
			bool act = false;
			if ((uint16)pd->state == 0) {
				if (ori[0] < 0.0f) {
					float v = pd->damage[1] + 0.1f;
					pd->damage[0] = v < 1.0f ? v : 1.0f;
				} else {
					float v = pd->damage[0] + 0.1f;
					pd->damage[1] = v < 1.0f ? v : 1.0f;
				}
				target = (eDSstate)3;
				act = true;
			} else if ((uint16)pd->state == 3 && 0.675f < pd->GetBulletDamage()) {
				if ((((uint16)pd->flags >> 2) & 1) != 0 && ori[0] < 0.0f) {
					act = true;
				} else if (0.0f <= ori[0]) {
					act = true;
				}
				target = (eDSstate)4;
			}
			if (act) {
				if (this->GetDamageSectionHolderIfNecessary() && this->GetMovingPartHolderIfNecessary() && dsid != 0xffffffff) {
					this->CVehicle::GetFlattenedPartTransform((int32)this->m_pDPLUT[dsid], MPI);
					this->m_pDSecs->GetDSec(dsid).DSstatechange(target, this, MPI, true, nullptr, false);
				}
				phObjectWakeUp((PHbaseObj *)this->m_piHandling.m_pPointer->GetPhysicsObject());
			}
		}
	}
	if (blockedByArmour()) {
		return false;
	}
	return bFoundAny ? bOnGlass : true;
