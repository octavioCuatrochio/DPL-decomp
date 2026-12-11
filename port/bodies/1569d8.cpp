	// register a shot at each side of the explosion
	float x = AP_F4(position.m_Vector)[0];
	float y = AP_F4(position.m_Vector)[1];
	float z = AP_F4(position.m_Vector)[2];
	MAv4 fromPosition;
	AP_SET4(fromPosition.m_Vector, x + 25.0f, y, z, 1.0f);
	RegisterShotFired(fromPosition);
	AP_SET4(fromPosition.m_Vector, x - 25.0f, y, z, 1.0f);
	RegisterShotFired(fromPosition);
	AP_SET4(fromPosition.m_Vector, x, y, z + 25.0f, 1.0f);
	RegisterShotFired(fromPosition);
	AP_SET4(fromPosition.m_Vector, x, y, z - 25.0f, 1.0f);
	RegisterShotFired(fromPosition);
	AP_SET4(fromPosition.m_Vector, x, y, z, 1.0f);
	RegisterShotFired(fromPosition);
