// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXBULLETIMPACT_H
#define PROJECTS_DRIVER4_SFX_SFXBULLETIMPACT_H

enum tBulletImpactColor {
	CSFXBULLETIMPACT_BROWN = 0,
	CSFXBULLETIMPACT_LIGHT_BROWN = 1,
	CSFXBULLETIMPACT_WHITE = 2,
	CSFXBULLETIMPACT_TRANSPARENT_WHITE = 3
};

struct CSfxBulletImpact {
private:
	CParticlesEmitter *m_Smoke;
	CParticlesEmitter *m_Debris;
	tBulletImpactColor m_BulletImpactColor;
	bool m_bRunning;
	int m_iFrameCounter;
	
public:
	CSfxBulletImpact& operator=();
	CSfxBulletImpact(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxBulletImpact();
	CSfxBulletImpact(CSfxBulletImpact*, int, void);
	void SetImpactColor(tBulletImpactColor iBulletImpactColor);
	bool Booom(float fPositionX, float fPositionY, float fPositionZ, float fDirectionX, float fDirectionY, float fDirectionZ);
	bool Booom();
	void Step();
	void Draw();
	void Reset();
	bool IsAvailable();
	unsigned int GetActiveParticleNumber();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSfxBulletImpact::~CSfxBulletImpact(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXBULLETIMPACT_H
