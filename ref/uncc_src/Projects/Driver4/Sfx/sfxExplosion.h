// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXEXPLOSION_H
#define PROJECTS_DRIVER4_SFX_SFXEXPLOSION_H

enum tCSfxExplosionType {
	CSFXEXPLOSION_SMALL = 0,
	CSFXEXPLOSION_NORMAL = 1,
	CSFXEXPLOSION_BIG = 2
};

struct CSfxExplosion {
private:
	tParticlesVector m_vExplosionPosition;
	float m_fHeightOfGround;
	bool m_bRunning;
	tCSfxExplosionType m_ExplosionType;
	int m_iFrameCounter;
	static float m_FireColor[10][3];
	CParticlesEmitter *m_pFire1[4];
	CParticlesEmitter *m_pFire2[4];
	CParticlesEmitter *m_pFireTrails[4];
	CParticlesEmitter *m_pTrails[3];
	CParticlesEmitter *m_pSmoke;
	CParticlesEmitter *m_pDebris;
	CParticlesEmitter *m_pGround;
	float m_FireTrailsAlpha;
	float m_TrailsAlpha;
	
public:
	CSfxExplosion& operator=();
	CSfxExplosion(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxExplosion();
	CSfxExplosion(CSfxExplosion*, int, void);
	void SetType(tCSfxExplosionType explosionType);
	bool Booom(float fPositionX, float fPositionY, float fPositionZ);
	bool Booom();
	void Step();
	void Draw(CAutoPtr<IViewport,int> pViewport, float fDrawTimeFraction);
	void Reset();
	bool IsAvailable();
	unsigned int GetActiveParticleNumber();
private:
	float GetHeightOfGround();
};

extern bool DEBRIS_ON;
extern bool GROUND_ON;
extern bool SMOKE_ON;
extern bool FIREONE_ON;
extern bool FIRETWO_ON;
extern bool FIRETRAILS_ON;
extern bool TRAILS_ON;
extern float fSmokeParticleAccelerationX;
extern float fSmokeParticleAccelerationY;
extern float fSmokeParticleAccelerationZ;
extern float fSmokeEmitterAccelerationX;
extern float fSmokeEmitterAccelerationY;
extern float fSmokeEmitterAccelerationZ;
extern float fSmokeStartColourR;
extern float fSmokeStartColourG;
extern float fSmokeStartColourB;
extern float fSmokeEndColourR;
extern float fSmokeEndColourG;
extern float fSmokeEndColourB;
extern float fSmokeStartSpeed;
extern float fSmokeStartSpeedVar;
extern float fSmokeEndSpeed;
extern float fSmokeEndSpeedVar;
extern float fSmokeLife;
extern float fSmokeLifeVar;
extern float fSmokeEmissionRate;
extern float fFireOneAccelerationX;
extern float fFireOneAccelerationY;
extern float fFireOneAccelerationZ;
extern float fFireOneStartSpeed;
extern float fFireOneStartSpeedVar;
extern float fFireOneEndSpeed;
extern float fFireOneEndSpeedVar;
extern float fFireOnePitch;
extern float fFireOnePitchVar;
extern float fFireOneYawVar;
extern float fFireOneLife;
extern float fFireOneLifeVar;
extern float fFireTwoAccelerationX;
extern float fFireTwoAccelerationY;
extern float fFireTwoAccelerationZ;
extern float fFireTwoStartSpeed;
extern float fFireTwoStartSpeedVar;
extern float fFireTwoEndSpeed;
extern float fFireTwoEndSpeedVar;
extern float fFireTwoPitch;
extern float fFireTwoPitchVar;
extern float fFireTwoYawVar;
extern float fFireTwoLife;
extern float fFireTwoLifeVar;
extern float CSfxExplosion::m_FireColor[10][3];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSfxExplosion::~CSfxExplosion(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXEXPLOSION_H
