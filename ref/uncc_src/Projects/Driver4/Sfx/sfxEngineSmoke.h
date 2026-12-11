// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXENGINESMOKE_H
#define PROJECTS_DRIVER4_SFX_SFXENGINESMOKE_H

struct CSfxEngineSmoke {
private:
	CParticlesEmitter *m_pSmoke;
	CParticlesEmitter *m_pFire;
	float m_fSmokeRatio;
	MAv4 m_v4Position;
	MAv4 m_v4Direction;
	unsigned int uiUnavailable;
	
public:
	CSfxEngineSmoke& operator=();
	CSfxEngineSmoke(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxEngineSmoke();
	CSfxEngineSmoke(CSfxEngineSmoke*, int, void);
	void StartEmittingSmoke();
	void StopEmittingSmoke();
	void SetSmokeRatio();
	void StartEmittingFire();
	void StopEmittingFire();
	void SetPosition();
	void SetDirection();
	void Step();
	void Draw(CAutoPtr<IViewport,int> pViewport, float fDrawTimeFraction);
	void Reset();
	bool IsAvailable();
	unsigned int GetActiveParticleNumber();
private:
	void SetFixedParameters();
	void SetVariableParameters();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSfxEngineSmoke::~CSfxEngineSmoke(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXENGINESMOKE_H
