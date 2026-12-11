	CharacterData *data = m_data;
	m_character->NotifyObservers(ENotification_OutOfVehicle, data->m_door, (EDetails)exitDetails);
	m_character->SetShootPositionOffset(CharacterData::VehicleToShootOffset(None, eCharPositionType_GenericPosition));
	data->m_previousDriver.m_pPointer = nullptr;
	AP_F4(data->m_qAttachOffset.m_Quaternion)[0] = 0.0f;
	AP_F4(data->m_qAttachOffset.m_Quaternion)[1] = 0.0f;
	AP_F4(data->m_qAttachOffset.m_Quaternion)[2] = 0.0f;
	data->m_bAnimateRootInWorld = true;
	ECharacterRoles role = data->m_eRoleInLife;
	ELodHint lodHint = ELodHint_Whatever;
	data->m_willEnter.m_drive = 0;
	data->m_willEnter.m_sit = 1;
	data->m_enterExitReason = eChangeVehicle_Undef;
	data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_v4AttachOffset.m_Vector)[i] = 0.0f;
		AP_F4(data->m_qAttachOffset.m_Quaternion)[i] = 0.0f;
	}
	data->m_fRootDuration = -3.40282347e+38f;
	const float identity[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_qPrevAnimatedRoot.m_Quaternion)[i] = identity[i];
		AP_F4(data->m_qEndRoot.m_Quaternion)[i] = identity[i];
	}
	data->m_animDriveType = None;
	data->m_animPositionType = eCharPositionType_GenericPosition;
	data->m_piAttachMatrix.m_pPointer = nullptr;
	data->m_fRootTimer = 0.0f;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_qAnimatedRoot.m_Quaternion)[i] = identity[i];
		AP_F4(data->m_qStartRoot.m_Quaternion)[i] = identity[i];
	}
	if (role != eCharacterRole_MissionBased) {
		lodHint = data->m_eLodHint;
	}
	data->m_eLodHint = lodHint;
	m_character->RemoveCharacterFromVehicle();
	m_character->ReleaseVehicle(true);
	m_character->ReleaseEnteringVehicle(true);
	data->m_requestedTargetOrientation = eCharacterOrientation_Undef;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_requestedOffset.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedCentre.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedTargetFacing.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedUp.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedHeading.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedTargetUp.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedTargetHeading.m_Vector)[i] = 0.0f;
	}
