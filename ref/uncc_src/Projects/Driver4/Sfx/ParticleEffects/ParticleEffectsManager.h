// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTSMANAGER_H
#define PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTSMANAGER_H

struct fixed_vector<CEmitterData,10,ri::fuz_container_failure_policy> {
private:
	a4 m_array[130];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CEmitterData,10,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CEmitterData& at();
	CEmitterData& at();
	CEmitterData& operator[]();
	CEmitterData& operator[]();
	CEmitterData* begin();
	CEmitterData* begin();
	CEmitterData* end();
	CEmitterData* end();
	reverse_iterator<CEmitterData *> rbegin();
	reverse_iterator<const CEmitterData *> rbegin();
	reverse_iterator<CEmitterData *> rend();
	reverse_iterator<const CEmitterData *> rend();
	CEmitterData& front();
	CEmitterData& front();
	CEmitterData& back();
	CEmitterData& back();
	void push_back();
	void pop_back();
	fixed_vector<CEmitterData,10,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CEmitterData* erase();
	CEmitterData* erase();
	void clear();
	CEmitterData* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CEmitterData* typed_array();
	CEmitterData* typed_array();
	CEmitterData* indexed_pointer();
	CEmitterData* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CParticleEffectData {
private:
	SParticleEffect *m_pHeader;
	fixed_vector<CEmitterData,10,ri::fuz_container_failure_policy> m_Emitters;
	
public:
	CParticleEffectData& operator=();
	CParticleEffectData(CParticleEffectData &_ctor_arg);
	CParticleEffectData();
	CParticleEffectData(CParticleEffectData*, int, void);
	void SetID();
	void AddEmitterData(CEmitterData &Emitter);
	void ClearData();
	bool IsValid();
	bool IsContinuous();
	bool IsMidPointStart();
	SParticleEffect* GetHeader();
	CEmitterData* GetEmitterData(uint uiEmitterNum);
	uint32_t GetID();
	uint32_t GetNumEmitters();
	uint32_t GetMaxNumParticles();
};

struct PARTICLE_EFFECT_HANDLE {
private:
	CParticleEffectInstance *m_pEffect;
	uint32_t m_uiEffectIssueNum;
	
public:
	PARTICLE_EFFECT_HANDLE& operator=();
	PARTICLE_EFFECT_HANDLE();
	PARTICLE_EFFECT_HANDLE();
	bool IsValid();
private:
	PARTICLE_EFFECT_HANDLE();
};

struct fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy> {
private:
	a4 m_array[6600];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CParticleEffectData& at();
	CParticleEffectData& at();
	CParticleEffectData& operator[]();
	CParticleEffectData& operator[]();
	CParticleEffectData* begin();
	CParticleEffectData* begin();
	CParticleEffectData* end();
	CParticleEffectData* end();
	reverse_iterator<CParticleEffectData *> rbegin();
	reverse_iterator<const CParticleEffectData *> rbegin();
	reverse_iterator<CParticleEffectData *> rend();
	reverse_iterator<const CParticleEffectData *> rend();
	CParticleEffectData& front();
	CParticleEffectData& front();
	CParticleEffectData& back();
	CParticleEffectData& back();
	void push_back();
	void pop_back();
	fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CParticleEffectData* erase();
	CParticleEffectData* erase();
	void clear();
	CParticleEffectData* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CParticleEffectData* typed_array();
	CParticleEffectData* typed_array();
	CParticleEffectData* indexed_pointer();
	CParticleEffectData* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CParticleEffectManager : IChunkDataReceiverTemplate<IChunkDataModule> {
private:
	CAutoPtr<IModelContainer,int> m_piParticlesMC;
	TEffectInstanceChain m_EffectsDrawChain;
	fixed_vector<CParticleEffectData,50,ri::fuz_container_failure_policy> m_EffectsData;
	bool m_bStepCalled;
	uint32_t m_uiStepCounter;
	
public:
	CParticleEffectManager& operator=();
	CParticleEffectManager(int __in_chrg);
	CParticleEffectManager();
	/* vtable[1] */ virtual CParticleEffectManager(CParticleEffectManager*, int, void);
	CAutoPtr<CParticleEffectManager,int> Initialise();
	void Release();
	void Step();
	void Draw(MAm4ref m4Camera, CAutoPtr<IViewport,int> piViewport);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	TEffectInstanceChain& GetEffectDrawChain();
	uint32_t GetNumDataEffects();
	CParticleEffectData* GetEffectData(uint uiEffectNum);
	CParticleEffectData* GetEffect(Type ParticleId);
	PARTICLE_EFFECT_HANDLE AddContinuousParticleEffect(Type ParticleId, MAm4ref m4Transform);
	PARTICLE_EFFECT_HANDLE AddOneShotParticleEffect(Type ParticleId, MAm4ref m4Transform);
	void RemoveParticleEffect(CParticleEffectInstance *pInstance);
	void EndParticleEffect(PARTICLE_EFFECT_HANDLE &hEffect);
	bool UpdateParticleEffectTransform(PARTICLE_EFFECT_HANDLE &hEffect, MAm4ref m4Transform);
private:
	PARTICLE_EFFECT_HANDLE AddParticleEffect(CParticleEffectData *pEffect, MAm4ref m4Transform);
	void RemoveParticleEffect();
	bool PrioritiseEffect(CParticleEffectData *pEffect, MAm4ref m4Transform);
	void PrintData();
};

struct CAutoPtr<CParticleEffectManager,int> {
	CParticleEffectManager *m_pPointer;
	
