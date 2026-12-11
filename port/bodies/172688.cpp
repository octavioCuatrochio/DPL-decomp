	static const int colourlist[16] = {142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157};
	CIVehicleManager *vehicleManager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];

	if (piVehicle.m_pPointer == nullptr) {
		_12garage_store_pModBaseVO3 = nullptr;
		return;
	}
	if (piVehicle.m_pPointer != _12garage_store_piModVehicle.m_pPointer) {
		CAutoPtr_IInformOnDeletion_int_ informee;
		informee.m_pPointer = &_12garage_store_shortstop;
		if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicle_int_ oldSubject;
			oldSubject.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
			_12garage_store_piModVehicle.m_pPointer->SetCustomCarData(nullptr, nullptr, nullptr);
			D4SafeDeleteSomebodyElsesVehicle(_12garage_store_piModVehicle);
			vehicleManager->CancelInformOfDeletion(informee, oldSubject, 0);
		}
		_12garage_store_piModVehicle = piVehicle;
		CAutoPtr_const_IVehicle_int_ newSubject;
		newSubject.m_pPointer = piVehicle.m_pPointer;
		if (!vehicleManager->InformOfDeletion(informee, newSubject, 0)) {
			_12garage_store_pModBaseVO3 = nullptr;
			_12garage_store_piModVehicle.m_pPointer = nullptr;
			return;
		}
	}
	CAutoPtr_const_IVehicleSpecification_int_ spec = piVehicle.m_pPointer->GetSpecification();
	_12garage_store_pModBaseVO3 = &((CVehicleSpecification *)spec.m_pPointer)->m_HandlingMagicVals;
	if (_12garage_store_pModBaseVO3 == nullptr) {
		_12garage_store_piModVehicle.m_pPointer = nullptr;
		return;
	}
	SVehicle *slot = &profile->m_vedit.sGarage.vehicles[gslot];
	_12garage_store_MVgarageslot = gslot;
	sCustomCar *modState = &slot->mod_state;
	if (modState == _12garage_store_piModVehicle.m_pPointer->GetCustomCarData()) {
		spec = piVehicle.m_pPointer->GetSpecification();
		tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
		bool differs = false;
		if ((slot->make_ID & 0xfff) != (vehicleType & 0xfff)) {
			differs = slot->make_ID != 0xc9;
		}
		if (differs) {
			_12garage_store_piModVehicle.m_pPointer->SetCustomCarData(nullptr, nullptr, nullptr);
		}
	}
	if (modState == _12garage_store_piModVehicle.m_pPointer->GetCustomCarData()) {
		uint slotMake = slot->make_ID;
		spec = piVehicle.m_pPointer->GetSpecification();
		tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
		if ((slotMake >> 0xc & 0xf) == (vehicleType >> 0xc & 0xf)) {
			_12garage_store_lastout = (tVehicleModelUID)slot->make_ID;
			return;
		}
	}
	_12garage_store_modprops = *_12garage_store_pModBaseVO3;
	unsigned char *pBuffer = slot->damage_state;
	sCustomCar *currentCustom = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	if (currentCustom == nullptr) {
		if (saving) {
			slot->felony = 0;
			slot->version = 2;
			slot->make_ID = 0xc9;
			modState->Reset();
			uint32 tint = piVehicle.m_pPointer->GetTint();
			uint32 colour = _12garage_store_pModBaseVO3->m_TweakVals[colourlist[tint]].data;
			modState->basetint.rgb[0] = (unsigned char)(int)((float)(colour >> 0x18) * 0.003921569f * 255.0f);
			modState->basetint.rgb[1] = (unsigned char)(int)((float)((colour & 0xff0000) >> 0x10) * 0.003921569f * 255.0f);
			modState->basetint.rgb[2] = (unsigned char)(int)((float)((colour & 0xff00) >> 8) * 0.003921569f * 255.0f);
			garage_store__SaveModVehicleFelonyToSlot();
			piVehicle.m_pPointer->SaveCreationData(pBuffer, 0x80, 1);
		}
	} else {
		if (modState != _12garage_store_piModVehicle.m_pPointer->GetCustomCarData()) {
			slot->felony = 0;
			slot->version = 2;
			slot->make_ID = 0xc9;
			modState->Reset();
			*modState = *_12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
		}
		_12garage_store_piModVehicle.m_pPointer->SaveCreationData(pBuffer, 0x80, 1);
	}
	_12garage_store_piModVehicle.m_pPointer->SetCustomCarData(modState, &_12garage_store_modprops, pBuffer);
	spec = piVehicle.m_pPointer->GetSpecification();
	tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
	modState->Apply(&_12garage_store_modprops, _12garage_store_pModBaseVO3, (vehicleType >> 0xc & 0xf) != 0);
	if (!saving) {
		_12garage_store_piModVehicle.m_pPointer->RestoreDamage(pBuffer);
		garage_store__RestoreModVehicleFelonyFromSlot();
	}
	spec = piVehicle.m_pPointer->GetSpecification();
	slot->make_ID = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
	_12garage_store_lastout = (tVehicleModelUID)slot->make_ID;
