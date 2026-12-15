// STATUS: PORTED untested: 0x184800 Step 0x184bb0 Draw 0x184ec8 UpdateEnvironment (PS2 crashes on random input; reviewed)
// note (retest 2026-12-14, classified): ParseMoodSequenceFile 0x184408 1/200 = random parser m_buffer pointer outside every test object (null natively: immediate EOF), as TextFileParser.cpp
// bucket: manual   PS2 file: Projects/Driver4/Life/LifeEnvironment.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeEnvironment.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1841e0 CLifeEnvironment::Initialise
void CLifeEnvironment::Initialise(char *moodFilename) {
	memcpy(this->m_MusicFilename, "MUSIC\\MUSIC.XA", 15);
	(this->m_lifeTime).hour = 0;
	(this->m_lifeTime).minute = 0;
	(this->m_lifeTime).seconds = 0.0f;
	(this->m_lifeTime).ticks = 0;
	(this->m_lifeTime).startMinute = 0;
	(this->m_lifeTime).day = 1;
	(this->m_lifeTime).tickRate = 4.0f;
	(this->m_lifeTime).startHour = 0xd;
	this->SetLifeTime(46800.0f);
	this->m_OneSizeFitsAllKerbHeight = 0.18f;
	for (int i = 0; i < 3; i++) {
		float level = (i == 2) ? 1.0f : 0.5f;
		AP_F4(this->m_HeadlightColour[i].m_Vector)[0] = level;
		AP_F4(this->m_HeadlightColour[i].m_Vector)[1] = level;
		AP_F4(this->m_HeadlightColour[i].m_Vector)[2] = level;
		AP_F4(this->m_HeadlightColour[i].m_Vector)[3] = 1.0f;
	}
	AP_F4((this->m_StreetlightColour).m_Vector)[0] = 1.0f;
	AP_F4((this->m_StreetlightColour).m_Vector)[1] = 0.9f;
	AP_F4((this->m_StreetlightColour).m_Vector)[2] = 0.7f;
	AP_F4((this->m_StreetlightColour).m_Vector)[3] = 1.0f;
	AP_F4((this->m_GreenStreetlightColour).m_Vector)[0] = 0.8f;
	AP_F4((this->m_GreenStreetlightColour).m_Vector)[1] = 1.0f;
	AP_F4((this->m_GreenStreetlightColour).m_Vector)[2] = 0.6f;
	AP_F4((this->m_GreenStreetlightColour).m_Vector)[3] = 1.0f;
	this->m_numMoods = 0;
	this->m_StreetLights = 0;
	this->m_HeadLights = 0;
	this->m_Rain = 0;
	char *moodText = (char *)((IInitialisationData *)(_7hamster_g_aSingletons[0x4e]))->GetMood();
	this->m_pBuffer = ((CTextFileParser *)(&this->m_fileParser))->CTextFileParser::OpenFile(moodText);
	((CTaskManager *)(_7hamster_g_aSingletons[9]))->AddTask(CAutoPtr_ITask_int_{this});
	this->m_currentMood = this->m_moods[0];
	float dirX = AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[0];
	float dirY = AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[1];
	float dirZ = AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[2];
	float shadowX = AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[0];
	float shadowY = AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[1];
	float shadowZ = AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[2];
	float shadowW = AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[3];
	float shadowScale = vu0_rsqrt(1.0f, shadowX * shadowX + shadowY * shadowY + shadowZ * shadowZ);
	float dirScale = vu0_rsqrt(1.0f, dirX * dirX + dirY * dirY + dirZ * dirZ);
	float dirW = AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[3] * dirScale;
	AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[0] = shadowX * shadowScale;
	AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[1] = shadowY * shadowScale;
	AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[2] = shadowZ * shadowScale;
	AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[3] = shadowW * shadowScale;
	AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[0] = dirX * dirScale;
	AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[1] = dirY * dirScale;
	AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[2] = dirZ * dirScale;
	AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[3] = dirW;
	AP_F4((this->m_currentMood).sunDirection.m_Vector)[0] = dirX * dirScale;
	AP_F4((this->m_currentMood).sunDirection.m_Vector)[1] = dirY * dirScale;
	AP_F4((this->m_currentMood).sunDirection.m_Vector)[2] = dirZ * dirScale;
	AP_F4((this->m_currentMood).sunDirection.m_Vector)[3] = dirW;
}

