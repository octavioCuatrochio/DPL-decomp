	WaveData *wave = this->m_waves;
	memset(row, 0, this->m_iMeshSideLength * sizeof(SStripVertexPNTC));
	for (int seedIndex = 0; seedIndex < 3; seedIndex++) {
		CalculateRow(row, this->m_iMeshSideLength, seeds[seedIndex], wave);
		wave++;
	}
	float zPos = this->m_fZStart;
	float texV = this->m_v2StartTexCoords.m_Vector.v[1];
	for (int i = 0; i < this->m_iMeshSideLength; i++) {
		float normalZ = row->normal[2];
		float normalX = row->normal[0];
		row->pos[0] = xPos;
		row->pos[2] = zPos;
		float height = row->pos[1] * this->m_fYScale + this->m_fWaterHeight;
		float normalLength = sqrtf(normalX * normalX + normalZ * normalZ + 1.0f);
		row->pos[1] = height;
		row->normal[2] = normalZ / normalLength;
		row->normal[0] = normalX / normalLength;
		row->normal[1] = 1.0f / normalLength;
		float toCameraX = xPos - this->m_fCameraX;
		float toCameraY = height - this->m_fCameraY;
		float toCameraZ = zPos - this->m_fCameraZ;
		float distanceSquared = toCameraX * toCameraX + toCameraY * toCameraY + toCameraZ * toCameraZ;
		float fade = 1.0f - distanceSquared / this->m_fRangeFactor;
		float red = this->m_fWaterRed;
		if (fade < 0.0f) {
			fade = 0.0f;
		}
		row->colour[0] = red;
		float green = this->m_fWaterGreen;
		row->colour[1] = green;
		float blue = this->m_fWaterBlue;
		row->colour[2] = blue;
		row->colour[3] = this->m_fWaterAlpha * fade;
		if (this->m_bSpecular != false) {
			float distance = sqrtf(distanceSquared);
			float halfX = toCameraX / distance + this->m_fLightX;
			float halfY = toCameraY / distance + this->m_fLightY;
			float halfZ = toCameraZ / distance + this->m_fLightZ;
			float halfLength = sqrtf(halfX * halfX + halfY * halfY + halfZ * halfZ);
			float specular = -(normalX / normalLength) * (halfX / halfLength)
				+ -(1.0f / normalLength) * (halfY / halfLength)
				+ -(normalZ / normalLength) * (halfZ / halfLength);
			if (0.0f < specular) {
				specular = specular * specular * specular * specular;
				specular = specular * specular;
				fade = specular * specular * fade;
				red = red + this->m_fSpecColourR * fade;
				row->colour[0] = red;
				row->colour[1] = green + this->m_fSpecColourG * fade;
				row->colour[2] = blue + this->m_fSpecColourB * fade;
				if (1.0f < red) {
					row->colour[0] = 1.0f;
				}
				if (1.0f < row->colour[1]) {
					row->colour[1] = 1.0f;
				}
				if (1.0f < row->colour[2]) {
					row->colour[2] = 1.0f;
				}
			}
		}
		row->uv[1] = texV;
		row->uv[0] = texU;
		row = row + 1;
		texV = texV + this->m_fTexScale;
		zPos = zPos + this->m_fScale;
	}
