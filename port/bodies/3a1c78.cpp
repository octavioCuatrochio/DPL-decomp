	Life__Actor__Path__Class *path = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Medium)) Life__Actor__Path__Class;
	AP_SET4(path->m_startPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	path->m_UID = 0;
	path->m_AISplineLineArraySize = 0;
	for (int i = 0; i < 31; i++) {
		AI__Spline__LineClass &line = path->m_AISplineLineArray[i];
		line.m_orientationX = 0.0f;
		line.m_orientationY = 0.0f;
		line.m_orientationZ = 0.0f;
		line.m_orientationW = 1.0f;
		line.m_length = 0.0f;
	}
	path->m_length = 0.0f;
	path->m_reciprocalLength = 0.0f;
	return path;
