// STATUS: NOT STARTED

#include "ParticleEffectsManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb13262;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<CParticleEffectManager,hamster::ESingletonType,ESingletonType_ParticleEffectManager,CParticleEffectManager> {
	SHamsterObject_OnHeap<CParticleEffectManager,hamster::ESingletonType,ESingletonType_ParticleEffectManager,CParticleEffectManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CParticleEffectManager,hamster::ESingletonType,ESingletonType_ParticleEffectManager,CParticleEffectManager>,hamster::SHamsterObject_InCage<CParticleEffectManager,hamster::ESingletonType,ESingletonType_ParticleEffectManager,CParticleEffectManager,ECageType_End> > : SHamsterObject_OnHeap<CParticleEffectManager,hamster::ESingletonType,ESingletonType_ParticleEffectManager,CParticleEffectManager> {
};

struct CHamsterObject<CParticleEffectManager,hamster::ESingletonType,ESingletonType_ParticleEffectManager,CParticleEffectManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CParticleEffectManager,hamster::ESingletonType,ESingletonType_ParticleEffectManager,CParticleEffectManager>,hamster::SHamsterObject_InCage<CParticleEffectManager,hamster::ESingletonType,ESingletonType_ParticleEffectManager,CParticleEffectManager,ECageType_End> > {
};

struct CSingleton<CParticleEffectManager,ESingletonType_ParticleEffectManager,ECageType_End> : CHamsterObject<CParticleEffectManager,hamster::ESingletonType,ESingletonType_ParticleEffectManager,CParticleEffectManager,ECageType_End> {
};

struct iterator_common<CParticleEffectInstance,CParticleEffectInstance,ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> > {
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *m_elem;
	
	iterator_common<CParticleEffectInstance,CParticleEffectInstance,ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> >& operator=();
	iterator_common();
	iterator_common();
	iterator_common();
	CParticleEffectInstance* operator->();
	CParticleEffectInstance& operator*();
	iterator_common<CParticleEffectInstance,CParticleEffectInstance,ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> >& operator++();
	iterator_common<CParticleEffectInstance,CParticleEffectInstance,ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> >& operator--();
	iterator_common<CParticleEffectInstance,CParticleEffectInstance,ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> > operator++();
	iterator_common<CParticleEffectInstance,CParticleEffectInstance,ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> > operator--();
};

struct iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> : iterator_common<CParticleEffectInstance,CParticleEffectInstance,ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> > {
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId>& operator=();
	iterator();
	iterator();
	iterator();
	const_iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> operator ri::chain::impl::const_iterator<CParticleEffectInstance, ri::chain::impl::DefaultGroupId>();
};

float PARTICLE_ATTRACTOR_DRAW_DISTANCE = 100.f;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CParticleEffectManager::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CParticleEffectManager::RegisterData,
		/* .__delta2 = */ -28040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CParticleEffectManager::UnRegisterData,
		/* .__delta2 = */ -26184
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet,
		/* .__delta2 = */ -72
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID,
		/* .__delta2 = */ -17408
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CParticleEffectManager::~CParticleEffectManager,
		/* .__delta2 = */ -29528
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CParticleEffectManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CParticleEffectManager::~CParticleEffectManager,
		/* .__delta2 = */ -29528
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -17392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -17376
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleActive,
		/* .__delta2 = */ -31024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleInactive,
		/* .__delta2 = */ -31016
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::~IChunkDataModule,
		/* .__delta2 = */ -28008
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<CParticleEffectManager,ESingletonType_ParticleEffectManager,ECageType_End> particleeffectmanager_singleton;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CParticleEffectManager::~CParticleEffectManager(int __in_chrg) {
	fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy> *this;
	fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy> *this;
	CParticleEffectData *from;
	size_t size;
	CParticleEffectData *to;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void CParticleEffectManager::Step() {
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> itor;
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> end_itor;
}

void CParticleEffectManager::Draw(MAm4ref m4Camera, CAutoPtr<IViewport,int> piViewport) {
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> itor;
	SDrawHelper DrawHelper;
	ELodType eLod;
	MAreal fNearestDist;
	MAreal draw_distance;
	ELodType &lod;
	MAreal &nearest_distance;
}

PARTICLE_EFFECT_HANDLE CParticleEffectManager::AddParticleEffect(CParticleEffectData *pEffect, MAm4ref m4Transform) {
	uint32_t uiNumEffectsLeft;
	uint32_t uiNumEmittersLeft;
	uint32_t uiNumParticlesLeft;
	PARTICLE_EFFECT_HANDLE *this;
	PARTICLE_EFFECT_HANDLE *this;
	PARTICLE_EFFECT_HANDLE *this;
}

bool CParticleEffectManager::PrioritiseEffect(CParticleEffectData *pEffect, MAm4ref m4Transform) {
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> itor;
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> delete_itor;
	MAreal fDist;
	bool bFoundContinuous;
	MAreal result;
	MAreal fNewEffectDist;
	MAm4 *this;
	MAreal result;
	CParticleEffectManager *this;
	CParticleEffectManager *this;
}

void CParticleEffectManager::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	uint *pData;
	uint uiNumEffects;
	uint uiCurEffect;
	CParticleEffectData CurEffect;
	uint uiNumEmitters;
	SEmitterData *pEmitterData;
	uint uiCurEmitter;
	CEmitterData Emitter;
	SParticleFrame *pFrame;
	size_t index;
}

