	// Hand-written from the asm (0x2ea828). On the PS2 the instance batch is built in scratchpad RAM
	// (0x70000000) and the lamp-trail ghosts follow it (0x70001270); here both are locals.
	static const uint32 wblur_matts[4] = {0, 1, 2, 3};   // wblur_matts.12628 (.rodata 0x44ca08)
	static const int32 wblur_set[3] = {161, 162, 163};     // wblur_set.12629 (.rodata 0x44ca18)
	auto modelHandle = [this](uint16 h) -> uint32 {
		uint32 t = (uint32)((CVehicleSpecification *)this->GetSpecification().m_pPointer)->GetVehicleType();
		return (((t & 0xfff) * 0x7c + 0x2001 + ((t >> 0xc) & 0xf)) << 0x10) | (h & 0x3ff);
	};
	auto tweak = [this](int32 idx) -> float {
		float f;
		memcpy(&f, &this->m_pParams->m_TweakVals[idx].data, 4);
		return f;
	};
	int32 option = (int32)this->m_variant;
	cInitLightingSettings InitLightingSettings(this->m_piManager, CAutoPtr_const_IVehicle_int_{(IVehicle *)this}, m4VehicleMatrix);
	bool bothered = InitLightingSettings.Bothered();
	cBatchLinearMorphInstance batch(piViewport, &m4VehicleMatrix, &InitLightingSettings, bothered, nullptr);
	cBatchLinearMorphInstance *pBatch = &batch;

	float t = this->m_30Hztimer + fStepFraction * 0.25f;
	SWheelDrawData wheeldrawdata;
	wheeldrawdata.fFrontWheelAngleY = LinearInterpolate(this->m_previousWheelDrawData.fFrontWheelAngleY, this->m_wheelDrawData.fFrontWheelAngleY, t);
	wheeldrawdata.fFrontWheelAngleX = LinearInterpolate(this->m_previousWheelDrawData.fFrontWheelAngleX, this->m_wheelDrawData.fFrontWheelAngleX, t);
	wheeldrawdata.fRearWheelAngleX = LinearInterpolate(this->m_previousWheelDrawData.fRearWheelAngleX, this->m_wheelDrawData.fRearWheelAngleX, t);
	for (int i = 0; i < 8; i++) {
		wheeldrawdata.fSuspensionCompression[i] = LinearInterpolate(this->m_previousWheelDrawData.fSuspensionCompression[i], this->m_wheelDrawData.fSuspensionCompression[i], t);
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

	bool bNoDrawPanelShadows = ((uint32)carlod & 6) == 0;
	SNewVehicleHierarchyPart *part = this->m_pParts;
	SNewVehicleHierarchyPart *end = part + part->m_nskip;
	MAm4 wheelmatrix;
	MAm4 identity;
	{
		float *c0 = AP_F4(identity.m_Matrix.col[0]), *c1 = AP_F4(identity.m_Matrix.col[1]);
		float *c2 = AP_F4(identity.m_Matrix.col[2]), *c3 = AP_F4(identity.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			c0[k] = k == 0 ? 1.0f : 0.0f;
			c1[k] = k == 1 ? 1.0f : 0.0f;
			c2[k] = k == 2 ? 1.0f : 0.0f;
			c3[k] = k == 3 ? 1.0f : 0.0f;
		}
	}
	int32 children = 0;   // parts left that hang off the last wheel (drawn with its matrix)
	while (part < end) {
		children = children - 1;
		if (part->m_eType == 1) {
			if ((part->m_PartFlags & 0x2000000) == 0 || (option = option - 1, option == -1)) {
				SBatchedLinearMorphInstance *inst = pBatch->Get();
				inst->nTransformIndex = 0;
				inst->fAlpha = 0.0f;
				uint32 shadow = 0;
				if (VehicleDayNightCycleStubs__ShadowsRequired()) {
					shadow = (uint16)(part->m_eSubType - 0x25) > 2 ? 0 : 0x20;
				}
				inst->eLOD = (ELodType)((uint32)carlod | shadow);
				inst->colour = this->m_Tint;
				inst->fZone2 = 0.0f;
				inst->fZone1 = 0.0f;
				uint16 h = part->m_ModelHandle;
				inst->hModel.handle_m = modelHandle(h) & 0xffff03ff;
				shadow = 0;
				if (VehicleDayNightCycleStubs__ShadowsRequired()) {
					uint16 st = part->m_eSubType;
					if (!bNoDrawPanelShadows || st == 0x26 || st == 0x27 || st == 0x25) {
						shadow = 0x20;
					}
				}
				inst->eLOD = (ELodType)((uint32)carlod | shadow);
				if (children > 0) {
					inst->nTransformIndex = -1;
					inst->mtxWorldTransform = wheelmatrix;
				}
				if (part->m_InstancePartRef != -1) {
					inst->nTransformIndex = -1;
					MAm4 &src = children > 0 ? inst->mtxWorldTransform : m4VehicleMatrix;
					inst->mtxWorldTransform = src.operator*(this->m_pIParts[part->m_InstancePartRef].m_Trans);
				}
			}
		} else if (part->m_eType == 2) {
			SBatchedLinearMorphInstance *inst = pBatch->Get();
			inst->nTransformIndex = -1;
			inst->fAlpha = 0.0f;
			inst->eLOD = (ELodType)((uint32)carlod | (VehicleDayNightCycleStubs__ShadowsRequired() ? 0x20u : 0u));
			inst->colour = this->m_Tint;
			inst->fZone2 = 0.0f;
			inst->fZone1 = 0.0f;
			uint16 h = part->m_ModelHandle;
			inst->hModel.handle_m = modelHandle(h) & 0xffff03ff;
			int wheel;
			switch (part->m_eSubType) {
			case 0x1b: wheel = 2; break;
			case 0x1d: wheel = 3; break;
			case 0x1e: wheel = 1; break;
			case 0x2a: wheel = 5; break;
			case 0x2b: wheel = 4; break;
			case 0x89: wheel = 6; break;
			case 0x8a: wheel = 7; break;
			default: wheel = 0; break;
			}
			bool front = wheel == 0 || wheel == 2;
			inst->whichSubstance = (int)(front ? blurF : blurB);
			children = 0;
			MAm4 m1 = identity;
			MAm4 m2 = identity;
			nDrawVehicleHierarchy__GetWheelTransform(*this, wheeldrawdata, *part, inst->mtxWorldTransform, m4VehicleMatrix, m1, m2);
			wheelmatrix = inst->mtxWorldTransform;
			if ((part->m_ChildTypes & 3) != 0) {
				children = part->m_nskip;
			}
			if (part->m_InstancePartRef != -1) {
				inst->mtxWorldTransform = inst->mtxWorldTransform.operator*(this->m_pIParts[part->m_InstancePartRef].m_Trans);
			}
		}
		part = part + ((part->m_ChildTypes & 3) != 0 ? 1 : part->m_nskip);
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
	if (anyLit) {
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
		SNewVehicleHierarchyPart *lparts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
		sVisitNode *walker = this->m_pLampsVL;
		sLampState *state = this->m_Lamps;
		while (walker->part != 0xffffffff && state < this->m_Lamps + 20) {
			SNewVehicleHierarchyPart *lp = &lparts[walker->part];
			if (lp->m_eType == 8 && ((lp->m_PartFlags & 0x2000000) == 0 || (option = option - 1, option == -1))) {
				if (!(state->bItsOn && !state->bBroke)) {
					state->iFramesOn = 0;
				} else {
					SBatchedLinearMorphInstance *inst = pBatch->Get();
					inst->nTransformIndex = 0;
					inst->eLOD = (ELodType)0x102;
					inst->fAlpha = 1.0f;
					inst->fZone1 = 0.0f;
					inst->fZone2 = 0.0f;
					inst->colour = this->m_Tint;
					inst->hModel.handle_m = modelHandle(lp->m_ModelHandle);
					if (lp->m_InstancePartRef != -1) {
						inst->nTransformIndex = -1;
						inst->mtxWorldTransform = m4VehicleMatrix.operator*(this->m_pIParts[lp->m_InstancePartRef].m_Trans);
					}
					if (!(state->alpha == 1.0f)) {
						inst->fAlpha = state->alpha;
						inst->eLOD = (ELodType)((uint32)inst->eLOD | 0x80);
					}
					uint16 st = lp->m_eSubType;
					if (lp->m_eType == 8 && st >= 0x50 && st < 0x54) {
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
						// lamps facing away from the camera get no blur trail (jump table 0x44ca30)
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
									a = a > 0.0f ? a : 0.0f;   // max.s
									ghost.fAlpha = alpha * a;
									pBatch->operator()(ghost);
									frames -= (int32)ghosts[g].key;
									g = k;
								} while (g < numghosts && frames > 0);
							}
							state->iFramesOn = state->iFramesOn + 1;
						}
					}
				}
			}
			bool wasLamp = lp->m_eType == 8;
			walker++;
			if (wasLamp) {
				state++;
			}
		}
	}