	CAutoPtr<CParticleEffectManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CParticleEffectManager,int>& operator=();
	CParticleEffectManager* operator->();
	CParticleEffectManager* operator CParticleEffectManager *();
	bool operator<();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Type {
	Invalid = 0,
	BarrelFire = 378342023,
	BarrelFireHit = 378342024,
	Bubbles = 378342038,
	CigaretteSmoke = 378342026,
	CrashBarrelSplash = 381987546,
	DustLarge = 383564403,
	DustRise = 378342074,
	DustSmall = 383565840,
	Fire = 377007022,
	FireHydrantWater = 378342029,
	FlareLarge = 378342035,
	Flies = 378342033,
	GlassShards = 378342030,
	HelicopterDamage = 378342071,
	HelicopterDust = 378342042,
	HelicopterSmoke = 383717715,
	HotdogStandDebris = 378342032,
	Nitro = 381196453,
	PedBloodImpact = 378342039,
	RedFlare = 382648747,
	SfxBulletImpact = 378342044,
	SfxDebris = 378342048,
	SfxDebrisSmoke = 378342050,
	SfxEngineSmoke = 378342051,
	SfxExhaustSmoke = 378342053,
	SfxExplosion = 378342054,
	SfxGlassSmash = 378342056,
	SfxGrenadeSmokeTrail = 378342057,
	SfxSmokeTrail = 378342059,
	SfxSplash = 378342060,
	SmokeLarge = 377007023,
	SmokeSmall = 378342065,
	SparksFalling = 378342066,
	SteamFalling = 378342081,
	SteamFalling02 = 378342041,
	SteamLarge = 378342068,
	SteamNow = 382404151,
	SteamSmall = 378342069,
	TokenStars = 378342036,
	TreeLeavesNOW = 378342072,
	WaterDrip = 378342047,
	WaterSpray = 378342045
};

struct const_iterator<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> : iterator_common<CParticleEffectInstance,const CParticleEffectInstance,const ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> > {
};

extern float PARTICLE_ATTRACTOR_DRAW_DISTANCE;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CParticleEffectManager::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type CParticleEffectManager virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CParticleEffectManager,ESingletonType_ParticleEffectManager,ECageType_End> particleeffectmanager_singleton;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CParticleEffectManager::~CParticleEffectManager(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
creator_function_return_type hamster::CHamsterObjectCreator<CParticleEffectManager, CParticleEffectManager>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void void ri::chain::unlink<CParticleEffectInstance, ri::chain::impl::DefaultGroupId>(link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> &what);
void void hamster::DeleteSingletonObjectVar<CParticleEffectGFXMemoryManager>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectsManager.cpphkaaaa();

#endif // PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTSMANAGER_H
