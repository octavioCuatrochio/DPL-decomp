	// Rewritten from the asm (0x2ed160).
	MAm4 frames[8];
	bool valid[8];
	((IQueryHandling *)piHandling.m_pPointer)->GetAllWheelContactFrames(frames, valid, ffrac, isplayer);
	float *out0 = AP_F4(frameout.m_Matrix.col[0]);
	float *out1 = AP_F4(frameout.m_Matrix.col[1]);
	float *out2 = AP_F4(frameout.m_Matrix.col[2]);
	float *out3 = AP_F4(frameout.m_Matrix.col[3]);
	auto dot4 = [](const float *a, const float *b) -> float {
		return ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
	};
	if (valid[0] && valid[2] && valid[3] && valid[1]) {
		float *p0 = AP_F4(frames[0].m_Matrix.col[3]);
		float *p1 = AP_F4(frames[1].m_Matrix.col[3]);
		float *p2 = AP_F4(frames[2].m_Matrix.col[3]);
		float *p3 = AP_F4(frames[3].m_Matrix.col[3]);
		float a[4], b[4], c[4], up[4];
		for (int i = 0; i < 4; i++) {
			a[i] = p1[i] - p3[i];
			b[i] = p2[i] - p3[i];
		}
		float ia = 1.0f / sqrtf(dot4(a, a));
		float ib = 1.0f / sqrtf(dot4(b, b));
		for (int i = 0; i < 4; i++) {
			a[i] = a[i] * ia;
			b[i] = b[i] * ib;
			c[i] = (((p0[i] + p2[i]) + p3[i]) + p1[i]) * 0.25f;
		}
		up[0] = a[1] * b[2] - b[1] * a[2];
		up[1] = a[2] * b[0] - b[2] * a[0];
		up[2] = a[0] * b[1] - b[0] * a[1];
		up[3] = 0.0f;
		c[3] = 1.0f;
		for (int i = 0; i < 4; i++) {
			out3[i] = c[i];
			out1[i] = up[i];
			out0[i] = a[i];
			out2[i] = b[i];
		}
		return true;
	}
	if (!valid[2] || !valid[3]) {
		return false;
	}
	float *f0 = AP_F4(frames[3].m_Matrix.col[0]);
	float *f1 = AP_F4(frames[3].m_Matrix.col[1]);
	float *f2 = AP_F4(frames[3].m_Matrix.col[2]);
	float *f3 = AP_F4(frames[3].m_Matrix.col[3]);
	if (!(0.5f < fabsf(dot4(AP_F4(m4VehicleMatrix.m_Matrix.col[1]), f2)))) {
		return false;
	}
	float *q2 = AP_F4(frames[2].m_Matrix.col[3]);
	float diff[4];
	for (int i = 0; i < 4; i++) {
		diff[i] = q2[i] - f3[i];
	}
	diff[3] = 0.0f;
	float len = sqrtf(dot4(diff, diff));
	float n1[4];
	for (int i = 0; i < 3; i++) {
		n1[i] = 0.0f - f2[i];
	}
	n1[3] = (1.0f - f2[3]) - 1.0f;
	float c3[4];
	for (int i = 0; i < 4; i++) {
		out1[i] = n1[i];
		c3[i] = f3[i] + (f0[i] * len) * 0.5f;
	}
	for (int i = 0; i < 4; i++) {
		out0[i] = f1[i];
		out2[i] = f0[i];
	}
	if (!isbike) {
		float w = vwidth * 0.5f;
		for (int i = 0; i < 4; i++) {
			c3[i] = c3[i] + f1[i] * w;
		}
	}
	for (int i = 0; i < 4; i++) {
		out3[i] = c3[i];
	}
	return true;
