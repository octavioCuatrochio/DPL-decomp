// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ENVIRONMENT_LIFEMOOD_H
#define PROJECTS_DRIVER4_LIFE_ENVIRONMENT_LIFEMOOD_H

struct SDirLight {
	MAv4 vDir;
	MAv4 vColour;
};

struct CLifeMood : ITask {
	uint32 m_startTime;
	bool m_bLoaded;
	char name[132];
	MAv4 sunDirection;
	MAv4 ambientLight;
	SDirLight shadow;
	SDirLight dirLight;
	SFog m_Fog;
	bool m_bExtraFogBlend;
	MAv4 m_fogColour2;
	MAv4 carSpecColour;
	MAv4 shinyRoadColour;
	MAv4 particleColour;
	MAv4 shoreWaveColour;
	MAv4 m_v4ProjectedHeadlightColour;
	MAv4 m_v4DirectionalFadeColour;
	MAv4 m_v4NearWaterColour;
	MAv4 shinyWaterColour;
	MAv4 m_v4DynamicSkyEastCloudColour;
	MAv4 m_v4DynamicSkyWestCloudColour;
	MAv4 m_v4DynamicSunMoonColour;
	MAv4 m_v4DynamicSunMoonGlowColour;
	MAv4 m_treeWallColour;
	float m_fDynamicSunMoonSizeModifier;
	float m_fDynamicSunMoonGlowSizeModifier;
	uint m_uiDynamicSkyDomeIndex;
	uint m_uiSunOn;
	uint m_uiMoonOn;
	uint m_uiStaticWindowSphereSubstance;
	float m_fTreeShadowOpacity;
	float m_fStreetLampOpacity;
	float m_fStreetLampSizeXModifier;
	float m_fStreetLampSizeYModifier;
	float m_fCarEnvironmentLerpFactor;
	uint m_uiStreetLampSubstance;
	MAreal m_fNightTimeLighting;
	bool m_nightTime;
	bool m_vehicleHeadlightBeams;
	bool m_vehicleHeadlightFlares;
	bool m_vehicleLampBlurs;
	bool m_vehicleLitInstance;
	bool m_vehicleShadowRequired;
	bool m_vehicleBlobShadowRequired;
	float m_headlightIntensity;
	float m_carSpecIntensityAwaySun;
	bool m_lightGlow;
	float m_lightGlowIntensity;
	float m_treeRange;
	float m_treeOffset;
	float m_treeColourVariation;
	float m_treeBrightnessVariation;
private:
	CTextFileParser m_fileParser;
	char *m_pBuffer;
	
public:
	CLifeMood& operator=();
	CLifeMood();
	/* vtable[1] */ virtual CLifeMood(CLifeMood*, int, void);
	CLifeMood();
	/* vtable[2] */ virtual bool AreYouDoneYet();
	void LoadMood(char *moodFile);
	void BlendMoods(CLifeMood &mood1, CLifeMood &mood2, float blendFactor);
	MAv4& GetAmbientLight();
	SDirLight* GetDirectionalLight();
	SDirLight* GetShadow();
};

extern __vtbl_ptr_type CLifeMood virtual table[4];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CLifeMood::~CLifeMood(int __in_chrg);

#endif // PROJECTS_DRIVER4_LIFE_ENVIRONMENT_LIFEMOOD_H
