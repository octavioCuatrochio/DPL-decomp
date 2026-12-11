	// Hand-written from the asm (0x3a2c98): the override moving object's matrix, else identity at
	// the last known position.
	SDependentObjectReference r = this->m_ref;
	IMovingObject *o = r.list->m_positional.piOverrideMovingObject;
	if (o != nullptr) {
		return o->GetMatrix();
	}
	MAm4 m4;
	for (int c = 0; c < 4; c++) {
		float *col = AP_F4(m4.m_Matrix.col[c]);
		for (int k = 0; k < 4; k++) {
			col[k] = c == k ? 1.0f : 0.0f;
		}
	}
	SDependentObjectReference r2 = this->m_ref;
	SPositionalStuff &ps = r2.list->m_positional;
	if (ps.piOverrideMovingObject != nullptr) {
		MAv4 p = ps.piOverrideMovingObject->GetPosition();
		m4.m_Matrix.col[3] = p.m_Vector;
	} else {
		m4.m_Matrix.col[3] = ps.v4LastKnownPosition.m_Vector;
	}
	return m4;
