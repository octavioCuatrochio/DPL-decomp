// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXDEBRISSMOKE_H
#define PROJECTS_DRIVER4_SFX_SFXDEBRISSMOKE_H

struct CSfxDebrisSmoke {
private:
	CParticlesEmitter *m_Smoke;
	bool m_bRunning;
	int m_iFrameCounter;
	
public:
	CSfxDebrisSmoke& operator=();
	CSfxDebrisSmoke(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxDebrisSmoke();
	CSfxDebrisSmoke(CSfxDebrisSmoke*, int, void);
	void SetVelocity(float fVelocity);
	bool Booom(float fPositionX, float fPositionY, float fPositionZ);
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

void CSfxDebrisSmoke::~CSfxDebrisSmoke(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXDEBRISSMOKE_H
