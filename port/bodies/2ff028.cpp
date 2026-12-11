	// Hand-written from the asm (0x2ff028).
	bool lit = VehicleDayNightCycleStubs__LitInstancesRequired();
	if (lit) {
		Illumination lighting;
		MAv4 where;
		where.m_Vector = m4w.m_Matrix.col[3];
		((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->Illuminate(where, lighting);
		conf = (ELightingConfig)1;   // LC_AMDIR2
		ambient = lighting.m_ambient_colour;
		lite.vColour = lighting.m_directional_colour;
		lite.vDir = lighting.m_direction;
	}
	return lit;
