	if (!recalculate) {
		return this->m_RestHeight;
	}
	if (this->m_htype == EFactoryType_Bike_Handling) {
		return 0.58f;
	}
	for (int i = 0; i < 8; i++) {
		if (this->m_bWheelIsValid[i] != 0) {
			float compression = this->GetRestSuspensionCompression(true);
			MAv4 centre = this->GetWheelCentrePosition((eWheelIndex)i, nullptr);
			// vsub.xyzw (centre - (0, radius, 0, 0)): only the y lane is read
			float y = AP_F4(centre.m_Vector)[1] - this->m_WheelRadii[i];
			return -compression - y;
		}
	}
	return 1.53f;
