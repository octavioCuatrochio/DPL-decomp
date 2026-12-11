	float bestDistSq = 0.0f;
	int bestPanel = -1;
	int bestMaterial = -1;
	for (int panel = 0; panel < 20; panel++) {
		for (int material = 0; material < 2; material++) {
			if (this->m_PanelData[panel].numbuckets[material] == 0) {
				continue;
			}
			float *pos = AP_F4(this->m_PanelData[panel].m_pos.m_Vector);
			float rel[4];
			float distSq = 0.0f;
			for (int lane = 0; lane < 4; lane++) {
				rel[lane] = (AP_F4(m4VehicleMatrix.m_Matrix.col[0])[lane] * pos[0] +
				             AP_F4(m4VehicleMatrix.m_Matrix.col[1])[lane] * pos[1] +
				             AP_F4(m4VehicleMatrix.m_Matrix.col[2])[lane] * pos[2] +
				             AP_F4(m4VehicleMatrix.m_Matrix.col[3])[lane] * pos[3]) - AP_F4(refpos.m_Vector)[lane];
			}
			distSq = rel[0] * rel[0] + rel[1] * rel[1] + rel[2] * rel[2] + rel[3] * rel[3];
			if (bestDistSq < distSq) {
				bestDistSq = distSq;
				bestPanel = panel;
				bestMaterial = material;
			}
		}
	}
	if (bestPanel == -1 || bestMaterial == -1) {
		return false;
	}
	uint numHeld = 0;
	uint bucket = 0;
	uint numBuckets = this->m_PanelData[bestPanel].numbuckets[bestMaterial];
	if (numBuckets != 0) {
		do {
			if (this->m_pBulletModels[bestPanel][bestMaterial][bucket] != nullptr) {
				numHeld = (numHeld + 1) & 0xff;
			}
			bucket = (bucket + 1) & 0xff;
		} while (bucket < 8 && numHeld < numBuckets);
	}
	this->FreeBucket(piSpec, bestPanel, bestMaterial, (bucket - 1) & 0xff);
	return true;
