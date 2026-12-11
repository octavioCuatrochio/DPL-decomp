	CharacterData *data = this->m_data;
	AnimLib__Id id((uint32)0);
	if (data->m_animDriveType != None) {
		uint32 hash = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                              data->m_animDriveType, data->m_weaponAnimType,
		                              data->m_animPositionType, anim, false);
		id.m_hashedName = hash;
	}
	HAnimControl *animControl = (this->m_data->m_piAnimControl).m_pPointer;
	if (animControl != nullptr) {
		StopFullBodyAnim();
		if ((uint32)id == 0) {
			PlayBindPoseAnim();
		} else {
			data = this->m_data;
			float blendIn = bReset ? 0.0f : -1.0f;
			HAnimInstance played = animControl->PlayAnimation(id, _17InCarStateMachine_s_fullSlot, blendIn);
			data->m_fullBodyAnim = played;
			if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
				this->m_data->m_fullBodyAnimType = eAnimType_Undef;
				PlayBindPoseAnim();
			} else {
				this->m_data->m_fullBodyAnimType = anim;
			}
		}
	}
