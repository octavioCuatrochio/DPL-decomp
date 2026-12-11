	Wave tempWaves[4];
	const float pi = 3.1415927f;
	const float twoPi = 6.2831855f;

	this->m_nModelNum = 0;
	this->m_fWaveFactor = 3000.0f;
	this->m_fAmplitudeFactor = 0.5f;
	this->m_fSpeedFactor = 0.3f;
	this->m_fScale = 1.0f;
	this->m_fTexScale = 0.1f;
	this->m_fYScale = 1.8f;

	memset(&tempWaves[0], 0, sizeof(Wave));
	float waveFactor = this->m_fWaveFactor;
	float speedFactor = this->m_fSpeedFactor;
	tempWaves[0].dir = 2887;
	tempWaves[0].FA = waveFactor * 0.05113f;
	tempWaves[0].FB = waveFactor * 0.7277f;
	tempWaves[0].size = (this->m_fAmplitudeFactor * 400.0f) / waveFactor;
	tempWaves[0].VA = (speedFactor + speedFactor) * 0.25f;
	tempWaves[0].VB = speedFactor * 15.0f;

	memset(&tempWaves[1], 0, sizeof(Wave));
	waveFactor = this->m_fWaveFactor;
	tempWaves[1].dir = 1722;
	tempWaves[1].FA = waveFactor * 0.07243f;
	tempWaves[1].size = (this->m_fAmplitudeFactor * 320.0f) / waveFactor;
	tempWaves[1].FB = waveFactor * 0.4034f;
	tempWaves[1].VA = this->m_fSpeedFactor * 0.375f;
	tempWaves[1].VB = this->m_fSpeedFactor * 12.5f;

	memset(&tempWaves[2], 0, sizeof(Wave));
	waveFactor = this->m_fWaveFactor;
	tempWaves[2].VB = this->m_fSpeedFactor * 25.0f;
	tempWaves[2].VA = this->m_fSpeedFactor * 1.125f;
	tempWaves[2].FA = waveFactor * 0.709546f;
	tempWaves[2].dir = 3515;
	tempWaves[2].FB = waveFactor * 1.2135f;
	tempWaves[2].size = (this->m_fAmplitudeFactor * 80.0f) / waveFactor;

	memset(&tempWaves[3], 0, sizeof(Wave));
	waveFactor = this->m_fWaveFactor;
	tempWaves[3].size = (this->m_fAmplitudeFactor * 120.0f) / waveFactor;
	tempWaves[3].FA = waveFactor * 0.40345f;
	tempWaves[3].VB = this->m_fSpeedFactor * 32.5f;
	tempWaves[3].dir = 599;
	tempWaves[3].FB = waveFactor * 1.8023f;
	tempWaves[3].VA = this->m_fSpeedFactor * 0.925f;

	for (int i = 0; i < 3; i++) {
		const Wave &source = tempWaves[i];
		WaveData &wave = this->m_waves[i];
		float angle = (float)source.dir;
		float sinAngle = vu0_sin(angle);
		float cosAngle = vu0_cos(angle);
		float difference = source.FA - source.FB;
		float sum = source.FA + source.FB;
		wave.CX = difference * sinAngle;
		wave.CZ = difference * cosAngle;
		wave.DX = sum * sinAngle;
		wave.DZ = sum * cosAngle;
		wave.DT = source.VA + source.VB;
		wave.CT = source.VA - source.VB;
		wave.CX = fmodf(wave.CX + pi, twoPi) - pi;
		wave.CZ = fmodf(wave.CZ + pi, twoPi) - pi;
		wave.DX = fmodf(wave.DX + pi, twoPi) - pi;
		wave.DZ = fmodf(wave.DZ + pi, twoPi) - pi;
		if (wave.CX < -pi) {
			wave.CX = wave.CX + twoPi;
		}
		if (wave.CZ < -pi) {
			wave.CZ = wave.CZ + twoPi;
		}
		if (wave.DX < -pi) {
			wave.DX = wave.DX + twoPi;
		}
		if (wave.DZ < -pi) {
			wave.DZ = wave.DZ + twoPi;
		}
		float cosCX = vu0_cos(wave.CX);
		wave.scaleCX = cosCX + cosCX;
		float cosCZ = vu0_cos(wave.CZ);
		wave.scaleCZ = cosCZ + cosCZ;
		float cosDX = vu0_cos(wave.DX);
		wave.scaleDX = cosDX + cosDX;
		float cosDZ = vu0_cos(wave.DZ);
		wave.scaleDZ = cosDZ + cosDZ;
		wave.halfSize = source.size * 0.5f;
	}

	PI_MATERIAL_HANDLE material;
	material.handle_m = 0x3b000f;
	CreateWaterRTModel(this->m_pRTNearWaterModel, material, 2, 0x1fa);
	this->m_pRTNearWaterModel.m_pPointer->SetDrawInterface(CAutoPtr_IDrawToRuntimeModelModule_int_{this});
	this->m_bUpdateWaterMesh = false;
	material.handle_m = 0x3b0018;
	CreateWaterRTModel(this->m_pRTHorizonGlowModel, material, 1, 4);
	material.handle_m = 0x3b001b;
	CreateWaterRTModel(this->m_pRTSunGlowModel, material, 1, 4);
	material.handle_m = 0x3b0019;
	CreateWaterRTModel(this->m_pRTSemiCircleGlowModel, material, 1, 4);
	this->m_bDrawHorizonGlow = true;
	this->m_StencilClearHandle.handle_m = 0x3b001a;
	this->m_bSpecular = true;
	((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->GetSeaSparklesFX(CAutoPtr_IObjectGetSFX_int_{nullptr}, this->m_pSeaSparkles);

	// Identity transform; the boxes below only differ by their translation.
	auto setIdentity = [](MAm4 &matrix) {
		for (int col = 0; col < 4; col++) {
			float *lanes = AP_F4(matrix.m_Matrix.col[col]);
			for (int lane = 0; lane < 4; lane++) {
				lanes[lane] = (lane == col) ? 1.0f : 0.0f;
			}
		}
	};
	auto setColour = [](MAv4 &colour, float r, float g, float b, float a) {
		AP_SET4(colour.m_Vector, r, g, b, a);
	};

	this->m_WaterVisibilityBoundingBoxes[0] = DebugBox(152.0f, 15.317f, 18.0f);
	setIdentity(this->m_m4WaterVisibilityBoundingBoxTransforms[0]);
	AP_SET4(this->m_m4WaterVisibilityBoundingBoxTransforms[0].m_Matrix.col[3], -300.0f, -2.0f, 144.0f, 1.0f);
	setColour(this->m_v4WaterVisibilityBoxColours[0], 1.0f, 0.0f, 0.0f, 1.0f);

	this->m_WaterVisibilityBoundingBoxes[1] = DebugBox(32.998f, 7.0f, 55.245f);
	setIdentity(this->m_m4WaterVisibilityBoundingBoxTransforms[1]);
	AP_SET4(this->m_m4WaterVisibilityBoundingBoxTransforms[1].m_Matrix.col[3], -352.001f, -3.5f, 1559.0f, 1.0f);
	setColour(this->m_v4WaterVisibilityBoxColours[1], 1.0f, 0.0f, 0.0f, 1.0f);

	this->m_WaterVisibilityBoundingBoxes[2] = DebugBox(1.0f, 1.0f, 1.0f);
	this->m_WaterVisibilityBoundingBoxes[2].SetPoints(32.0f, -10.0f, -1855.0f, 768.0f, 30.0f, -450.0f);
	setIdentity(this->m_m4WaterVisibilityBoundingBoxTransforms[2]);
	setColour(this->m_v4WaterVisibilityBoxColours[2], 1.0f, 0.0f, 0.0f, 1.0f);

	this->m_WaterVisibilityBoundingBoxes[3] = DebugBox(1.0f, 1.0f, 1.0f);
	this->m_WaterVisibilityBoundingBoxes[3].SetPoints(220.0f, -10.0f, -1160.0f, 410.0f, 25.0f, -950.0f);
	setIdentity(this->m_m4WaterVisibilityBoundingBoxTransforms[3]);
	setColour(this->m_v4WaterVisibilityBoxColours[3], 0.0f, 0.0f, 1.0f, 1.0f);
