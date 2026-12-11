	for (int i = 0; i < 20; i++) {
		cDamageSection &dsec = this->m_DSecs[i];
		if (dsec.state != eNormal || dsec.pPhys != nullptr) {
			dsec.Revert(pOwner);
		}
		dsec.state = eNormal;
		dsec.flags = 0;
		dsec.damage[1] = 0.0f;
		dsec.damage[0] = 0.0f;
		dsec.pPhys = nullptr;
		dsec.nocollidetimer = 0.0f;
		dsec.autoclosetimer = 0.0f;
		dsec.Cdamage3 = 0.0f;
		dsec.Cdamage = 0.0f;
		dsec.Bdamage = 0.0f;
		dsec.window.state = (eState__700_30901)0;
		dsec.window.hits = 0;
		dsec.lastdamage = 0.0f;
		if (piSpec.m_pPointer->m_Window[i].haswindow == false) {
			dsec.flags = dsec.flags & 0xfffd;
		} else {
			dsec.flags = 2;
		}
	}
