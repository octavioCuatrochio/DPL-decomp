	if (AIManagerSingletonExists) {
		return ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerAICivilianCarManagerAddVehicle(vehicleAutoPtr, roadNormalLane, AILaneExitAIExtremity, AIVehicleRandomSeed, approximateWheelGroundHeight, useHorn);
	}
	return nullptr;
