// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTEMITTERINSTANCE_H
#define PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTEMITTERINSTANCE_H

struct SParticle {
	MAv4 initialPosition;
	MAv4 initialVelocity;
	MAv4 initialAcceleration;
	MAv4 startingEndingSize;
	MAv4 startingColour;
	MAv4 endingColour;
	float startingLife;
	float endingLife;
};

struct SParticleIterator {
	uint32_t m_uiCurrentParticleIndex;
	const_iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> m_BlockItor;
	const_iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> m_BlockStart;
	const_iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> m_BlockEnd;
	
	SParticleIterator& operator=();
	SParticleIterator();
	SParticleIterator();
	void operator++();
};

struct CEmitterInstance : link<CEmitterInstance,ri::chain::impl::DefaultGroupId> {
private:
	CEmitterData *m_pEmitterData;
	SEmitterData m_RawEmitterDataCopy;
	TParticleEffectBlockChain m_MemBlockChain;
	SParticleIterator m_ParticleItor;
	MAm4 m_m4Transform;
	MAreal m_fTime;
	MAreal m_fPrevTime;
	float m_fNumParticlesToCreate;
	uint m_uiNumParticlesCreated;
	bool m_bActive;
	bool m_bAlive;
	uint32_t m_uiDeathClock;
	uint32_t m_uiActiveKeyFrame;
	float m_fAlphaMultiplier;
	bool m_bStepCalled;
	
public:
	CEmitterInstance& operator=();
	CEmitterInstance();
	CEmitterInstance();
	CEmitterInstance(CEmitterInstance*, int, void);
	void Step(uint32_t uiStepCounter);
	void Draw(CAutoPtr<IViewport,int> piViewport, uint32_t uiStepCounter);
	bool Initialise(CEmitterData *pData, MAm4ref m4Transform, bool bMidPointStart);
	void Release();
	bool IsAlive();
	bool IsActive();
	void Deactivate(uint32_t uiStepCounter);
	void FadeOut();
	float GetParticleStartAlpha();
	float GetParticleStartAlphaVar();
	float GetEmissionRate();
	float GetEmissionRateVar();
	float GetParticleLifetime();
	float GetParticleLifetimeVar();
	void SetTransform(MAm4ref m4Transform);
	void SetAlphaMultiplier(float fAlpha);
private:
	void UpdateEmitterParticleCreationPos(MAm4ref m4Transform);
	void StepEmitterFrames(float fCurTime, SEmitterData *pEmitterDataCopy);
	MAv4 GetParticlePosition(MAv4ref v4EffectPos);
	float GetRandomVariationZeroToOne();
	float GetRandomVariationMinusOneToOne();
	void RotationToDirection(float fPitchRad, float fYawRad, MAv4 *v4Direction);
	void DirectionToRotation(MAv4ref v4Direction, float *pfPitch, float *pfYaw);
	SParticle CreateParticle(float fTimeInTicks, MAv4ref v4EffectPos, SEmitterData *pEmitterDataCopy);
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void CEmitterInstance::~CEmitterInstance(int __in_chrg);
void void ri::chain::unlink<CEmitterInstance, ri::chain::impl::DefaultGroupId>(link<CEmitterInstance,ri::chain::impl::DefaultGroupId> &what);
void void ri::chain::unlink<SParticleGroupHeader, ri::chain::impl::DefaultGroupId>(link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> &what);
void _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectEmitterInstance.cppTLaaaa();

#endif // PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTEMITTERINSTANCE_H
