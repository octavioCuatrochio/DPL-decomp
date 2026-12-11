// STATUS: NOT STARTED

#include "ParticleEffectInstance.h"

struct iterator_common<CEmitterInstance,CEmitterInstance,ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> > {
	link<CEmitterInstance,ri::chain::impl::DefaultGroupId> *m_elem;
	
	iterator_common<CEmitterInstance,CEmitterInstance,ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> >& operator=();
	iterator_common();
	iterator_common();
	iterator_common();
	CEmitterInstance* operator->();
	CEmitterInstance& operator*();
	iterator_common<CEmitterInstance,CEmitterInstance,ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> >& operator++();
	iterator_common<CEmitterInstance,CEmitterInstance,ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> >& operator--();
	iterator_common<CEmitterInstance,CEmitterInstance,ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> > operator++();
	iterator_common<CEmitterInstance,CEmitterInstance,ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> > operator--();
};

struct iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> : iterator_common<CEmitterInstance,CEmitterInstance,ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> > {
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId>& operator=();
	iterator();
	iterator();
	iterator();
	const_iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> operator ri::chain::impl::const_iterator<CEmitterInstance, ri::chain::impl::DefaultGroupId>();
};

struct iterator_common<CEmitterInstance,const CEmitterInstance,const ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> > {
	link<CEmitterInstance,ri::chain::impl::DefaultGroupId> *m_elem;
	
	iterator_common<CEmitterInstance,const CEmitterInstance,const ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> >& operator=();
	iterator_common();
	iterator_common();
	iterator_common();
	CEmitterInstance* operator->();
	CEmitterInstance& operator*();
	iterator_common<CEmitterInstance,const CEmitterInstance,const ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> >& operator++();
	iterator_common<CEmitterInstance,const CEmitterInstance,const ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> >& operator--();
	iterator_common<CEmitterInstance,const CEmitterInstance,const ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> > operator++();
	iterator_common<CEmitterInstance,const CEmitterInstance,const ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> > operator--();
};

struct const_iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> : iterator_common<CEmitterInstance,const CEmitterInstance,const ri::chain::link<CEmitterInstance,ri::chain::impl::DefaultGroupId> > {
};

float PARTICLE_FADE_IN_OUT_DISTANCE = 20.f;
float PARTICLE_FADE_IN_COMPLETION_POINT;
float PARTICLE_FADE_OUT_START_POINT;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool CParticleEffectInstance::Initialise(CParticleEffectData *pEffectData, MAm4ref m4Transform) {
	uint32_t uiNumEmitters;
	uint32_t uiCurEmitter;
	CEmitterData *pCurEmitterData;
}

void CParticleEffectInstance::Step() {
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> itor;
	bool bEffectAlive;
	bool bEmitterAlive;
}

void CParticleEffectInstance::SetDistanceAlpha() {
	MAv4 v4Pos;
	MAreal fDist;
	float fEffectDist;
	float fDistPercentage;
	MAreal result;
}

MAreal CParticleEffectInstance::GetHighestParticleLifetime() {
	const_iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> itor;
	float fHighestParticleLife;
	float fParticleLife;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CParticleEffectInstance* CParticleEffectInstance::CParticleEffectInstance() {
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
	head<CEmitterInstance,ri::chain::impl::DefaultGroupId> *this;
	link<CEmitterInstance,ri::chain::impl::DefaultGroupId> *this;
}

void CParticleEffectInstance::~CParticleEffectInstance(int __in_chrg) {
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
	int __in_chrg;
}

void CParticleEffectInstance::Release() {
	head<CEmitterInstance,ri::chain::impl::DefaultGroupId> *this;
}

void CParticleEffectInstance::Draw(CAutoPtr<IViewport,int> piViewport) {
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> itor;
}

bool CParticleEffectInstance::IsMidPointStart() {}

bool CParticleEffectInstance::IsContinuous() {}

bool CParticleEffectInstance::IsAlive() {}

void CParticleEffectInstance::SetAlphaMultiplier(float fAlpha) {
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> itor;
}

void CParticleEffectInstance::KillEffect() {
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> itor;
}

void CParticleEffectInstance::SetTransform(MAm4ref m4Transform) {
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> itor;
}

uint32_t CParticleEffectInstance::GetType() {}

MAv4 CParticleEffectInstance::GetPosition() {}

float CParticleEffectInstance::GetIntensity() {
	const_iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> itor;
	float fHighestEmissionRate;
	float fEmissionRate;
}

MAreal CParticleEffectInstance::GetBoundingRadius() {}

uint32_t CParticleEffectInstance::GetIssueNum() {}

uint32_t CParticleEffectInstance::GetStepCounter() {}

MAreal CParticleEffectInstance::GetHighestParticleStartAlpha() {
	const_iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> itor;
	float fHighestParticleStartAlpha;
	float fParticleStartAlpha;
}

void void ri::chain::unlink<CParticleEffectInstance, ri::chain::impl::DefaultGroupId>(link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> &what) {}

void void ri::chain::unlink<CEmitterInstance, ri::chain::impl::DefaultGroupId>(link<CEmitterInstance,ri::chain::impl::DefaultGroupId> &what) {}

void _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectInstance.cpposaaaa() {}
