	CIVehicleManager *vehicleManager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	AP_F4(m_DisplayPosition.m_Vector)[0] = AP_F4(pos.m_Vector)[0];
	AP_F4(m_DisplayPosition.m_Vector)[1] = AP_F4(pos.m_Vector)[1];
	AP_F4(m_DisplayPosition.m_Vector)[2] = AP_F4(pos.m_Vector)[2];
	AP_F4(m_DisplayPosition.m_Vector)[3] = AP_F4(pos.m_Vector)[3];
	m_DisplayHeading = facing;
	UnSpawnDisplayVehicle();

	// can the vehicle the player drove in be reused as the display vehicle?
	bool reuseEntry = false;
	if (m_bEntryVehicleSelected && m_piEntryVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicleSpecification_int_ entrySpec = m_piEntryVehicle.m_pPointer->GetSpecification();
		if (((CVehicleSpecification *)entrySpec.m_pPointer)->GetVehicleType() == m_SelectedVehicle) {
			reuseEntry = true;
		}
	}

	if (!reuseEntry) {
		if (m_piEntryVehicle.m_pPointer != nullptr) {
			m_piEntryVehicle.m_pPointer->SetLodHint(ELodHint_DontDraw);
		}
		CVehicleSpecificationManager_Proper *specManager = (CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1];
		if (!specManager->IsVehicleLoaded(make)) {
			return false;
		}
		CAutoPtr_const_IVehicleSpecification_int_ makeSpecPtr = specManager->GetVehicleSpecification(make);
		CVehicleSpecification *makeSpec = (CVehicleSpecification *)makeSpecPtr.m_pPointer;
		float x = AP_F4(pos.m_Vector)[0];
		float y = AP_F4(pos.m_Vector)[1];
		float z = AP_F4(pos.m_Vector)[2];
		float w = AP_F4(pos.m_Vector)[3];
		ICreateVehicle *creator = static_cast<ICreateVehicle *>((IVehicleManager *)vehicleManager);
		eVehicleType vehicleClass = makeSpec->GetVehicleClass();
		bool isBike = vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped;
		if (isBike) {
			MAv4 wheelCentre = makeSpec->GetWheelCentrePosition(eWheelFL, nullptr);
			y = y - (AP_F4(wheelCentre.m_Vector)[1] - makeSpec->m_WheelRadii[2]);
		} else {
			y = y + makeSpec->GetRestHeight(true);
		}
		AP_F4(m_DisplayPosition.m_Vector)[0] = x;
		AP_F4(m_DisplayPosition.m_Vector)[1] = y;
		AP_F4(m_DisplayPosition.m_Vector)[2] = z;
		AP_F4(m_DisplayPosition.m_Vector)[3] = w;
		if (vehicleManager->FreeVehicles() == 0) {
			AIManagerDeleteLeastSignificantVehicle(true);
		}
		vehicleManager->LockMultiCreation(true);
		int retries = 0x20;
		while (true) {
			MAv4 createPos;
			AP_F4(createPos.m_Vector)[0] = x;
			AP_F4(createPos.m_Vector)[1] = y;
			AP_F4(createPos.m_Vector)[2] = z;
			AP_F4(createPos.m_Vector)[3] = w;
			CAutoPtr_IVehicle_int_ created = creator->CreateVehicle(make, createPos, facing, false, false, false);
			m_piDisplayVehicle.m_pPointer = created.m_pPointer;
			retries--;
			if (created.m_pPointer != nullptr || retries == -1) break;
			AIManagerDeleteLeastSignificantVehicle(true);
		}
		vehicleManager->LockMultiCreation(false);
		if (m_piDisplayVehicle.m_pPointer == nullptr) {
			return false;
		}
		sSimpleInstruction_eMsgResetWheels_ resetWheels;
		resetWheels.msgid = eMsgResetWheels;
		m_piDisplayVehicle.m_pPointer->SendVehicleMessage(resetWheels);
		CAutoPtr_IInformOnDeletion_int_ informee;
		informee.m_pPointer = this;
		CAutoPtr_const_IVehicle_int_ displaySubject;
		displaySubject.m_pPointer = m_piDisplayVehicle.m_pPointer;
		if (!vehicleManager->InformOfDeletion(informee, displaySubject, 1)) {
			UnSpawnDisplayVehicle();
			return false;
		}
		m_piDisplayVehicle.m_pPointer->SetPhysicsState(eSuspended);
		uint garageSlot;
		if (!m_bEntryVehicleSelected) {
			garageSlot = FindCarInGarage(make);
		} else {
			garageSlot = m_EntryVehicleSlot;
		}
		bool wrongMake = false;
		tVehicleModelUID slotMake = (tVehicleModelUID)profile->m_vedit.sGarage.vehicles[garageSlot].make_ID;
		if (garageSlot != 0 && slotMake != tVehicleModelUID_Invalid) {
			wrongMake = ((slotMake ^ make) & 0xfff) != tVehicleModelUID_First;
		}
		if (wrongMake) {
			CAutoPtr_const_IVehicleSpecification_int_ displaySpec = m_piDisplayVehicle.m_pPointer->GetSpecification();
			tVehicleModelUID displayType = ((CVehicleSpecification *)displaySpec.m_pPointer)->GetVehicleType();
			garageSlot = GarageSlotFromVehicleID(displayType, true);
			if (garageSlot == 0) {
				return false;
			}
		}
		garage_store__SetCurrentModCar(m_piDisplayVehicle, garageSlot, false);
		if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ modSpec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
			m_TuningLimits.GetAll(modSpec);
		}
		if (m_piDisplayVehicle.m_pPointer->QueryVehicleDeathState() == eVDSBlownUp) {
			MAv4 npos;
			AP_F4(npos.m_Vector)[0] = AP_F4(pos.m_Vector)[0];
			AP_F4(npos.m_Vector)[1] = AP_F4(pos.m_Vector)[1];
			AP_F4(npos.m_Vector)[2] = AP_F4(pos.m_Vector)[2];
			AP_F4(npos.m_Vector)[3] = AP_F4(pos.m_Vector)[3];
			CAutoPtr_const_IVehicleSpecification_int_ displaySpec = m_piDisplayVehicle.m_pPointer->GetSpecification();
			eVehicleType displayClass = ((CVehicleSpecification *)displaySpec.m_pPointer)->GetVehicleClass();
			bool displayIsBike = displayClass == eVehicleType_Bike || displayClass == eVehicleType_RoadBike || displayClass == eVehicleType_Moped;
			displaySpec = m_piDisplayVehicle.m_pPointer->GetSpecification();
			if (displayIsBike) {
				AP_F4(npos.m_Vector)[1] = AP_F4(npos.m_Vector)[1] + ((CVehicleSpecification *)displaySpec.m_pPointer)->m_Bounds[0] * 0.5;
			} else {
				AP_F4(npos.m_Vector)[1] = AP_F4(npos.m_Vector)[1] - ((CVehicleSpecification *)displaySpec.m_pPointer)->m_ChassisBase;
			}
			AP_F4(m_DisplayPosition.m_Vector)[0] = AP_F4(npos.m_Vector)[0];
			AP_F4(m_DisplayPosition.m_Vector)[1] = AP_F4(npos.m_Vector)[1];
			AP_F4(m_DisplayPosition.m_Vector)[2] = AP_F4(npos.m_Vector)[2];
			AP_F4(m_DisplayPosition.m_Vector)[3] = AP_F4(npos.m_Vector)[3];
		}
	} else {
		float displayY = AP_F4(pos.m_Vector)[1];
		m_piDisplayVehicle.m_pPointer = m_piEntryVehicle.m_pPointer;
		CAutoPtr_const_IVehicleSpecification_int_ spec = m_piDisplayVehicle.m_pPointer->GetSpecification();
		eVehicleType vehicleClass = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleClass();
		bool isBike = vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped;
		eVehicleDeathState deathState = m_piDisplayVehicle.m_pPointer->QueryVehicleDeathState();
		spec = m_piDisplayVehicle.m_pPointer->GetSpecification();
		CVehicleSpecification *displaySpec = (CVehicleSpecification *)spec.m_pPointer;
		if (isBike) {
			if (deathState == eVDSBlownUp) {
				displayY = displayY + displaySpec->m_Bounds[0] * 0.5;
			} else {
				MAv4 wheelCentre = displaySpec->GetWheelCentrePosition(eWheelFL, nullptr);
				displayY = displayY - (AP_F4(wheelCentre.m_Vector)[1] - displaySpec->m_WheelRadii[2]);
			}
		} else {
			if (deathState == eVDSBlownUp) {
				displayY = displayY - displaySpec->m_ChassisBase;
			} else {
				displayY = displayY + displaySpec->GetRestHeight(true);
			}
		}
		AP_F4(m_DisplayPosition.m_Vector)[0] = AP_F4(pos.m_Vector)[0];
		AP_F4(m_DisplayPosition.m_Vector)[1] = displayY;
		AP_F4(m_DisplayPosition.m_Vector)[2] = AP_F4(pos.m_Vector)[2];
		AP_F4(m_DisplayPosition.m_Vector)[3] = AP_F4(pos.m_Vector)[3];
		if (_12garage_store_piModVehicle.m_pPointer != m_piEntryVehicle.m_pPointer) {
			garage_store__SetCurrentModCar(m_piEntryVehicle, m_EntryVehicleSlot, false);
		}
		m_piEntryVehicle.m_pPointer->SetLodHint(ELodHint_Whatever);
		DisappearDriverAndPassengers(m_piEntryVehicle, true);
		sSimpleInstruction_eMsgResetPanelRelativeTransforms_ resetPanels;
		resetPanels.msgid = eMsgResetPanelRelativeTransforms;
		m_piEntryVehicle.m_pPointer->SendVehicleMessage(resetPanels);
	}

	CAutoPtr_const_IVehicleSpecification_int_ finalSpec = m_piDisplayVehicle.m_pPointer->GetSpecification();
	m_SelectedVehicle = ((CVehicleSpecification *)finalSpec.m_pPointer)->GetVehicleType();
	m_GarageCam.SetVehicle(m_piDisplayVehicle);
	UpdateDisplayVehicleTransform();
	if (m_piDisplayVehicle.m_pPointer->QueryVehicleDeathState() == eVDSBlownUp) {
		sSimpleInstruction_eMsgDrawVirtualShadowOff_ shadowOff;
		shadowOff.msgid = eMsgDrawVirtualShadowOff;
		m_piDisplayVehicle.m_pPointer->SendVehicleMessage(shadowOff);
	} else {
		sSimpleInstruction_eMsgDrawVirtualShadowOn_ shadowOn;
		shadowOn.msgid = eMsgDrawVirtualShadowOn;
		m_piDisplayVehicle.m_pPointer->SendVehicleMessage(shadowOn);
	}
	return true;
