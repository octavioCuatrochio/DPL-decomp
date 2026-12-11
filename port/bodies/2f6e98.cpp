	if ((this->flags & 1) == 0) {
		if ((this->flags >> 1 & 1) != 0) {
			phObjectOrientationSet((PHbaseObj *)pObj, (MAq *)&this->orientation);
		}
	} else {
		MAv3 pos3;
		AP_SET4(pos3.m_Vector, AP_F4(this->position.m_Vector)[0] + 0.0f, AP_F4(this->position.m_Vector)[1] + 0.0f, AP_F4(this->position.m_Vector)[2] + 0.0f, 0.0f);
		if ((this->flags >> 1 & 1) == 0) {
			phObjectPositionSet((PHbaseObj *)pObj, &pos3);
		} else {
			phObjectPositionAndOrientationSet((PHbaseObj *)pObj, &pos3, (MAq *)&this->orientation);
		}
	}
	if ((this->flags >> 2 & 1) != 0) {
		MAv3 vel3;
		AP_SET4(vel3.m_Vector, 0.0f + AP_F4(this->velocity.m_Vector)[0], 0.0f + AP_F4(this->velocity.m_Vector)[1], 0.0f + AP_F4(this->velocity.m_Vector)[2], 0.0f);
		phObjectVelocitySet((OBobject *)pObj, &vel3);
	}
	if ((this->flags >> 3 & 1) != 0) {
		MAv3 avel3;
		AP_SET4(avel3.m_Vector, 0.0f + AP_F4(this->avel.m_Vector)[0], 0.0f + AP_F4(this->avel.m_Vector)[1], 0.0f + AP_F4(this->avel.m_Vector)[2], 0.0f);
		phObjectAngularVelocitySet((OBobject *)pObj, &avel3);
	}
