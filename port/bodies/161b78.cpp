	MAv4 cameraPosition;
	cameraPosition.m_Vector = m4CameraMatrix.m_Matrix.col[3];
	bool cameraInBox = this->IsCameraInWaterVisibilityBox(this->m_WaterVisibilityBoundingBoxes + 3,
		this->m_m4WaterVisibilityBoundingBoxTransforms[3], this->m_v4WaterVisibilityBoxColours[3], cameraPosition);
	if (!cameraInBox && this->m_pSeaSparkles != nullptr) {
		this->m_pSeaSparkles->m_Sparkles->m_bEmitterIsEmitting = false;
		MAv4 sunVector = ((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->GetSunDirection();
		float sunX = AP_F4(sunVector.m_Vector)[0];
		float sunZ = AP_F4(sunVector.m_Vector)[2];
		float sunW = AP_F4(sunVector.m_Vector)[3];
		float invLength = 1.0f / sqrtf(sunX * sunX + 0.0f + sunZ * sunZ + sunW * sunW);
		float centreX = AP_F4(m4CameraMatrix.m_Matrix.col[3])[0] + sunX * invLength * -30.0f;
		float centreZ = AP_F4(m4CameraMatrix.m_Matrix.col[3])[2] + sunZ * invLength * -30.0f;
		CParticlesEmitter *emitter = this->m_pSeaSparkles->m_Sparkles;
		emitter->m_vEmitterPosition[0].fX = -10.0f + centreX;
		emitter->m_vEmitterPosition[3].fZ = -180.0f + centreZ;
		emitter->m_vEmitterPosition[0].fY = -1.7f;
		emitter->m_vEmitterPosition[0].fZ = centreZ;
		emitter->m_vEmitterPosition[1].fX = 10.0f + centreX;
		emitter->m_vEmitterPosition[1].fY = -1.7f;
		emitter->m_vEmitterPosition[1].fZ = centreZ;
		emitter->m_vEmitterPosition[2].fX = -80.0f + centreX;
		emitter->m_vEmitterPosition[2].fY = -1.7f;
		emitter->m_vEmitterPosition[2].fZ = -180.0f + centreZ;
		emitter->m_vEmitterPosition[3].fX = 80.0f + centreX;
		emitter->m_vEmitterPosition[3].fY = -1.7f;
		this->m_pSeaSparkles->m_Sparkles->m_bEmitterIsEmitting = true;
	}
