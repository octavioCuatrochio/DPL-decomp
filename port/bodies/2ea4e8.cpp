	// Hand-written from the asm (0x2ea4e8).
	(void)m1;
	int nWheelIndex;
	switch (CPart.m_eSubType) {
	case 0x1b: nWheelIndex = 2; break;
	case 0x1c: nWheelIndex = 0; break;
	case 0x1d: nWheelIndex = 3; break;
	case 0x1e: nWheelIndex = 1; break;
	case 0x2a: nWheelIndex = 5; break;
	case 0x2b: nWheelIndex = 4; break;
	case 0x89: nWheelIndex = 6; break;
	case 0x8a: nWheelIndex = 7; break;
	default: nWheelIndex = 0; break;
	}
	float *c0 = AP_F4(m4out.m_Matrix.col[0]);
	float *c1 = AP_F4(m4out.m_Matrix.col[1]);
	float *c2 = AP_F4(m4out.m_Matrix.col[2]);
	float *c3 = AP_F4(m4out.m_Matrix.col[3]);
	if (nWheelIndex == 0 || nWheelIndex == 2) {
		// front wheel: steer (Y) and roll (X) angles; VU0 program 4 gives both sine/cosine pairs
		float sc[4] = {-wheeldrawdata.fFrontWheelAngleX, 0.0f, wheeldrawdata.fFrontWheelAngleY, 0.0f};
		vu0_micro_sincos2(sc);
		float sx = sc[0], cx = sc[1], sy = sc[2], cy = sc[3];
		c0[0] = cy;       c0[1] = 0.0f; c0[2] = -sy;      c0[3] = 0.0f;
		c1[0] = -sx * sy; c1[1] = cx;   c1[2] = -sx * cy; c1[3] = 0.0f;
		c2[0] = cx * sy;  c2[1] = sx;   c2[2] = cx * cy;  c2[3] = 0.0f;
		c3[0] = 0.0f;     c3[1] = 0.0f; c3[2] = 0.0f;     c3[3] = 1.0f;
	} else {
		m4out.setXRotation(wheeldrawdata.fRearWheelAngleX);
	}
	EFactoryType handling = ((CVehicleSpecification *)drawdata.m_piSpecification.m_pPointer)->GetHandlingType();
	c3[1] = c3[1] + CVehicleSpecification::GetAdjustedSuspensionCompression(
		wheeldrawdata.fSuspensionCompression[nWheelIndex], handling, drawdata.m_pParams, false);
	float *rp = AP_F4(drawdata.m_pHMParts[CPart.m_MovingPartRef].m_RotationPos.m_Vector);
	float *m2c3 = AP_F4(m2.m_Matrix.col[3]);
	m2c3[0] = 0.0f - rp[0];
	m2c3[1] = 0.0f - rp[1];
	m2c3[2] = 0.0f - rp[2];
	m2c3[3] = 1.0f;
	m4out = m4out.operator*(m2);
	c3[0] = c3[0] + rp[0];
	c3[1] = c3[1] + rp[1];
	c3[2] = c3[2] + rp[2];
	c3[3] = 1.0f;
	m4out = m4in.operator*(m4out);
