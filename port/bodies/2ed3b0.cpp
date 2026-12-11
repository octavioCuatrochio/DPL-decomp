	// Hand-written from the asm (0x2ed3b0).
	static const int32 vehicle_lod_dists[4] = {227, 228, 229, 230};   // .rodata 0x44cc70 (eVPropID)
	static const int32 vehicle_lods[4] = {2, 4, 8, 1};                // .rodata 0x44cc80 (ELodType)
	auto mulv = [](MAm4 &m, const float v[4], float out[4]) {
		const float *c0 = AP_F4(m.m_Matrix.col[0]), *c1 = AP_F4(m.m_Matrix.col[1]);
		const float *c2 = AP_F4(m.m_Matrix.col[2]), *c3 = AP_F4(m.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			out[k] = c0[k] * v[0] + c1[k] * v[1] + c2[k] * v[2] + c3[k] * v[3];
		}
	};
	auto lampLit = [this](int32 idx) -> bool {
		sLampState *s = this->m_Lamps + idx;   // idx may be -1 on the PS2 too (no check there)
		return s->bItsOn && !s->bBroke;
	};
	auto modelHandle = [this](uint16 h) -> uint32 {
		uint32 t = (uint32)((CVehicleSpecification *)this->GetSpecification().m_pPointer)->GetVehicleType();
		return (((t & 0xfff) * 0x7c + 0x2001 + ((t >> 0xc) & 0xf)) << 0x10) | (h & 0x3ff);
	};
	auto tweak = [this](int32 idx) -> float {
		float f;
		memcpy(&f, &this->m_pParams->m_TweakVals[idx].data, 4);
		return f;
	};
	auto flash = [this](uint16 st) -> float {
		float tm = this->m_LightFlashTimer;
		if ((uint16)(st - 0x50) < 2) {
			return 1.0f < tm ? 2.0f - tm : tm;
		}
		if ((uint16)(st - 0x52) < 2) {
			return 1.0f < tm ? tm - 1.0f : 1.0f - tm;
		}
		return 1.0f;
	};
	CVehicleSpecification *spec = (CVehicleSpecification *)this->m_piSpecification.m_pPointer;
	CPS2Viewport *vp = (CPS2Viewport *)piViewport.m_pPointer;
	CAutoPtr_IViewport_int_ piVP = {(CViewport *)(void *)piViewport.m_pPointer};
	CAutoPtr_const_IVehicleSpecification_int_ piSpec = {(IVehicleSpecification *)this->m_piSpecification.m_pPointer};

	if (((uint32)this->m_LodDrawn & 6) == 0) {
		// lamp trail reset (inlined cCameraSpaceInstanceTrail / cFixedQueue code)
		int32 n = this->m_LampTrail.m_trail.m_size;
		this->m_LampTrail.m_Radius = 0.25f;
		this->m_LampTrail.m_Length = 1.0f;
		if (n > 0) {
			int32 a = this->m_LampTrail.m_trail.m_size;
			int32 b = this->m_LampTrail.m_dtrail.m_size;
			do {
				a = a - 1;
				b = b - 1;
			} while (a > 0);
			this->m_LampTrail.m_trail.m_size = a;
			this->m_LampTrail.m_dtrail.m_size = b;
		}
	}
	this->m_LodDrawn = (ELodType)0;
	float t;
	memcpy(&t, (const void *)_7hamster_g_aSingletons[0x25], 4);
	MAm4 m4VehicleMatrix = this->m_piQueryHandling.m_pPointer->GetMatrix(t);
	this->CorrectVehicleOrigin(m4VehicleMatrix);
	this->m_piHandling.m_pPointer->Draw(piViewport, m4VehicleMatrix);
	if (this->m_eLodHint == ELodHint_DrawTimeUpdatesOnly) {
		return;
	}

	// ---- headlight beams ----
	if (!this->m_bExploded && VehicleDayNightCycleStubs__HeadlightBeamsRequired() && !garage_store__InGarageMode()) {
		int hl[2];
		spec->GetHeadlights(hl);
		sLampInfo *lamps = spec->GetLampInfo();
		if (this->m_RenderingPri == 1) {
			MAm4 rx;
			rx.setXRotation(0.1308997f);
			SAntiShadowConeInstance cone;
			cone.mtxObjectToWorld = m4VehicleMatrix.operator*(rx);
			cone.angle = headlightConeAngle_g;
			cone.length = headlightConeLength_g;
			for (int k = 0; k < 2; k++) {
				if (hl[k] != -1 && lampLit(hl[k])) {
					mulv(m4VehicleMatrix, AP_F4(lamps[hl[k]].info.pos.m_Vector), AP_F4(cone.mtxObjectToWorld.m_Matrix.col[3]));
					vp->AddAntiShadowConeInstance(&cone);
				}
			}
		}
		if (this->m_RenderingPri == 1) {
			bool l = lampLit(hl[0]);
			bool r = lampLit(hl[1]);
			MiscVehicleStuff__DrawPS2RTQuadHeadLights(piVP, m4VehicleMatrix, piSpec, l, r);
		} else {
			bool l = lampLit(hl[0]);
			bool r = lampLit(hl[1]);
			MiscVehicleStuff__DrawFakeHeadlightBeams(piVP, m4VehicleMatrix, piSpec, l, r);
		}
	}
	if (this->m_eLodHint == ELodHint_DontDraw) {
		return;
	}
	if (this->m_eLodHint == ELodHint_DrawShadowOnly) {
		if (VehicleDayNightCycleStubs__ShadowsRequired()) {
			IVehicle__Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi_0__sDrawShadowOnly__DrawShadowOnly(this, m4VehicleMatrix, piViewport);
		}
		return;
	}

	// ---- culling ----
	bool drawShadowWhenCulled = false;
	MAm4 &Mcam = vp->GetCameraToWorldTransform();
	float d[4];
	{
		const float *a = AP_F4(m4VehicleMatrix.m_Matrix.col[3]);
		const float *b = AP_F4(Mcam.m_Matrix.col[3]);
		for (int k = 0; k < 4; k++) {
			d[k] = a[k] - b[k];
		}
	}
	float fov = vp->GetFOV();
	d[3] = 0.0f;
	float dist2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3];
	float radius = this->m_piOverride.m_pPointer->GetBoundingRadius() * 1.25f;
	auto camDot = [&]() -> float {
		const float *c2 = AP_F4(Mcam.m_Matrix.col[2]);
		return d[0] * c2[0] + d[1] * c2[1] + d[2] * c2[2] + d[3] * c2[3];
	};
	bool culled = false;
	if (VehicleDayNightCycleStubs__ShadowsRequired()) {
		if (dist2 < radius * radius * 16.0f) {
			drawShadowWhenCulled = true;
		} else {
			float dot = camDot();
			float c = vu0_cos(fov * 0.75f);   // vcallms 0x530
			drawShadowWhenCulled = dot < -c;
		}
	}
	if (radius * radius * 4.0f < dist2 && fov < 3.1415927f) {
		float half = fov * 0.5f;
		float s = maSin(half);
		float tn = s / maCos(half);
		float dz = -camDot();
		float r = (dz * tn + radius) * 1.4142135f;
		if (r * r < dist2 - dz * dz) {
			culled = true;
		}
	}
	if (!culled && !spec->VehicleBBoxMayBeFromTheWrongCollisionShape()) {
		MAv4 v4hack;
		bool hack = this->m_piOverride.m_pPointer->GetBoundingBoxHack(v4hack);
		MAv4 box[8];
		const float *h = AP_F4(v4hack.m_Vector);
		for (int k = 0; k < 8; k++) {
			box[k] = spec->m_bbox[k];
			float *b = AP_F4(box[k].m_Vector);
			if (hack) {
				for (int c = 0; c < 3; c++) {
					b[c] = b[c] < 0.0f ? b[c] - h[c] : b[c] + h[c];
				}
			}
			float in[4] = {b[0], b[1], b[2], b[3]};
			mulv(m4VehicleMatrix, in, b);
		}
		uint32 roomMask = ((CIVehicleManager *)this->m_piManager.m_pPointer)->GetVehicleZoneMask(CAutoPtr_const_IVehicle_int_{(IVehicle *)this}, m4VehicleMatrix);
		if (!vp->IsBoxVisible(box, true, true, roomMask)) {
			culled = true;
		}
	}
	if (culled) {
		if (drawShadowWhenCulled) {
			IVehicle__Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi_0__sDrawShadowOnly__DrawShadowOnly(this, m4VehicleMatrix, piViewport);
		}
		return;
	}

	// ---- LOD ----
	float lodMeasure;
	if (fov == 0.0f || dist2 == 0.0f) {
		lodMeasure = 100000.0f;
	} else {
		lodMeasure = radius / (__builtin_sqrtf(dist2) * fov);
	}
	int i = 0;
	while (lodMeasure < 3.0f / (tweak(vehicle_lod_dists[i]) * 1.5707964f)) {
		if (i == 3) {
			break;
		}
		i++;
	}
	if (this->m_eLodHint == ELodHint_PanelDrawingLodsOnly && !(i < 2)) {
		i = 1;
	}
	uint32 lod = (uint32)vehicle_lods[i];
	if (this->m_eLodHint == ELodHint_AlwaysHigh) {
		lod = 2;
	}
	if (this->m_eLodHint == ELodHint_AlwaysLow) {
		lod = 1;
	}
	if (lod == 2 && !((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->GetHighDetailDrawPermission()) {
		lod = 4;
	}
	this->m_LodDrawn = (ELodType)lod;

	// ---- headlight flares ----
	CIFlareManager *flares = ((CISFXServer *)this->m_piSFXServer.m_pPointer)->GetFlareManager().m_pPointer;
	if (VehicleDayNightCycleStubs__HeadlightFlaresRequired() && !this->m_bExploded) {
		MAv4 colour = ((CLifeEnvironment *)_7hamster_g_aSingletons[0xaf])->GetHeadlightFlareColour();
		int hl[2];
		spec->GetHeadlights(hl);
		sLampInfo *lamps = spec->GetLampInfo();
		for (int k = 0; k < 2; k++) {
			if (hl[k] == -1 || (k == 1 && hl[1] == hl[0])) {
				if (k == 0) {
					continue;
				}
				break;
			}
			if (!lampLit(hl[k])) {
				continue;
			}
			AP_F4(colour.m_Vector)[3] = this->m_Lamps[hl[k]].alpha;
			MAv4 v1, v2;
			mulv(m4VehicleMatrix, AP_F4(lamps[hl[k]].info.pos.m_Vector), AP_F4(v1.m_Vector));
			memcpy(AP_F4(v2.m_Vector), AP_F4(m4VehicleMatrix.m_Matrix.col[2]), 16);
			flares->AddDirectionalFlare(v1, v2, 1.5f, 0.5f, colour);
		}
	}

	// ---- siren flares ----
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	if (spec->VehicleHasSirenLights()) {
		sVisitNode *walker = this->m_pLampsVL;
		sLampState *state = this->m_Lamps;
		while (walker->part != 0xffffffff && state < this->m_Lamps + 20) {
			SNewVehicleHierarchyPart *lp = &parts[walker->part];
			uint16 st = lp->m_eSubType;
			if (lp->m_eType == 8 && st >= 0x50 && st < 0x54 && lp->m_MarkerPointRef != -1 && state->bItsOn && !state->bBroke) {
				MAv4 pos;
				mulv(m4VehicleMatrix, AP_F4(this->m_pMarkers[lp->m_MarkerPointRef].m_Pos.m_Vector), AP_F4(pos.m_Vector));
				MAv4 colour = spec->GetSirenColour((ePartSubType)lp->m_eSubType);
				float fade = flash(lp->m_eSubType);
				float flashbright = tweak(0x122);
				float size1 = tweak(0x11f);
				float size2 = tweak(0x120);
				float size3 = tweak(0x121);
				if (spec->VehicleHas2in1SirenLights()) {
					MAv4 p2 = this->m_pMarkers[lp->m_MarkerPointRef].m_Pos;
					float *p2f = AP_F4(p2.m_Vector);
					p2f[0] = lp->m_eSubType == 0x50 ? p2f[0] + -0.2f : p2f[0] + 0.2f;
					MAv4 pos2;
					mulv(m4VehicleMatrix, p2f, AP_F4(pos2.m_Vector));
					MAv4 colour2 = spec->GetSirenColour((ePartSubType)0x51);
					flares->CreateSirenFlashFlare(pos, pos2, colour, colour2, fade, size1, size2, size3, flashbright, true);
				} else {
					MAv4 pos2 = {}, colour2 = {};   // uninitialised stack on the PS2 (unused when !b2in1lights)
					flares->CreateSirenFlashFlare(pos, pos2, colour, colour2, fade, size1, size2, size3, flashbright, false);
				}
			}
			bool wasLamp = lp->m_eType == 8;
			walker++;
			if (wasLamp) {
				state++;
			}
		}
	}

	// ---- shadow ----
	if (lod == 2 || lod == 4) {
		if (this->m_bDrawVirtualShadow) {
			MiscVehicleStuff__DrawFakeShadow(m4VehicleMatrix, piSpec, true);
		} else {
			MAm4 frame;
			for (int c = 0; c < 4; c++) {
				float *col = AP_F4(frame.m_Matrix.col[c]);
				for (int k = 0; k < 4; k++) {
					col[k] = c == k ? 1.0f : 0.0f;
				}
			}
			bool isbike = spec->GetHandlingType() == (EFactoryType)0x13e;
			CAutoPtr_const_IQueryHandling_int_ qh = {(IQueryHandling *)this->m_piQueryHandling.m_pPointer};
			if (IVehicle__Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi_1__sGetCarShadowPlane__GetCarShadowPlane(qh, m4VehicleMatrix, frame, isbike, spec->m_Bounds[0], t, this->m_RenderingPri == 1)) {
				const float *mp = AP_F4(m4VehicleMatrix.m_Matrix.col[3]);
				const float *fp = AP_F4(frame.m_Matrix.col[3]);
				const float *fy = AP_F4(frame.m_Matrix.col[1]);
				float dd = (mp[0] - fp[0]) * fy[0] + (mp[1] - fp[1]) * fy[1] + (mp[2] - fp[2]) * fy[2] + (mp[3] - fp[3]) * fy[3];
				sBlobShadow blob;
				blob.axis[0].m_Vector = frame.m_Matrix.col[0];
				blob.axis[1].m_Vector = frame.m_Matrix.col[1];
				blob.axis[2].m_Vector = frame.m_Matrix.col[2];
				float *pt = AP_F4(blob.point.m_Vector);
				for (int k = 0; k < 4; k++) {
					pt[k] = mp[k] - fy[k] * dd;
				}
				pt[1] = pt[1] + 0.1f;
				blob.iscarshadow = true;
				blob.hwidth = spec->m_Bounds[0] * 0.65625f;
				blob.fade = 0.5f;
				blob.hlength = spec->m_Bounds[2] * 0.525f;
				((CISFXServer *)this->m_piSFXServer.m_pPointer)->AddBlobShadow(blob);
			}
		}
	}

	if (lod != 8 && lod != 1) {
		// ---- full detail ----
		if (VehicleDayNightCycleStubs__LampBlursRequired()) {
			MAm4 Icam;
			Icam.invertRotateTranslate(vp->GetCameraToWorldTransform());
			this->m_LampTrail.Push(m4VehicleMatrix, Icam, fov);
		}
		VehicleDayNightCycleStubs__ShadowsRequired();   // result unused on the PS2
		ELodType carlod = (ELodType)(lod | 0x100);
		bool hier = this->m_pDSecs != nullptr || this->m_pMParts != nullptr || this->m_damagewheels.Touched() || this->m_pChav != nullptr;
		if (hier) {
			this->DrawVehicleHierarchy(m4VehicleMatrix, carlod, t, piViewport, lodMeasure);
		} else {
			this->DrawVehicleHierarchyLite(m4VehicleMatrix, carlod, t, piViewport, lodMeasure);
		}
		return;
	}

	// ---- low detail: one LOD model (or the loose panels of a wreck) ----
	SLitLinearMorphInstance inst;
	inst.mtxWorldTransform = m4VehicleMatrix;
	inst.colour = this->m_Tint;
	inst.hModel.handle_m = 0xcccccccc;
	inst.fZone2 = 0.0f;
	inst.eLOD = (ELodType)(lod | 0x100);
	inst.whichSubstance = 0;
	inst.roomMask = 1;
	inst.distanceFromCamera = 0.0f;
	inst.bDisableShininess = false;
	inst.fAlpha = 0.0f;
	inst.fZone1 = 0.0f;
	bool lit = VehicleDayNightCycleStubs__LitInstancesRequired();
	if (lit) {
		((CIVehicleManager *)this->m_piManager.m_pPointer)->GetVehicleLighting(CAutoPtr_const_IVehicle_int_{(IVehicle *)this}, m4VehicleMatrix, inst.eConfig, inst.ambColour, inst.light);
	}
	if (this->m_bExploded) {
		inst.bDisableShininess = true;
		inst.eLOD = (ELodType)0x104;
	}
	VehicleDayNightCycleStubs__ShadowsRequired();   // result unused on the PS2
	auto add = [&]() {
		if (lit) {
			vp->AddLinearMorphInstance(&inst);
		} else {
			vp->AddLinearMorphInstance((SLinearMorphInstance *)&inst);
		}
	};
	if (this->m_bExploded && !this->m_bChassisBroken) {
		for (sVisitNode *walker = this->m_pPanelsVL; walker->part != 0xffffffff; walker++) {
			SNewVehicleHierarchyPart *p = &parts[walker->part];
			if ((uint16)(p->m_eSubType - 0x25) < 3) {
				inst.hModel.handle_m = modelHandle(p->m_ModelHandle) & 0xffff03ff;
				add();
			}
		}
	} else {
		inst.hModel.handle_m = spec->m_LODhandle.handle_m;
		add();
	}
	if (lod != 8 && !spec->VehicleHasSirenLights()) {
		return;
	}
	sVisitNode *walker = this->m_pLampsVL;
	sLampState *state = this->m_Lamps;
	while (walker->part != 0xffffffff && state < this->m_Lamps + 20) {
		SNewVehicleHierarchyPart *lp = &parts[walker->part];
		if (lp->m_eType == 8 && state->bItsOn && !state->bBroke) {
			inst.eLOD = (ELodType)0x102;
			inst.hModel.handle_m = modelHandle(lp->m_ModelHandle) & 0xffff03ff;
			if (!(state->alpha == 1.0f)) {
				inst.fAlpha = state->alpha;
				inst.eLOD = (ELodType)((uint32)inst.eLOD | 0x80);
			}
			uint16 st = lp->m_eSubType;
			if (st >= 0x50 && st < 0x54) {
				inst.fAlpha = flash(st);
				inst.eLOD = (ELodType)((uint32)inst.eLOD | 0x80);
			}
			add();
		}
		bool wasLamp = lp->m_eType == 8;
		walker++;
		if (wasLamp) {
			state++;
		}
	}
