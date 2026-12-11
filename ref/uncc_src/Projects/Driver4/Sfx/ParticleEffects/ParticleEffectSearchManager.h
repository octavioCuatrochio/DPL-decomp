// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTSEARCHMANAGER_H
#define PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTSEARCHMANAGER_H

struct SAttractorParticleEffect {
	Base m_base;
	Orientation m_orientation;
	RegionId m_region_id;
	InstanceIndex m_instance_index;
	uint16_t m_effect_uid_hi;
	uint16_t m_effect_uid_lo;
	uint16_t m_effect_flags;
	
	SAttractorParticleEffect& operator=();
	SAttractorParticleEffect();
	SAttractorParticleEffect();
	MAv4 GetPosition();
	EAttractorType GetType();
	EAttractorSubType GetSubType();
	MAm4 GetAttractorToWorld();
	MAm4 GetRotation();
	RegionId GetRegionId();
	uint32_t GetInstanceIndex();
	uint32_t GetEffectUID();
	void SetEffectUID();
	uint32_t GetEffectProperties();
	void SetEffectProperties();
};

struct CrcTable {
	unsigned int m_table[256];
};

struct ParticleEffectReference {
	PARTICLE_EFFECT_HANDLE hEffect;
	uint uiCRCId;
	uint32_t uiType;
	MAm4 m4Transform;
};

typedef fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> TEffectList;

struct fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> {
private:
	a16 m_array[225];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	ParticleEffectReference& at();
	ParticleEffectReference& at();
	ParticleEffectReference& operator[]();
	ParticleEffectReference& operator[]();
	ParticleEffectReference* begin();
	ParticleEffectReference* begin();
	ParticleEffectReference* end();
	ParticleEffectReference* end();
	reverse_iterator<ParticleEffectReference *> rbegin();
	reverse_iterator<const ParticleEffectReference *> rbegin();
	reverse_iterator<ParticleEffectReference *> rend();
	reverse_iterator<const ParticleEffectReference *> rend();
	ParticleEffectReference& front();
	ParticleEffectReference& front();
	ParticleEffectReference& back();
	ParticleEffectReference& back();
	void push_back();
	void pop_back();
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy>& operator=();
	void assign();
	ParticleEffectReference* erase();
	ParticleEffectReference* erase();
	void clear();
	ParticleEffectReference* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	ParticleEffectReference* typed_array();
	ParticleEffectReference* typed_array();
	ParticleEffectReference* indexed_pointer();
	ParticleEffectReference* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CParticleEffectSearchManager : IDataObserver {
private:
	MAv4 m_v4PrevSearchPos;
	TEffectList m_EffectList1;
	TEffectList m_EffectList2;
	TEffectList *m_pCurEffectList;
	TEffectList *m_pPrevEffectList;
	
public:
	CParticleEffectSearchManager& operator=();
	CParticleEffectSearchManager();
	CParticleEffectSearchManager();
	/* vtable[1] */ virtual CParticleEffectSearchManager(CParticleEffectSearchManager*, int, void);
	void Draw();
	void Step();
protected:
	void SearchForParticleEffects();
	/* vtable[2] */ virtual void OnDataEvent(void *event_data, void *user_data);
};

extern float PARTICLE_ATTRACTOR_SEARCH_DIST;
extern float PARTICLE_ATTRACTOR_SEARCH_UPDATE_DIST;
extern unsigned int MIN_NUM_DYNAMIC_ATTRACTOR_PARTICLE_EFFECTS;
extern CrcTable _Q29ri_detail33crc2__H1Zv_9ri_detailPCvUiUi_Ui.0$s_table;
extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorParticleEffect> > virtual table[3];
extern __vtbl_ptr_type attractor::ArrayInserterNearest<SAttractorParticleEffect> virtual table[4];
extern __vtbl_ptr_type CParticleEffectSearchManager virtual table[4];
extern __vtbl_ptr_type IDataObserver virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CParticleEffectSearchManager,ESingletonType_ParticleEffectSearchManager,ECageType_End> singleton_particlesearchmanager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CParticleEffectSearchManager::~CParticleEffectSearchManager(int __in_chrg);
unsigned int unsigned int ri_detail::crc2<void>(void *data, unsigned int data_size, unsigned int initial_value);
SObserverData* SObserverData * find<SObserverData *, SObserverData>(SObserverData *__first, SObserverData *__last, SObserverData &__val);
void void __make_heap<SAttractorParticleEffect **, attractor::InserterNearestPred<SAttractorParticleEffect>, SAttractorParticleEffect *, int>(SAttractorParticleEffect **__first, SAttractorParticleEffect **__last, InserterNearestPred<SAttractorParticleEffect> __comp);
void void __pop_heap_aux<SAttractorParticleEffect **, SAttractorParticleEffect *, attractor::InserterNearestPred<SAttractorParticleEffect> >(SAttractorParticleEffect **__first, SAttractorParticleEffect **__last, InserterNearestPred<SAttractorParticleEffect> __comp);
void void __partial_sort<SAttractorParticleEffect **, SAttractorParticleEffect *, attractor::InserterNearestPred<SAttractorParticleEffect> >(SAttractorParticleEffect **__first, SAttractorParticleEffect **__middle, SAttractorParticleEffect **__last, InserterNearestPred<SAttractorParticleEffect> __comp);
void void __introsort_loop<SAttractorParticleEffect **, SAttractorParticleEffect *, int, attractor::InserterNearestPred<SAttractorParticleEffect> >(SAttractorParticleEffect **__first, SAttractorParticleEffect **__last, int __depth_limit, InserterNearestPred<SAttractorParticleEffect> __comp);
void void __final_insertion_sort<SAttractorParticleEffect **, attractor::InserterNearestPred<SAttractorParticleEffect> >(SAttractorParticleEffect **__first, SAttractorParticleEffect **__last, InserterNearestPred<SAttractorParticleEffect> __comp);
SAttractorParticleEffect** SAttractorParticleEffect ** __lower_bound<SAttractorParticleEffect **, float, attractor::InserterNearestPred<SAttractorParticleEffect>, int>(SAttractorParticleEffect **__first, SAttractorParticleEffect **__last, float &__val, InserterNearestPred<SAttractorParticleEffect> __comp);
void IDataObserver::~IDataObserver(int __in_chrg);
void attractor::ArrayInserterNearest<SAttractorParticleEffect>::~ArrayInserterNearest(int __in_chrg);
void attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorParticleEffect> >::AddResult(Base &attractor, float distSq);
creator_function_return_type hamster::CHamsterObjectCreator<CParticleEffectSearchManager, CParticleEffectSearchManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectSearchManager.cpp9Iaaaa();

#endif // PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTSEARCHMANAGER_H
