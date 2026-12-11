	if (AIManagerSingletonExists) {
		return ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerAICivilianCarManagerAddVehicle(vehicleAutoPtr, AIVehicleRandomSeed, useHorn, journeyUpdatesAreRequired, atlas);
	}
	return nullptr;
