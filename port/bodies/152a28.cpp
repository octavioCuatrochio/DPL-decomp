	if (pCheckPavementLane == nullptr && eDirectionWith == AIDirectionNumberOf) {
		CAutoPtr_const_GenericPavementWrapper_int_ currentPath = inPedestrian.m_pPointer->m_CPedestrianRoute.getCurrentGenericPath();
		MAreal checkParameterDistance = -1.0f;
		if (currentPath.m_pPointer->m_bDirectionWith) {
			checkParameterDistance = 1.0f;
		}
		if (inPedestrian.m_pPointer->m_CPedestrianRoute.currentRouteSectionBlockage(inPedestrian.m_pPointer->m_rLaneParameter, checkParameterDistance)) {
			// blocked: only arcs may carry on
			if (currentPath.m_pPointer->eRoadSegmentType != WrappedType_Segment) {
				return RouteGrowType_None;
			}
			if (currentPath.m_pPointer->pPavementSegment.m_pPointer->ePavementPieceType != PavementPieceTypeArc) {
				return RouteGrowType_None;
			}
		}
		if (inPedestrian.m_pPointer->m_CPedestrianRoute.hasFurtherSections()) {
			return RouteGrowType_ExistingSection;
		}
	}
	AIExtremityEnum extremity;
	if (pCheckPavementLane == nullptr && eDirectionWith == AIDirectionNumberOf) {
		CAutoPtr_const_GenericPavementWrapper_int_ currentPath = inPedestrian.m_pPointer->m_CPedestrianRoute.getCurrentGenericPath();
		if (currentPath.m_pPointer->eRoadSegmentType == WrappedType_Segment) {
			return RouteGrowType_Lost;
		}
		pCheckPavementLane = currentPath.m_pPointer->pPavementLane.m_pPointer;
		extremity = currentPath.m_pPointer->TravelAlignedSegmentExtremity();
	} else {
		extremity = (AIExtremityEnum)(eDirectionWith == AIDirectionWith);
	}
	auto *continuousExit = pCheckPavementLane->continiousJunctionExitPtr(extremity);
	auto *crossingExit = pCheckPavementLane->crossingJunctionExitPtr(extremity);
	// a crossing can only be used when the pedestrian light says go
	bool crossingAllowed = false;
	if (crossingExit != nullptr) {
		auto *road = pCheckPavementLane->roadPtr();
		if (road != nullptr) {
			auto *light = road->pedestrianTrafficLightPtr(extremity);
			if (light != nullptr) {
				crossingAllowed = light->m_state == Go;
			}
		}
	}
	RouteGrowType result;
	if (continuousExit != nullptr || crossingAllowed) {
		result = RouteGrowType_NewSection_Crossing;
		if (continuousExit != nullptr && (!crossingAllowed || GetRandomBool())) {
			result = RouteGrowType_NewSection;
			crossingExit = continuousExit;
		}
		OUTpNextPavementLane = (AI__Road__PavementLane__Class *)crossingExit->toPavementLanePtr();
		OUTbDirectionWith = crossingExit->toExtremity() == AIExtremityStart;
		return result;
	}
	uint8 connectorCount = pCheckPavementLane->connectorArraySize(extremity);
	result = RouteGrowType_None;
	if (connectorCount != 0) {
		uint32 random = GetRandomUInt32();
		auto connector = pCheckPavementLane->connector(extremity, (unsigned char)((int)random % (int)(char)connectorCount));
		auto *nextLane = connector.ptr();
		if (nextLane != nullptr) {
			OUTpNextPavementLane = (AI__Road__PavementLane__Class *)nextLane;
			OUTbDirectionWith = connector.extremity() == AIExtremityStart;
			result = RouteGrowType_NewSection;
		}
	}
	return result;
