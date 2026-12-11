// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXHELICOPTERSMOKE_H
#define PROJECTS_DRIVER4_SFX_SFXHELICOPTERSMOKE_H

struct CSfxHelicopterSmoke {
private:
	bool m_bRunning;
	CParticlesEmitter *m_Smoke;
	float m_fAlphaRatio;
	
public:
	CSfxHelicopterSmoke& operator=();
	CSfxHelicopterSmoke(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxHelicopterSmoke();
	CSfxHelicopterSmoke(CSfxHelicopterSmoke*, int, void);
	void StartEmittingSmoke();
	void StopEmittingSmoke();
	void SetEmitterDirection(MAv4 v4Direction);
	void SetEmitterPosition(MAv4 v4Position);
	void SetAlphaRatio(float fRatio);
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

void CSfxHelicopterSmoke::~CSfxHelicopterSmoke(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXHELICOPTERSMOKE_H
