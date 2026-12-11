	void *this_00;
	unsigned __int128 auVar2;
	MAv4 MVar3;
	int i;
	float r;

	auVar2 = (unsigned __int128)0x0;
	if (this->m_data->m_health != 0.0f) {
		if (0 < this->m_additiveTimer) {
			this->m_additiveTimer = this->m_additiveTimer + -1;
		}
		if (this->m_data->m_requestedBeenShot != false) {
			r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
			i = (int)(r * 2.5f);
			if (i == this->m_lastHitAnimIndexPlayed) {
				i = (i + 1) % 2;
			}
			this->m_lastHitAnimIndexPlayed = i;
			r = this->PlayAdditiveAnim(HitAnims[i]);
			this->m_additiveTimer = (int)(r * 30.0f);
			this_00 = _7hamster_g_aSingletons[0x60];
			MVar3 = (this->m_character)->GetPosition();
			((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Shot(MVar3);
		}
	}
	return;
