	float lowestX = 100000.0f;
	float lowestY = 100000.0f;
	float lowestZ = 100000.0f;
	float highestX = -100000.0f;
	float highestY = -100000.0f;
	float highestZ = -100000.0f;
	for (uint32_t uiCurFace = 0; uiCurFace < 6; uiCurFace++) {
		for (uint32_t uiCurVert = 0; uiCurVert < 4; uiCurVert++) {
			const float *vert = AP_F4(pBox->m_Faces[uiCurFace].m_Verts[uiCurVert].m_Vector);
			float vertX = vert[0];
			float vertY = vert[1];
			float vertZ = vert[2];
			float vertW = vert[3];
			const float *col0 = AP_F4(m4BoxTransform.m_Matrix.col[0]);
			const float *col1 = AP_F4(m4BoxTransform.m_Matrix.col[1]);
			const float *col2 = AP_F4(m4BoxTransform.m_Matrix.col[2]);
			const float *col3 = AP_F4(m4BoxTransform.m_Matrix.col[3]);
			float worldX = col0[0] * vertX + col1[0] * vertY + col2[0] * vertZ + col3[0] * vertW;
			float worldY = col0[1] * vertX + col1[1] * vertY + col2[1] * vertZ + col3[1] * vertW;
			float worldZ = col0[2] * vertX + col1[2] * vertY + col2[2] * vertZ + col3[2] * vertW;
			if (worldX < lowestX) {
				lowestX = worldX;
			}
			if (worldY < lowestY) {
				lowestY = worldY;
			}
			if (worldZ < lowestZ) {
				lowestZ = worldZ;
			}
			if (highestX < worldX) {
				highestX = worldX;
			}
			if (highestY < worldY) {
				highestY = worldY;
			}
			if (highestZ < worldZ) {
				highestZ = worldZ;
			}
		}
	}
	float *colour = AP_F4(v4BoxColour.m_Vector);
	colour[0] = 1.0f;
	colour[1] = 0.0f;
	colour[2] = 0.0f;
	colour[3] = 1.0f;
	const float *cameraPos = AP_F4(v4CameraPos.m_Vector);
	if (lowestX < cameraPos[0] && cameraPos[0] < highestX) {
		if (cameraPos[1] <= lowestY) {
			return false;
		}
		if (cameraPos[1] < highestY) {
			if (cameraPos[2] <= lowestZ) {
				return false;
			}
			if (highestZ <= cameraPos[2]) {
				return false;
			}
			colour[0] = 0.0f;
			colour[1] = 1.0f;
			colour[2] = 0.0f;
			colour[3] = 1.0f;
			return true;
		}
	}
	return false;
