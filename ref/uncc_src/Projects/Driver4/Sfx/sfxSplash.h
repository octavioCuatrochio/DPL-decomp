// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXSPLASH_H
#define PROJECTS_DRIVER4_SFX_SFXSPLASH_H

struct CSfxSplash {
private:
	CParticlesEmitter *m_Smoke;
	bool m_bRunning;
	int m_iFrameCounter;
	
public:
	CSfxSplash& operator=();
	CSfxSplash(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxSplash();
	CSfxSplash(CSfxSplash*, int, void);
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

void CSfxSplash::~CSfxSplash(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXSPLASH_H
