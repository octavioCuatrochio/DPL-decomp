	float fade = 1.0f;
	float startDecomposeTime = m_data.m_startDecomposeTime;
	if (-1.0f < startDecomposeTime) {
		float elapsed = (float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - startDecomposeTime;
		fade = 1.0f - (elapsed + elapsed);
		if (fade < 1e-05f) {
			fade = 0.0f;
		}
		if (0.99999f < fade) {
			fade = 1.0f;
		}
	}
	return fade;
