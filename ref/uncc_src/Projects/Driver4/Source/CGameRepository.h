// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SOURCE_CGAMEREPOSITORY_H
#define PROJECTS_DRIVER4_SOURCE_CGAMEREPOSITORY_H

struct fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	Element& front();
	Element& front();
	Element& back();
	Element& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > {
	static size_t num_segments;
private:
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> m_list;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > m_iter[257];
	
public:
	segmented_list();
	segmented_list(segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> >*, int, void);
	segmented_list();
	size_t size();
	size_t size();
	bool empty();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	Element& front();
	Element& front();
	Element& back();
	Element& back();
	Element& front();
	Element& front();
	Element& back();
	Element& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void remove();
private:
	void adjust_iterators();
};

struct Store<SAttractorCollectable,200> : IStore {
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> m_store;
	
	Store<SAttractorCollectable,200>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorCollectable,200>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct DynamicMap {
private:
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > m_map;
	uint32_t m_issue;
	IStore *m_storage[16];
	Store<SAttractorNone,0> m_store_None;
	Store<SAttractorParkedVehicle,0> m_store_ParkedVehicle;
	Store<SAttractorAntiParking,0> m_store_AntiParking;
	Store<SAttractorTree,0> m_store_Tree;
	Store<SAttractorStreetLight,0> m_store_StreetLight;
	Store<SAttractorTrafficLight,0> m_store_TrafficLight;
	Store<SAttractorSound,0> m_store_Sound;
	Store<SAttractorParticleEffect,0> m_store_ParticleEffect;
	Store<SAttractorVolumeParticleEffect,0> m_store_VolumeParticleEffect;
	Store<SAttractorCollectable,200> m_store_Collectable;
	Store<SAttractorCharacterSnapToLocation,0> m_store_CharacterSnapToLocation;
	Store<SAttractorGunEffect,0> m_store_GunEffect;
	Store<SAttractorGarageDisplayPosition,0> m_store_GarageDisplayPosition;
	Store<SAttractorSoundVolume,0> m_store_SoundVolume;
	Store<SAttractorEnvironmentLight,0> m_store_EnvironmentLight;
	Store<SAttractorParkedPed,0> m_store_ParkedPed;
	
public:
	DynamicMap& operator=();
	DynamicMap();
	DynamicMap(DynamicMap*, int, void);
	DynamicMap();
	void Initialise();
	Handle Add(Base *attractor);
	void Delete(Handle handle);
	void Update(Handle &handle, Base *attractor);
	Base& Get(Handle handle);
	void FindAttractors(Search &search, AccessorObjectBase &accessor);
private:
	uint32_t GetUnclampedGridCoord();
	uint32_t GetSegmentIndex();
	uint32_t GetSegmentIndex();
};

struct IGameRepository : IInterface {
	IGameRepository& operator=();
	IGameRepository();
	IGameRepository();
	/* vtable[1] */ virtual IGameRepository(IGameRepository*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IGameRepository,int> Initialise();
};

struct CAutoPtr<IGameRepository,int> {
	IGameRepository *m_pPointer;
	
	CAutoPtr<IGameRepository,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IGameRepository,int>& operator=();
	IGameRepository* operator->();
	IGameRepository* operator IGameRepository *();
	bool operator<();
};

extern __vtbl_ptr_type CGameRepository virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CGameRepository,ESingletonType_GameRepository,ECageType_End> singleton_gameRepository;
extern SpoolCentre *m_pSpoolCentre;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

void CGameRepository::~CGameRepository(int __in_chrg);
void ri::segmented_list<256, fuz::fixed_list<attractor::dynamic_map::Element, 1000, ri::fuz_container_failure_policy> >::~segmented_list(int __in_chrg);
void attractor::Store<SAttractorCollectable, 200>::~Store(int __in_chrg);
void attractor::DynamicMap::~DynamicMap(int __in_chrg);
void void hamster::DeleteCageSlotObject<AttractorManager>(AttractorManager *ptr, ECageType eCage);
void void hamster::SHamsterDelete::operator()<AttractorManager>(AttractorManager *pPointer);
void void hamster::DeleteSingletonObjectVar<CLifeEnvironment>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IVehicleManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<SpoolableResourceManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CGameTime>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IRuntimeModelManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<AttractorManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CLifeEventDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IChunkDataCoordinator>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CCharacterCategoryManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<HAnimSystem>(ESingletonType eSingletonType);
creator_function_return_type hamster::CHamsterObjectCreator<CGameRepository, IGameRepository>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Source_CGameRepository.cppmCaaaa();

#endif // PROJECTS_DRIVER4_SOURCE_CGAMEREPOSITORY_H
