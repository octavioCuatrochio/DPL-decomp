	if (2 < (ushort)pDSec->state) {
		SNewVehicleHierarchyPart *child = &currentPart;
		for (uint remaining = (uint)(ushort)currentPart.m_nskip - 1; (int)remaining > 0; remaining--) {
			child = child + 1;
			if (child->m_eType == 8) {
				sVisitNode *node = this->m_pLampsVL;
				sLampState *lamp = this->m_Lamps;
				while (node->part != 0xffffffff) {
					if (this->m_pParts + node->part == child) {
						break;
					}
					if (this->m_pParts[node->part].m_eType == 8) {
						lamp = lamp + 1;
					}
					node = node + 1;
				}
				if (lamp->bBroke == false) {
					lamp->sLampState::SmashIt(this, (ePartSubType)(ushort)child->m_eSubType);
				}
				lamp->bBroke = true;
			}
			long damagePartRef = (long)(short)child->m_DamagePartRef;
			if (damagePartRef != -1 && damagePartRef < this->m_NumDS && 3 < (ushort)pDSec->state) {
				cDamageSection *tpDSec = this->m_pDSecs->m_DSecs + (short)child->m_DamagePartRef;
				tpDSec->DSstatechange(eDetached, this, currenttransform, false, nullptr, nofragments);
			}
		}
	}
