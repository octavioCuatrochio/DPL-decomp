	if (this->m_overlayMode == eOverlayMode_AimWeapon) {
		return;
	}
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(1, 1.0f);
	ResetOverlayTimer();
	AnimLib__Id low = GetIDForAnim(eAnimType_AimLow, true);
	AnimLib__Id high = GetIDForAnim(eAnimType_AimHigh, true);
	HAnimClip lowClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(low);
	HAnimClip highClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(high);
	if (lowClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
		CharacterData *data = this->m_data;
		HAnimClip lowCopy = lowClip;
		HAnimInstance played = (data->m_piAnimControl).m_pPointer->PlayAnimation(lowCopy, _17InCarStateMachine_s_overlaySlot, -1.0f);
		data->m_overlayAnim = played;
		this->m_data->m_overlayAnim.DisableTimerUpdates();
		MAreal pitch = ((this->m_data->m_cLineOfSight).m_fCurrentLOSPitch - g_fMinAimPitchAngle) /
		               (g_fMaxAimPitchAngle - g_fMinAimPitchAngle);
		MAm4 characterMatrix = this->m_character->GetMatrix();
		MAv4 lineOfSight = this->m_character->GetLineOfSight();
		MAreal time = GetClipTimeFromDirection(characterMatrix, lineOfSight);
		if (time == -256.0f) {
			time = 0.5f;
		}
		if (this->m_data->m_overlayAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			HAnimClip highCopy = highClip;
			this->m_data->m_overlayAnim.AddClip(highCopy);
			float clampedPitch = 0.0f;
			float clampedTime = 0.0f;
			if (0.0f <= pitch) {
				clampedPitch = (pitch < 1.0f) ? pitch : 1.0f;
			}
			if (0.0f <= time) {
				clampedTime = (time < 1.0f) ? time : 1.0f;
			}
			float blend[2];
			blend[1] = 1.0f - clampedPitch;
			blend[0] = 1.0f - blend[1];
			this->m_data->m_overlayAnim.SetNormalisedClipBlends(blend, 2, false, true);
			this->m_data->m_overlayAnim.SetInputDrivenClipTime(clampedTime, 0, true);
			this->m_data->m_overlayAnim.SetInputDrivenClipTime(clampedTime, 1, true);
		}
	}
	this->m_overlayMode = eOverlayMode_AimWeapon;
