	SNewVehicleHierarchyPart *first = this->m_pNewParts;
	SNewVehicleHierarchyPart *end = first + first->m_nskip;
	SNewVehicleHierarchyPart *cur = first;
	unsigned int lampIndex = 0;
	this->m_HLLS[0] = -1;
	this->m_HLLS[1] = -1;
	this->m_bHasSidelights = false;
	this->m_bHasSirenLights = false;
	while (cur < end) {
		if (lampIndex < 0x14 && cur->m_eType == 8) {
			if (cur->m_eSubType == 0x32) {
				if (this->m_HLLS[0] == -1) {
					this->m_HLLS[0] = (int)lampIndex;
				}
			}
			if (cur->m_eSubType == 0x33) {
				if (this->m_HLLS[1] == -1) {
					this->m_HLLS[1] = (int)lampIndex;
				}
			}
			if ((unsigned int)cur->m_eSubType - 0x4e < 2u) {
				this->m_bHasSidelights = true;
			}
			if ((unsigned int)cur->m_eSubType - 0x50 < 4u) {
				this->m_bHasSirenLights = true;
			}
			if (cur->m_eType == 8) {
				bool canBlur;
				switch (cur->m_eSubType) {
				case 9: case 10: case 0xb: case 0xc: case 0xd: case 0x10:
				case 0x2e: case 0x2f: case 0x30: case 0x31: case 0x32: case 0x33:
				case 0x46: case 0x47: case 0x4e: case 0x4f: case 0x50: case 0x51: case 0x52: case 0x53:
					canBlur = true;
					break;
				default:
					canBlur = false;
					break;
				}
				sLampInfo *lamp = &this->m_LampInfo[lampIndex];
				lamp->canblur = canBlur;
				lamp->info.ispresent = true;
				lamp->info.PID = (int)(cur - this->m_pNewParts);
				lamp->info.pos = this->m_pMarkers[cur->m_MarkerPointRef].m_Pos;
				SNewVehicleHierarchyPart *search = cur;
				if (cur->m_DamagePartRef == -1) {
					// walk back to the nearest preceding part that contains this one and has a damage part
					for (;;) {
						int steps = 0;
						SNewVehicleHierarchyPart *cand = search;
						do {
							if (!(this->m_pNewParts < cand)) {
								break;
							}
							steps++;
							cand--;
						} while (steps >= (int)cand->m_nskip);
						if (cand == search) {
							break;
						}
						search = cand;
						if (cand->m_DamagePartRef != -1) {
							break;
						}
					}
					if (search->m_DamagePartRef != -1) {
						lamp->info.DPID = (int)search->m_DamagePartRef;
					}
				} else {
					lamp->info.DPID = (int)cur->m_DamagePartRef;
				}
				lamp->type = (ePartSubType)cur->m_eSubType;
			}
		}
		unsigned int skip = 1;
		lampIndex += (cur->m_eType == 8) ? 1u : 0u;
		if ((cur->m_ChildTypes & 0x80) == 0) {
			skip = cur->m_nskip;
		}
		cur = cur + skip;
	}
	if (this->m_HLLS[0] == -1) {
		this->m_HLLS[0] = this->m_HLLS[1];
	}
	if (this->m_HLLS[1] == -1) {
		this->m_HLLS[1] = this->m_HLLS[0];
	}
