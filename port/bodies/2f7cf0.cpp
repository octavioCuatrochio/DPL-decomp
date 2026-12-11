	if (this->nocollidetimer != 0.0f) {
		this->nocollidetimer = this->nocollidetimer - frac;
		if (this->nocollidetimer <= 0.0f) {
			this->nocollidetimer = 0.0f;
		}
	}
	if ((ushort)this->state == 3 && this->pPhys != nullptr &&
	    (BITCAST(float, phObjectGetJointPos((OBobject *)this->pPhys)) < -1.1780972f ||
	     1.1780972f < BITCAST(float, phObjectGetJointPos((OBobject *)this->pPhys)))) {
		MAm4 id;
		AP_SET4(id.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(id.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(id.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(id.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		this->DSstatechange(eDetached, pParent, id, true, nullptr, false);
	}
