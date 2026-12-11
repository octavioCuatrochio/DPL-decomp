	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	sCustomCar *customCar = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		customCar = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	float value = 0.0f;
	cVehicleProperties *props = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		props = _12garage_store_piModVehicle.m_pPointer->GetVehicleProperties();
	}
	char *name = szCommand + 9;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	auto clamp01 = [](float f) {
		f = f < 1.0f ? f : 1.0f;
		return 0.0f < f ? f : 0.0f;
	};
	auto isBike = [](eVehicleType vehicleClass) {
		return vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped;
	};

	if (matches(name, "handling")) {
		if (isdisplaymsg) {
			return;
		}
		if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
			float frontFriction = GetModVehiclePerformance(eVProp_Flfriction);
			float rearFriction = GetModVehiclePerformance(eVProp_Rlfriction);
			value = (frontFriction + rearFriction) * BITCAST(float, _12garage_store_pModBaseVO3->m_TweakVals[0x11b].data) * 0.5f;
			value = clamp01(value);
		}
		menuLink->SetFloatValue(value * 100.0f);
		return;
	}
	if (matches(name, "speed")) {
		if (isdisplaymsg) {
			return;
		}
		if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
			if (isBike(((CVehicleSpecification *)spec.m_pPointer)->GetVehicleClass())) {
				MAcubic cubic;
				cubic.a = BITCAST(float, props->m_TweakVals[0x61].data) * -0.0473f;
				cubic.c = BITCAST(float, props->m_TweakVals[0x60].data);
				cubic.d = BITCAST(float, props->m_TweakVals[0x2b].data) * 19.444445f;
				cubic.nroots = -1;
				cubic.b = 0.0f;
				maSolveCubic(&cubic);
				if (cubic.nroots == 1) {
					value = cubic.roots[0] * 0.96f;
				}
			} else {
				float power = BITCAST(float, props->m_TweakVals[0x12].data);
				value = (power + power) / BITCAST(float, props->m_TweakVals[0xd].data);
			}
			value = value * BITCAST(float, _12garage_store_pModBaseVO3->m_TweakVals[0x11c].data) * 0.018487934f;
			value = clamp01(value);
		}
		menuLink->SetFloatValue(value * 100.0f);
		return;
	}
	if (matches(name, "accel")) {
		if (isdisplaymsg) {
			return;
		}
		if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
			float scale;
			float power;
			if (isBike(((CVehicleSpecification *)spec.m_pPointer)->GetVehicleClass())) {
				scale = 0.77309626f;
				power = BITCAST(float, props->m_TweakVals[0x2b].data);
			} else {
				power = BITCAST(float, props->m_TweakVals[0x12].data);
				scale = 2.8888888f;
			}
			value = (power / BITCAST(float, props->m_TweakVals[0].data)) * scale * BITCAST(float, _12garage_store_pModBaseVO3->m_TweakVals[0x11d].data);
			value = clamp01(value);
		}
		menuLink->SetFloatValue(value * 100.0f);
		return;
	}
	int colourIndex = -1;
	if (matches(name, "red")) {
		colourIndex = 0;
	} else if (matches(name, "green")) {
		colourIndex = 1;
	} else if (matches(name, "blue")) {
		colourIndex = 2;
	}
	if (colourIndex != -1) {
		if (isdisplaymsg) {
			return;
		}
		uint8 component = GetCurrentColourComponent(colourIndex);
		int percent = (int)((float)component * 0.3921569f);
		if (percent < 0) {
			percent = 0;
		}
		if (percent > 100) {
			percent = 100;
		}
		menuLink->SetFloatValue((float)percent);
		return;
	}
	if (matches(name, "felony")) {
		if (isdisplaymsg) {
			return;
		}
		if (_12garage_store_piModVehicle.m_pPointer == nullptr || _12garage_store_pModBaseVO3 == nullptr) {
			return;
		}
		CAutoPtr_const_IVehicle_int_ vehicle;
		vehicle.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
		float felony = ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetVehicleFelonyLevel(vehicle, (AIFelonySystemPatrolCarTypeEnum)0);
		menuLink->SetFloatValue(clamp01(felony) * 100.0f);
		return;
	}
	if (matches(name, "damage")) {
		if (isdisplaymsg) {
			return;
		}
		if (_12garage_store_piModVehicle.m_pPointer == nullptr || _12garage_store_pModBaseVO3 == nullptr) {
			return;
		}
		float damage = _12garage_store_piModVehicle.m_pPointer->QueryVehicleDamage(false);
		menuLink->SetFloatValue(clamp01(1.0f - damage) * 100.0f);
		return;
	}
	if (matches(name, "nitro")) {
		if (isdisplaymsg) {
			return;
		}
		if (customCar == nullptr) {
			return;
		}
		float nitroScale = 1.0f;
		if (((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->IsCheatActive(eCheat_DoubleNitro)) {
			nitroScale = 2.0f;
		}
		float nitro = customCar->nitro * (1.0f / (nitroScale * 40.0f));
		menuLink->SetFloatValue(clamp01(nitro) * 100.0f);
		return;
	}
