// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTGFXMEMORYMANAGER_H
#define PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTGFXMEMORYMANAGER_H

enum EParticleType {
	EParticleType_Line = 0,
	EParticleType_Quad = 1,
	EParticleType_NUM = 2
};

struct link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> {
private:
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *m_next;
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *m_prev;
};

struct SParticleGroupHeader : link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> {
	uint32_t m_uiNumParticles;
	EParticleType m_eType;
	PI_MODEL_HANDLE m_hParticleModel;
};

typedef head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> TParticleEffectBlockChain;

struct head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> : link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> {
	head(head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId>*, int, void);
	head();
	const_iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> begin();
	iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> begin();
	const_iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> end();
	iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> end();
	SParticleGroupHeader& front();
	SParticleGroupHeader& front();
	SParticleGroupHeader& back();
	SParticleGroupHeader& back();
	bool empty();
	void clear();
	iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> insert();
	iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> insert();
	iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> erase();
	iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> erase();
	size_t size();
	void push_front();
	void push_back();
	void splice();
	void splice();
private:
	head();
	head<SParticleGroupHeader,ri::chain::impl::DefaultGroupId>& operator=();
};

struct const_iterator<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> : iterator_common<SParticleGroupHeader,const SParticleGroupHeader,const ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> > {
};

struct link<CEmitterInstance,ri::chain::impl::DefaultGroupId> {
private:
	link<CEmitterInstance,ri::chain::impl::DefaultGroupId> *m_next;
	link<CEmitterInstance,ri::chain::impl::DefaultGroupId> *m_prev;
};

typedef head<CEmitterInstance,ri::chain::impl::DefaultGroupId> TEmitterInstanceChain;

struct link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> {
private:
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *m_next;
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *m_prev;
};

struct head<CEmitterInstance,ri::chain::impl::DefaultGroupId> : link<CEmitterInstance,ri::chain::impl::DefaultGroupId> {
	head(head<CEmitterInstance,ri::chain::impl::DefaultGroupId>*, int, void);
	head();
	const_iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> begin();
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> begin();
	const_iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> end();
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> end();
	CEmitterInstance& front();
	CEmitterInstance& front();
	CEmitterInstance& back();
	CEmitterInstance& back();
	bool empty();
	void clear();
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> insert();
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> insert();
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> erase();
	iterator<CEmitterInstance,ri::chain::impl::DefaultGroupId> erase();
	size_t size();
	void push_front();
	void push_back();
	void splice();
	void splice();
private:
	head();
	head<CEmitterInstance,ri::chain::impl::DefaultGroupId>& operator=();
};

typedef head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> TEffectInstanceChain;

struct head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> : link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> {
	head(head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId>*, int, void);
	head();
	const_iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> begin();
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> begin();
	const_iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> end();
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> end();
	CParticleEffectInstance& front();
	CParticleEffectInstance& front();
	CParticleEffectInstance& back();
	CParticleEffectInstance& back();
	bool empty();
	void clear();
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> insert();
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> insert();
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> erase();
	iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> erase();
	size_t size();
	void push_front();
	void push_back();
	void splice();
	void splice();
private:
	head();
	head<CParticleEffectInstance,ri::chain::impl::DefaultGroupId>& operator=();
};

