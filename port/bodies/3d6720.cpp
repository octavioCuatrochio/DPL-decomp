	SNewVehicleHierarchyPart *parts = this->m_pParts;
	sLampState *lamp = this->m_Lamps;
	for (sVisitNode *node = this->m_pLampsVL; node->part != 0xffffffff; node++) {
		if (lamp >= &this->m_Lamps[20]) {
			return;
		}
		SNewVehicleHierarchyPart *part = parts + node->part;
		if (part->m_eType == 8 && (int)type == (int)(ushort)part->m_eSubType) {
			lamp->bItsOn = onoff;
			if (onoff || over) {
				lamp->bExternal = true;
			} else {
				lamp->bExternal = false;
			}
		}
		if (parts[node->part].m_eType == 8) {
			lamp = lamp + 1;
		}
	}
