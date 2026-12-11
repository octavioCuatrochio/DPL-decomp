	for (int count = (int)currentPart.m_nskip - 1, child = 1; count > 0; count--, child++) {
		int16 damagePartRef = (&currentPart)[child].m_DamagePartRef;
		if ((long)damagePartRef != -1 && (long)damagePartRef < (long)this->m_NumDS) {
			cDamageSection *tpDSec = this->m_pDSecs->m_DSecs + damagePartRef;
			ushort dsState = (ushort)tpDSec->state;
			if (1 < dsState && dsState < 4) {
				tpDSec->DSstatechange(eDetached, this, currenttransform, false, nullptr, nofragments);
			}
		}
	}
