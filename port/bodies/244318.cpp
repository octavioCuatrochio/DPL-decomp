	if (this->m_data->m_breatheAdditiveAnim.__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		if (this->m_bAdditiveTimerOn == false) {
			if (this->m_fAdditiveTimer == this->m_fAdditiveTimerTarget) {
				AnimLib__Id breatheId = GetIDForAnim(eAnimType_Breathing, false);
				HAnimClip breatheClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(breatheId);
				if (breatheClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
					PlayBreatheAdditiveAnim(eAnimType_Breathing, true, _17InCarStateMachine_s_breatheAdditiveSlot, 1.0f, 0.0f);
				}
				this->m_fAdditiveTimerTarget = -1.0f;
			} else {
				float target = (maRand() / this->m_fSeed) * 3.5f;
				this->m_fAdditiveTimerTarget = target;
				float clamped;
				if (1.5749999f <= target) {
					clamped = (target < 3.9375f) ? target : 3.9375f;
				} else {
					clamped = 3.9375f;
				}
				this->m_fAdditiveTimerTarget = clamped;
				this->m_bAdditiveTimerOn = true;
				this->m_fAdditiveTimer = 0.0f;
			}
		}
	} else if (this->m_data->m_breatheAdditiveAnim.IsFinished()) {
		PlayBreatheAdditiveAnim(eAnimType_Breathing, false, _17InCarStateMachine_s_breatheAdditiveSlot, 1.0f, 0.0f);
	}
