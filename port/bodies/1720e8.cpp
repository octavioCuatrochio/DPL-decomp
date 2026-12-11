	// Forwards every attractor found to the collector (attractor::AccessorObject<AlwaysTrue>).
	struct AlwaysTrueAccessor : public AccessorObjectBase {
		ICollector &m_collector;
		explicit AlwaysTrueAccessor(ICollector &collector) : m_collector(collector) {}
		void AddResult(attractor__Base &attractor, float distSq) override { m_collector.AddResult(attractor, distSq); }
	};
	bool typesToConsiderArray[4];
	SAttractorParkedVehicle *parkingspaces[16];
	Search search;
	attractor__ArrayInserterNearest_SAttractorParkedVehicle_ attractorInserter;
	MAm4 ori;
	MAv4 nearbyPos;
	CAutoPtr_IVehicle_int_ nearbyVehicle;
	IOverridePhysics__cMaskedSnapshot snap;

	memset(typesToConsiderArray, 0, 4);
	typesToConsiderArray[2] = true;
	search.m_type = EAttractorType_None;
	AP_SET4(search.m_where.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	search.m_radius = 0.0f;
	search.m_search_static_structures = false;
	search.m_search_runtime_structures = false;
	MAv4 position = (piVehicle.m_pPointer)->GetPosition();
	attractorInserter.m_array = parkingspaces;
	AlwaysTrueAccessor accessor(attractorInserter);
	AP_COPY4(search.m_where.m_Vector, position.m_Vector);
	search.m_radius = 75.0f;
	search.m_search_static_structures = true;
	attractorInserter.m_max_elements = 0x10;
	search.m_type = EAttractorType_ParkedVehicle;
	attractorInserter.m_is_sorted = false;
	attractorInserter.m_num_elements = 0;
	AP_COPY4(attractorInserter.m_pred.m_search_centre.m_Vector, search.m_where.m_Vector);
	((AttractorManager *)(_7hamster_g_aSingletons[0x30]))->FindAttractors(search, accessor);
	if (attractorInserter.m_num_elements == 0) {
		return;
	}
	for (uint i = 0; i < attractorInserter.m_num_elements; i++) {
		SAttractorParkedVehicle *space = parkingspaces[i];
		uint attempts = 0;
		bool spaceFree;
		// clear whatever vehicle is parked on the space (at most twice)
		while (true) {
			CIVehicleManager *vehicleManager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
			MAv4 spacePos = space->m_base.GetPosition();
			AP_SET4(nearbyPos.m_Vector, AP_F4(spacePos.m_Vector)[0] + 0.0f, AP_F4(spacePos.m_Vector)[1] + 1.0f,
			        AP_F4(spacePos.m_Vector)[2] + 0.0f, AP_F4(spacePos.m_Vector)[3] + 0.0f);
			unsigned int found = vehicleManager->GetNearbyVehicles(nearbyPos, &nearbyVehicle, 1, 1.5f);
			spaceFree = attempts < 2;
			if (found == 0) break;
			attempts++;
			spaceFree = attempts < 2;
			if (!spaceFree) break;
			D4SafeDeleteSomebodyElsesVehicle(nearbyVehicle);
		}
		if (!spaceFree) continue;
		// clear AI vehicles on the space, give up on the space if it stays occupied
		uint occupied = 0;
		float speed = 0.0f;
		while (true) {
			MovingObjectManagerClass *movingObjects = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
			MAv4 spacePos = space->m_base.GetPosition();
			MAv4 spaceDir = space->m_direction.GetDirection();
			bool isOccupied = movingObjects->locationOccupied(spacePos, spaceDir, speed, 1.0f, 1.0f, speed, typesToConsiderArray);
			if (!isOccupied) break;
			occupied++;
			if (occupied > 1) break;
			AIVehicleAutoPtrClass dummy = (AIVehicleAutoPtrClass)nullptr;
			spacePos = space->m_base.GetPosition();
			AIVector3FloatClass where;
			where.m_x = AP_F4(spacePos.m_Vector)[0];
			where.m_y = AP_F4(spacePos.m_Vector)[1];
			where.m_z = AP_F4(spacePos.m_Vector)[2];
			unsigned int numFound = AIManagerAIVehiclesInCylinder(where, 1.0f, 1.0f, &dummy, 1);
			if (numFound != 0 && dummy != (AIVehicleAutoPtrClass)nullptr) {
				AI__Manager__vehicleDelete(dummy);
			}
		}
		if (occupied >= 2) continue;

		snap.flags = 0;
		float zero = 0.0f;
		float fVar14 = zero;
		float fVar13 = zero;
		float fVar10 = zero;
		MAv4 spacePos = space->m_base.GetPosition();
		CAutoPtr_const_IVehicleSpecification_int_ spec = (piVehicle.m_pPointer)->GetSpecification();
		MAreal restHeight = ((CVehicleSpecification *)spec.m_pPointer)->GetRestHeight(true);
		MAv4 vin;
		AP_SET4(vin.m_Vector, AP_F4(spacePos.m_Vector)[0] + fVar10, AP_F4(spacePos.m_Vector)[1] + restHeight,
		        AP_F4(spacePos.m_Vector)[2] + fVar14, AP_F4(spacePos.m_Vector)[3] + fVar13);
		snap.SetPosition(vin);
		// orientation: forward = parking direction, up = world Y
		AP_SET4(ori.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		AP_SET4(ori.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(ori.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(ori.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		MAv4 spaceDir = space->m_direction.GetDirection();
		AP_COPY4(ori.m_Matrix.col[2], spaceDir.m_Vector);
		float *fwd = AP_F4(ori.m_Matrix.col[2]);
		AP_SET4(ori.m_Matrix.col[1], fVar10, 1.0f, fVar14, fVar13);
		fVar13 = fwd[2] * 1.0f - fwd[1] * fVar14;
		fVar14 = fVar14 * fwd[0] - fwd[2] * fVar10;
		fVar10 = fVar10 * fwd[1] - fwd[0] * 1.0f;
		AP_SET4(ori.m_Matrix.col[0], fVar13, fVar14, fVar10, 0.0f);
		float rightX = fwd[1] * fVar10 - fVar14 * fwd[2];
		float rightY = fwd[2] * fVar13 - fVar10 * fwd[0];
		float rightZ = fwd[0] * fVar14 - fVar13 * fwd[1];
		AP_SET4(ori.m_Matrix.col[1], rightX, rightY, rightZ, 0.0f);
		MAq qin = MAq::construct(ori);
		snap.SetOrientation(qin);
		(piVehicle.m_pPointer)->ApplyPhysicsState(&snap);
		(piVehicle.m_pPointer)->SetLodHint(ELodHint_Whatever);
		return;
	}
