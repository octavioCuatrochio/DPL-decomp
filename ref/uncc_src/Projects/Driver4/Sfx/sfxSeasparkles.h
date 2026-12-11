// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXSEASPARKLES_H
#define PROJECTS_DRIVER4_SFX_SFXSEASPARKLES_H

struct CSfxSeaSparkles {
private:
	CParticlesEmitter *m_Sparkles;
	unsigned int uiUnavailable;
	
public:
	CSfxSeaSparkles& operator=();
	CSfxSeaSparkles(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxSeaSparkles();
	CSfxSeaSparkles(CSfxSeaSparkles*, int, void);
	void SetPosition();
	void SetPosition();
	void StartSparkling();
	void StopSparkling();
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

void CSfxSeaSparkles::~CSfxSeaSparkles(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXSEASPARKLES_H
