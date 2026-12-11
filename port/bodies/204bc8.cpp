	CSFXServer *server = this->m_pI;
	float level = intensity;
	server->m_pHeadLights->SetHeadlightsIntensity(intensity);
	server->m_pNewHeadLights->SetHeadlightsIntensity(level);
