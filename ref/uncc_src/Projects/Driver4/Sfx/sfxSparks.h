// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXSPARKS_H
#define PROJECTS_DRIVER4_SFX_SFXSPARKS_H

struct CSfxSparks {
private:
	bool m_bRunning;
	int m_iFrameCounter;
	int m_iEmitTime;
	int m_iLifeTime;
	CParticlesEmitter *m_Sparks;
	
public:
	CSfxSparks& operator=();
	CSfxSparks(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxSparks();
	CSfxSparks(CSfxSparks*, int, void);
	bool Booom(float fPositionX, float fPositionY, float fPositionZ, float fDirectionX, float fDirectionY, float fDirectionZ, float fStrenght);
	bool Booom();
	void Scrape(MAv3 pos, MAv3 dir, MAv3 vel, float fStrenght);
	void Scrape();
	void Scrape();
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

void CSfxSparks::~CSfxSparks(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXSPARKS_H
