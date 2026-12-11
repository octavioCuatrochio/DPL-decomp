	this->UpdateMainDebugOptions();
	float seconds = (this->m_lifeTime).seconds + (this->m_lifeTime).tickRate;
	(this->m_lifeTime).ticks = (this->m_lifeTime).ticks + 1;
	(this->m_lifeTime).seconds = seconds;
	int totalMinutes = (int)(seconds * 0.016666668f);
	int minute = totalMinutes % 0x3c;
	(this->m_lifeTime).hour = totalMinutes / 0x3c;
	(this->m_lifeTime).minute = minute;
	if (minute < 0) {
		(this->m_lifeTime).minute = minute + 0x3c;
	}
	int hour = (this->m_lifeTime).hour % 0x18;
	(this->m_lifeTime).hour = hour;
	if (hour < 0) {
		(this->m_lifeTime).hour = hour + 0x18;
	}
	(this->m_lifeTime).day = (this->m_lifeTime).hour / 0x18;
	if (((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_NUM_CHEATCODE_UNLOCKABLE)) {
		(this->m_lifeTime).ticks = 0;
		(this->m_lifeTime).seconds = 9000.0f;
		(this->m_lifeTime).minute = 0x1e;
		(this->m_lifeTime).hour = 2;
		(this->m_lifeTime).day = 0;
	}
	if (this->m_numMoods != 1) {
		uint i = 0;
		do {
			uint next = i + 1;
			uint startTime = this->m_moods[i].m_startTime;
			uint endTime = this->m_moods[i + 1].m_startTime;
			uint currentHour = (this->m_lifeTime).hour;
			if (endTime < startTime) {
				if (currentHour < endTime) {
					currentHour = currentHour + 0x18;
				}
				endTime = endTime + 0x18;
			}
			if ((startTime <= currentHour) && (currentHour < endTime)) {
				blend = (float)(currentHour - startTime);
				float span = (float)(endTime - startTime);
				float currentSeconds = (this->m_lifeTime).seconds;
				CLifeMood *currentMood = &this->m_currentMood;
				blend = blend / span + ((float)(this->m_lifeTime).minute * 0.016666668f) / span +
				        ((currentSeconds - (float)(int)(currentSeconds * 0.016666668f) * 60.0f) * 0.00027777778f) / span;
				currentMood->CLifeMood::BlendMoods(this->m_moods[i], this->m_moods[i + 1], blend);
				strcpy((this->m_currentMood).name, this->m_moods[i].name);
				this->m_blendIntoMood = this->m_moods[i + 1];
				this->UpdateEnvironment();
				((CSkyManager *)(_7hamster_g_aSingletons[0x77]))->CSkyManager::Step(currentMood, this->m_moods[i].m_uiDynamicSkyDomeIndex, this->m_moods[i + 1].m_uiDynamicSkyDomeIndex, blend);
				((CProjectedMeshManager *)(_7hamster_g_aSingletons[0x78]))->CProjectedMeshManager::Step(currentMood);
				return;
			}
			i = next;
		} while (i < this->m_numMoods - 1);
	}
	this->UpdateEnvironment();
	return;
