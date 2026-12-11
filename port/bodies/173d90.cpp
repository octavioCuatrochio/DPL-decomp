	m_bEntryVehicleSelected = false;
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	profile->m_vedit.sGarage.vehicles[0].make_ID = 0xc9;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		_12garage_store_piModVehicle.m_pPointer->SaveCreationData(profile->m_vedit.sGarage.vehicles[_12garage_store_MVgarageslot].damage_state, 0x80, 1);
	}
	CAutoPtr_IVehicle_int_ piSubject = GetCurrentPlayerCar();
	m_piEntryVehicle.m_pPointer = piSubject.m_pPointer;
	if (piSubject.m_pPointer != nullptr) {
		CAutoPtr_IInformOnDeletion_int_ piInformee;
		piInformee.m_pPointer = this;
		CAutoPtr_const_IVehicle_int_ constSubject;
		constSubject.m_pPointer = piSubject.m_pPointer;
		if (((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->InformOfDeletion(piInformee, constSubject, 0)) {
			m_bEntryVehicleSelected = true;
			CAutoPtr_const_IVehicleSpecification_int_ spec = piSubject.m_pPointer->GetSpecification();
			m_EntryVehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
			if (_12garage_store_MVgarageslot == 0 || piSubject.m_pPointer != _12garage_store_piModVehicle.m_pPointer) {
				spec = piSubject.m_pPointer->GetSpecification();
				tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
				uint gslot = GarageSlotFromVehicleID(vehicleType, false);
				if (gslot == 0) {
					m_bLaunchOverwriteScreen = true;
					if (piSubject.m_pPointer != _12garage_store_piModVehicle.m_pPointer && _12garage_store_MVgarageslot == 0) {
						garage_store__SeverModVehicleConnectionToProfile();
						D4SafeDeleteSomebodyElsesVehicle(_12garage_store_piModVehicle);
					}
				}
				garage_store__SetCurrentModCar(piSubject, gslot, true);
			}
			m_EntryVehicleSlot = _12garage_store_MVgarageslot;
			if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
				spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
				m_TuningLimits.GetAll(spec);
			}
			sSimpleInstruction_eMsgResetWheels_ msg;
			msg.msgid = eMsgResetWheels;
			m_piEntryVehicle.m_pPointer->SendVehicleMessage(msg);
			return;
		}
		m_piEntryVehicle.m_pPointer = nullptr;
	}
	_12garage_store_pModBaseVO3 = nullptr;
