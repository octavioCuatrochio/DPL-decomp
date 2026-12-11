	CharacterData *data = this->m_data;
	float *fwd = AP_F4(data->m_m4Matrix.m_Matrix.col[2]);
	const float *dest = AP_F4(normalisedDestinationVector.m_Vector);
	// PS2: VU0 four-lane dot product, ((x + y) + z) + w
	float dot = ((fwd[0] * dest[0] + fwd[1] * dest[1]) + fwd[2] * dest[2]) + fwd[3] * dest[3];
	float cosTurn = vu0_cos(turnRate);
	bool reached;
	if (cosTurn <= dot) {
		for (int i = 0; i < 4; i++) {
			fwd[i] = dest[i];
		}
		reached = true;
	}
	else {
		// fwd x dest: only its y decides which way to turn
		float crossY = fwd[2] * dest[0] - dest[2] * fwd[0];
		MAm4 rot;
		rot.setYRotation(0.0f < crossY ? turnRate : -turnRate);
		data = this->m_data;
		float f[4];
		for (int i = 0; i < 4; i++) {
			f[i] = AP_F4(data->m_m4Matrix.m_Matrix.col[2])[i];
		}
		for (int i = 0; i < 4; i++) {
			AP_F4(data->m_m4Matrix.m_Matrix.col[2])[i] =
				((AP_F4(rot.m_Matrix.col[0])[i] * f[0] + AP_F4(rot.m_Matrix.col[1])[i] * f[1]) +
				 AP_F4(rot.m_Matrix.col[2])[i] * f[2]) + AP_F4(rot.m_Matrix.col[3])[i] * f[3];
		}
		reached = false;
	}
	data = this->m_data;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[0] = 0.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[1] = 1.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[2] = 0.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[3] = 0.0f;
	data = this->m_data;
	// side = up x forward (VU0 outer product), w = 0
	const float *up = AP_F4(data->m_m4Matrix.m_Matrix.col[1]);
	const float *fw = AP_F4(data->m_m4Matrix.m_Matrix.col[2]);
	float side[4];
	side[0] = up[1] * fw[2] - fw[1] * up[2];
	side[1] = up[2] * fw[0] - fw[2] * up[0];
	side[2] = up[0] * fw[1] - fw[0] * up[1];
	side[3] = 0.0f;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_m4Matrix.m_Matrix.col[0])[i] = side[i];
	}
	return reached;
