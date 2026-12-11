	// dpl.h declares phObjectPostCollisionCallBackData as returning int (a pointer on PS2); should return IPostCollisionCallbackHandle *
	PHobject *floorObject = this->m_data->m_floorObject;
	if (floorObject != nullptr) {
		IPostCollisionCallbackHandle *handle = (IPostCollisionCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData((PHbaseObj *)floorObject);
		if (handle != nullptr) {
			return handle->postCollisionCallbackHandleVehicleAutoPtr();
		}
	}
	IVehicle *vehicle = nullptr;
	if (this->m_character->IsStandingOnMissionTruck()) {
		vehicle = static_cast<IVehicle *>(this->m_data->m_piAttachMatrix.m_pPointer);
	}
	return CAutoPtr_IVehicle_int_{vehicle};
