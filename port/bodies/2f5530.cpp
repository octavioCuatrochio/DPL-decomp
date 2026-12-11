	static const int colourlist[8] = {142, 143, 144, 145, 146, 147, 148, 149};
	uint colourIdx = colour & 7;
	if (this->m_pChav == nullptr) {
		uint rgba = this->m_pParams->m_TweakVals[colourlist[colourIdx]].data;
		AP_F4(this->m_Tint.m_Vector)[0] = (float)(rgba >> 0x18) * 0.003921569f;
		AP_F4(this->m_Tint.m_Vector)[1] = (float)((rgba & 0xff0000) >> 0x10) * 0.003921569f;
		AP_F4(this->m_Tint.m_Vector)[2] = (float)((rgba & 0xff00) >> 8) * 0.003921569f;
		AP_F4(this->m_Tint.m_Vector)[3] = (float)(rgba & 0xff) * 0.003921569f;
	}
	this->m_TintIdx = (int8)colourIdx;
	uint numPanelOptions = this->m_piSpecification.m_pPointer->m_NumPanelOptions;
	if (numPanelOptions < 2) {
		this->m_variant = (int8)(colour & 1);
	} else {
		this->m_variant = (int8)((int)colourIdx % (int)numPanelOptions);
	}
	if (this->m_pDSecs != nullptr) {
		int variant = (int)this->m_variant;
		for (uint i = 0; i < (uint)this->m_NumDS; i++) {
			if ((this->m_pParts[this->m_pDPLUT[i]].m_PartFlags & 0x2000000) != 0) {
				cDamageSection &dsec = this->m_pDSecs->m_DSecs[i];
				if (variant == 0) {
					dsec.flags = dsec.flags & 0xffdf;
				} else {
					dsec.flags = dsec.flags | 0x20;
				}
				variant = variant - 1;
			}
		}
	}
