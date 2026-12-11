	float fEventTime = -3.40282347e+38f;
	if (data != nullptr && eAnimType_Undef < anim && anim < eAnimType_End) {
		AnimLib__Id animID(GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                                   data->m_animDriveType, data->m_weaponAnimType, data->m_animPositionType,
		                                   anim, false));
		if ((uint32)animID != 0) {
			HAnimClip animClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(animID);
			if (animClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
				uint32 numEvents = animClip.GetNumEvents();
				CAnimClipEvent *pEventFound = nullptr;
				uint32 event = 0;
				if (numEvents != 0) {
					do {
						CAnimClipEvent *pEvent = animClip.GetEvent(event);
						event++;
						if (((1 << (pEvent->uiEventCode & 0x1f)) & animEvent) != 0) {
							pEventFound = pEvent;
						}
					} while (event < numEvents && pEventFound == nullptr);
				}
				if (pEventFound != nullptr) {
					fEventTime = pEventFound->m_fTime;
				}
			}
		}
	}
	return fEventTime;
