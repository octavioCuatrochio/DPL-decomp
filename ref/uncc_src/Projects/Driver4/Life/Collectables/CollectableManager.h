// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_COLLECTABLES_COLLECTABLEMANAGER_H
#define PROJECTS_DRIVER4_LIFE_COLLECTABLES_COLLECTABLEMANAGER_H

typedef Handle AttractorHandle;

struct CAutoPtr<CLifeActor_Collectable,int> {
	CLifeActor_Collectable *m_pPointer;
	
	CAutoPtr<CLifeActor_Collectable,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeActor_Collectable,int>& operator=();
	CLifeActor_Collectable* operator->();
	CLifeActor_Collectable* operator CLifeActor_Collectable *();
	bool operator<();
};

struct SCollectableObject {
	MAm4 m_matrix;
	int m_collectableType;
	AttractorHandle m_attractorHandle;
	PI_HANDLE m_modelHandle;
	Handle m_propHandle;
	bool m_bDisplay;
	MAreal m_value;
	MAreal m_respawnTime;
	CAutoPtr<CLifeActor_Collectable,int> m_pOwner;
	MAreal m_internalCounter;
};

struct fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a16 m_array[768];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static SCollectableObject& get_node_value(/* parameters unknown */);
	static SCollectableObject& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<SCollectableObject,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<SCollectableObject,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	SCollectableObject& front();
	SCollectableObject& front();
	SCollectableObject& back();
	SCollectableObject& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct CCollectableManager : ICallbackReceiver {
private:
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> m_collectableObjects;
	CAutoPtr<ICamera,int> m_pCamera;
	MAreal m_cameraTimer;
	MAreal m_SpinVal;
	PARTICLE_EFFECT_HANDLE m_CollectEffect;
	LocalisedString m_CollectedTokenString;
	MAreal m_stringTimer;
	int m_flashTimer;
	
public:
	CCollectableManager& operator=();
	CCollectableManager();
	CCollectableManager();
	/* vtable[1] */ virtual CCollectableManager(CCollectableManager*, int, void);
	void Initialise();
	void RespawnCollectible(SCollectableObject &_object);
	void CollectCollectible(uint64 _UID);
	void RespawnCollectible();
	void CollectCollectible();
	void Step();
	void Draw(CAutoPtr<IViewport,int> piViewport);
	AttractorHandle AddCollectable(MAm4ref matrix, int type, MAreal value, MAreal respawnTime, bool physical, CAutoPtr<CLifeActor_Collectable,int> pOwner);
	void RemoveCollectable(CAutoPtr<CLifeActor_Collectable,int> toRemove);
	MAv4 GetCollectablePosition(CAutoPtr<const CLifeActor_Collectable,int> owner);
	void RemoveDroppedCollectables();
private:
	void DeleteCollectable(SCollectableObject &object);
	bool CollectableAction(SCollectableObject &object);
	bool HealthPickup(SCollectableObject &object);
	bool WeaponPickup(SCollectableObject &object);
	bool CheatTokenPickup(SCollectableObject &object);
	void SetupThrillCam();
	void StopThrillCam();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	SCollectableObject& operator*();
	SCollectableObject* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject, 96, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	SCollectableObject& operator*();
	SCollectableObject* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type attractor::Nearest<attractor::Base> virtual table[4];
extern __vtbl_ptr_type wipe::fade_from_colour virtual table[5];
extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CCollectableManager,ESingletonType_CollectableManager,ECageType_End> singleton_collectableManaer;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type CCollectableManager virtual table[8];
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;
extern __vtbl_ptr_type prop::ICallbackReceiver virtual table[8];

Handle CreateProp(MAm4ref _matrix, PI_HANDLE _handle, ICallbackReceiver *pCallback);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void wipe::fade_from_colour::~fade_from_colour(int __in_chrg);
void fuz::fixed_list<SCollectableObject, 96, ri::fuz_container_failure_policy>::push_back(SCollectableObject &val);
void attractor::Nearest<attractor::Base>::~Nearest(int __in_chrg);
EWeapons ConvertFlagToWeaponEnum(uint gadgetID);
void ri::singleton<SLifeEventDebugging>::destroy_node();
void void hamster::SHamsterDelete::operator()<ICamera>(ICamera *pPointer);
void attractor::Nearest<attractor::Base>::AddResult(Base &attractor, float distSq_2d);
void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq);
creator_function_return_type hamster::CHamsterObjectCreator<CCollectableManager, CCollectableManager>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void CCollectableManager::~CCollectableManager(int __in_chrg);
void prop::ICallbackReceiver::~ICallbackReceiver(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_Collectables_CollectableManager.cppjEaaaa();

#endif // PROJECTS_DRIVER4_LIFE_COLLECTABLES_COLLECTABLEMANAGER_H
