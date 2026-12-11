	// Rewritten from the asm (0x2f3ac0).
	this->params = *pParams;
	float t = this->params.time;
	float twice = fabsf(t + t);
	if (fabsf(t) < ((twice < 1.0f) ? 1.0f : twice) * 5e-06f) {
		this->params.time = 0.008333334f;
	}
	t = this->params.time;
	this->ootimefull = 1.0f / t;
	this->params.time = t - 0.008333334f;
	float axis[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	const IVehicleSpecificationInternal *spec = piSpecification.m_pPointer;
	int n = (int)spec->m_pNewHeader->m_uiNumParts;
	SNewVehicleHierarchyPart *part = spec->m_pNewParts;
	for (; n > 0; n--, part++) {
		if (part->m_eType == 1 && (uint)this->params.partID == (uint)part->m_eSubType && part->m_MovingPartRef != -1) {
			SNewVehicleHierarchyMovingPart *mp = ((CVehicleSpecification *)spec)->GetMovingParts();
			float *ra = AP_F4(mp[part->m_MovingPartRef].m_RotationAxis.m_Vector);
			axis[0] = 0.0f + ra[0];
			axis[1] = 0.0f + ra[1];
			axis[2] = 0.0f + ra[2];
			axis[3] = 0.0f;
			break;
		}
	}
	if (!pParams->isslidingdoor) {
		float inv = 1.0f / sqrtf((axis[0] * axis[0] + axis[1] * axis[1]) + axis[2] * axis[2]);
		float an[4];
		for (int i = 0; i < 4; i++) {
			an[i] = axis[i] * inv;
		}
		MAv3 zero;
		for (int i = 0; i < 4; i++) {
			AP_F4(zero.m_Vector)[i] = 0.0f;
		}
		auto rot = [&](float angle, MAm4 &out) {
			float h = angle * 1.5707964f * 0.5f;
			float s = vu0_sin(h);
			float c = vu0_cos(h);
			MAq q;
			AP_F4(q.m_Quaternion)[0] = an[0] * s;
			AP_F4(q.m_Quaternion)[1] = an[1] * s;
			AP_F4(q.m_Quaternion)[2] = an[2] * s;
			AP_F4(q.m_Quaternion)[3] = 1.0f * c;
			MAm4 m;
			m.initFromQandV3(q, zero);
			out = m;
		};
		rot(this->params.startangle, this->from);
		rot(this->params.endangle, this->to);
	}
	float oot = this->ootimefull;
	for (int i = 0; i < 4; i++) {
		AP_F4(this->vel.m_Vector)[i] = (AP_F4(this->to.m_Matrix.col[3])[i] - AP_F4(this->from.m_Matrix.col[3])[i]) * oot;
		AP_F4(this->avel.m_Vector)[i] = 0.0f;
	}
	float best = 1.0f;
	uint idx = 3;
	for (uint i = 0; i < 3; i++) {
		float *a = AP_F4(this->to.m_Matrix.col[i]);
		float *b = AP_F4(this->from.m_Matrix.col[i]);
		float d = ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
		if (fabsf(d - 1.0f) < 1e-05f) {
			idx = i;
		}
		if (d < best) {
			best = d;
			if (1e-05f <= fabsf(d + 1.0f)) {
				float *av = AP_F4(this->avel.m_Vector);
				av[0] = b[1] * a[2] - a[1] * b[2];
				av[1] = b[2] * a[0] - a[2] * b[0];
				av[2] = b[0] * a[1] - a[0] * b[1];
				av[3] = 0.0f;
				float ang;
				if (d < 0.0f) {
					float x = -d;
					ang = 3.1415927f - (((x * -0.0187293f + 0.074261f) * x - 0.2121144f) * x + 1.5707288f) * sqrtf(1.0f - x);
				}
				else {
					ang = (((d * -0.0187293f + 0.074261f) * d - 0.2121144f) * d + 1.5707288f) * sqrtf(1.0f - d);
				}
				float k = ang * this->ootimefull;
				for (int j = 0; j < 4; j++) {
					av[j] = av[j] * k;
				}
			}
		}
	}
	if (best <= -0.99999f && idx < 3) {
		float *c = AP_F4(this->from.m_Matrix.col[idx]);
		float oot2 = this->ootimefull;
		for (int j = 0; j < 4; j++) {
			AP_F4(this->avel.m_Vector)[j] = (c[j] * 3.1415927f) * oot2;
		}
	}
