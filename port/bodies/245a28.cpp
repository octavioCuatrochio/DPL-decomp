	if (!this->m_data->m_overlayAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		return;
	}
	float losPitch = (this->m_data->m_cLineOfSight).m_fCurrentLOSPitch;
	MAreal pitch;
	if ((this->m_data->m_p_target).m_pPointer->IsValid()) {
		MAm4 characterMatrix = this->m_character->GetMatrix();
		MAv4 targetPosition = (this->m_data->m_p_target).m_pPointer->GetPosition();
		MAv4 &shootOffset = this->m_character->GetShootPositionOffset();
		pitch = GetClipBlendFromTarget(characterMatrix, targetPosition, shootOffset);
	} else {
		pitch = (losPitch - g_fMinAimPitchAngle) / (g_fMaxAimPitchAngle - g_fMinAimPitchAngle);
	}
	MAreal clipTime;
	if ((this->m_data->m_p_target).m_pPointer->IsValid()) {
		MAm4 characterMatrix = this->m_character->GetMatrix();
		MAv4 targetPosition = (this->m_data->m_p_target).m_pPointer->GetPosition();
		MAv4 &shootOffset = this->m_character->GetShootPositionOffset();
		clipTime = GetClipTimeFromTarget(characterMatrix, targetPosition, shootOffset);
	} else {
		MAm4 characterMatrix = this->m_character->GetMatrix();
		MAv4 lineOfSight = this->m_character->GetLineOfSight();
		clipTime = GetClipTimeFromDirection(characterMatrix, lineOfSight);
	}
	float time = 0.5f;
	if (clipTime != -256.0f) {
		time = clipTime;
	}
	float blendPitch = 0.0f;
	if (0.0f <= pitch) {
		blendPitch = (pitch < 1.0f) ? pitch : 1.0f;
	}
	float blendTime = 0.0f;
	if (0.0f <= time) {
		blendTime = (time < 1.0f) ? time : 1.0f;
	}
	if (!(this->m_data->m_p_target).m_pPointer->IsValid()) {
		blendPitch = 1.0f - blendPitch;
	}
	if (1.0f < blendPitch) {
		blendPitch = 1.0f;
	}
	if (blendPitch < 0.0f) {
		blendPitch = 0.0f;
	}
	float blend[2];
	blend[0] = 1.0f - blendPitch;
	blend[1] = blendPitch;
	this->m_data->m_overlayAnim.SetNormalisedClipBlends(blend, 2, false, true);
	this->m_data->m_overlayAnim.SetInputDrivenClipTime(blendTime, 0, true);
	this->m_data->m_overlayAnim.SetInputDrivenClipTime(blendTime, 1, true);
