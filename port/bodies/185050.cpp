	static uint32 timeOnOffOptionIndex = 0xffffffff;
	static uint32 timeSettingIndex = 0xffffffff;
	static uint32 timeRateSettingIndex = 0xffffffff;
	static uint32 timeRateOverrideIndex = 0xffffffff;
	CDebugOptions *debugOptions = (CDebugOptions *)(_7hamster_g_aSingletons[0xc0]);
	uint32 numOptions = debugOptions->CDebugOptions::GetNumOptions();
	bool checkTimeOverride = true;
	if (timeOnOffOptionIndex == 0xffffffff) {
		if ((timeRateSettingIndex == 0xffffffff) && (timeSettingIndex == 0xffffffff) && (numOptions != 0)) {
			uint32 option = 0;
			do {
				char *optionName = debugOptions->CDebugOptions::GetOptionName(option);
				if (strcmp(optionName, (char *)"Override Time") == 0) {
					timeOnOffOptionIndex = option;
				}
				if (strcmp(optionName, (char *)"Set Time (hours)") == 0) {
					timeSettingIndex = option;
				}
				if (strcmp(optionName, (char *)"Set Rate Of Time [seconds per hour]") == 0) {
					timeRateSettingIndex = option;
				}
				if (strcmp(optionName, (char *)"Override Rate of Time") == 0) {
					timeRateOverrideIndex = option;
				}
				option = option + 1;
			} while (option < numOptions);
		}
		if (timeOnOffOptionIndex == 0xffffffff) {
			checkTimeOverride = false;
		}
	}
	if (checkTimeOverride && (timeSettingIndex != 0xffffffff) &&
	    (debugOptions->CDebugOptions::GetOptionValueI32(timeOnOffOptionIndex) == 1)) {
		int32 hours = debugOptions->CDebugOptions::GetOptionValueI32(timeSettingIndex);
		(this->m_lifeTime).ticks = 0;
		int totalSeconds = (int)((float)hours * 3600.0f);
		(this->m_lifeTime).seconds = (float)hours * 3600.0f;
		(this->m_lifeTime).day = (uint32)(totalSeconds / 0x15180) % 0x15180;
		(this->m_lifeTime).minute = (totalSeconds / 0x3c) % 0x3c;
		(this->m_lifeTime).hour = (totalSeconds / 0xe10) % 0xe10;
	}
	if ((timeRateSettingIndex != 0xffffffff) && (timeRateOverrideIndex != 0xffffffff) &&
	    (debugOptions->CDebugOptions::GetOptionValueI32(timeRateOverrideIndex) == 1)) {
		int32 secondsPerHour = debugOptions->CDebugOptions::GetOptionValueI32(timeRateSettingIndex);
		(this->m_lifeTime).tickRate = (3600.0f / (float)secondsPerHour) * 0.008333334f;
	}
	return;
