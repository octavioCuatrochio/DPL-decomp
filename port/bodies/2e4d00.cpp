	// angular-velocity block rewritten from the asm (Ghidra divided 0 by the length)
	PHcollisionModel *model = (PHcollisionModel *)(intptr_t)phGetModel((MMmodelList *)pModels, (uint)part.m_PhysicsModelRef);
	if (model == nullptr) {
		return;
	}
	if (phCMGetCount(model) < 1) {
		return;
	}
	if (phCMGetPrimitive(model, 0) == nullptr) {
		return;
	}
	MAm4 phystransI;
	phystransI.invertRotateTranslate(LPD.m_PhysTrans);
	MAm4 partI = partM * phystransI;
	MAm4 ctrans = m4VehicleMatrix * partI;
	MAq tempq = MAq::construct(ctrans);
	MAv3 tempv;
	for (int i = 0; i < 3; i++) {
		AP_F4(tempv.m_Vector)[i] = 0.0f + AP_F4(ctrans.m_Matrix.col[3])[i];
	}
	AP_F4(tempv.m_Vector)[3] = 0.0f;
	phObjectCreate(g_physics_engine, model, &tempv, &tempq, &this->pPhys);
	if (this->pPhys == nullptr) {
		return;
	}
	MAv3 MOI;
	for (int i = 0; i < 3; i++) {
		AP_F4(MOI.m_Vector)[i] = 0.0f + AP_F4(LPD.m_MOIandMass.m_Vector)[i];
	}
	AP_F4(MOI.m_Vector)[3] = 0.0f;
	phObjectMassSet(this->pPhys, AP_F4(LPD.m_MOIandMass.m_Vector)[3]);
	phObjectMassTensorSet(this->pPhys, &MOI);
	unsigned int group = phObjectCollisionGroupGet((PHbaseObj *)pOwner->m_piHandling.m_pPointer->GetPhysicsObject());
	phObjectCollisionGroupSet((PHbaseObj *)this->pPhys, group == 4 ? 5u : group);
	MAv3 CAV, TV;
	phObjectGetAngularVelocity(pparent, &CAV);
	phObjectGetVelocity(pparent, &TV);
	float *cav = AP_F4(CAV.m_Vector);
	float *tv = AP_F4(TV.m_Vector);
	// r = (vehicle matrix without translation) * phystransI.col3
	float *p = AP_F4(phystransI.m_Matrix.col[3]);
	float *c0 = AP_F4(m4VehicleMatrix.m_Matrix.col[0]);
	float *c1 = AP_F4(m4VehicleMatrix.m_Matrix.col[1]);
	float *c2 = AP_F4(m4VehicleMatrix.m_Matrix.col[2]);
	const float c3[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	float r[4];
	for (int i = 0; i < 4; i++) {
		r[i] = ((c0[i] * p[0] + c1[i] * p[1]) + c2[i] * p[2]) + c3[i] * p[3];
	}
	r[3] = 0.0f;
	float lenSq = (cav[0] * cav[0] + cav[1] * cav[1]) + cav[2] * cav[2];
	if (!(lenSq < 1e-10f)) {
		float inv = 1.0f / sqrtf(lenSq);
		float axis[4];
		for (int i = 0; i < 4; i++) {
			axis[i] = cav[i] * inv;
		}
		float d = (axis[0] * r[0] + axis[1] * r[1]) + axis[2] * r[2];
		for (int i = 0; i < 3; i++) {
			r[i] = r[i] - axis[i] * d;
		}
		float x[3];
		x[0] = cav[1] * r[2] - r[1] * cav[2];
		x[1] = cav[2] * r[0] - r[2] * cav[0];
		x[2] = cav[0] * r[1] - r[0] * cav[1];
		for (int i = 0; i < 3; i++) {
			tv[i] = tv[i] + x[i];
		}
		tv[3] = tv[3] + axis[3];
	}
	phObjectVelocitySet(this->pPhys, &TV);
	phObjectAngularVelocitySet(this->pPhys, &CAV);
	unsigned int lineCheck = phObjectGetLineCheck((PHbaseObj *)pOwner->m_piHandling.m_pPointer->GetPhysicsObject());
	phObjectSetLineCheck((PHbaseObj *)this->pPhys, lineCheck & 0xfffffffd);
	MAm4 m4VehicleMatrixI;
	m4VehicleMatrixI.invertRotateTranslate(m4VehicleMatrix);
	MAm4 *physM = (MAm4 *)phObjectTransform((PHbaseObj *)this->pPhys);
	if (part.m_MovingPartRef != -1 && pOwner->GetMovingPartHolderIfNecessary()) {
		short ref = part.m_MovingPartRef;
		MAm4 t = *physM * LPD.m_PhysTrans;
		sData &data = pOwner->m_pMParts->m_MParts[ref].data;
		data.m_trans = t;
		data.m_prtrans = t;
		pOwner->m_pMParts->m_MParts[(short)part.m_MovingPartRef].data.m_bIdentity = false;
		pOwner->m_pMParts->m_MParts[(short)part.m_MovingPartRef].data.m_bOverride = true;
	}
