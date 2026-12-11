	// Hand-written from the asm (0x2eb750). On the PS2 the per-part matrices live in scratchpad RAM
	// (0x70000000, 64 bytes each, [20] = the vehicle matrix at 0x70000500), the instance batch at
	// 0x70000540 and the lamp ghosts at 0x700017b0; here they are locals. nTransformIndex is the
	// index of the part matrix in that array (the PS2 computes (ptr - 0x70000000) >> 6).
	static const uint32 wblur_matts[4] = {0, 1, 2, 3};   // wblur_matts.12628 (.rodata 0x44ca08)
	static const int32 wblur_set[3] = {161, 162, 163};     // wblur_set.12629 (.rodata 0x44ca18)
	static const uint32 wind_matts[3] = {0, 1, 2};         // window substances (.rodata 0x44bfe0)
	auto modelHandle = [this](uint16 h) -> uint32 {
		uint32 t = (uint32)((CVehicleSpecification *)this->GetSpecification().m_pPointer)->GetVehicleType();
		return (((t & 0xfff) * 0x7c + 0x2001 + ((t >> 0xc) & 0xf)) << 0x10) | (h & 0x3ff);
	};
	auto tweak = [this](int32 idx) -> float {
		float f;
		memcpy(&f, &this->m_pParams->m_TweakVals[idx].data, 4);
		return f;
	};
	auto wheelIndex = [](uint16 st) -> int {
		switch (st) {
		case 0x1b: return 2;
		case 0x1d: return 3;
		case 0x1e: return 1;
		case 0x2a: return 5;
		case 0x2b: return 4;
		case 0x89: return 6;
		case 0x8a: return 7;
		default: return 0;
		}
	};
	auto setIdentity = [](MAm4 &m) {
		for (int c = 0; c < 4; c++) {
			float *col = AP_F4(m.m_Matrix.col[c]);
			for (int k = 0; k < 4; k++) {
				col[k] = c == k ? 1.0f : 0.0f;
			}
		}
	};
	// a damaged-off panel (state >= 1 with no physics object, or flagged invisible) is not drawn
	auto hiddenByDamage = [this](int16 dref) -> bool {
		cDamageSection &ds = this->m_pDSecs->m_DSecs[dref];
		if (!((int32)(uint16)ds.state < 1) && ds.pPhys == nullptr) {
			return true;
		}
		return ((uint16)ds.flags & 1) != 0;
	};
	MAm4 mats[21];
	MAm4 *pmidtrans_array[21];
	MAm4 *matstack[64];   // cFixedStack<MAm4 *, 8> on the PS2
	MAm4 **pNext = matstack;
	int32 option = (int32)this->m_variant;
	cInitLightingSettings InitLightingSettings(this->m_piManager, CAutoPtr_const_IVehicle_int_{(IVehicle *)this}, m4VehicleMatrix);
	bool bothered = InitLightingSettings.Bothered();
	cBatchLinearMorphInstance batch(piViewport, mats, &InitLightingSettings, bothered, nullptr);
	cBatchLinearMorphInstance *pBatch = &batch;

	float t = this->m_30Hztimer + fStepFraction * 0.25f;
	SWheelDrawData wheeldrawdata;
	wheeldrawdata.fFrontWheelAngleY = LinearInterpolate(this->m_previousWheelDrawData.fFrontWheelAngleY, this->m_wheelDrawData.fFrontWheelAngleY, t);
	wheeldrawdata.fFrontWheelAngleX = LinearInterpolate(this->m_previousWheelDrawData.fFrontWheelAngleX, this->m_wheelDrawData.fFrontWheelAngleX, t);
	wheeldrawdata.fRearWheelAngleX = LinearInterpolate(this->m_previousWheelDrawData.fRearWheelAngleX, this->m_wheelDrawData.fRearWheelAngleX, t);
	for (int i = 0; i < 8; i++) {
		wheeldrawdata.fSuspensionCompression[i] = LinearInterpolate(this->m_previousWheelDrawData.fSuspensionCompression[i], this->m_wheelDrawData.fSuspensionCompression[i], t);
	}
	MAm4 *vehicleMat = &mats[20];
	*vehicleMat = m4VehicleMatrix;
	*pNext++ = vehicleMat;
	MAm4 m1, m2;
	setIdentity(m1);
	setIdentity(m2);
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);

	// ---- moving parts: build their matrices ----
	for (sVisitNode *walker = this->m_pMPVL; walker->part != 0xffffffff; walker++) {
		SNewVehicleHierarchyPart *CPart = &parts[walker->part];
		int32 ref = CPart->m_MovingPartRef;
		MAm4 *dst = &mats[ref];
		if (CPart->m_eType == 2) {
			nDrawVehicleHierarchy__GetWheelTransform(*this, wheeldrawdata, *CPart, *dst, *pNext[-1], m1, m2);
		} else {
			CVehicle__cMovingPartHolder *mp = this->m_pMParts;
			if (mp == nullptr || mp->m_MParts[ref].data.m_bIdentity) {
				dst = pNext[-1];
			} else {
				sData &d = mp->m_MParts[ref].data;
				float frac = d.m_bOverride != d.m_bLastOverride ? 1.0f : fStepFraction;
				if (d.m_bOverride) {
					*dst = DrawLinearInterpolate(d.m_prtrans, d.m_trans, frac);
				} else {
					const float *rp = AP_F4(this->m_pHMParts[ref].m_RotationPos.m_Vector);
					float *m2c3 = AP_F4(m2.m_Matrix.col[3]);
					m2c3[0] = 0.0f - rp[0];
					m2c3[1] = 0.0f - rp[1];
					m2c3[2] = 0.0f - rp[2];
					m2c3[3] = 1.0f;
					MAm4 T = DrawLinearInterpolate(d.m_prtrans, d.m_trans, frac);
					*dst = T.operator*(m2);
					float *c3 = AP_F4(dst->m_Matrix.col[3]);
					c3[0] = c3[0] + rp[0];
					c3[1] = c3[1] + rp[1];
					c3[2] = c3[2] + rp[2];
					c3[3] = 1.0f;
					*dst = pNext[-1]->operator*(*dst);
				}
			}
		}
		*pNext++ = dst;
		pmidtrans_array[CPart->m_MovingPartRef] = dst;
		pNext -= walker->pop;
	}

	// motion-blur substance per axle from the wheel speed
	float speed = this->m_piHandling.m_pPointer->GetFrontWheelSpeed();
	float v = __builtin_fabsf(speed) * 10.185917f * 0.018f;
	uint32 i = 0;
	while (i < 3 && tweak(wblur_set[i]) <= v) {
		i++;
	}
	uint32 blurF = wblur_matts[i];
	speed = this->m_piHandling.m_pPointer->GetRearWheelSpeed();
	v = __builtin_fabsf(speed) * 10.185917f * 0.018f;
	i = 0;
	while (i < 3 && tweak(wblur_set[i]) <= v) {
		i++;
	}
	uint32 blurB = wblur_matts[i];

	// ---- wheels ----
	matstack[0] = vehicleMat;
	pNext = &matstack[1];
	for (sVisitNode *walker = this->m_pWheelsVL; walker->part != 0xffffffff; walker++) {
		SNewVehicleHierarchyPart *part = &parts[walker->part];
		if (part->m_MovingPartRef != -1) {
			*pNext++ = pmidtrans_array[part->m_MovingPartRef];
		}
		int16 dref = part->m_DamagePartRef;
		if (dref != -1 && this->m_pDSecs != nullptr && hiddenByDamage(dref)) {
			pNext -= walker->pop;
			continue;
		}
		if (part->m_eType == 2) {
			int wheel = wheelIndex(part->m_eSubType);
			if (!this->m_damagewheels.damagewheel[wheel].bOff) {
				SBatchedLinearMorphInstance *inst = pBatch->Get();
				inst->fAlpha = 0.0f;
				inst->nTransformIndex = (int)(pNext[-1] - mats);
				inst->eLOD = (ELodType)((uint32)carlod | (VehicleDayNightCycleStubs__ShadowsRequired() ? 0x20u : 0u));
				inst->colour = this->m_Tint;
				inst->fZone2 = 0.0f;
				inst->fZone1 = 0.0f;
				int w2 = wheelIndex(part->m_eSubType);
				inst->whichSubstance = (int)((w2 == 0 || w2 == 2) ? blurF : blurB);
				inst->hModel.handle_m = modelHandle(part->m_ModelHandle) & 0xffff03ff;
				if (part->m_InstancePartRef != -1) {
					inst->nTransformIndex = -1;
					inst->mtxWorldTransform = *pNext[-1];
					inst->mtxWorldTransform = inst->mtxWorldTransform.operator*(this->m_pIParts[part->m_InstancePartRef].m_Trans);
				}
			}
		}
		pNext -= walker->pop;
	}

	// ---- panels ----
	matstack[0] = vehicleMat;
	pNext = &matstack[1];
	for (sVisitNode *walker = this->m_pPanelsVL; walker->part != 0xffffffff; walker++) {
		SNewVehicleHierarchyPart *part = &parts[walker->part];
		if (part->m_MovingPartRef != -1) {
			*pNext++ = pmidtrans_array[part->m_MovingPartRef];
		}
		int16 dref = part->m_DamagePartRef;
		if (dref != -1 && this->m_pDSecs != nullptr && hiddenByDamage(dref)) {
			pNext -= walker->pop;
			continue;
		}
		if (part->m_eType != 1) {
			pNext -= walker->pop;
			continue;
		}
		if ((part->m_PartFlags & 0x2000000) != 0) {
			option = option - 1;
			if (option != -1) {
				continue;   // the PS2 skips the pop here too
			}
		}
		bool glassOK = true;
		VehicleDayNightCycleStubs__ShadowsRequired();   // result unused on the PS2
		SBatchedLinearMorphInstance *inst = pBatch->Get();
		inst->fAlpha = 0.0f;
		inst->nTransformIndex = (int)(pNext[-1] - mats);
		bool shadows = VehicleDayNightCycleStubs__ShadowsRequired();
		inst->fZone1 = 0.0f;
		inst->fZone2 = 0.0f;
		inst->eLOD = (ELodType)((uint32)carlod | (shadows ? 0x20u : 0u));
		inst->whichSubstance = 0;
		inst->colour = this->m_Tint;
		inst->bDisableShininess = this->m_bExploded;
		if (this->m_pDSecs != nullptr && dref != -1) {
			cDamageSection &ds = this->m_pDSecs->m_DSecs[dref];
			uint16 st = part->m_eSubType;
			bool isLight = st > 0x41 && st < 0x46;
			uint32 morph = 0;
			if (!isLight && !((uint16)(st - 0x3d) < 5) && st != 0x2d && st != 0x57 && st != 0x58 && st != 0x59) {
				morph = part->m_PartFlags & 1;
			}
			if (morph != 0) {
				float z = ds.damage[0];
				z = z > 0.0f ? z : 0.0f;
				inst->fZone1 = z < 1.0f ? z : 1.0f;
				z = ds.damage[1];
				z = z > 0.0f ? z : 0.0f;
				inst->fZone2 = z < 1.0f ? z : 1.0f;
			}
			inst->whichSubstance = (int)wind_matts[(uint8)ds.window.state];
			glassOK = (uint8)ds.window.state < 2;
		}
		sCustomCar *chav = this->m_pChav;
		if (chav != nullptr) {
			bool custom = dref != -1 && (chav->panelversion[dref] >> 7) != 0;
			if (custom) {
				const unsigned char *rgb = chav->panelcolour[dref].rgb;
				float *col = AP_F4(inst->colour.m_Vector);
				col[0] = (float)rgb[0] * 0.003921569f;
				col[1] = (float)rgb[1] * 0.003921569f;
				col[2] = (float)rgb[2] * 0.003921569f;
				col[3] = 1.0f;
			}
			if (((this->m_pChav->KitParts >> 0xf) & 1) != 0 && inst->whichSubstance == 0) {
				inst->whichSubstance = 3;
			}
		}
		float avgZone = (inst->fZone1 + inst->fZone2) * 0.5f;
		inst->hModel.handle_m = modelHandle(part->m_ModelHandle) & 0xffff03ff;
		if (part->m_InstancePartRef != -1) {
			inst->nTransformIndex = -1;
			inst->mtxWorldTransform = *pNext[-1];
			inst->mtxWorldTransform = inst->mtxWorldTransform.operator*(this->m_pIParts[part->m_InstancePartRef].m_Trans);
		}
		if (this->m_pBulletHoleMgr != nullptr) {
			SLitLinearMorphInstances &lit = pBatch->GetLitInstances();
			sPassLightsAround pass;
			pass.ambColour = lit.ambColour;
			pass.light = lit.light;
			pass.eConfig = lit.eConfig;
			MAm4 *mtx = inst->nTransformIndex == -1 ? &inst->mtxWorldTransform : pNext[-1];
			bool glass = avgZone <= 0.5f ? glassOK : false;
			bool lighting = InitLightingSettings.Bothered();
			sBulletHolder *mgr = this->m_pBulletHoleMgr;
			for (int k = 0; k < 8; k++) {
				cQuadDecalBucket *b = mgr->m_pBulletModels[dref][0][k];
				if (b != nullptr) {
					b->Draw(piViewport, *mtx, &pass, lighting, false, 0);
				}
			}
			for (int k = 0; k < 8; k++) {
				if (!glass) {
					continue;
				}
				cQuadDecalBucket *b = mgr->m_pBulletModels[dref][1][k];
				if (b != nullptr) {
					b->Draw(piViewport, *mtx, &pass, lighting, false, 0);
				}
			}
		}
		pNext -= walker->pop;
	}
	pBatch->Switch(false);

	// ---- lamps ----
	option = (int32)this->m_variant;
	bool anyLit = false;
	for (int k = 0; k < 20; k++) {
		if (this->m_Lamps[k].bItsOn && !this->m_Lamps[k].bBroke) {
			anyLit = true;
			break;
		}
	}
	if (!anyLit) {
		return;
	}
	sGhostInstance ghosts[8];
	uint32 numghosts = 0;
	float lampcam[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	if (VehicleDayNightCycleStubs__LampBlursRequired()) {
		uint32 skip;
		if (!(LodMeasure <= 0.2546479f)) {
			skip = 0;
		} else if (!(LodMeasure <= 0.19098593f)) {
			skip = 1;
		} else if (!(LodMeasure <= 0.12732396f)) {
			skip = 2;
		} else if (!(0.09549297f < LodMeasure)) {
			skip = 4;
		} else {
			skip = 3;
		}
		numghosts = this->m_LampTrail.Draw(ghosts, skip);
		MAm4 Mcam = ((CPS2Viewport *)piViewport.m_pPointer)->GetCameraToWorldTransform();
		float cz[4];
		memcpy(cz, AP_F4(Mcam.m_Matrix.col[2]), sizeof(cz));
		cz[3] = 0.0f;
		MAm4 MI;
		MI.invertRotateTranslate(m4VehicleMatrix);
		const float *c0 = AP_F4(MI.m_Matrix.col[0]), *c1 = AP_F4(MI.m_Matrix.col[1]);
		const float *c2 = AP_F4(MI.m_Matrix.col[2]), *c3 = AP_F4(MI.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			lampcam[k] = c0[k] * cz[0] + c1[k] * cz[1] + c2[k] * cz[2] + c3[k] * cz[3];
		}
		for (uint32 g = 0; g < numghosts; g++) {
			ghosts[g].mtx = Mcam.operator*(ghosts[g].mtx);
		}
	}
	matstack[0] = vehicleMat;
	pNext = &matstack[1];
	sVisitNode *walker = this->m_pLampsVL;
	sLampState *state = this->m_Lamps;
	while (walker->part != 0xffffffff && state < this->m_Lamps + 20) {
		SNewVehicleHierarchyPart *lp = &parts[walker->part];
		do {
			if (lp->m_MovingPartRef != -1) {
				*pNext++ = pmidtrans_array[lp->m_MovingPartRef];
			}
			int16 dref = lp->m_DamagePartRef;
			if (dref != -1 && this->m_pDSecs != nullptr && hiddenByDamage(dref)) {
				pNext -= walker->pop;
				break;
			}
			if (lp->m_eType != 8) {
				pNext -= walker->pop;
				break;
			}
			if ((lp->m_PartFlags & 0x2000000) != 0) {
				option = option - 1;
				if (option != -1) {
					break;   // no pop, as on the PS2
				}
			}
			if (!(state->bItsOn && !state->bBroke)) {
				state->iFramesOn = 0;
				pNext -= walker->pop;
				break;
			}
			SBatchedLinearMorphInstance *inst = pBatch->Get();
			inst->eLOD = (ELodType)0x102;
			inst->fAlpha = 1.0f;
			inst->fZone1 = 0.0f;
			inst->nTransformIndex = (int)(pNext[-1] - mats);
			inst->fZone2 = 0.0f;
			inst->colour = this->m_Tint;
			inst->hModel.handle_m = modelHandle(lp->m_ModelHandle);
			if (lp->m_InstancePartRef != -1) {
				inst->nTransformIndex = -1;
				inst->mtxWorldTransform = *pNext[-1];
				inst->mtxWorldTransform = inst->mtxWorldTransform.operator*(this->m_pIParts[lp->m_InstancePartRef].m_Trans);
			}
			if (!(state->alpha == 1.0f)) {
				inst->fAlpha = state->alpha;
				inst->eLOD = (ELodType)((uint32)inst->eLOD | 0x80);
			}
			uint16 st = lp->m_eSubType;
			if (st >= 0x50 && st < 0x54) {
				float tm = this->m_LightFlashTimer;
				float a;
				if ((uint16)(st - 0x50) < 2) {
					a = 1.0f < tm ? 2.0f - tm : tm;
				} else if ((uint16)(st - 0x52) < 2) {
					a = 1.0f < tm ? tm - 1.0f : 1.0f - tm;
				} else {
					a = 1.0f;
				}
				inst->fAlpha = a;
				inst->eLOD = (ELodType)((uint32)inst->eLOD | 0x80);
			}
			if (VehicleDayNightCycleStubs__LampBlursRequired() && state->bCanBlur) {
				bool draw = true;
				switch (lp->m_eSubType) {
				case 9: case 50: case 51: case 70: case 71:
					draw = !(lampcam[2] <= 0.25881904f);
					break;
				case 10: case 11: case 12: case 13: case 46: case 47: case 48: case 49: case 78: case 79:
					draw = !(-0.25881904f <= lampcam[2]);
					break;
				default:
					break;
				}
				if (draw) {
					SBatchedLinearMorphInstance blur = *inst;
					blur.nTransformIndex = -1;
					SBatchedLinearMorphInstance ghost = blur;
					MAm4 *itrans = lp->m_InstancePartRef != -1 ? &this->m_pIParts[lp->m_InstancePartRef].m_Trans : nullptr;
					ghost.eLOD = (ELodType)((uint32)ghost.eLOD | 0x80);
					float alpha = state->alpha;
					int32 frames = state->iFramesOn;
					int32 n = 0;
					if (numghosts != 0 && frames > 0) {
						uint32 g = 0;
						do {
							frames -= (int32)ghosts[g].key;
							g++;
							n++;
						} while (g < numghosts && frames > 0);
					}
					float step = 0.375f;
					if (n > 0) {
						step = 0.375f / (float)(n + 1);
					}
					frames = state->iFramesOn;
					if (numghosts != 0 && frames > 0) {
						uint32 g = 0;
						do {
							ghost.mtxWorldTransform = ghosts[g].mtx;
							if (itrans != nullptr) {
								ghost.mtxWorldTransform = ghost.mtxWorldTransform.operator*(*itrans);
							}
							uint32 k = g + 1;
							float a = 0.375f - (float)k * step;
							a = a > 0.0f ? a : 0.0f;
							ghost.fAlpha = alpha * a;
							pBatch->operator()(ghost);
							frames -= (int32)ghosts[g].key;
							g = k;
						} while (g < numghosts && frames > 0);
					}
					state->iFramesOn = state->iFramesOn + 1;
				}
			}
			pNext -= walker->pop;
		} while (false);
		bool wasLamp = lp->m_eType == 8;
		walker++;
		if (wasLamp) {
			state++;
		}
	}
