	CharacterData *data = this->m_data;
	AnimLib__Id id((uint32)0);
	if (data->m_animDriveType != None) {
		id.m_hashedName = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                                  data->m_animDriveType, data->m_weaponAnimType,
		                                  data->m_animPositionType, anim, true);
	}
	HAnimControl *animControl = (this->m_data->m_piAnimControl).m_pPointer;
	StopOverlayAnim();
	if ((uint32)id == 0) {
		PlayBindPoseAnim();
		return;
	}
	if (bTerminal) {
		animControl->PlayTerminalAnimation(id, _17InCarStateMachine_s_overlaySlot, fSpeed, fStart);
		this->m_data->m_overlayAnim.__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	} else {
		data = this->m_data;
		HAnimInstance played = animControl->PlayAnimation(id, _17InCarStateMachine_s_overlaySlot, -1.0f);
		data->m_overlayAnim = played;
		if (this->m_data->m_overlayAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			this->m_data->m_overlayAnim.SetPlaybackSpeed(fSpeed);
			this->m_data->m_overlayAnim.SetClipTime(fStart);
		}
	}
	if (this->m_data->m_overlayAnim.IsUnstarted()) {
		this->m_data->m_overlayAnimType = eAnimType_None;
		PlayFullBodyAnim(eAnimType_StandardPose, false);
	} else {
		this->m_data->m_overlayAnimType = anim;
	}
