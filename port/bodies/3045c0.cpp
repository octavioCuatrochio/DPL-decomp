	for (unsigned int i = 0; i < this->m_pHeader->m_uiNumParts; i++) {
		SNewVehicleHierarchyPart *part = this->m_pNewParts + i;
		if ((unsigned int)part->m_eType == (unsigned int)ptype && (unsigned int)stype == (unsigned int)part->m_eSubType
			&& part->m_MarkerPointRef != -1) {
			const MAv4 &pos = this->m_pMarkers[part->m_MarkerPointRef].m_Pos;
			float x = AP_F4(pos.m_Vector)[0];
			float y = AP_F4(pos.m_Vector)[1];
			float z = AP_F4(pos.m_Vector)[2];
			float w = AP_F4(pos.m_Vector)[3];
			AP_F4(out.m_Vector)[0] = x;
			AP_F4(out.m_Vector)[1] = y;
			AP_F4(out.m_Vector)[2] = z;
			AP_F4(out.m_Vector)[3] = w;
			// vmul.w vf1, vf0, vf0: vf0 = (0,0,0,1), so only w changes: 1.0 * 1.0
			AP_F4(out.m_Vector)[3] = 1.0f;
			return;
		}
	}
