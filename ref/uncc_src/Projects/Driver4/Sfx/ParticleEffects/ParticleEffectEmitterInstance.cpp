// STATUS: NOT STARTED

#include "ParticleEffectEmitterInstance.h"

struct iterator_common<SParticleGroupHeader,SParticleGroupHeader,ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> > {
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *m_elem;
	
	iterator_common<SParticleGroupHeader,SParticleGroupHeader,ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> >& operator=();
	iterator_common();
	iterator_common();
	iterator_common();
	SParticleGroupHeader* operator->();
	SParticleGroupHeader& operator*();
	iterator_common<SParticleGroupHeader,SParticleGroupHeader,ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> >& operator++();
	iterator_common<SParticleGroupHeader,SParticleGroupHeader,ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> >& operator--();
	iterator_common<SParticleGroupHeader,SParticleGroupHeader,ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> > operator++();
	iterator_common<SParticleGroupHeader,SParticleGroupHeader,ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> > operator--();
};

struct iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> : iterator_common<SParticleGroupHeader,SParticleGroupHeader,ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> > {
	iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId>& operator=();
	iterator();
	iterator();
	iterator();
	const_iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> operator ri::chain::impl::const_iterator<SParticleGroupHeader, ri::chain::impl::DefaultGroupId>();
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

bool CEmitterInstance::Initialise(CEmitterData *pData, MAm4ref m4Transform, bool bMidPointStart) {
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *elem;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *elem;
}

void CEmitterInstance::Step(uint32_t uiStepCounter) {
	float fNumParticlesToCreate;
	float fCurTime;
	SParticle Particle;
	SUpdateParticle UpdateParticles;
}

void CEmitterInstance::Draw(CAutoPtr<IViewport,int> piViewport, uint32_t uiStepCounter) {
	float fCurTime;
	float fFinalTime;
	SParticleGroupInstance ParticleGroupInstance;
	const_iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> CurBlock;
	uint id;
}

SParticle CEmitterInstance::CreateParticle(float fTimeInTicks, MAv4ref v4EffectPos, SEmitterData *pEmitterDataCopy) {
	SParticle Particle;
	MAv4 v4ParticlePos;
	float fLifeTimeInTicks;
	MAv4 v4MoodColourModifier;
	float fStartColourR;
	float fStartColourG;
	float fStartColourB;
	float fEndColourR;
	float fEndColourG;
	float fEndColourB;
	float fPitchRad;
	float fYawRad;
	MAv4 v4StartDirection;
	MAv4 v4EndDirection;
	float fLifespan;
	CEmitterInstance *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	MAv4 *this;
	CEmitterInstance *this;
	MAv4 *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	MAv4 *this;
	CEmitterInstance *this;
	MAv4 *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	float fPitchRad;
	float fYawRad;
	float fZ;
	float fX;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal z;
	MAreal x;
	MAreal x;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAv4 *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
}

void CEmitterInstance::UpdateEmitterParticleCreationPos(MAm4ref m4Transform) {
	SEmitterData *pEmitterData;
	MAv4 v4P1;
	MAv4 v4P2;
	MAv4 *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAm4 *this;
	SEmitterData *pEmitterData;
	MAv4 v4Positions[4];
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAv4 CEmitterInstance::GetParticlePosition(MAv4ref v4EffectPos) {
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	CEmitterInstance *this;
	CEmitterInstance *this;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv4 v4Positions[4];
	float fHighestX;
	float fHighestY;
	float fHighestZ;
	float fLowestX;
	float fLowestY;
	float fLowestZ;
	float fFinalX;
	float fFinalY;
	float fFinalZ;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	CEmitterInstance *this;
	CEmitterInstance *this;
	CEmitterInstance *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	CEmitterInstance *this;
	MAreal dummy;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

CEmitterInstance* CEmitterInstance::CEmitterInstance() {
	link<CEmitterInstance,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
}

void CEmitterInstance::~CEmitterInstance(int __in_chrg) {
	link<CEmitterInstance,ri::chain::impl::DefaultGroupId> *this;
	int __in_chrg;
}

void CEmitterInstance::Release() {}

float CEmitterInstance::GetRandomVariationMinusOneToOne() {}

float CEmitterInstance::GetRandomVariationZeroToOne() {}

void CEmitterInstance::RotationToDirection(float fPitchRad, float fYawRad, MAv4 *v4Direction) {
	float fX;
	float fZ;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

void CEmitterInstance::DirectionToRotation(MAv4ref v4Direction, float *pfPitch, float *pfYaw) {
	MAreal result;
	MAreal fResult;
	MAreal fResult;
	MAreal result;
}

void CEmitterInstance::StepEmitterFrames(float fCurTime, SEmitterData *pEmitterDataCopy) {
	uint uiNumFrames;
	uint uiCurFrame;
	SParticleFrame *pFrame;
	float *pProperty;
}

bool CEmitterInstance::IsActive() {}

bool CEmitterInstance::IsAlive() {}

void CEmitterInstance::Deactivate(uint32_t uiStepCounter) {
	float fLifeTime;
}

float CEmitterInstance::GetEmissionRate() {}

float CEmitterInstance::GetEmissionRateVar() {}

float CEmitterInstance::GetParticleLifetime() {}

float CEmitterInstance::GetParticleLifetimeVar() {}

float CEmitterInstance::GetParticleStartAlpha() {}

float CEmitterInstance::GetParticleStartAlphaVar() {}

void CEmitterInstance::SetAlphaMultiplier(float fAlpha) {}

void CEmitterInstance::SetTransform(MAm4ref m4Transform) {}

void void ri::chain::unlink<CEmitterInstance, ri::chain::impl::DefaultGroupId>(link<CEmitterInstance,ri::chain::impl::DefaultGroupId> &what) {}

void void ri::chain::unlink<SParticleGroupHeader, ri::chain::impl::DefaultGroupId>(link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> &what) {}

void _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectEmitterInstance.cppTLaaaa() {}
