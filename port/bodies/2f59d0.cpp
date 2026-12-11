	// Rewritten from the asm (0x2f59d0): Ghidra lost most of Booom's arguments.
	if (this->m_bDamageFXEmbargo > 0 || this->m_pBullets == nullptr) {
		return;
	}
	MAm4 part;
	this->GetFlattenedPartTransform(this->m_pDPLUT[dpid], part);
	MAm4 vehicleM = this->GetMatrix();
	MAm4 M = vehicleM * part;
	float *c0 = AP_F4(M.m_Matrix.col[0]);
	float *c1 = AP_F4(M.m_Matrix.col[1]);
	float *c2 = AP_F4(M.m_Matrix.col[2]);
	float *c3 = AP_F4(M.m_Matrix.col[3]);
	auto xform = [&](const float *v, float *out) {
		for (int i = 0; i < 4; i++) {
			out[i] = ((c0[i] * v[0] + c1[i] * v[1]) + c2[i] * v[2]) + c3[i] * v[3];
		}
	};
	auto cross = [](const float *a, const float *b, float *out) {
		out[0] = a[1] * b[2] - b[1] * a[2];
		out[1] = a[2] * b[0] - b[2] * a[0];
		out[2] = a[0] * b[1] - b[0] * a[1];
	};
	PHobject *phys = this->m_piHandling.m_pPointer->GetPhysicsObject();
	MAv3 cvV, cavV;
	phObjectGetVelocity(phys, &cvV);
	phObjectGetAngularVelocity(phys, &cavV);
	float *cv = AP_F4(cvV.m_Vector);
	float *cav = AP_F4(cavV.m_Vector);
	bool isWindscreen = this->m_pParts[this->m_pDPLUT[dpid]].m_eSubType == 0x26;
	uint quadrant[2][2];
	memset(quadrant, 0, sizeof(quadrant));
	cBulletDataReader reader;
	reader.m_pHeader = this->m_pBullets;
	reader.m_pBullets = nullptr;
	reader.FindBullets();
	SBullet *bullet = reader.m_pBullets + reader.m_pHeader[dpid + 2];
	uint end;
	if ((uint)(dpid + 1) < reader.m_pHeader[1]) {
		end = reader.m_pHeader[dpid + 3];
	}
	else {
		end = reader.m_pHeader[0];
	}
	int count = (int)(end - reader.m_pHeader[dpid + 2]);
	for (; count > 0; count--, bullet++) {
		if (bullet->m_bIsOnGlass == 0) {
			continue;
		}
		this->m_bGlassShatterEvent = true;
		MAv4 posV = bullet->CleanPos();
		MAv4 normV = bullet->CleanNorm();
		float *pos = AP_F4(posV.m_Vector);
		float n[4] = {AP_F4(normV.m_Vector)[0], AP_F4(normV.m_Vector)[1], AP_F4(normV.m_Vector)[2], 0.0f};
		if (isWindscreen) {
			uint &q = quadrant[pos[0] < 0.0f][pos[2] < 0.0f];
			q = q + 1;
			if (!(q < 5)) {
				continue;
			}
		}
		CVSfxGlassSmash *fx = ((CISFXServer *)this->m_piSFXServer.m_pPointer)->GetGlassSmashFX();
		if (fx == nullptr) {
			return;
		}
		const float up[3] = {0.0f, 1.0f, 0.0f};
		const float xAxis[3] = {1.0f, 0.0f, 0.0f};
		float side[4];
		cross(n, up, side);
		side[3] = 0.0f;
		pos[3] = 0.0f;
		float lenSq = ((side[0] * side[0] + side[1] * side[1]) + side[2] * side[2]) + side[3] * side[3];
		if (lenSq < 1e-10f) {
			cross(n, xAxis, side);
			side[3] = 0.0f;
			lenSq = ((side[0] * side[0] + side[1] * side[1]) + side[2] * side[2]) + side[3] * side[3];
			if (lenSq < 1e-10f) {
				return;
			}
		}
		float inv = 1.0f / sqrtf(lenSq);
		for (int i = 0; i < 4; i++) {
			side[i] = side[i] * inv;
		}
		float upv[4];
		cross(n, side, upv);
		upv[3] = 0.0f;
		float s2[4], u2[4], pPlus[4], pMinus[4];
		for (int i = 0; i < 4; i++) {
			s2[i] = side[i] * 0.2f;
			u2[i] = upv[i] * 0.2f;
			pMinus[i] = pos[i] - s2[i];
			pPlus[i] = pos[i] + s2[i];
		}
		float r[4];
		xform(pos, r);
		r[3] = 0.0f;
		float rc[3];
		cross(r, cav, rc);
		float vel[4];
		for (int i = 0; i < 3; i++) {
			vel[i] = (rc[i] + cv[i] * 0.9f) + r[i];
		}
		vel[3] = 0.0f;
		float v1[4], v2[4], v3[4], v4[4];
		for (int i = 0; i < 4; i++) {
			v1[i] = pPlus[i] + u2[i];
			v2[i] = pMinus[i] + u2[i];
			v3[i] = pPlus[i] - u2[i];
			v4[i] = pMinus[i] - u2[i];
		}
		v1[3] = v2[3] = v3[3] = v4[3] = 1.0f;
		float w1[4], w2[4], w3[4], w4[4];
		xform(v1, w1);
		xform(v2, w2);
		xform(v3, w3);
		xform(v4, w4);
		float speedSq = (vel[0] * vel[0] + vel[1] * vel[1]) + vel[2] * vel[2];
		float speed;
		if (speedSq < 1e-10f) {
			speed = 0.0f;
		}
		else {
			speed = sqrtf(speedSq);
		}
		if (0.0f < speed) {
			float is = 1.0f / speed;
			for (int i = 0; i < 3; i++) {
				vel[i] = vel[i] * is;
			}
		}
		fx->SetDebrisVelocity(speed * 0.5f);
		fx->Booom(w1[0], w1[1], w1[2], w2[0], w2[1], w2[2], w3[0], w3[1], w3[2], w4[0], w4[1], w4[2], vel[0], vel[1], vel[2]);
	}