// 0x184408 CLifeEnvironment::ParseMoodSequenceFile
bool CLifeEnvironment::ParseMoodSequenceFile() {
	char moodName[128];
	char moodFlag[128];
	uint moodStart;
	struct SDataRequest dataRequests[4];
	char Token[32];
	MAreal startTime;
	static char *moodTitles[10] = {
		(char *)"Day beginning", (char *)"Day Early", (char *)"Day", (char *)"Late Day", (char *)"End Day",
		(char *)"Night Beginning", (char *)"Night Early", (char *)"Night", (char *)"Night Late", (char *)"Night End"
	};
	uint moodCount = 0;
	dataRequests[0].nameTag = (char *)"MOOD";
	dataRequests[0].dataType = EDT_STRING;
	dataRequests[0].dataAddress = moodName;
	dataRequests[1].nameTag = (char *)"START";
	dataRequests[1].dataType = EDT_UINT;
	dataRequests[1].dataAddress = &moodStart;
	dataRequests[2].nameTag = (char *)"FLAG";
	dataRequests[2].dataType = EDT_UINT;
	dataRequests[2].dataAddress = moodFlag;
	dataRequests[3].nameTag = (char *)"ENDMOOD";
	dataRequests[3].dataType = EDT_NONE;
	dataRequests[3].dataAddress = nullptr;
	this->m_InitialRateofTime = 60.0f;
	((CTextFileParser *)(&this->m_fileParser))->CTextFileParser::SkipWhiteSpace(this->m_pBuffer);
	while (true) {
		char *&file = this->m_pBuffer;
		CTextFileParser *parser = &this->m_fileParser;
		if (parser->CTextFileParser::GetCharCode(file) == CC_EOF) break;
		bool found = false;
		parser->CTextFileParser::ScanWord(Token, file, 0x20);
		if (strcasecmp((char *)"TIME", Token) == 0) {
			parser->CTextFileParser::ScanFloat(&startTime, file);
			(this->m_lifeTime).startHour = (int)(startTime);
			this->SetLifeTime(startTime * 3600.0f);
		} else if (strcasecmp((char *)"RATE", Token) == 0) {
			parser->CTextFileParser::ScanFloat(&this->m_InitialRateofTime, file);
		} else {
			uint r = 0;
			do {
				if (strcasecmp(dataRequests[r].nameTag, Token) == 0) {
					switch (dataRequests[r].dataType) {
					case EDT_NONE:
						this->m_moods[moodCount].CLifeMood::LoadMood(moodName);
						this->m_moods[moodCount].m_startTime = moodStart;
						strcpy(this->m_moods[moodCount].name, moodTitles[moodCount]);
						moodCount = moodCount + 1;
						break;
					case EDT_STRING:
						found = true;
						parser->CTextFileParser::ScanString((char *)dataRequests[r].dataAddress, file, 0x80);
						break;
					case EDT_UINT:
						found = true;
						parser->CTextFileParser::ScanUINT((uint *)dataRequests[r].dataAddress, file);
						break;
					case EDT_FLOAT:
						found = true;
						parser->CTextFileParser::ScanFloat((float *)dataRequests[r].dataAddress, file);
						break;
					case EDT_MAV4:
						found = true;
						parser->CTextFileParser::ScanMAv4((MAv4 *)dataRequests[r].dataAddress, file);
					}
				}
				r = r + 1;
			} while ((r < 4) && (!found));
		}
	}
	this->m_numMoods = moodCount;
	this->SetShortestDayRate();
	this->m_fileParser.CTextFileParser::Close();
	return true;
}

