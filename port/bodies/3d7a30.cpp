	for (int wheel = 0; wheel < 8; wheel++) {
		this->damagewheel[wheel].bOff = false;
		this->damagewheel[wheel].bShot = false;
		this->damagewheel[wheel].cdamage = 0.0f;
		this->damagewheel[wheel].nocollide = 0.0f;
	}
	this->bTouched = false;
