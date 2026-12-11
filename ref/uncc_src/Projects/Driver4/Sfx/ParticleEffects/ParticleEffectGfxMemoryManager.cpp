// STATUS: NOT STARTED

#include "ParticleEffectGfxMemoryManager.h"

struct SHamsterObject_OnHeap<CParticleEffectGFXMemoryManager,hamster::ESingletonType,ESingletonType_ParticleEffectGFXMemoryManager,CParticleEffectGFXMemoryManager> {
	SHamsterObject_OnHeap<CParticleEffectGFXMemoryManager,hamster::ESingletonType,ESingletonType_ParticleEffectGFXMemoryManager,CParticleEffectGFXMemoryManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CParticleEffectGFXMemoryManager,hamster::ESingletonType,ESingletonType_ParticleEffectGFXMemoryManager,CParticleEffectGFXMemoryManager>,hamster::SHamsterObject_InCage<CParticleEffectGFXMemoryManager,hamster::ESingletonType,ESingletonType_ParticleEffectGFXMemoryManager,CParticleEffectGFXMemoryManager,ECageType_End> > : SHamsterObject_OnHeap<CParticleEffectGFXMemoryManager,hamster::ESingletonType,ESingletonType_ParticleEffectGFXMemoryManager,CParticleEffectGFXMemoryManager> {
};

struct CHamsterObject<CParticleEffectGFXMemoryManager,hamster::ESingletonType,ESingletonType_ParticleEffectGFXMemoryManager,CParticleEffectGFXMemoryManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CParticleEffectGFXMemoryManager,hamster::ESingletonType,ESingletonType_ParticleEffectGFXMemoryManager,CParticleEffectGFXMemoryManager>,hamster::SHamsterObject_InCage<CParticleEffectGFXMemoryManager,hamster::ESingletonType,ESingletonType_ParticleEffectGFXMemoryManager,CParticleEffectGFXMemoryManager,ECageType_End> > {
};

struct CSingleton<CParticleEffectGFXMemoryManager,ESingletonType_ParticleEffectGFXMemoryManager,ECageType_End> : CHamsterObject<CParticleEffectGFXMemoryManager,hamster::ESingletonType,ESingletonType_ParticleEffectGFXMemoryManager,CParticleEffectGFXMemoryManager,ECageType_End> {
};

__vtbl_ptr_type CDeleteRuntimeModelContainer virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer,
		/* .__delta2 = */ -12392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeleteRuntimeModelContainer::AreYouDoneYet,
		/* .__delta2 = */ -12344
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CParticleEffectGFXMemoryManager,ESingletonType_ParticleEffectGFXMemoryManager,ECageType_End> particleeffectgfxmemorymanager_singleton;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

CParticleEffectGFXMemoryManager* CParticleEffectGFXMemoryManager::CParticleEffectGFXMemoryManager() {
	CAutoPtr<IModelContainer,int> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<CEmitterInstance,ri::chain::impl::DefaultGroupId> *this;
	link<CEmitterInstance,ri::chain::impl::DefaultGroupId> *this;
	head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
}

void CParticleEffectGFXMemoryManager::~CParticleEffectGFXMemoryManager(int __in_chrg) {
	CAutoPtr<IModelContainer,int> *this;
	CAutoPtr<IModelContainer,int> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	SParticleGroupHeader *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	SParticleGroupHeader *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	SParticleGroupHeader *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	SParticleGroupHeader *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
}

bool CParticleEffectGFXMemoryManager::AllocateParticleGroupBlocks(uint uiNumParticles, TParticleEffectBlockChain *pMemBlockChain) {
	int32_t iNumSize20Blocks;
	int32_t iNumSize50Blocks;
	int32_t iNumSize100Blocks;
	int32_t iNumSize250Blocks;
	uint32_t uiNumParticlesAdded;
	uint uiCurMemTotal;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	int32_t iCur20Block;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	int32_t iCur50Block;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	int32_t iCur100Block;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	int32_t iCur250Block;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
}

void CParticleEffectGFXMemoryManager::ClearParticleBlock(SParticleGroupHeader *pParticleGroupHeader) {
	SUpdateParticle UpdateParticles;
	SParticle Particle;
	uint32_t uiCurParticle;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg) {
	ITask *this;
	IInterface *this;
}

bool CDeleteRuntimeModelContainer::AreYouDoneYet() {
	bool bDone;
	CAutoPtr<IModelContainer,int> *this;
}

uint32_t CParticleEffectGFXMemoryManager::NumEffectsAvailable() {
	head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *i;
}

uint32_t CParticleEffectGFXMemoryManager::NumEmittersAvailable() {
	head<CEmitterInstance,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<CEmitterInstance,ri::chain::impl::DefaultGroupId> *i;
}

uint32_t CParticleEffectGFXMemoryManager::NumParticlesAvailable() {
	uint uiNumVerySmallParticleGroups;
	uint uiNumSmallParticleGroups;
	uint uiNumMediumParticleGroups;
	uint uiNumLargeParticleGroups;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
	size_t count;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *i;
}

void CParticleEffectGFXMemoryManager::Initialise() {}

CAutoPtr<IModelContainer,int> CParticleEffectGFXMemoryManager::GetModelContainer() {}

void CParticleEffectGFXMemoryManager::CreateParticleEffectInstances() {
	uint32_t uiCurEffectInst;
}

void CParticleEffectGFXMemoryManager::CreateParticleEmitterInstances() {
	uint32_t uiCurEmitterInst;
}

void CParticleEffectGFXMemoryManager::BeginModelContainerCreation() {
	CAutoPtr<IModelContainer,int> *this;
}

void CParticleEffectGFXMemoryManager::CreateParticleGroups(uint32_t uiNumGroups, uint32_t uiNumParticles, TParticleEffectBlockChain &Chain, SParticleGroupHeader *pParticleGroupHeader, EParticleType eType) {
	uint uiCurGroup;
}

void CParticleEffectGFXMemoryManager::CreateParticleGroup(uint32_t uiNumParticles, TParticleEffectBlockChain &Chain, SParticleGroupHeader *pParticleGroupHeader, EParticleType eType) {
	SParticleGroup ParticleGroup;
	CAutoPtr<IModelContainer,int> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> &what;
}

void CParticleEffectGFXMemoryManager::EndModelContainerCreation() {}

bool CParticleEffectGFXMemoryManager::AllocateEmitterMemory(TEmitterInstanceChain &MemBlockChain) {
	head<CEmitterInstance,ri::chain::impl::DefaultGroupId> *this;
	head<CEmitterInstance,ri::chain::impl::DefaultGroupId> *this;
}

bool CParticleEffectGFXMemoryManager::AllocateEffectMemory(TEffectInstanceChain &MemBlockChain) {
	head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
	head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *this;
}

void CParticleEffectGFXMemoryManager::ReleaseParticleGroupBlocks(TParticleEffectBlockChain &MemBlockChain) {
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *this;
}

void CParticleEffectGFXMemoryManager::ReleaseEmitterMemory(CEmitterInstance &EmitterInst) {}

void CParticleEffectGFXMemoryManager::ReleaseEffectMemory(CParticleEffectInstance &EffectInst) {}

void void ri::chain::unlink<SParticleGroupHeader, ri::chain::impl::DefaultGroupId>(link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> &what) {}

void void ri::chain::unlink<CEmitterInstance, ri::chain::impl::DefaultGroupId>(link<CEmitterInstance,ri::chain::impl::DefaultGroupId> &what) {}

void void ri::chain::unlink<CParticleEffectInstance, ri::chain::impl::DefaultGroupId>(link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> &what) {}

void void ri::chain::insert<SParticleGroupHeader, ri::chain::impl::DefaultGroupId>(link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> &where, link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> &what) {}

creator_function_return_type hamster::CHamsterObjectCreator<CParticleEffectGFXMemoryManager, CParticleEffectGFXMemoryManager>::Create() {}

void void ri::chain::insert<CParticleEffectInstance, ri::chain::impl::DefaultGroupId>(link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> &where, link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> &what) {}

void void ri::chain::insert<CEmitterInstance, ri::chain::impl::DefaultGroupId>(link<CEmitterInstance,ri::chain::impl::DefaultGroupId> &where, link<CEmitterInstance,ri::chain::impl::DefaultGroupId> &what) {}

void _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectGfxMemoryManager.cppsraaaa() {}
