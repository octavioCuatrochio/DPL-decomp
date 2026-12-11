	tVehicleModelUID buffy[12];
	CIVehicleManager *manager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	uint num = ((CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1])->GetLoadedVehiclesList(buffy, 0xc);
	if (num == 0) {
		return;
	}
	// Age (seconds) of the pending request that would bring in 'model', or 0 if there is none.
	auto requestAge = [&](tVehicleModelUID model) -> float {
		CVehicleManager__tRequestList *list = &manager->m_pI->m_Available;
		uint idx = list->FindIncoming(model);
		return idx == 0xffffffff ? 0.0f : list->list.m_Stack[idx].age;
	};
	CVehicleManager__tRequestList *available = &manager->m_pI->m_Available;
	uint youngest = available->FindYoungestRequest();
	tVehicleModelUID notme = tVehicleModelUID_Invalid;
	if (youngest != 0xffffffff) {
		notme = available->list.m_Stack[youngest].incoming;
	}
	for (uint i = 0; i < num; i++) {
		if (notme == buffy[i]) {
			continue;
		}
		if (manager->CIVehicleManager::IsRequired(buffy[i])) {
			continue;
		}
		if (manager->CIVehicleManager::IsNominated(buffy[i])) {
			continue;
		}
		if (manager->CIVehicleManager::NoInstancesRemaining(buffy[i]) &&
		    nVehicleGameSpoolingStubs__GameHasNoInstancesRemaining(buffy[i])) {
			if (3.0f < requestAge(buffy[i])) {
				SetPushingVehicle(buffy[i]);
				return;
			}
		}
	}
	tVehicleModelUID gamechoice = nVehicleGameSpoolingStubs__GameNominateVehicleToPush(buffy, num, notme);
	bool usegamechoice = false;
	if (gamechoice != tVehicleModelUID_Invalid && notme != gamechoice && m_pushee != gamechoice) {
		if ((gamechoice >> 0xc & 0xf) == 0 ||
		    nVehicleGameSpoolingStubs__GameHasNoInstancesRemaining(gamechoice)) {
			usegamechoice = 3.0f < requestAge(gamechoice);
		}
	}
	if (usegamechoice) {
		SetPushingVehicle(gamechoice);
		return;
	}
	float rnd = manager->CIVehicleManager::GetRandom();
	uint r = (uint)(int)floorf(rnd * (float)num) % num;
	uint rch = r;
	do {
		if (!manager->CIVehicleManager::IsRequired(buffy[r]) && !manager->CIVehicleManager::IsNominated(buffy[r]) &&
		    notme != buffy[r]) {
			// the original tests the age of 'gamechoice' here, not of the candidate
			if (3.0f < requestAge(gamechoice)) {
				SetPushingVehicle(buffy[r]);
				return;
			}
		}
		r = (r + 1) % num;
	} while (r != rch);
	SetPushingVehicle(tVehicleModelUID_Invalid);
