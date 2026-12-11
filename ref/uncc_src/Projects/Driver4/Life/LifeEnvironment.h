// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFEENVIRONMENT_H
#define PROJECTS_DRIVER4_LIFE_LIFEENVIRONMENT_H

struct SFog {
	float fNearDistance;
	float fNearValue;
	float fFarDistance;
	float fFarValue;
	MAv4 colour;
};

struct SLifeTime {
	uint32 day;
	int hour;
	int minute;
	MAreal seconds;
	int ticks;
	MAreal tickRate;
	int startHour;
	int startMinute;
	
	SLifeTime& operator=();
	SLifeTime();
	SLifeTime();
	void ResetTime();
	int GetTicks();
	MAreal GetTickRate();
	int GetHour();
	int GetMinute();
	MAreal GetSeconds();
	int GetDay();
	void SetTimeInSecondsIgnoringStartHour();
	void TickTock();
	MAreal GetTimeInSeconds();
};

struct CLifeEnvironment : ITask {
private:
	char m_MusicFilename[128];
	int m_StreetLights;
	int m_HeadLights;
	int m_Rain;
	int m_SeaColour;
	float m_InitialRateofTime;
	MAv4 m_StreetlightColour;
	MAv4 m_GreenStreetlightColour;
	MAv4 m_HeadlightColour[3];
	float m_OneSizeFitsAllKerbHeight;
	char *m_pBuffer;
	RI_HFILE m_fileHandle;
	CTextFileParser m_fileParser;
	SLifeTime m_lifeTime;
	float m_moodBlendtimes[12];
	CLifeMood m_moods[12];
	uint m_numMoods;
	CLifeMood m_previousMood;
	CLifeMood m_blendIntoMood;
	CLifeMood m_currentMood;
	uint32 m_fadeTime;
	MAreal m_blendFactor;
	
public:
	CLifeEnvironment& operator=();
	CLifeEnvironment();
	/* vtable[1] */ virtual CLifeEnvironment(CLifeEnvironment*, int, void);
	CLifeEnvironment();
	void Initialise(char *moodFilename);
	void Release();
	void Reset();
	MAreal GetNightTimeLighting();
	MAv4& GetDirectionalLightDirection();
	MAv4& GetDirectionalLightColour();
	MAv4& GetAmbientLightColour();
	MAv4& GetSunDirection();
	MAv4& GetShinyRoadColour();
	MAv4& GetShinyWaterColour();
	MAv4& GetShoreWaveColour();
	MAv4& GetCarSpecularColour();
	MAv4& GetParticleColour();
	int GetHeadLights();
	char* GetMusicFilename();
	MAv4& GetShadowDirection();
	MAv4& GetSkyColour();
	MAv4& GetNightStreetlightColour();
	MAv4& GetNightGreenStreetlightColour();
	float GetKerbHeightForStreetlights();
	MAv4& GetCheapHeadlightColour();
	MAv4& GetHeadlightFlareColour();
	MAv4& GetSunMoonColour();
	MAv4& GetNearWaterColour();
	bool IsNightTime();
	SLifeTime& GetLifeTime();
	void SetLifeTime(MAreal timeinseconds);
	void SetShortestDayRate();
	void Step();
	void Draw(CAutoPtr<IViewport,int> piViewport);
	/* vtable[2] */ virtual bool AreYouDoneYet();
	void SetAmbientLight(MAv4 &colour);
	void SetDirectionalLight(MAv4 &direction, MAv4 &colour);
	void SetShadowDirection(MAv4 &direction);
	void SetFog(SFog *pFog);
	void SetShinyRoadColour(MAv4 &colour);
	void SetShinyWaterColour(MAv4 &colour);
	void SetShoreWaveColour(MAv4 &colour);
	void SetCarSpecularColour(MAv4 &colour);
	void SetParticleColour(MAv4 &colour);
	void SetStreetLights(CLifeEnvironment*, int, void);
	void SetHeadLights(int value);
	void SetRain(CLifeEnvironment*, int, void);
	void SetSeaColour(CLifeEnvironment*, int, void);
	void SetNightStreetlightColour();
	void SetNightGreenStreetlightColour();
	void SetKerbHeightForStreetlights(float kheight);
private:
	bool ParseMoodSequenceFile();
	void UpdateEnvironment();
	bool UpdateDebugOptions();
	void UpdateMainDebugOptions();
};

extern __vtbl_ptr_type CLifeEnvironment virtual table[4];
extern CSingleton<CLifeEnvironment,ESingletonType_LifeEnvironment,ECageType_End> g_MissionEnvironment;
extern float blend;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CHamsterObjectCreator<CLifeEnvironment, CLifeEnvironment>::Create();
void CLifeEnvironment::~CLifeEnvironment(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeEnvironment.cppsyaaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFEENVIRONMENT_H
