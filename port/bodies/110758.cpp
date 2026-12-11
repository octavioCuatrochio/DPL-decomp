	CAutoPtr_IVehicle_int_ vehicle = vehicleAutoPtr;
	Enum vehicleType = NumberOf;
	AIVehicleAutoPtrClass aiVehicle = nullptr;
	if (vehicle.m_pPointer != nullptr) {
		for (unsigned int type = Civilian; type < NumberOf; type++) {
			aiVehicle = AIManagerAIVehicle((Enum)type, vehicle);
			if (aiVehicle != nullptr) {
				vehicleType = (Enum)type;
				break;
			}
		}
	}
	if (aiVehicle == nullptr || !aiVehicle->AIVehicleGetIsBorrowed()) {
		return;
	}
	if (vehicleType == Civilian) {
		m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr = aiVehicle;
	}
	aiVehicle->AIVehicleSetIsBorrowed(false);
	SVehicleManipulationPacket vehicleManipulationPacket;
	vehicleManipulationPacket.fBurnout = 0.0f;
	vehicleManipulationPacket.fHornVolume = 0.0f;
	vehicleManipulationPacket.fLeanFB = 0.0f;
	vehicleManipulationPacket.bHandbrake = false;
	vehicleManipulationPacket.bNitro = false;
	vehicleManipulationPacket.bAction1 = false;
	vehicleManipulationPacket.bBrakeIsPressed = false;
	vehicleManipulationPacket.fThrust = 0.0f;
	vehicleManipulationPacket.fSteerValue = 0.0f;
	vehicleManipulationPacket.bHandbrake = aiVehicle->vehicleHandlingGetHandbrakeState();
	vehicleManipulationPacket.fBurnout = 0.0f;
	vehicleManipulationPacket.fHornVolume = 0.0f;
	vehicleManipulationPacket.fLeanFB = 0.0f;
	aiVehicle->vehicleSendManipulationPacket(vehicleManipulationPacket);
	MAv4 position = aiVehicle->position();
	MAv2 position2d;
	position2d.m_Vector.v[0] = AP_F4(position.m_Vector)[0];
	position2d.m_Vector.v[1] = AP_F4(position.m_Vector)[2];
	float radius = aiVehicle->radius();
	if (residentAreaGetSingleton()->residentAreaResident(position2d, radius, m_realVehiclePingOutRadius)) {
		return;
	}
	vehicleAutoPtr.m_pPointer = nullptr;
	for (unsigned int type = Civilian; type < NumberOf; type++) {
		unsigned int numberOfVehicles = AIManagerNumberOfAIVehicles((Enum)type);
		for (unsigned int index = 0; index < numberOfVehicles; index++) {
			AIVehicleAutoPtrClass candidate = AIManagerAIVehicle((Enum)type, index);
			if (aiVehicle == candidate) {
				AIManagerAIVehicleDelete(aiVehicle, (Enum)type);
				return;
			}
		}
	}
