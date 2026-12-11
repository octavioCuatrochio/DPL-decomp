	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
	}
	if ((animType < eAnimType_Bind) || (eAnimType_Idle < animType)) {
		return;
	}
	MAm4 startM = this->m_character->GetMatrix();
	MAm4 vehicleM = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
	CharacterData *data = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_requestedCentre.m_Vector)[i] = 0.0f;
	}
	data->m_bAnimLinearIsWorld = false;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_animLinearVelocity.m_Vector)[i] = 0.0f;
	}
	MAm4 vehicleInvM;
	vehicleInvM.invertRotateTranslate(vehicleM);
	startM = vehicleInvM * startM;
	MAv4 seatedOffset;
	GetSeatedOffset(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer}, door, seatedOffset);
	data = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_requestedOffset.m_Vector)[i] = AP_F4(seatedOffset.m_Vector)[i];
	}
	MAv4 rootTranslation = CharacterData::GetAnimationRootTranslation(data, animType, EVehicleDoor_Undef);
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] =
			(AP_F4(seatedOffset.m_Vector)[i] - AP_F4(rootTranslation.m_Vector)[i]) - AP_F4(startM.m_Matrix.col[3])[i];
	}
	AP_F4(v4AnimationOffset.m_Vector)[3] = 0.0f;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_animatedAttachOffset.m_Vector)[i] = AP_F4(startM.m_Matrix.col[3])[i] - AP_F4(seatedOffset.m_Vector)[i];
	}
	AP_F4(data->m_animatedAttachOffset.m_Vector)[3] = 0.0f;
	data->m_prevAnimatedAttachOffset = data->m_animatedAttachOffset;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_requestedUp.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedHeading.m_Vector)[i] = 0.0f;
	}
	data->m_bAnimateRootInWorld = false;
	data->m_animLinearRotationY = 0.0f;
	data->m_qStartRoot = MAq::construct(startM);
	MAm4 endM;
	MAm4 vehicleM2 = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
	endM.m_Matrix.col[2] = vehicleM2.m_Matrix.col[2];
	MAm4 vehicleM3 = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
	MAv4 vUp;
	vUp.m_Vector = vehicleM3.m_Matrix.col[1];
	endM = this->m_character->GetMatrixByUpWithHeading(endM, vUp);
	endM = vehicleInvM * endM;
	data->m_qEndRoot = MAq::construct(endM);
	data->m_qAnimatedRoot = data->m_qStartRoot;
	data->m_qPrevAnimatedRoot = data->m_qStartRoot;
	data->m_fRootTimer = 0.0f;
	data->m_fRootDuration = CharacterData::GetAnimationDuration(data, animType, EVehicleDoor_Undef);
	if (data->m_fRootDuration < 0.0f) {
		data->m_fRootDuration = 0.033333335f;
	}