// 0x184800 CLifeEnvironment::Step
void CLifeEnvironment::Step() {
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
}

// 0x184bb0 CLifeEnvironment::Draw
void CLifeEnvironment::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	IRenderer *renderer = (IRenderer *)(_7hamster_g_aSingletons[4]);
	float carSpecularIntensity;
	float shinyRoadIntensity;
	renderer->SetMoodPrivate(ERendererMood_EmissiveAmount, &(this->m_currentMood).m_fNightTimeLighting);
	renderer->SetMoodPrivate(ERendererMood_Headlights, &(this->m_currentMood).m_nightTime);
	renderer->SetMoodPrivate(ERendererMood_HeadlightIntensity, &(this->m_currentMood).m_headlightIntensity);
	renderer->SetMoodPrivate(ERendererMood_CarSpecularColour, &(this->m_currentMood).carSpecColour);
	carSpecularIntensity = AP_F4((this->m_currentMood).carSpecColour.m_Vector)[3];
	renderer->SetMoodPrivate(ERendererMood_CarSpecularIntensity, &carSpecularIntensity);
	renderer->SetMoodPrivate(ERendererMood_CarSpecularIntensityAwaySun, &(this->m_currentMood).m_carSpecIntensityAwaySun);
	renderer->SetMoodPrivate(ERendererMood_ShinyRoadTint, &(this->m_currentMood).shinyRoadColour);
	shinyRoadIntensity = AP_F4((this->m_currentMood).shinyRoadColour.m_Vector)[3];
	renderer->SetMoodPrivate(ERendererMood_ShinyRoadIntensity, &shinyRoadIntensity);
	renderer->SetMoodPrivate(ERendererMood_EnableLightGlow, &(this->m_currentMood).m_lightGlow);
	renderer->SetMoodPrivate(ERendererMood_LightGlowIntensity, &(this->m_currentMood).m_lightGlowIntensity);
	renderer->SetMoodPrivate(ERendererMood_TreeRange, &(this->m_currentMood).m_treeRange);
	renderer->SetMoodPrivate(ERendererMood_TreeOffset, &(this->m_currentMood).m_treeOffset);
	renderer->SetMoodPrivate(ERendererMood_TreeColourVariation, &(this->m_currentMood).m_treeColourVariation);
	renderer->SetMoodPrivate(ERendererMood_TreeBrightnessVariation, &(this->m_currentMood).m_treeBrightnessVariation);
	renderer->SetMoodPrivate(ERendererMood_ProjectedHeadlightColour, &(this->m_currentMood).m_v4ProjectedHeadlightColour);
	renderer->SetMoodPrivate(ERendererMood_CarEnvLerpFactor, &(this->m_currentMood).m_fCarEnvironmentLerpFactor);
	renderer->SetMoodPrivate(ERendererMood_TreeWallColour, &(this->m_currentMood).m_treeWallColour);
	float *fadeColour = AP_F4((this->m_currentMood).m_v4DirectionalFadeColour.m_Vector);
	if ((fadeColour[0] - 1.0f != 0.0f) || (fadeColour[1] - 0.0f != 0.0f) ||
	    (fadeColour[2] - 1.0f != 0.0f) || (fadeColour[3] - 1.0f != 0.0f)) {
		renderer->SetMoodPrivate(ERendererMood_DirectionalFadeColour, &(this->m_currentMood).m_v4DirectionalFadeColour);
	}
	((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::SetLightingConfig(LC_AMDIR);
	((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::SetAmbientLight(&(this->m_currentMood).ambientLight);
	((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::SetDirectionalLight(&(this->m_currentMood).dirLight, &(this->m_currentMood).shadow);
	((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::SetFog(&(this->m_currentMood).m_Fog);
	((CSkyManager *)(_7hamster_g_aSingletons[0x77]))->CSkyManager::Draw(piViewport.m_pPointer);
	((CProjectedMeshManager *)(_7hamster_g_aSingletons[0x78]))->CProjectedMeshManager::Draw(piViewport.m_pPointer);
	return;
}

// 0x184ec8 CLifeEnvironment::UpdateEnvironment
void CLifeEnvironment::UpdateEnvironment() {
	// the function's statics are the PS2 globals (dpl.h): xval 0x3f0570, zval 0x3f0574, vec 0x46f3c0 + its guard
	float &xval = CLifeEnvironment__UpdateEnvironment__xval;
	float &zval = CLifeEnvironment__UpdateEnvironment__zval;
	MAv4 &vec = CLifeEnvironment__UpdateEnvironment__vec;
	float dirX = AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[0];
	float dirY = AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[1];
	float dirZ = AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[2];
	float shadowX = AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[0];
	float shadowY = AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[1];
	float shadowZ = AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[2];
	float shadowW = AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[3];
	xval = xval + 0.0001f;
	float dirScale = vu0_rsqrt(1.0f, dirX * dirX + dirY * dirY + dirZ * dirZ);
	float dirW = AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[3] * dirScale;
	float shadowScale = vu0_rsqrt(1.0f, shadowX * shadowX + shadowY * shadowY + shadowZ * shadowZ);
	AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[0] = dirX * dirScale;
	AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[1] = dirY * dirScale;
	AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[2] = dirZ * dirScale;
	AP_F4((this->m_currentMood).dirLight.vDir.m_Vector)[3] = dirW;
	AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[0] = shadowX * shadowScale;
	AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[1] = shadowY * shadowScale;
	AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[2] = shadowZ * shadowScale;
	AP_F4((this->m_currentMood).shadow.vDir.m_Vector)[3] = shadowW * shadowScale;
	AP_F4((this->m_currentMood).sunDirection.m_Vector)[0] = dirX * dirScale;
	AP_F4((this->m_currentMood).sunDirection.m_Vector)[1] = dirY * dirScale;
	AP_F4((this->m_currentMood).sunDirection.m_Vector)[2] = dirZ * dirScale;
	AP_F4((this->m_currentMood).sunDirection.m_Vector)[3] = dirW;
	if (1.0f < xval) {
		xval = 0.0f;
	}
	zval = 1.0f - xval;
	if (CLifeEnvironment__UpdateEnvironment__vec__guard == 0) {   // vec's first-use construction (MAv4: no-op)
		CLifeEnvironment__UpdateEnvironment__vec__guard = 1;
	}
	float vecScale = vu0_rsqrt(1.0f, xval * xval + 0.0f + zval * zval);
	AP_F4(vec.m_Vector)[0] = xval * vecScale;
	AP_F4(vec.m_Vector)[1] = 0.0f * vecScale;
	AP_F4(vec.m_Vector)[2] = zval * vecScale;
	AP_F4(vec.m_Vector)[3] = 0.0f * vecScale;
	VehicleDayNightCycleStubs__SetNightLightsDefaultOn((this->m_currentMood).m_nightTime);
	VehicleDayNightCycleStubs__SetHeadlightBeamsRequired((this->m_currentMood).m_vehicleHeadlightBeams);
	VehicleDayNightCycleStubs__SetHeadlightFlaresRequired((this->m_currentMood).m_vehicleHeadlightFlares);
	VehicleDayNightCycleStubs__SetLampBlursRequired((this->m_currentMood).m_vehicleLampBlurs);
	VehicleDayNightCycleStubs__SetLitInstancesRequired((this->m_currentMood).m_vehicleLitInstance);
	VehicleDayNightCycleStubs__SetShadowsRequired((this->m_currentMood).m_vehicleShadowRequired);
	VehicleDayNightCycleStubs__SetBlobShadowsRequired((this->m_currentMood).m_vehicleBlobShadowRequired);
	((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::SetHeadlightsIntensity((this->m_currentMood).m_headlightIntensity);
	((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::SetFlareSubstance((this->m_currentMood).m_uiStreetLampSubstance);
	VehicleDayNightCycleStubs__SetDimLightsValue((this->m_currentMood).m_fNightTimeLighting);
	((LightingEnvironment *)(_7hamster_g_aSingletons[0x5c]))->LightingEnvironment::SetEnvironmentConstants((this->m_currentMood).ambientLight, (this->m_currentMood).m_nightTime);
	((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piGameOverlay.m_pPointer->m_bNightLightsOn = (this->m_currentMood).m_nightTime;
	return;
}

// 0x185050 CLifeEnvironment::UpdateMainDebugOptions
void CLifeEnvironment::UpdateMainDebugOptions() {
	// the function's static locals are the PS2 globals (initial value -1)
	int32 &timeOnOffOptionIndex = CLifeEnvironment__UpdateMainDebugOptions__timeOnOffOptionIndex;
	int32 &timeSettingIndex = CLifeEnvironment__UpdateMainDebugOptions__timeSettingIndex;
	int32 &timeRateSettingIndex = CLifeEnvironment__UpdateMainDebugOptions__timeRateSettingIndex;
	int32 &timeRateOverrideIndex = CLifeEnvironment__UpdateMainDebugOptions__timeRateOverrideIndex;
	CDebugOptions *debugOptions = (CDebugOptions *)(_7hamster_g_aSingletons[0xc0]);
	uint32 numOptions = debugOptions->CDebugOptions::GetNumOptions();
	bool checkTimeOverride = true;
	if (timeOnOffOptionIndex == -1) {
		if ((timeRateSettingIndex == -1) && (timeSettingIndex == -1) && (numOptions != 0)) {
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
		if (timeOnOffOptionIndex == -1) {
			checkTimeOverride = false;
		}
	}
	if (checkTimeOverride && (timeSettingIndex != -1) &&
	    (debugOptions->CDebugOptions::GetOptionValueI32(timeOnOffOptionIndex) == 1)) {
		int32 hours = debugOptions->CDebugOptions::GetOptionValueI32(timeSettingIndex);
		(this->m_lifeTime).ticks = 0;
		int totalSeconds = (int)((float)hours * 3600.0f);
		(this->m_lifeTime).seconds = (float)hours * 3600.0f;
		(this->m_lifeTime).day = (uint32)(totalSeconds / 0x15180) % 0x15180;
		(this->m_lifeTime).minute = (totalSeconds / 0x3c) % 0x3c;
		(this->m_lifeTime).hour = (totalSeconds / 0xe10) % 0xe10;
	}
	if ((timeRateSettingIndex != -1) && (timeRateOverrideIndex != -1) &&
	    (debugOptions->CDebugOptions::GetOptionValueI32(timeRateOverrideIndex) == 1)) {
		int32 secondsPerHour = debugOptions->CDebugOptions::GetOptionValueI32(timeRateSettingIndex);
		(this->m_lifeTime).tickRate = (3600.0f / (float)secondsPerHour) * 0.008333334f;
	}
	return;
}

// 0x1852e0 CLifeEnvironment::Reset
void CLifeEnvironment::Reset() {
  this->SetLifeTime((float)((this->m_lifeTime).startHour * 0xe10));
  return;
}

// 0x185318 CLifeEnvironment::AreYouDoneYet
bool CLifeEnvironment::AreYouDoneYet() {
  bool bVar1;
  
  bVar1 = ((CTextFileParser *)(&this->m_fileParser))->CTextFileParser::AreYouDoneYet();
  if (bVar1) {
    bVar1 = true;
    if (this->m_numMoods == 0) {
      this->ParseMoodSequenceFile();
      bVar1 = true;
    }
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

// 0x185368 CLifeEnvironment::GetNightTimeLighting
MAreal CLifeEnvironment::GetNightTimeLighting() {
  return (this->m_currentMood).m_fNightTimeLighting;
}

// 0x185370 CLifeEnvironment::GetAmbientLightColour
struct MAv4 &CLifeEnvironment::GetAmbientLightColour() {
  return (this->m_currentMood).ambientLight;
}

// 0x185378 CLifeEnvironment::GetDirectionalLightColour
struct MAv4 &CLifeEnvironment::GetDirectionalLightColour() {
  return (this->m_currentMood).dirLight.vColour;
}

// 0x185380 CLifeEnvironment::GetDirectionalLightDirection
struct MAv4 &CLifeEnvironment::GetDirectionalLightDirection() {
  return (this->m_currentMood).dirLight.vDir;
}

// 0x185388 CLifeEnvironment::GetSunDirection
struct MAv4 &CLifeEnvironment::GetSunDirection() {
  return (this->m_currentMood).sunDirection;
}

// 0x185390 CLifeEnvironment::GetParticleColour
struct MAv4 &CLifeEnvironment::GetParticleColour() {
  return (this->m_currentMood).particleColour;
}

// 0x185398 CLifeEnvironment::GetNearWaterColour
struct MAv4 &CLifeEnvironment::GetNearWaterColour() {
  return (this->m_currentMood).m_v4NearWaterColour;
}

// 0x1853a0 CLifeEnvironment::IsNightTime
bool CLifeEnvironment::IsNightTime() {
  return (this->m_currentMood).m_nightTime;
}

// 0x1853a8 CLifeEnvironment::GetShadowDirection
struct MAv4 &CLifeEnvironment::GetShadowDirection() {
  return (this->m_currentMood).shadow.vDir;
}

// 0x1853b0 CLifeEnvironment::GetHeadlightFlareColour
struct MAv4 &CLifeEnvironment::GetHeadlightFlareColour() {
  return *(this->m_HeadlightColour + 2);
}

// 0x1853b8 CLifeEnvironment::GetSunMoonColour
struct MAv4 &CLifeEnvironment::GetSunMoonColour() {
  return (this->m_currentMood).m_v4DynamicSunMoonColour;
}

// 0x1853c0 CLifeEnvironment::GetLifeTime
struct SLifeTime &CLifeEnvironment::GetLifeTime() {
  return this->m_lifeTime;
}

// 0x1853c8 CLifeEnvironment::SetLifeTime
void CLifeEnvironment::SetLifeTime(MAreal timeinseconds) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal numSeconds;
  int iVar1;
  
  // cvt.w.s: the PS2 saturates out-of-range floats
  if (timeinseconds >= 2147483648.0f) iVar1 = 0x7fffffff;
  else if (timeinseconds < -2147483648.0f) iVar1 = (int)0x80000000;
  else iVar1 = (int)(timeinseconds);
  (this->m_lifeTime).ticks = 0;
  (this->m_lifeTime).seconds = timeinseconds;
  (this->m_lifeTime).minute = (iVar1 / 0x3c) % 0x3c;
  (this->m_lifeTime).hour = (iVar1 / 0xe10) % 0xe10;
  // divu: the day count is reduced unsigned
  (this->m_lifeTime).day = (int)((unsigned int)(iVar1 / 0x15180) % 0x15180u);
  return;
}

// 0x185428 CLifeEnvironment::SetShortestDayRate
void CLifeEnvironment::SetShortestDayRate() {
  bool isCheatActive;
  
  (this->m_lifeTime).tickRate = (60.0f / this->m_InitialRateofTime) * 0.008333334f;
  isCheatActive = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_ShortestDay);
  if (isCheatActive) {
    (this->m_lifeTime).tickRate = (this->m_lifeTime).tickRate * 20.0f;
  }
  return;
}

