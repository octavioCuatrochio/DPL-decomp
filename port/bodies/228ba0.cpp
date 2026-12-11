	AnimLib__Id animId(hashCode);
	HAnimClip clip = ((HAnimSystem *)_7hamster_g_aSingletons[0x1a])->GetClip(animId);
	if (clip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
		uint32 slotSet = clip.GetFlags() & 1;
		if (slotSet < 2) {
			int slot = 0;
			if (!startImmediately) {
				for (; slot < 2; slot++) {
					if (eMissionAnimationPlayingState_playing < m_data.m_missionAnimations[slotSet][slot].m_state) {
						break;
					}
				}
			}
			if (1 < slot) {
				return;
			}
			m_data.m_missionAnimations[slotSet][slot].m_state = eMissionAnimationPlayingState_notStarted;
			m_data.m_missionAnimations[slotSet][slot].m_requestedHashCode = hashCode;
			m_data.m_missionAnimations[slotSet][slot].m_requestedStartImmediately = startImmediately;
		}
	}
