	MAreal duration = 0.0f;
	CharacterData *data = this->m_data;
	AnimLib__Id id((uint32)0);
	if (data->m_animDriveType != None) {
		id.m_hashedName = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                                  data->m_animDriveType, data->m_weaponAnimType,
		                                  data->m_animPositionType, anim, true);
	}
	HAnimControl *animControl = (this->m_data->m_piAnimControl).m_pPointer;
	if (animControl == nullptr) {
		return 0.0f;
	}
	StopAdditiveAnim(_17InCarStateMachine_s_additiveSlot);
	if ((uint32)id != 0) {
		if (bTerminal) {
			animControl->PlayTerminalAnimation(id, additiveSlot, fSpeed, fStart);
			this->m_data->m_additiveAnim.__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		} else {
			data = this->m_data;
			HAnimInstance played = animControl->PlayAnimation(id, additiveSlot, -1.0f);
			data->m_additiveAnim = played;
			if (this->m_data->m_additiveAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
				this->m_data->m_additiveAnim.SetPlaybackSpeed(fSpeed);
				this->m_data->m_additiveAnim.SetClipTime(fStart);
			}
		}
		HAnimClip clip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(id);
		if (clip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
			duration = clip.GetDuration();
			this->m_data->m_additiveAnimType = anim;
		} else {
			duration = 0.0f;
			this->m_data->m_additiveAnimType = eAnimType_Undef;
		}
	}
	return duration;
