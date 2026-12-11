	CharacterData *data = this->m_data;
	AnimLib__Id id((uint32)0);
	if (data->m_animDriveType != None) {
		id.m_hashedName = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                                  data->m_animDriveType, data->m_weaponAnimType,
		                                  data->m_animPositionType, anim, false);
	}
	if ((uint32)id == 0) {
		StopFullBodyAnim();
		PlayBindPoseAnim();
	}
	bool needsPlay = true;
	if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		HAnimClip clip = this->m_data->m_fullBodyAnim.GetClip(0);
		if (clip.GetId() == id) {
			needsPlay = false;
			if (this->m_data->m_fullBodyAnim.IsTimeDriven()) {
				this->m_data->m_fullBodyAnim.DisableTimerUpdates();
			}
		}
	}
	if (needsPlay) {
		PlayFullBodyAnim(anim, blendDuration == 0.0f);
		this->m_data->m_fullBodyAnim.DisableTimerUpdates();
		HAnimClip newClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(id);
		if (blendDuration == -1.0f) {
			if (newClip.GetBlendInTime() <= 0.0f) {
				this->m_data->m_fullBodyAnim.SetBlendIn(0.2f);
			}
		} else {
			this->m_data->m_fullBodyAnim.SetBlendIn(blendDuration);
		}
	}
	this->m_data->m_fullBodyAnim.SetInputDrivenClipTime(alpha, 0, blendDuration == 0.0f);
