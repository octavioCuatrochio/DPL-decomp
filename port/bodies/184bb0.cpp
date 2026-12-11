	IRenderer *renderer = (IRenderer *)(_7hamster_g_aSingletons[4]);
	float carSpecularIntensity;
	float shinyRoadIntensity;
	renderer->SetMoodPrivate(ERendererMood_EmissiveAmount, &(this->m_currentMood).m_fNightTimeLighting);
	renderer->SetMoodPrivate(ERendererMood_Headlights, &(this->m_currentMood).m_nightTime);
	renderer->SetMoodPrivate(ERendererMood_HeadlightIntensity, &(this->m_currentMood).m_headlightIntensity);
	renderer->SetMoodPrivate(ERendererMood_CarSpecularColour, &(this->m_currentMood).carSpecColour);
	carSpecularIntensity = AP_F4((this->m_currentMood).carSpecColour.m_Vector)[3];
	renderer->SetMoodPrivate(ERendererMood_CarSpecularIntensity, &carSpecularIntensity);
	renderer->SetMoodPrivate(ERendererMood_CarSpecularIntensityAwaySun, &(this->m_currentMood).m_carSpecIntensityAwaySun);
	renderer->SetMoodPrivate(ERendererMood_ShinyRoadTint, &(this->m_currentMood).shinyRoadColour);
	shinyRoadIntensity = AP_F4((this->m_currentMood).shinyRoadColour.m_Vector)[3];
	renderer->SetMoodPrivate(ERendererMood_ShinyRoadIntensity, &shinyRoadIntensity);
	renderer->SetMoodPrivate(ERendererMood_EnableLightGlow, &(this->m_currentMood).m_lightGlow);
	renderer->SetMoodPrivate(ERendererMood_LightGlowIntensity, &(this->m_currentMood).m_lightGlowIntensity);
	renderer->SetMoodPrivate(ERendererMood_TreeRange, &(this->m_currentMood).m_treeRange);
	renderer->SetMoodPrivate(ERendererMood_TreeOffset, &(this->m_currentMood).m_treeOffset);
	renderer->SetMoodPrivate(ERendererMood_TreeColourVariation, &(this->m_currentMood).m_treeColourVariation);
	renderer->SetMoodPrivate(ERendererMood_TreeBrightnessVariation, &(this->m_currentMood).m_treeBrightnessVariation);
	renderer->SetMoodPrivate(ERendererMood_ProjectedHeadlightColour, &(this->m_currentMood).m_v4ProjectedHeadlightColour);
	renderer->SetMoodPrivate(ERendererMood_CarEnvLerpFactor, &(this->m_currentMood).m_fCarEnvironmentLerpFactor);
	renderer->SetMoodPrivate(ERendererMood_TreeWallColour, &(this->m_currentMood).m_treeWallColour);
	float *fadeColour = AP_F4((this->m_currentMood).m_v4DirectionalFadeColour.m_Vector);
	if ((fadeColour[0] - 1.0f != 0.0f) || (fadeColour[1] - 0.0f != 0.0f) ||
	    (fadeColour[2] - 1.0f != 0.0f) || (fadeColour[3] - 1.0f != 0.0f)) {
		renderer->SetMoodPrivate(ERendererMood_DirectionalFadeColour, &(this->m_currentMood).m_v4DirectionalFadeColour);
	}
	((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::SetLightingConfig(LC_AMDIR);
	((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::SetAmbientLight(&(this->m_currentMood).ambientLight);
	((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::SetDirectionalLight(&(this->m_currentMood).dirLight, &(this->m_currentMood).shadow);
	((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::SetFog(&(this->m_currentMood).m_Fog);
	((CSkyManager *)(_7hamster_g_aSingletons[0x77]))->CSkyManager::Draw(piViewport.m_pPointer);
	((CProjectedMeshManager *)(_7hamster_g_aSingletons[0x78]))->CProjectedMeshManager::Draw(piViewport.m_pPointer);
	return;
