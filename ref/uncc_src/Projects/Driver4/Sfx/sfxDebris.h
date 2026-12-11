// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXDEBRIS_H
#define PROJECTS_DRIVER4_SFX_SFXDEBRIS_H

struct CSfxDebris {
private:
	CParticlesEmitter *m_Debris1;
	CParticlesEmitter *m_Debris2;
	CParticlesEmitter *m_Debris3;
	bool m_bRunning;
	int m_iFrameCounter;
	
public:
	CSfxDebris& operator=();
	CSfxDebris(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxDebris();
	CSfxDebris(CSfxDebris*, int, void);
	void SetDebrisColor(float fColorR, float fColorG, float fColorB);
	void SetDebrisAmount(float fDebrisAmount);
	void SetDebrisVelocity(float fVelocity);
	bool Booom(float fPositionX, float fPositionY, float fPositionZ, float fDirectionX, float fDirectionY, float fDirectionZ);
	bool Booom();
	void Step();
	void Draw(CAutoPtr<IViewport,int> pViewport, float fDrawTimeFraction);
	void Reset();
	bool IsAvailable();
	unsigned int GetActiveParticleNumber();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSfxDebris::~CSfxDebris(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXDEBRIS_H
