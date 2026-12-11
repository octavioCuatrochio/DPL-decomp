// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXGUNSMOKE_H
#define PROJECTS_DRIVER4_SFX_SFXGUNSMOKE_H

struct CSfxGunSmoke {
private:
	bool m_bRunning;
	int m_iFrameCounter;
	CParticlesEmitter *m_Smoke;
	
public:
	CSfxGunSmoke& operator=();
	CSfxGunSmoke(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxGunSmoke();
	CSfxGunSmoke(CSfxGunSmoke*, int, void);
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

void CSfxGunSmoke::~CSfxGunSmoke(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXGUNSMOKE_H
