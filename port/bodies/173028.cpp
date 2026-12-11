	cVehicleProperties temp;
	sCustomCar maxx0r;
	cVehicleProperties *pBase = &((CVehicleSpecification *)piSpec.m_pPointer)->m_HandlingMagicVals;

	temp = *pBase;
	maxx0r.Reset();
	maxx0r.KitParts = 0xffffffff;
	for (uint k = 0; k < 6; k++) {
		maxx0r.tunables[k] = tunable_limits[k][1];
	}
	maxx0r.Apply(&temp, pBase, true);
	for (uint i = 0; i < 5; i++) {
		eVPropID prop = Match(i);
		if (prop == eVPropTerminator) break;
		float tuned = BITCAST(float, temp.m_TweakVals[prop].data);
		float base = BITCAST(float, pBase->m_TweakVals[Match(i)].data);
		this->limits[i] = 0.0f;
		if (1e-05f < ABS(base)) {
			this->limits[i] = tuned / base;
		}
	}
