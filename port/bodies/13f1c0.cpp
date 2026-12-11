	struct MAv4 *cityPositions[3] = {_Q42AI4Game2GP9NewJersey_positionArray, _Q42AI4Game2GP9Manhattan_positionArray, _Q42AI4Game2GP8Brooklyn_positionArray};
	struct AI__Road__Class **cityRoads[3] = {_Q42AI4Game2GP9NewJersey_roadPtrArray, _Q42AI4Game2GP9Manhattan_roadPtrArray, _Q42AI4Game2GP8Brooklyn_roadPtrArray};
	static const unsigned int cityPositionCount[3] = {0x24, 0x2d, 0x28};
	for (int city = 0; city < 3; city++) {
		for (unsigned int positionIndex = 0; positionIndex < cityPositionCount[city]; positionIndex++) {
			float closestRoadParameter = 0.0f;
			float closestRoadDistanceSquared = 0.0f;
			MAv4 closestRoadPosition;
			AP_SET4(closestRoadPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
			cityRoads[city][positionIndex] = atlas.AI__Atlas__Class::closestRoadPtr(cityPositions[city][positionIndex], closestRoadParameter, closestRoadDistanceSquared, closestRoadPosition, true, true);
		}
	}
	_Q32AI4Game2GP_initialised = true;
	return;
