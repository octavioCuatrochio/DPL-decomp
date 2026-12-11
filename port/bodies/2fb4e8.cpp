	// Hand-written from the asm (0x2fb4e8). Vehicles of rendering priority 1..2 draw first; the rest
	// draw nearest-first (squared distance to the camera), skipping those behind the camera unless
	// the camera is inside their bounding radius (compared against the squared distance, as on the
	// PS2). The PS2 sorts through a function-local static fuz::fixed_list (sortedVehicleDrawList),
	// cleared on entry; a local array gives the same order.
	this->m_DrawHigh = 0;
	for (size_t k = 0; k < this->m_vVehicles.m_size; k++) {
		IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		uint32 p = (uint32)v->GetRenderingPriority();
		if (p <= 2 && p != 0) {
			this->m_vVehicles.m_array[k].piVehicle.m_pPointer->Draw(piDraw);
		}
	}
	float facing[4] = {0.0f, 0.0f, 1.0f, 0.0f};
	float campos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	GameCamera *gc = GameCamera::GetInstance();
	if (gc != nullptr) {
		MAm4 m = gc->GetCameraMatrix();
		const float *c2 = AP_F4(m.m_Matrix.col[2]);
		const float *c3 = AP_F4(m.m_Matrix.col[3]);
		for (int c = 0; c < 4; c++) {
			facing[c] = c2[c] * -1.0f;
			campos[c] = c3[c];
		}
	}
	struct Entry { float d2; IVehicle *v; };
	Entry sorted[64];
	int n = 0;
	for (size_t k = 0; k < this->m_vVehicles.m_size; k++) {
		IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		uint32 p = (uint32)v->GetRenderingPriority();
		if (p < 3 && p != 0) {
			continue;
		}
		MAv4 pos = v->GetPosition();
		const float *pp = AP_F4(pos.m_Vector);
		float d[4] = {pp[0] - campos[0], pp[1] - campos[1], pp[2] - campos[2], pp[3] - campos[3]};
		float dot = d[0] * facing[0] + d[1] * facing[1] + d[2] * facing[2] + d[3] * facing[3];
		float d2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3];
		if (dot <= 0.0f && v->GetBoundingRadius() <= d2) {
			continue;
		}
		int at = 0;
		while (at < n && sorted[at].d2 < d2) {
			at++;
		}
		for (int j = n; j > at; j--) {
			sorted[j] = sorted[j - 1];
		}
		sorted[at].d2 = d2;
		sorted[at].v = v;
		n++;
	}
	for (int j = 0; j < n; j++) {
		sorted[j].v->Draw(piDraw);
	}
