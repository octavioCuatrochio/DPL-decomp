	MAv4 offset;
	CAutoPtr_IVehicle_int_ vehicle = this->m_character->GetVehicle();
	GetSeatedOffset(CAutoPtr_const_IVehicle_int_{vehicle.m_pPointer}, this->m_data->m_door, offset);
	if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
		AP_F4(offset.m_Vector)[2] = AP_F4(offset.m_Vector)[2] + 1.0f;
	}
	vehicle = this->m_character->GetVehicle();
	(this->m_data->m_piAttachMatrix).m_pPointer = vehicle.m_pPointer;
	CharacterData *data = this->m_data;
	AP_F4((data->m_v4AttachOffset).m_Vector)[0] = AP_F4(offset.m_Vector)[0];
	AP_F4((data->m_v4AttachOffset).m_Vector)[1] = AP_F4(offset.m_Vector)[1];
	AP_F4((data->m_v4AttachOffset).m_Vector)[2] = AP_F4(offset.m_Vector)[2];
	AP_F4((data->m_v4AttachOffset).m_Vector)[3] = AP_F4(offset.m_Vector)[3];
	data = this->m_data;
	AP_F4((data->m_qAttachOffset).m_Quaternion)[0] = 0.0f;
	AP_F4((data->m_qAttachOffset).m_Quaternion)[1] = 0.0f;
	AP_F4((data->m_qAttachOffset).m_Quaternion)[2] = 0.0f;
	AP_F4((data->m_qAttachOffset).m_Quaternion)[3] = 0.0f;
	this->m_data->m_onMissionTruck = false;
	this->m_character->CalculateCharacterMatrix_Attached(0.033333335f);
	this->m_data->m_onMissionTruck = true;
	data = this->m_data;
	data->m_m4PreviousMatrix = data->m_m4Matrix;
