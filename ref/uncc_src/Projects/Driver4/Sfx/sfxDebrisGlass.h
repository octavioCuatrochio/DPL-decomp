// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXDEBRISGLASS_H
#define PROJECTS_DRIVER4_SFX_SFXDEBRISGLASS_H

struct CSfxDebrisGlass {
private:
	CParticlesEmitter *m_Debris;
	bool m_bRunning;
	int m_iFrameCounter;
	
public:
	CSfxDebrisGlass& operator=();
	CSfxDebrisGlass(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxDebrisGlass();
	CSfxDebrisGlass(CSfxDebrisGlass*, int, void);
	void SetDebrisAmount(float fDebrisAmount);
	void SetDebrisVelocity(float fVelocity);
	bool Booom(float fPosition1X, float fPosition1Y, float fPosition1Z, float fPosition2X, float fPosition2Y, float fPosition2Z, float fPosition3X, float fPosition3Y, float fPosition3Z, float fPosition4X, float fPosition4Y, float fPosition4Z, float fDirectionX, float fDirectionY, float fDirectionZ);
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

void CSfxDebrisGlass::~CSfxDebrisGlass(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXDEBRISGLASS_H
