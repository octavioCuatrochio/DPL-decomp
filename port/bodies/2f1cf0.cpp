	// Rewritten from the asm (0x2f1cf0). Lanes the asm leaves unset (qmtc2 upper words) are taken as 0.
	if (wpart.m_MovingPartRef == -1) {
		return;
	}
	auto wheelIndex = [](uint sub) -> int {
		switch (sub) {
		case 0x1e: return 1;
		case 0x1b: return 2;
		case 0x1d: return 3;
		case 0x2b: return 4;
		case 0x2a: return 5;
		case 0x89: return 6;
		case 0x8a: return 7;
		default: return 0;
		}
	};
	MAm4 noTrans = m4VehicleMatrix;
	for (int r = 0; r < 4; r++) {
		AP_F4(noTrans.m_Matrix.col[3])[r] = (r == 3) ? 1.0f : 0.0f;
	}
	PHobject *carPhys = this->m_piHandling.m_pPointer->GetPhysicsObject();
	this->StepFlattenHierarchy();
	MAm4 *partFlat = &m4VehicleMatrix;
	if (this->m_pMParts != nullptr) {
		partFlat = &this->m_pMParts->m_FlatHierarchy[wpart.m_MovingPartRef];
	}
	bool shot = false;
	if (this->m_piSpecification.m_pPointer->m_damagewheelpart != -1) {
		shot = this->m_damagewheels.damagewheel[wheelIndex(wpart.m_eSubType)].bShot;
	}
	MAm4 phystrans;
	for (int c = 0; c < 4; c++) {
		for (int r = 0; r < 4; r++) {
			AP_F4(phystrans.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
		}
	}
	float *rp = AP_F4(this->m_pHMParts[wpart.m_MovingPartRef].m_RotationPos.m_Vector);
	for (int r = 0; r < 3; r++) {
		AP_F4(phystrans.m_Matrix.col[3])[r] = rp[r];
	}
	AP_F4(phystrans.m_Matrix.col[3])[3] = 1.0f;
	PHobject *pPhys = nullptr;
	uint modelRef;
	if (shot) {
		modelRef = this->m_pParts[this->m_piSpecification.m_pPointer->m_damagewheelpart].m_PhysicsModelRef;
	}
	else {
		modelRef = wpart.m_PhysicsModelRef;
	}
	MAm4 temp;
	PHcollisionModel *model = (PHcollisionModel *)(intptr_t)phGetModel((MMmodelList *)this->m_pModels, (int)modelRef);
	if (model != nullptr && 0 < phCMGetCount(model) && phCMGetPrimitive(model, 0) != nullptr) {
		MAm4 local = *partFlat * phystrans;
		temp = m4VehicleMatrix * local;
		MAq tempq = MAq::construct(temp);
		MAv3 tempv;
		for (int r = 0; r < 3; r++) {
			AP_F4(tempv.m_Vector)[r] = AP_F4(temp.m_Matrix.col[3])[r];
		}
		AP_F4(tempv.m_Vector)[3] = 0.0f;
		phObjectCreate(g_physics_engine, model, &tempv, &tempq, &pPhys);
		if (pPhys == nullptr) {
			goto done;
		}
		MAv3 MOI;
		AP_F4(MOI.m_Vector)[0] = 1.0f;
		AP_F4(MOI.m_Vector)[1] = 1.0f;
		AP_F4(MOI.m_Vector)[2] = 1.0f;
		AP_F4(MOI.m_Vector)[3] = 0.0f;
		phObjectMassSet(pPhys, 10.0f);
		phObjectMassTensorSet(pPhys, &MOI);
		MAv3 CAV, TV;
		phObjectGetAngularVelocity(carPhys, &CAV);
		phObjectGetVelocity(carPhys, &TV);
		float *cav = AP_F4(CAV.m_Vector);
		float *tv = AP_F4(TV.m_Vector);
		float *pr = AP_F4(phystrans.m_Matrix.col[3]);
		float r4[4];
		for (int r = 0; r < 4; r++) {
			r4[r] = ((AP_F4(noTrans.m_Matrix.col[0])[r] * pr[0] + AP_F4(noTrans.m_Matrix.col[1])[r] * pr[1]) + AP_F4(noTrans.m_Matrix.col[2])[r] * pr[2]) + AP_F4(noTrans.m_Matrix.col[3])[r] * pr[3];
		}
		r4[3] = 0.0f;
		float len = (cav[0] * cav[0] + cav[1] * cav[1]) + cav[2] * cav[2];
		if (9.9999994e-11f <= len) {
			float k = 1.0f / sqrtf(len);
			float ax[4];
			for (int r = 0; r < 4; r++) {
				ax[r] = cav[r] * k;
			}
			float d = (ax[0] * r4[0] + ax[1] * r4[1]) + ax[2] * r4[2];
			for (int r = 0; r < 3; r++) {
				r4[r] = r4[r] - ax[r] * d;
			}
			// vopmula/vopmsub: CAV x r
			float cx = cav[1] * r4[2] - r4[1] * cav[2];
			float cy = cav[2] * r4[0] - r4[2] * cav[0];
			float cz = cav[0] * r4[1] - r4[0] * cav[1];
			tv[0] = tv[0] + cx;
			tv[1] = tv[1] + cy;
			tv[2] = tv[2] + cz;
			tv[3] = tv[3] + ax[3];
		}
		int idx = wheelIndex(wpart.m_eSubType);
		float push = (idx == 3 || idx == 5 || idx == 2 || idx == 6) ? 2.5f : -2.5f;
		float *x = AP_F4(m4VehicleMatrix.m_Matrix.col[0]);
		for (int r = 0; r < 3; r++) {
			tv[r] = tv[r] + x[r] * push;
		}
		float speed;
		if (idx == 0 || idx == 2) {
			speed = this->m_piHandling.m_pPointer->GetFrontWheelSpeed();
		}
		else {
			speed = this->m_piHandling.m_pPointer->GetRearWheelSpeed();
		}
		for (int r = 0; r < 3; r++) {
			cav[r] = cav[r] + x[r] * speed;
		}
		phObjectVelocitySet(pPhys, &TV);
		phObjectAngularVelocitySet(pPhys, &CAV);
		phObjectCollisionGroupSet((PHbaseObj *)pPhys, 2);
		phObjectSetLineCheck((PHbaseObj *)pPhys, 0xcf);
	}
	if (pPhys != nullptr) {
		temp.invertRotateTranslate(phystrans);
		if (wpart.m_InstancePartRef != -1) {
			MAm4 t2 = temp * this->m_pIParts[wpart.m_InstancePartRef].m_Trans;
			temp = t2;
		}
		uint32 type = (uint32)((CVehicleSpecification *)this->GetSpecification().m_pPointer)->GetVehicleType();
		SCreateVehiclePanel1 panel_frag;
		panel_frag.m_physical.m_graphics_to_physics = &temp;
		panel_frag.m_physical.m_physics_object = pPhys;
		panel_frag.m_physical.m_model_handle.handle_m = (((type & 0xfff) * 0x7c + 0x2001 + ((type >> 0xc) & 0xf)) << 0x10) | ((uint)wpart.m_ModelHandle & 0x3ff);
		panel_frag.m_physical.m_region_id.xz = 0xffffffffu;
		panel_frag.m_physical.m_prop_overrides.m_overrides = 0;
		panel_frag.m_physical.m_pre_collision_callbacks = false;
		panel_frag.m_rgba_colour = this->m_Tint;
		panel_frag.m_zone2 = 0.0f;
		panel_frag.m_substance = 0;
		panel_frag.m_morphable = false;
		panel_frag.m_zone1 = 0.0f;
		void_FragmentManager *fm = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
		fm->CreateFragmentImpl(panel_frag, fm->m_vehicle_panel, nullptr);
	}
done:
	{
		int idx = wheelIndex(wpart.m_eSubType);
		this->m_damagewheels.damagewheel[idx].bOff = true;
		this->m_damagewheels.bTouched = true;
	}