struct CParticleEffectGFXMemoryManager {
private:
	CAutoPtr<IModelContainer,int> m_piParticlesMC;
	TParticleEffectBlockChain m_Size20QuadBlockChain;
	TParticleEffectBlockChain m_Size50QuadBlockChain;
	TParticleEffectBlockChain m_Size100QuadBlockChain;
	TParticleEffectBlockChain m_Size250QuadBlockChain;
	TParticleEffectBlockChain m_Size20LineBlockChain;
	TParticleEffectBlockChain m_Size50LineBlockChain;
	TParticleEffectBlockChain m_Size100LineBlockChain;
	TParticleEffectBlockChain m_Size250LineBlockChain;
	TEmitterInstanceChain m_EmitterInstanceChain;
	TEffectInstanceChain m_EffectInstanceChain;
	SParticleGroupHeader m_Size20QuadBlocks[60];
	SParticleGroupHeader m_Size50QuadBlocks[25];
	SParticleGroupHeader m_Size100QuadBlocks[10];
	SParticleGroupHeader m_Size250QuadBlocks[4];
	uint32_t m_uiTotalNumParticlesFree;
	CEmitterInstance m_ParticleEmitterInstances[90];
	CParticleEffectInstance m_ParticleEffectInstances[45];
	
public:
	CParticleEffectGFXMemoryManager& operator=();
	CParticleEffectGFXMemoryManager();
	CParticleEffectGFXMemoryManager();
	CParticleEffectGFXMemoryManager(CParticleEffectGFXMemoryManager*, int, void);
	void Initialise();
	CAutoPtr<IModelContainer,int> GetModelContainer();
	uint32_t NumEffectsAvailable();
	uint32_t NumEmittersAvailable();
	uint32_t NumParticlesAvailable();
	void ReleaseParticleGroupBlocks(TParticleEffectBlockChain &MemBlockChain);
	void ReleaseEmitterMemory(CEmitterInstance &EmitterInst);
	void ReleaseEffectMemory(CParticleEffectInstance &EffectInst);
	bool AllocateEffectMemory(TEffectInstanceChain &MemBlockChain);
	bool AllocateEmitterMemory(TEmitterInstanceChain &MemBlockChain);
	bool AllocateParticleGroupBlocks(uint uiNumParticles, TParticleEffectBlockChain *pMemBlockChain);
private:
	void CreateParticleEffectInstances();
	void CreateParticleEmitterInstances();
	void BeginModelContainerCreation();
	void CreateParticleGroups(uint32_t uiNumGroups, uint32_t uiNumParticles, TParticleEffectBlockChain &Chain, SParticleGroupHeader *pParticleGroupHeader, EParticleType eType);
	void CreateParticleGroup(uint32_t uiNumParticles, TParticleEffectBlockChain &Chain, SParticleGroupHeader *pParticleGroupHeader, EParticleType eType);
	void EndModelContainerCreation();
	void ClearParticleBlock(SParticleGroupHeader *pParticleGroupHeader);
};

extern __vtbl_ptr_type CDeleteRuntimeModelContainer virtual table[4];
extern CSingleton<CParticleEffectGFXMemoryManager,ESingletonType_ParticleEffectGFXMemoryManager,ECageType_End> particleeffectgfxmemorymanager_singleton;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CParticleEffectGFXMemoryManager::~CParticleEffectGFXMemoryManager(int __in_chrg);
void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg);
void void ri::chain::unlink<SParticleGroupHeader, ri::chain::impl::DefaultGroupId>(link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> &what);
void void ri::chain::unlink<CEmitterInstance, ri::chain::impl::DefaultGroupId>(link<CEmitterInstance,ri::chain::impl::DefaultGroupId> &what);
void void ri::chain::unlink<CParticleEffectInstance, ri::chain::impl::DefaultGroupId>(link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> &what);
void void ri::chain::insert<SParticleGroupHeader, ri::chain::impl::DefaultGroupId>(link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> &where, link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> &what);
creator_function_return_type hamster::CHamsterObjectCreator<CParticleEffectGFXMemoryManager, CParticleEffectGFXMemoryManager>::Create();
void void ri::chain::insert<CParticleEffectInstance, ri::chain::impl::DefaultGroupId>(link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> &where, link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> &what);
void void ri::chain::insert<CEmitterInstance, ri::chain::impl::DefaultGroupId>(link<CEmitterInstance,ri::chain::impl::DefaultGroupId> &where, link<CEmitterInstance,ri::chain::impl::DefaultGroupId> &what);
void _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectGfxMemoryManager.cppsraaaa();

#endif // PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTGFXMEMORYMANAGER_H
