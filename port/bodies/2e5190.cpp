	// Hand-written from the asm (0x2e5190; jump tables 0x44bff0 old state, 0x44c010 new state,
	// 0x44c030 joint parameters by part subtype).
	static const uint32 wind_matts[3] = {0, 1, 2};   // window substances (.rodata 0x44bfe0)
	auto mulv = [](MAm4 &m, const float v[4], float out[4]) {
		const float *c0 = AP_F4(m.m_Matrix.col[0]), *c1 = AP_F4(m.m_Matrix.col[1]);
		const float *c2 = AP_F4(m.m_Matrix.col[2]), *c3 = AP_F4(m.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			out[k] = c0[k] * v[0] + c1[k] * v[1] + c2[k] * v[2] + c3[k] * v[3];
		}
	};
	// m * (v.xyz, 1) with the result's w cleared (the VU code sets w = 1 before and 0 after)
	auto xform = [&mulv](MAm4 &m, const float *v, float *out) {
		float in[4] = {v[0], v[1], v[2], 1.0f};
		mulv(m, in, out);
		out[3] = 0.0f;
	};
	auto len2 = [](const float *v) -> float { return v[0] * v[0] + v[1] * v[1] + v[2] * v[2]; };
	CIVehicleManager *vmgr = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	CAutoPtr_IVehicle_int_ piOwner = {(IVehicle *)pOwner};

	int32 dpid = (int32)(this - pOwner->m_pDSecs->m_DSecs);
	PHmodelList *pModels = pOwner->m_pModels;
	PHobject *pReturnPhys = nullptr;
	PHobject *pparent = pOwner->m_piHandling.m_pPointer->GetPhysicsObject();
	SNewVehicleHierarchyPart *currentPart = &pOwner->m_pParts[pOwner->m_pDPLUT[dpid]];
	SNewVehicleHierarchyDamagingPart *LPD = &pOwner->m_pDParts[dpid];
	MAm4 m4VehicleMatrix = pOwner->GetMatrix();
	if ((((uint16)this->flags >> 5) & 1) != 0) {
		return nullptr;
	}
	if ((uint32)newstate == (uint32)(uint16)this->state || currentPart->m_eSubType == 0x26) {
		return nullptr;
	}
	bool canMulti = false;
	if (pOwner->m_bMultiAllowed != 0 && pOwner->m_piPartner.m_pPointer == nullptr) {
		bool cop = false;
		if ((uint32)(pOwner->m_PhysicsPri - 6) < 2) {
			cop = ((CVehicleSpecification *)pOwner->m_piSpecification.m_pPointer)->VehicleIsACop();
		}
		if (!cop && pOwner->m_PhysicsPri != 5 && (int32)pOwner->m_PhysicsState == 0) {
			canMulti = (int32)pOwner->m_piHandling.m_pPointer->GetPhysicsState() == 0;
		}
	}
	int32 ns = (int32)newstate;
	if (!canMulti && ns >= 2 && ns < 4) {
		return nullptr;
	}
	if (pOwner->m_bRecordedVehicle && ns == 3) {
		return nullptr;
	}
	if (ns > 0 && ns < 4) {
		if (currentPart->m_MovingPartRef == -1) {
			return nullptr;
		}
		if (!pOwner->GetMovingPartHolderIfNecessary()) {
			return nullptr;
		}
	}
	if (((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->LooseCarDoorsDisallowed() && ns == 3) {
		uint16 st = currentPart->m_eSubType;
		if (currentPart->m_eType == 1 && ((st >= 0x1f && st < 0x3a) || st == 1)) {
			return nullptr;
		}
	}
	uint16 flags = (uint16)this->flags;
	if ((flags & 1) != 0 && ns > 0) {
		return nullptr;
	}
	if (((flags >> 3) & 1) != 0 && ns == 3) {
		return nullptr;
	}
	if (((flags >> 4) & 1) != 0 && ns == 4) {
		return nullptr;
	}

	// ---- physical parent: nearest ancestor panel that is still attached and physical ----
	SNewVehicleHierarchyDamagingPart *pparLPD = nullptr;
	MAm4 *pparpartM = nullptr;
	if (1 < ns) {
		SNewVehicleHierarchyPart *base = (SNewVehicleHierarchyPart *)(pOwner->m_pHierarchy + 1);
		auto parentOf = [base](SNewVehicleHierarchyPart *cur) -> SNewVehicleHierarchyPart * {
			int count = 0;
			while (base < cur) {
				cur--;
				count++;
				if (count < (int)cur->m_nskip) {
					break;
				}
			}
			return cur;
		};
		SNewVehicleHierarchyPart *par = parentOf(currentPart);
		while (par->m_eType == 1) {
			int16 dref = par->m_DamagePartRef;
			if (dref != -1) {
				cDamageSection &pds = pOwner->m_pDSecs->m_DSecs[dref];
				if (pds.pPhys != nullptr && (uint16)pds.state < 4) {
					pparent = pds.pPhys;
					pparLPD = &pOwner->m_pDParts[dref];
					pOwner->StepFlattenHierarchy();
					pparpartM = &pOwner->m_pMParts->m_FlatHierarchy[par->m_MovingPartRef];
					break;
				}
			}
			par = parentOf(par);
		}
	}

	// ---- leaving a jointed state ----
	uint16 oldstate = (uint16)this->state;
	if (oldstate == 2 || oldstate == 3) {
		pOwner->DetachLinkedPhysicalChildren(this, *currentPart, partM, suppressfragments);
		this->MultiUnlink(pOwner);
		if (this->pPhys != nullptr && phObjectPreCollisionCallBackData((PHbaseObj *)this->pPhys) == 2) {
			phObjectPreCollisionCallBackDataSet((PHbaseObj *)this->pPhys, 0);
		}
	}

	switch ((uint32)ns) {
	case 0: {
		CVehicle__cMovingPartHolder *mph = pOwner->m_pMParts;
		int16 ref = pOwner->m_pParts[pOwner->m_pDPLUT[dpid]].m_MovingPartRef;
		if (mph != nullptr && ref != -1) {
			sData &d = mph->m_MParts[ref].data;
			for (int c = 0; c < 4; c++) {
				float *t1 = AP_F4(d.m_trans.m_Matrix.col[c]);
				float *t2 = AP_F4(d.m_prtrans.m_Matrix.col[c]);
				for (int k = 0; k < 4; k++) {
					t1[k] = c == k ? 1.0f : 0.0f;
					t2[k] = c == k ? 1.0f : 0.0f;
				}
			}
			d.m_bIdentity = true;
			d.m_bOverride = false;
			d.m_bLastIdentity = true;
			d.m_bMiss1Store = false;
			d.m_bLastOverride = false;
		}
		if (this->pPhys != nullptr) {
			this->MakeUnPhysical();
		}
		this->state = newstate;
		break;
	}
	case 1:
		if (this->pPhys == nullptr) {
			this->MakePhysical(partM, pModels, pparent, *currentPart, *LPD, m4VehicleMatrix, pOwner);
		}
		this->state = newstate;
		break;
	case 2:
	case 3: {
		PHmulti *multi = nullptr;
		bool fail = false;
		if (this->pPhys == nullptr) {
			if (!pOwner->IncPhysicalChildren()) {
				fail = true;
			} else if (!vmgr->GetMultibodyPanelToken(piOwner)) {
				fail = true;
			} else {
				multi = pOwner->GetMulti();
				if (multi == nullptr) {
					vmgr->ReleaseMultibodyPanelToken(piOwner);
				} else {
					this->MakePhysical(partM, pModels, pparent, *currentPart, *LPD, m4VehicleMatrix, pOwner);
					if (this->pPhys == nullptr) {
						vmgr->ReleaseMultibodyPanelToken(piOwner);
						pOwner->DecPhysicalChildren();
					}
				}
			}
		} else if (vmgr->GetMultibodyPanelToken(piOwner)) {
			multi = pOwner->GetMulti();
		}
		if (this->pPhys == nullptr || multi == nullptr || fail) {
			return nullptr;
		}
		SNewVehicleHierarchyMovingPart *mp = &((CVehicleSpecification *)pOwner->GetSpecification().m_pPointer)->GetMovingParts()[currentPart->m_MovingPartRef];
		const float *mpos = AP_F4(mp->m_RotationPos.m_Vector);
		const float *maxis = AP_F4(mp->m_RotationAxis.m_Vector);
		MAv3 rotP, rotA;
		float *rp = AP_F4(rotP.m_Vector);
		float *ra = AP_F4(rotA.m_Vector);
		rp[0] = mpos[0]; rp[1] = mpos[1]; rp[2] = mpos[2]; rp[3] = 0.0f;
		ra[0] = maxis[0]; ra[1] = maxis[1]; ra[2] = maxis[2]; ra[3] = 0.0f;
		bool isDoor = currentPart->m_eType == 1 && (uint16)(currentPart->m_eSubType - 0x23) < 2;
		if (isDoor) {
			if (this->damage[1] < this->damage[0]) {
				this->flags = (int16)((uint16)this->flags | 4);
			}
			float sign = this->damage[1] < this->damage[0] ? 1.0f : -1.0f;
			ra[0] = ra[0] * sign; ra[1] = ra[1] * sign; ra[2] = ra[2] * sign;
			float bounds = ((CVehicleSpecification *)pOwner->CVehicle::GetSpecification().m_pPointer)->m_Bounds[0];
			rp[0] = mpos[0] + sign * bounds * 0.4375f;
			rp[1] = mpos[1];
			rp[2] = mpos[2];
			rp[3] = 0.0f;
		}
		MAv3 off = pOwner->GetHingeCrumpleOffset(dpid, rotP);
		const float *of = AP_F4(off.m_Vector);
		for (int k = 0; k < 4; k++) {
			rp[k] = rp[k] + of[k];
		}
		MAm4 DSPT;
		DSPT.invertRotateTranslate(partM);
		MAm4 DSPTR = LPD->m_PhysTrans.operator*(DSPT);
		MAm4 DSPTRrot = DSPTR;
		{
			float *c3 = AP_F4(DSPTRrot.m_Matrix.col[3]);
			c3[0] = 0.0f; c3[1] = 0.0f; c3[2] = 0.0f; c3[3] = 1.0f;
		}
		int njoint = (currentPart->m_eSubType == 0x74 || currentPart->m_eSubType == 0x78) ? 2 : 1;
		float hz[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		nRICarPartCharacteristics__GetPartHingeZero((ePartSubType)currentPart->m_eSubType, hz);
		MAv3 zero;
		memset(&zero, 0, sizeof(zero));
		// parz = (rotA x hingezero) x rotA (vopmula/vopmsub pairs)
		float cx[3] = {ra[1] * hz[2] - hz[1] * ra[2], ra[2] * hz[0] - hz[2] * ra[0], ra[0] * hz[1] - hz[0] * ra[1]};
		MAv3 parz;
		float *pz = AP_F4(parz.m_Vector);
		pz[0] = cx[1] * ra[2] - ra[1] * cx[2];
		pz[1] = cx[2] * ra[0] - ra[2] * cx[0];
		pz[2] = cx[0] * ra[1] - ra[0] * cx[1];
		pz[3] = ra[3];
		if (parz.approxEqual(zero)) {
			this->MakeUnPhysical();
			pOwner->DecPhysicalChildren();
			vmgr->ReleaseMultibodyPanelToken(piOwner);
			return nullptr;
		}
		MAv3 localaxis, localz, localjp, parjp, axis;
		xform(DSPTRrot, ra, AP_F4(localaxis.m_Vector));
		xform(DSPTRrot, pz, AP_F4(localz.m_Vector));
		xform(DSPTR, rp, AP_F4(localjp.m_Vector));
		parjp = rotP;
		axis = rotA;
		if (pparLPD != nullptr) {
			MAm4 Mi;
			Mi.invertRotateTranslate(*pparpartM);
			MAm4 parDSPTR = pparLPD->m_PhysTrans.operator*(Mi);
			MAm4 parRot = parDSPTR;
			float *c3 = AP_F4(parRot.m_Matrix.col[3]);
			c3[0] = 0.0f; c3[1] = 0.0f; c3[2] = 0.0f; c3[3] = 1.0f;
			xform(parDSPTR, rp, AP_F4(parjp.m_Vector));
			xform(parRot, ra, AP_F4(axis.m_Vector));
			float pz0[4] = {pz[0], pz[1], pz[2], pz[3]};
			xform(parRot, pz0, pz);
		}
		if (njoint == 1 && ns == 3) {
			// loose door: hinge rest position a quarter turn open (rotation of -pi/8 * 2 about the axis)
			float *la = AP_F4(localaxis.m_Vector);
			float rs = 1.0f / __builtin_sqrtf(la[0] * la[0] + la[1] * la[1] + la[2] * la[2]);   // vrsqrt
			float n[4] = {la[0] * rs, la[1] * rs, la[2] * rs, la[3] * rs};
			float s = vu0_sin(-0.3926991f);   // vcallms 0x478
			float c = vu0_cos(-0.3926991f);   // vcallms 0x530
			MAq q;
			float *qf = AP_F4(q.m_Quaternion);
			qf[0] = n[0] * s; qf[1] = n[1] * s; qf[2] = n[2] * s; qf[3] = c;
			MAm4 R;
			R.initFromQandV3(q, zero);
			float lz[4];
			memcpy(lz, AP_F4(localz.m_Vector), sizeof(lz));
			xform(R, lz, AP_F4(localz.m_Vector));
		}
		PHobject *link = pLinkTo != nullptr ? pLinkTo : pparent;
		if (phObjectMakeJoint(this->pPhys, &localjp, &localaxis, &localz, link, &parjp, &axis, &parz, njoint) != 2) {
			this->MakeUnPhysical();
			pOwner->DecPhysicalChildren();
			vmgr->ReleaseMultibodyPanelToken(piOwner);
			return nullptr;
		}
		float lowlimit = 0.0f, highlimit = 0.0f, restpos = 0.0f;
		if (currentPart->m_eSubType == 0x27) {
			lowlimit = -6.2831855f;
			highlimit = 6.2831855f;
		} else if (currentPart->m_eSubType == 0x73) {
			highlimit = 1.5707964f;
		} else if (njoint == 1 && ns == 3) {
			lowlimit = -0.7853982f;
			highlimit = 0.7853982f;
			restpos = -0.7853982f;
		}
		phObjectSetLowLimit(this->pPhys, lowlimit);
		phObjectSetHighLimit(this->pPhys, highlimit);
		phObjectSetJointPos(this->pPhys, restpos);
		float spring, damping, airresist, restit;
		if (currentPart->m_eSubType == 4) {
			spring = 24.0f; damping = 1.0f; airresist = 2.0f; restit = 0.6f;
		} else if (currentPart->m_eSubType == 5) {
			spring = 12.0f; damping = 1.0f; airresist = 0.1f; restit = 0.6f;
		} else {
			spring = 0.0f; damping = 9.0f; airresist = 1.5f; restit = 0.2f;
		}
		phObjectSetSpring(this->pPhys, spring);
		phObjectSetDamping(this->pPhys, damping);
		phObjectSetAirResistance(this->pPhys, airresist);
		phObjectSetLimitRestitution(this->pPhys, restit);
		if (currentPart->m_eType == 1 && (uint16)(currentPart->m_eSubType - 0x23) < 2) {
			phObjectDisableMultibodyParentImpulses(this->pPhys);
			phObjectPreCollisionCallBackDataSet((PHbaseObj *)this->pPhys, 2);
		}
		if (currentPart->m_eSubType == 4) {
			phObjectDisableMultibodyParentImpulses(this->pPhys);
			phObjectPreCollisionCallBackDataSet((PHbaseObj *)this->pPhys, 2);
		}
		// PS2 API: the callback data is a 32-bit address (truncated on a 64-bit build)
		phObjectPostCollisionCallBackDataSet((PHbaseObj *)this->pPhys, (int)(intptr_t)&pOwner->m_CBHandle);
		this->autoclosetimer = ns == 3 ? 20.0f : 0.0f;
		this->lastdamage = (this->damage[0] + this->damage[1]) * 0.5f;
		this->state = newstate;
		break;
	}
	case 4: {
		this->DetachDamageVehicle(pOwner);
		if (suppressfragments) {
			this->state = newstate;
			break;
		}
		if (this->pPhys == nullptr) {
			if (((uint16)this->flags & 1) == 0) {
				this->MakePhysical(partM, pModels, pparent, *currentPart, *LPD, m4VehicleMatrix, pOwner);
			}
		} else {
			MAv3 vel, avel, cvel, cavel;
			phObjectGetVelocity(this->pPhys, &vel);
			phObjectGetAngularVelocity(this->pPhys, &avel);
			phObjectGetVelocity(pOwner->m_piHandling.m_pPointer->GetPhysicsObject(), &cvel);
			phObjectGetAngularVelocity(pOwner->m_piHandling.m_pPointer->GetPhysicsObject(), &cavel);
			float *v = AP_F4(vel.m_Vector), *av = AP_F4(avel.m_Vector);
			float *cv = AP_F4(cvel.m_Vector), *cav = AP_F4(cavel.m_Vector);
			const float *cachev = AP_F4(pOwner->m_CacheVel.m_Vector);
			const float *cacheav = AP_F4(pOwner->m_CacheAV.m_Vector);
			for (int k = 0; k < 3; k++) {
				cv[k] = (cv[k] + cachev[k]) * 0.5f;
				cav[k] = (cav[k] + cacheav[k]) * 0.5f;
			}
			float limv = len2(cv) < 9.9999994e-11f ? 0.0f : __builtin_sqrtf(len2(cv)) * 2.0f;
			float lima = len2(cav) < 9.9999994e-11f ? 0.0f : __builtin_sqrtf(len2(cav)) * 2.0f;
			// pull the panel's own velocity toward the car's until it is no more than twice as fast
			if (!(len2(v) < 9.9999994e-11f)) {
				int i = 5;
				for (;;) {
					float l = __builtin_sqrtf(len2(v));
					i--;
					if (!(limv < l) || i == -1) {
						break;
					}
					for (int k = 0; k < 3; k++) {
						v[k] = (v[k] + cv[k]) * 0.5f;
					}
				}
			}
			if (!(len2(av) < 9.9999994e-11f)) {
				int i = 5;
				for (;;) {
					float l = __builtin_sqrtf(len2(av));
					i--;
					if (!(lima < l) || i == -1) {
						break;
					}
					for (int k = 0; k < 3; k++) {
						av[k] = (av[k] + cav[k]) * 0.5f;
					}
				}
			}
			phObjectVelocitySet(this->pPhys, &vel);
			phObjectAngularVelocitySet(this->pPhys, &avel);
		}
		if (this->pPhys != nullptr) {
			uint16 st = currentPart->m_eSubType;
			if (st == 0x25 || st == 0x27 || st == 0xe) {
				float t0, t15, t16, t17;
				memcpy(&t0, &pOwner->m_pParams->m_TweakVals[0].data, 4);
				phObjectMassSet(this->pPhys, t0 * 0.33333334f);
				memcpy(&t15, &pOwner->m_pParams->m_TweakVals[15].data, 4);
				memcpy(&t16, &pOwner->m_pParams->m_TweakVals[16].data, 4);
				memcpy(&t17, &pOwner->m_pParams->m_TweakVals[17].data, 4);
				MAv3 MOI;
				float *moi = AP_F4(MOI.m_Vector);
				moi[0] = t15 * 0.33333334f;
				moi[1] = t16 * 0.33333334f;
				moi[2] = t17;
				moi[3] = 0.0f;
				phObjectMassTensorSet(this->pPhys, &MOI);
			}
			uint16 type = currentPart->m_eType;
			bool isLight = (type == 1 && st > 0x41 && st < 0x46) || (type == 8 && st > 0x47 && st < 0x4e);
			bool morph;
			if (isLight) {
				morph = false;
			} else if (type != 1) {
				morph = (currentPart->m_PartFlags & 1) != 0;
			} else if ((uint16)(st - 0x3d) < 5 || st == 0x2d || st == 0x57 || st == 0x59 || st == 0x58) {
				morph = false;
			} else {
				morph = (currentPart->m_PartFlags & 1) != 0;
			}
			phObjectCollisionGroupSet((PHbaseObj *)this->pPhys, 2);
			phObjectSetLineCheck((PHbaseObj *)this->pPhys, 0xcf);
			SCreateVehiclePanel1 create;
			memset(&create, 0, sizeof(create));
			create.m_physical.m_graphics_to_physics = &LPD->m_PhysTrans;
			create.m_physical.m_physics_object = this->pPhys;
			create.m_physical.m_region_id.xz = 0xffffffffu;
			create.m_physical.m_prop_overrides.m_overrides = 0;
			uint32 vt = (uint32)((CVehicleSpecification *)pOwner->GetSpecification().m_pPointer)->GetVehicleType();
			create.m_physical.m_pre_collision_callbacks = false;
			create.m_rgba_colour = pOwner->m_Tint;
			create.m_physical.m_model_handle.handle_m = (((vt & 0xfff) * 0x7c + 0x2001 + ((vt >> 0xc) & 0xf)) << 0x10) | ((uint32)currentPart->m_ModelHandle & 0x3ff);
			create.m_substance = wind_matts[(uint8)this->window.state];
			create.m_morphable = morph;
			create.m_zone1 = morph ? this->damage[0] : 0.0f;
			create.m_zone2 = morph ? this->damage[1] : 0.0f;
			sCustomCar *chav = pOwner->m_pChav;
			if (chav != nullptr) {
				if (dpid != -1 && (chav->panelversion[dpid] >> 7) != 0) {
					const unsigned char *rgb = chav->panelcolour[dpid].rgb;
					float *col = AP_F4(create.m_rgba_colour.m_Vector);
					col[0] = (float)rgb[0] * 0.003921569f;
					col[1] = (float)rgb[1] * 0.003921569f;
					col[2] = (float)rgb[2] * 0.003921569f;
					col[3] = 1.0f;
				}
				if (((pOwner->m_pChav->KitParts >> 0xf) & 1) != 0) {
					create.m_substance = 3;
				}
			}
			void_FragmentManager *fm = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
			fm->CreateFragmentImpl(create, fm->m_vehicle_panel, nullptr);
			pReturnPhys = this->pPhys;
			this->pPhys = nullptr;
		}
		this->state = newstate;
		break;
	}
	default:
		this->state = newstate;
		break;
	}

	if (dochilddetach) {
		pOwner->ChildDetach(this, *currentPart, partM, suppressfragments);
	}
	if (pOwner->m_pNetworkWrapper != nullptr) {
		sPanelDamage msg;
		msg.msgid = eMsgPanelDamage;
		msg.dpid = dpid;
		msg.data.damage[0] = this->damage[0];
		msg.data.damage[1] = this->damage[1];
		msg.data.state = (eState)(uint16)this->state;
		msg.data.suppressfragmentcreation = false;
		pOwner->m_pNetworkWrapper->NotifyPanelDamage(msg);
	}
	return pReturnPhys;
