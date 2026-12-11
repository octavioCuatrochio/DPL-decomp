	CIVehicleManager *vehicleManager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	// put the player character into a vehicle (or back on foot) with all of its current settings
	auto putCharacterInVehicle = [](CCharacter *character, CAutoPtr_IVehicle_int_ vehicle) {
		MAv4 offset;
		AP_SET4(offset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		ECharacterType characterType = character->GetCharacterType();
		ECharacterRoles role = character->GetRole();
		CAutoPtr_IWeapon_int_ weapon = character->GetWeapon__c();
		MAreal health = character->GetHealth();
		character->Reset(vehicle, offset, characterType, role, EVehicleDoor_FrontLeft, eACond_Default, eAState_Default, weapon, eWeaponAnimType_Undef, health);
	};

	if (m_piDisplayVehicle.m_pPointer == nullptr) {
		IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
		if (player != nullptr) {
			player->SetPlayerPosition(veditGarage__GetGarageOnFootExitPosition(m_Garage));
		}
	}

	MAv4 exitpos;
	if (!_12garage_store_bTTA) {
		if (m_piDisplayVehicle.m_pPointer == nullptr) {
			exitpos = veditGarage__GetGarageOnFootExitPosition(m_Garage);
		} else {
			exitpos = veditGarage__GetGarageExitPosition(m_Garage);
		}
	} else {
		exitpos = m_DisplayPosition;
	}
	float heading = veditGarage__GetGarageExitHeading(m_Garage) * 3.1415927f;

	CVehicleSpecificationManager_Proper *specManager = (CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1];
	if (!specManager->IsVehicleLoaded(m_SelectedVehicle)) {
		return false;
	}

	// move any vehicle blocking the exit out of the way
	CAutoPtr_const_IVehicleSpecification_int_ selectedSpec = specManager->GetVehicleSpecification(m_SelectedVehicle);
	CVehicleSpecification *selectedVehicleSpec = (CVehicleSpecification *)selectedSpec.m_pPointer;
	CAutoPtr_IVehicle_int_ vehicleInTheWay;
	vehicleInTheWay.m_pPointer = nullptr;
	int retries = 9;
	while (vehicleManager->GetNearbyVehicles(exitpos, &vehicleInTheWay, 1, selectedVehicleSpec->m_BoundingRadius * 1.5f) != 0) {
		retries--;
		if (vehicleInTheWay.m_pPointer != nullptr) {
			ParkVehicle(vehicleInTheWay);
		}
		if (retries == -1) {
			break;
		}
	}

	IVehicle *displayVehicle = m_piDisplayVehicle.m_pPointer;
	IVehicle *entryVehicle = m_piEntryVehicle.m_pPointer;
	if (displayVehicle == entryVehicle && entryVehicle != nullptr) {
		// the vehicle the player came in with is the one that leaves
		sReturnJoinedVehicleWithoutCrashingCamera msg;
		msg.ret.m_pPointer = nullptr;
		msg.msgid = eMsgReturnJoinedVehicleWithoutCrashingCamera;
		entryVehicle->SendVehicleMessage(msg);
		if (msg.ret.m_pPointer != nullptr) {
			AP_F4(exitpos.m_Vector)[0] = AP_F4(exitpos.m_Vector)[0] + vu0_sin(heading) * 10.0f;
			AP_F4(exitpos.m_Vector)[1] = AP_F4(exitpos.m_Vector)[1] + 0.0f;
			AP_F4(exitpos.m_Vector)[2] = AP_F4(exitpos.m_Vector)[2] + vu0_cos(heading) * 10.0f;
			AP_F4(exitpos.m_Vector)[3] = AP_F4(exitpos.m_Vector)[3] + 0.0f;
		}
		SpawnDisplayVehicle(m_SelectedVehicle, exitpos, heading);
		IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
		if (player != nullptr) {
			CAutoPtr_CCharacter_int_ character = player->GetCharacter();
			if (character.m_pPointer != nullptr && character.m_pPointer->GetVehicle().m_pPointer != m_piEntryVehicle.m_pPointer) {
				putCharacterInVehicle(character.m_pPointer, m_piEntryVehicle);
			}
		}
		GameCamera::GetInstance()->Step();
		return false;
	}

	// otherwise a fresh copy of the selected vehicle is parked at the exit
	if (displayVehicle != nullptr) {
		UnSpawnDisplayVehicle();
	}
	tVehicleModelUID selected = m_SelectedVehicle;
	if (selected == tVehicleModelUID_Invalid || !specManager->IsVehicleLoaded(selected)) {
		return false;
	}
	CAutoPtr_const_IVehicleSpecification_int_ spec = specManager->GetVehicleSpecification(selected);
	MAreal restHeight = ((CVehicleSpecification *)spec.m_pPointer)->GetRestHeight(true);
	CVehicleSpecification::g_bTankEnable = true;
	AP_F4(exitpos.m_Vector)[1] = AP_F4(exitpos.m_Vector)[1] + restHeight;
	AIVector3FloatClass position;
	position.m_x = AP_F4(exitpos.m_Vector)[0];
	position.m_y = AP_F4(exitpos.m_Vector)[1];
	position.m_z = AP_F4(exitpos.m_Vector)[2];
	AIVector3FloatClass tangentDirectionUnit;
	tangentDirectionUnit.m_x = 0.0f;
	tangentDirectionUnit.m_y = 0.0f;
	tangentDirectionUnit.m_z = 1.0f;
	AIVector3FloatClass normalDirectionUnit;
	normalDirectionUnit.m_x = 1.0f;
	normalDirectionUnit.m_y = 0.0f;
	normalDirectionUnit.m_z = 0.0f;
	AIVector3FloatClass binormalDirectionUnit;
	binormalDirectionUnit.m_x = 0.0f;
	binormalDirectionUnit.m_y = 1.0f;
	binormalDirectionUnit.m_z = 0.0f;
	bool parked = ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerParkedCivilianPingInReal(0, position, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit, spec, CivilianParked, 0, false);
	CVehicleSpecification::g_bTankEnable = false;
	if (!parked) {
		return false;
	}

	CAutoPtr_IVehicle_int_ vehicle;
	vehicle.m_pPointer = nullptr;
	vehicleManager->GetNearbyVehicles(exitpos, &vehicle, 1, 1.0f);
	if (vehicle.m_pPointer == nullptr) {
		return false;
	}
	// face the vehicle along the exit heading
	float halfHeading = heading * 0.5f;
	float sinHalf = vu0_sin(halfHeading);
	MAq orientation;
	AP_SET4(orientation.m_Quaternion, 0.0f * sinHalf, 1.0f * sinHalf, 0.0f * sinHalf, 1.0f * vu0_cos(halfHeading));
	IOverridePhysics__cMaskedSnapshot snap;
	snap.flags = 0;
	snap.SetOrientation(orientation);
	snap.SetPosition(exitpos);
	vehicle.m_pPointer->ApplyPhysicsState(&snap);
	uint garageSlot;
	if (!m_bEntryVehicleSelected) {
		garageSlot = FindCarInGarage(selected);
	} else {
		garageSlot = m_EntryVehicleSlot;
	}
	garage_store__SetCurrentModCar(vehicle, garageSlot, false);
	vehicle.m_pPointer->SetPhysicsState(eDynamic);
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	if (player != nullptr) {
		CAutoPtr_CCharacter_int_ character = player->GetCharacter();
		if (character.m_pPointer != nullptr) {
			bool wasDriving = character.m_pPointer->IsDriving();
			if (wasDriving) {
				character.m_pPointer->ExitVehicleImmediate();
				GameCamera::GetInstance()->Reset(true);
			}
			vehicle.m_pPointer->SetPhysicsPriority(eVehicleControlHighestPlayer);
			vehicle.m_pPointer->SetRenderingPriority(eVehicleControlHighestPlayer);
			putCharacterInVehicle(character.m_pPointer, vehicle);
			if (wasDriving) {
				GameCamera::GetInstance()->Step();
			}
		}
	}
	if (((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->IsCheatActive(eCheat_ArmouredCars) && vehicle.m_pPointer != nullptr) {
		vehicle.m_pPointer->SetIValue(eDamageMultiplier, 0.5f);
	}
	return true;
