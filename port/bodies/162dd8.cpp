	if (this->m_bWaterVisible != false) {
		DrawNearWater(m4CameraMatrix, piViewport);
	}
	DrawSeaSparkles(m4CameraMatrix);
	DrawHorizonGlow(m4CameraMatrix, CAutoPtr_IViewport_Draw_int_{piViewport.m_pPointer});