void CParticleEffectManager::PrintData() {
	CParticleEffectData *cur_itor;
	uint32_t uiHighestNumEmitters;
	uint32_t uiHighestNumParticles;
	uint32_t uiLowestNumParticles;
	uint32_t uiHighestNumFrames;
	size_t index;
	uint uiCurEmitter;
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

creator_function_return_type hamster::CHamsterObjectCreator<CParticleEffectManager, CParticleEffectManager>::Create() {
	head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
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

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

CParticleEffectData* CParticleEffectData::CParticleEffectData(CParticleEffectData &_ctor_arg) {
	size_t size;
	size_t size;
}

CParticleEffectManager* CParticleEffectManager::CParticleEffectManager(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
	head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
}

CAutoPtr<CParticleEffectManager,int> CParticleEffectManager::Initialise() {
	creator_function_return_type p;
	CParticleEffectManager *pToCopy;
	CParticleEffectManager *from;
	CParticleEffectManager *p;
	CParticleEffectManager *from;
}

void CParticleEffectManager::Release() {
	head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
	fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy> *this;
	fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy> *this;
	size_t size;
	CParticleEffectData *to;
}

TEffectInstanceChain& CParticleEffectManager::GetEffectDrawChain() {}

uint32_t CParticleEffectManager::GetNumDataEffects() {}

CParticleEffectData* CParticleEffectManager::GetEffectData(uint uiEffectNum) {
	fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy> *this;
	fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy> *this;
}

CParticleEffectData* CParticleEffectManager::GetEffect(Type ParticleId) {
	uint uiNumEffects;
	uint uiCurEffect;
	size_t index;
	size_t index;
}

PARTICLE_EFFECT_HANDLE CParticleEffectManager::AddContinuousParticleEffect(Type ParticleId, MAm4ref m4Transform) {
	CParticleEffectData *pEffect;
	CParticleEffectManager *this;
	Type ParticleId;
	uint uiNumEffects;
	uint uiCurEffect;
	size_t index;
	size_t index;
	PARTICLE_EFFECT_HANDLE *this;
	PARTICLE_EFFECT_HANDLE *this;
}

PARTICLE_EFFECT_HANDLE CParticleEffectManager::AddOneShotParticleEffect(Type ParticleId, MAm4ref m4Transform) {
	CParticleEffectData *pEffect;
	CParticleEffectManager *this;
	Type ParticleId;
	uint uiNumEffects;
	uint uiCurEffect;
	size_t index;
	size_t index;
	PARTICLE_EFFECT_HANDLE *this;
	PARTICLE_EFFECT_HANDLE *this;
}

void CParticleEffectManager::EndParticleEffect(PARTICLE_EFFECT_HANDLE &hEffect) {
	PARTICLE_EFFECT_HANDLE *this;
}

void CParticleEffectManager::RemoveParticleEffect(PARTICLE_EFFECT_HANDLE &hEffect) {
	PARTICLE_EFFECT_HANDLE *this;
}

void CParticleEffectManager::RemoveParticleEffect(CParticleEffectInstance *pInstance) {}

bool CParticleEffectManager::UpdateParticleEffectTransform(PARTICLE_EFFECT_HANDLE &hEffect, MAm4ref m4Transform) {
	PARTICLE_EFFECT_HANDLE *this;
}

void CParticleEffectManager::UnRegisterData() {
	uint uiCurEffect;
	size_t index;
	size_t index;
	fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy> *this;
	fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy> *this;
	size_t size;
	CParticleEffectData *to;
}

void void ri::chain::unlink<CParticleEffectInstance, ri::chain::impl::DefaultGroupId>(link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> &what) {}

bool IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet() {}

uint32 IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID() {
	CChunkDataReceiver *this;
}

CAutoPtr<IChunkDataModule,int> IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule() {}

void IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule() {}

void void hamster::DeleteSingletonObjectVar<CParticleEffectGFXMemoryManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CParticleEffectGFXMemoryManager *p;
	CParticleEffectGFXMemoryManager *pPointer;
	ECageType eCage;
	CParticleEffectGFXMemoryManager *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectsManager.cpphkaaaa() {}
