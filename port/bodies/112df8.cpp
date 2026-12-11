	if (AIManagerSingletonExists) {
		return ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerAICivilianCarManagerAddVehicle(vehicleAutoPtr, civilianJourney, AIVehicleRandomSeed, approximateWheelGroundHeight, useHorn, journeyUpdatesAreRequired);
	}
	return nullptr;
