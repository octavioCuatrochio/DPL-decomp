	if (this->m_bDamageFXEmbargo >= 1) {
		return;
	}
	this->m_bGlassShatterEvent = true;
	if (type == PST_NONE || ((int)type >= 0x50 && (int)type <= 0x53)) {
		return;
	}
	CVSfxGlassSmash *pSmash = ((CISFXServer *)this->m_piSFXServer.m_pPointer)->CISFXServer::GetGlassSmashFX();
	if (pSmash == nullptr) {
		return;
	}
	sLampInfo *lampInfo = ((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::GetLampInfo() + lpid;
	float lampX = AP_F4(lampInfo->info.pos.m_Vector)[0];
	float lampY = AP_F4(lampInfo->info.pos.m_Vector)[1];
	float lampZ = AP_F4(lampInfo->info.pos.m_Vector)[2];
	float lampW = AP_F4(lampInfo->info.pos.m_Vector)[3];
	MAm4 m4VehicleMatrix = this->GetMatrix();
	float *col0 = AP_F4(m4VehicleMatrix.m_Matrix.col[0]);
	float *col1 = AP_F4(m4VehicleMatrix.m_Matrix.col[1]);
	float *col2 = AP_F4(m4VehicleMatrix.m_Matrix.col[2]);
	float *col3 = AP_F4(m4VehicleMatrix.m_Matrix.col[3]);
	float centre[3];
	for (int lane = 0; lane < 3; lane++) {
		centre[lane] = col0[lane] * lampX + col1[lane] * lampY + col2[lane] * lampZ + col3[lane] * lampW;
	}
	float side = 1.0f;
	if (col2[0] * (centre[0] - col3[0]) + col2[1] * (centre[1] - col3[1]) + col2[2] * (centre[2] - col3[2]) +
	        col2[3] * (1.0f - col3[3]) < 0.0f) {
		side = -1.0f;
	}
	float kick[3] = {col2[0] * side, col2[1] * side, col2[2] * side};
	pSmash->CSfxDebrisGlass::SetDebrisVelocity(0.6f);
	float right[3] = {col0[0] * 0.15f, col0[1] * 0.15f, col0[2] * 0.15f};
	float up[3] = {col1[0] * 0.15f, col1[1] * 0.15f, col1[2] * 0.15f};
	float cornerPlusUp[3];
	float cornerMinusUp[3];
	for (int lane = 0; lane < 3; lane++) {
		cornerPlusUp[lane] = centre[lane] + up[lane];
		cornerMinusUp[lane] = centre[lane] - up[lane];
	}
	pSmash->CSfxDebrisGlass::Booom(
		cornerPlusUp[0] + right[0], cornerPlusUp[1] + right[1], cornerPlusUp[2] + right[2],
		cornerMinusUp[0] + right[0], cornerMinusUp[1] + right[1], cornerMinusUp[2] + right[2],
		cornerPlusUp[0] - right[0], cornerPlusUp[1] - right[1], cornerPlusUp[2] - right[2],
		cornerMinusUp[0] - right[0], cornerMinusUp[1] - right[1], cornerMinusUp[2] - right[2],
		kick[0], kick[1], kick[2]);
