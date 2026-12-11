	// function-local statics in the PS2 build: s_lowSlungVehicleNames = { "citation" }, s_nLowSlungVehicleNames = 1
	static const char *const s_lowSlungVehicleNames[] = { "citation" };
	static const int s_nLowSlungVehicleNames = 1;
	if (piVehicle.m_pPointer == nullptr) {
		return false;
	}
	if (piVehicle.m_pPointer->GetSpecification().m_pPointer == nullptr) {
		return false;
	}
	int found = -1;
	CAutoPtr_const_IVehicleSpecification_int_ spec = piVehicle.m_pPointer->GetSpecification();
	tVehicleModelUID muid = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
	char vehicleName[32];
	GetVehicleNameFromID(muid, vehicleName, 0x20);
	for (int i = 0; i < s_nLowSlungVehicleNames && found == -1; i++) {
		for (char *c = vehicleName; *c != '\0'; c++) {
			if (*c >= 'A' && *c <= 'Z') {
				*c = (char)(*c + ('a' - 'A'));
			}
		}
		if (strcmp(vehicleName, s_lowSlungVehicleNames[i]) == 0) {
			found = i;
		}
	}
	return found != -1;
