	// Hand-written from the asm (0x3a2bb8): the override moving object's heading vector, else
	// (sin h, 0, cos h, 0) of the last known heading (VU0 table sine/cosine).
	SDependentObjectReference r = this->m_ref;
	SPositionalStuff &ps = r.list->m_positional;
	if (ps.piOverrideMovingObject != nullptr) {
		return ps.piOverrideMovingObject->GetHeadingVector();
	}
	float h = ps.fLastKnownHeading;
	MAv4 v;
	float *f = AP_F4(v.m_Vector);
	f[0] = vu0_sin(h);
	f[1] = 0.0f;
	f[2] = vu0_cos(h);
	f[3] = 0.0f;
	return v;
