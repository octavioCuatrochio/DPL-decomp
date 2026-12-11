	if (!(this->m_30Hztimer < 0.25f)) {
		return;
	}
	float deb = this->m_SirenState.debounce - 0.13333334f;
	this->m_SirenState.debounce = (0.0f < deb) ? deb : 0.0f;
	cVehicleProperties *props = this->GetVehicleProperties();
	float flash = this->m_LightFlashTimer + BITCAST(float, props->m_TweakVals[0x11e].data) * 0.033333335f;
	this->m_LightFlashTimer = flash;
	if (2.0f <= flash) {
		this->m_LightFlashTimer = 0.0f;
	}
	auto spec = [this]() -> CVehicleSpecification * {
		return (CVehicleSpecification *)this->m_piSpecification.m_pPointer;
	};
	auto parked = [this, &spec]() -> bool {
		return !spec()->VehicleNeverParks() && this->m_bForcePark;
	};
	if (parked()) {
		if (this->CVehicle::QueryVehicleDamageInternal() == 0.0f && this->m_pDSecs == nullptr) {
			return;
		}
	}
	int chassis = this->m_MChassisDPID;
	float chassisDamage = 0.0f;
	if (chassis != -1 && this->m_pDSecs != nullptr) {
		cDamageSection &ds = this->m_pDSecs->m_DSecs[chassis];
		chassisDamage = (ds.damage[0] + ds.damage[1]) * 0.5f;
	}
	bool hasSidelights = spec()->HasSidelights();
	bool reversing = false;
	if (this->m_piHandling.m_pPointer->IsReversing()) {
		reversing = !parked();
	}
	bool braking = false;
	if (this->m_piHandling.m_pPointer->IsBraking()) {
		braking = !parked();
	}
	float rearSpeed = this->m_piHandling.m_pPointer->GetRearWheelSpeed();
	float frontSpeed = this->m_piHandling.m_pPointer->GetFrontWheelSpeed();
	float rearT = 1.0f - BITCAST(float, this->m_pParams->m_TweakVals[0x27].data);
	float frontT = 1.0f - BITCAST(float, this->m_pParams->m_TweakVals[0x26].data);
	bool hasDriver = this->m_piDriver.m_pPointer != nullptr;
	float frontThresh = ((0.049999997f < frontT) ? frontT : 0.049999997f) * 0.2f;
	float rearThresh = ((0.049999997f < rearT) ? rearT : 0.049999997f) * 0.2f;
	if (spec()->VehicleLampsAreHighlyMorphSensitive()) {
		rearThresh = 0.01f;
		frontThresh = 0.01f;
	}
	float c00 = this->m_fCrumple[0][0];
	float c01 = this->m_fCrumple[0][1];
	float c10 = this->m_fCrumple[1][0];
	float c11 = this->m_fCrumple[1][1];
	float frontR = c01 * 0.2f + c00 * 0.8f;
	float rearR = c11 * 0.2f + c10 * 0.8f;
	float frontL = c01 * 0.8f + c00 * 0.2f;
	float rearL = c11 * 0.8f + c10 * 0.2f;
	SNewVehicleHierarchyPart *parts = this->m_pParts;
	sLampState *lamp = this->m_Lamps;
	auto smash = [this](sLampState *l, uint type) {
		if (!l->bBroke) {
			l->SmashIt(this, (ePartSubType)type);
		}
		l->bBroke = true;
	};
	auto nightOn = [&](sLampState *l) {
		if (!l->bExternal && hasDriver) {
			if (!parked()) {
				l->bItsOn = VehicleDayNightCycleStubs__NightLightsDefaultOn();
			}
			else {
				l->bItsOn = false;
			}
		}
	};
	// side lights (0x4e/0x4f); brake lights fall through to this when unlit
	auto sideLights = [&](sLampState *l, SNewVehicleHierarchyPart *p) {
		nightOn(l);
		if (p->m_eSubType == 0x4e && rearThresh <= rearL) {
			smash(l, PST_LSIDELIGHT);
		}
		if (p->m_eSubType == PST_RSIDELIGHT && rearThresh <= rearR) {
			smash(l, PST_RSIDELIGHT);
		}
	};
	sVisitNode *node = this->m_pLampsVL;
	if (node->part == 0xffffffffu) {
		return;
	}
	do {
		if (&this->m_Lamps[20] <= lamp) {
			return;
		}
		SNewVehicleHierarchyPart *p = parts + node->part;
		if (p->m_eType == 8) {
			uint sub = p->m_eSubType;
			switch (sub) {
			case 0xc:
				if (rearThresh <= rearL) {
					smash(lamp, sub);
				}
				break;
			case 0xd:
				if (rearThresh <= rearR) {
					smash(lamp, sub);
				}
				break;
			case 0x46:
				if (frontThresh <= frontL) {
					smash(lamp, sub);
				}
				break;
			case 0x47:
				if (frontThresh <= frontR) {
					smash(lamp, sub);
				}
				break;
			case 0x11: case 0x12: case 0x13: case 0x14: case 0x15:
				if (!lamp->bExternal) {
					if (sub - 0x14 < 2) {
						lamp->bItsOn = 349.06586f <= rearSpeed;
					}
					else {
						lamp->bItsOn = 349.06586f <= frontSpeed;
					}
				}
				break;
			case 0x2e: case 0x2f:
				lamp->alpha = 1.0f;
				if (!lamp->bExternal && hasDriver) {
					lamp->bItsOn = braking;
				}
				if (p->m_eSubType == 0x2e && rearThresh <= rearL) {
					smash(lamp, PST_LBRAKELIGHT);
				}
				if (p->m_eSubType == 0x2f && rearThresh <= rearR) {
					smash(lamp, 0x2f);
				}
				if (!hasSidelights && !(lamp->bItsOn && !lamp->bBroke)) {
					lamp->alpha = 0.75f;
					sideLights(lamp, p);
				}
				break;
			case 0x30: case 0x31:
				if (!lamp->bExternal && hasDriver) {
					lamp->bItsOn = reversing;
				}
				if (p->m_eSubType == 0x30 && rearThresh <= rearL) {
					smash(lamp, 0x30);
				}
				if (p->m_eSubType == 0x31 && rearThresh <= rearR) {
					smash(lamp, 0x31);
				}
				break;
			case 0x32: case 0x33:
				nightOn(lamp);
				if (p->m_eSubType == 0x32 && frontThresh <= frontL) {
					smash(lamp, 0x32);
				}
				if (p->m_eSubType == 0x33 && frontThresh <= frontR) {
					smash(lamp, 0x33);
				}
				if (this->m_piHandling.m_pPointer->BikeGetState() == 2) {
					lamp->bItsOn = false;
				}
				lamp->alpha = VehicleDayNightCycleStubs__DimLightValue();
				break;
			case 0x4e: case 0x4f:
				sideLights(lamp, p);
				break;
			case 0x50: case 0x51: case 0x52: case 0x53:
				if (this->m_SirenState.state != lamp->bItsOn) {
					this->m_SirenState.state = lamp->bItsOn;
					this->m_SirenState.debounce = 1.0f;
				}
				if (!(chassisDamage < 0.6f)) {
					smash(lamp, p->m_eSubType);
				}
				break;
			default:
				break;
			}
		}
		if (parts[node->part].m_eType == 8) {
			lamp = lamp + 1;
		}
		node = node + 1;
	} while (node->part != 0xffffffffu);
