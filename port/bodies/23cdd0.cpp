	ResetDoorTimer();
	this->m_bCloseDoorOn = false;
	eAnimType animType = eAnimType_Slump;
	if (this->m_character->ValidWeapon()) {
		animType = eAnimType_DieFlop;
		if (this->m_mode == eMode_HolsterWeapon) {
			animType = eAnimType_Slump;
		}
	}
	AnimLib__Id deathId = GetIDForAnim(animType, false);
	HAnimClip deathClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(deathId);
	(this->m_data->m_animState).m_state = eAState_Dead;
	if (deathClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
		if ((deathClip.GetFlags() & 1) != 0) {
			// an overlay death animation played over the draw-gun pose, backwards
			PlayFullBodyAnim(eAnimType_DrawGun, false);
			if (this->m_data->m_fullBodyAnim.IsPlaying()) {
				this->m_data->m_fullBodyAnim.PlayBackwards();
				this->m_mode = eMode_Death;
			}
			StopAdditiveAnim(_17InCarStateMachine_s_additiveSlot);
			StopAdditiveAnim(_17InCarStateMachine_s_breatheAdditiveSlot);
			this->m_additiveMode[0] = eAdditiveMode_None;
			this->m_additiveMode[1] = eAdditiveMode_None;
			ResetOverlayAnim();
			CharacterData *data = this->m_data;
			HAnimClip clipCopy = deathClip;
			HAnimInstance played = (data->m_piAnimControl).m_pPointer->PlayAnimation(clipCopy, _17InCarStateMachine_s_overlaySlot, -1.0f);
			data->m_overlayAnim = played;
			if (this->m_data->m_overlayAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
				this->m_data->m_overlayAnimType = eAnimType_DieFlop;
				this->m_mode = eMode_Death;
				this->m_overlayMode = eOverlayMode_None;
			} else {
				this->m_overlayMode = eOverlayMode_None;
				if (this->m_mode != eMode_Death) {
					this->m_mode = eMode_Dead;
				}
			}
			return;
		}
		CharacterData *data = this->m_data;
		HAnimClip clipCopy = deathClip;
		HAnimInstance played = (data->m_piAnimControl).m_pPointer->PlayAnimation(clipCopy, 0, -1.0f);
		data->m_fullBodyAnim = played;
		if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			this->m_data->m_fullBodyAnimType = eAnimType_Slump;
			this->m_mode = eMode_Death;
			StopAdditiveAnim(_17InCarStateMachine_s_additiveSlot);
			StopAdditiveAnim(_17InCarStateMachine_s_breatheAdditiveSlot);
			this->m_additiveMode[0] = eAdditiveMode_None;
			this->m_additiveMode[1] = eAdditiveMode_None;
			ResetOverlayAnim();
			this->m_overlayMode = eOverlayMode_None;
			return;
		}
	}
	StopAdditiveAnim(_17InCarStateMachine_s_additiveSlot);
	StopAdditiveAnim(_17InCarStateMachine_s_breatheAdditiveSlot);
	this->m_additiveMode[0] = eAdditiveMode_None;
	this->m_additiveMode[1] = eAdditiveMode_None;
	ResetOverlayAnim();
	this->m_overlayMode = eOverlayMode_None;
	StopFullBodyAnim();
	this->m_character->InvalidateWeapon();
	(this->m_data->m_animState).m_condition = eACond_Frozen;
	this->m_mode = eMode_Dead;
