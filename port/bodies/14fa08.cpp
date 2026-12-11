	pPreviousTargetedPedestrian.m_pPointer = nullptr;
	m_randomNumberGenerator.m_index = 0;
	// seeded from the CPU cycle counter (the PS2 code reads COP0 Count)
	int32 count = (int32)__builtin_readcyclecounter();
	uint32 seed = (uint32)(int32)((float)count * 3.390842e-09f * 34521.0f) | 1;
	for (int i = 0; i < 17; i++) {
		m_randomNumberGenerator.m_state[i] = (int)seed;
		seed = seed * 0x1e0f3 + 0x23ec4e;
	}
	for (int i = 0; i < 20; i++) {
		m_randomNumberGenerator.asInt32();
	}
	m_tannerOnlyOverrideOn = false;
	m_tannerOptionIndex = -1;
	SetPedestrianDensity(1.0f);
	m_bPopulateStreets = true;
	ui8InCarOnFoot = ' ';
	m_ui8DesiredPedestrianNumber = ' ';
