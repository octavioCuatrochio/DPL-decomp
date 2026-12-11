// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTINSTANCE_H
#define PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTINSTANCE_H

struct CParticleEffectInstance : link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> {
private:
	MAm4 m_m4Transform;
	bool m_bAlive;
	uint32_t m_uiStepCounter;
	CParticleEffectData *m_pParticleEffectData;
	TEmitterInstanceChain m_EmitterInstanceChain;
	uint32_t m_uiIssueNum;
	
public:
	CParticleEffectInstance& operator=();
	CParticleEffectInstance();
	CParticleEffectInstance();
	CParticleEffectInstance(CParticleEffectInstance*, int, void);
	void Step();
	void Draw(CAutoPtr<IViewport,int> piViewport);
	bool Initialise(CParticleEffectData *pEffectData, MAm4ref m4Transform);
	void Release();
	bool IsContinuous();
	bool IsAlive();
	bool IsMidPointStart();
	void SetDistanceAlpha();
	void SetAlphaMultiplier(float fAlpha);
	void KillEffect();
	uint32_t GetStepCounter();
	MAreal GetHighestParticleStartAlpha();
	MAreal GetHighestParticleLifetime();
	uint32_t GetIssueNum();
	void SetAlive();
	void SetTransform(MAm4ref m4Transform);
	uint32_t GetType();
	MAv4 GetPosition();
	float GetIntensity();
	MAreal GetBoundingRadius();
};

extern float PARTICLE_FADE_IN_OUT_DISTANCE;
extern float PARTICLE_FADE_IN_COMPLETION_POINT;
extern float PARTICLE_FADE_OUT_START_POINT;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CParticleEffectInstance::~CParticleEffectInstance(int __in_chrg);
void void ri::chain::unlink<CParticleEffectInstance, ri::chain::impl::DefaultGroupId>(link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> &what);
void void ri::chain::unlink<CEmitterInstance, ri::chain::impl::DefaultGroupId>(link<CEmitterInstance,ri::chain::impl::DefaultGroupId> &what);
void _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectInstance.cpposaaaa();

#endif // PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTINSTANCE_H
