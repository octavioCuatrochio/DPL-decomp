// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SPOOLING_SPOOLDATAFACTORY_H
#define PROJECTS_DRIVER4_SPOOLING_SPOOLDATAFACTORY_H

struct CAutoPtr<IChunkDataModule,int> {
	IChunkDataModule *m_pPointer;
	
	CAutoPtr<IChunkDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IChunkDataModule,int>& operator=();
	IChunkDataModule* operator->();
	IChunkDataModule* operator IChunkDataModule *();
	bool operator<();
};

struct CAutoPtr<SpoolDataFactory,int> {
	SpoolDataFactory *m_pPointer;
	
	CAutoPtr<SpoolDataFactory,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<SpoolDataFactory,int>& operator=();
	SpoolDataFactory* operator->();
	SpoolDataFactory* operator SpoolDataFactory *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<PropDataModule,int>,6,ri::fuz_container_failure_policy> {
private:
	a4 m_array[6];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<PropDataModule,int>,6,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<PropDataModule,int>& at();
	CAutoPtr<PropDataModule,int>& at();
	CAutoPtr<PropDataModule,int>& operator[]();
	CAutoPtr<PropDataModule,int>& operator[]();
	CAutoPtr<PropDataModule,int>* begin();
	CAutoPtr<PropDataModule,int>* begin();
	CAutoPtr<PropDataModule,int>* end();
	CAutoPtr<PropDataModule,int>* end();
	reverse_iterator<hamster::CAutoPtr<PropDataModule,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<PropDataModule,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<PropDataModule,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<PropDataModule,int> *> rend();
	CAutoPtr<PropDataModule,int>& front();
	CAutoPtr<PropDataModule,int>& front();
	CAutoPtr<PropDataModule,int>& back();
	CAutoPtr<PropDataModule,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<PropDataModule,int>,6,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<PropDataModule,int>* erase();
	CAutoPtr<PropDataModule,int>* erase();
	void clear();
	CAutoPtr<PropDataModule,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<PropDataModule,int>* typed_array();
	CAutoPtr<PropDataModule,int>* typed_array();
	CAutoPtr<PropDataModule,int>* indexed_pointer();
	CAutoPtr<PropDataModule,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<hamster::CAutoPtr<AnimatedObjectDataModule,int>,5,ri::fuz_container_failure_policy> {
private:
	a4 m_array[5];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<AnimatedObjectDataModule,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<AnimatedObjectDataModule,int>& at();
	CAutoPtr<AnimatedObjectDataModule,int>& at();
	CAutoPtr<AnimatedObjectDataModule,int>& operator[]();
	CAutoPtr<AnimatedObjectDataModule,int>& operator[]();
	CAutoPtr<AnimatedObjectDataModule,int>* begin();
	CAutoPtr<AnimatedObjectDataModule,int>* begin();
	CAutoPtr<AnimatedObjectDataModule,int>* end();
	CAutoPtr<AnimatedObjectDataModule,int>* end();
	reverse_iterator<hamster::CAutoPtr<AnimatedObjectDataModule,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<AnimatedObjectDataModule,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<AnimatedObjectDataModule,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<AnimatedObjectDataModule,int> *> rend();
	CAutoPtr<AnimatedObjectDataModule,int>& front();
	CAutoPtr<AnimatedObjectDataModule,int>& front();
	CAutoPtr<AnimatedObjectDataModule,int>& back();
	CAutoPtr<AnimatedObjectDataModule,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<AnimatedObjectDataModule,int>,5,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<AnimatedObjectDataModule,int>* erase();
	CAutoPtr<AnimatedObjectDataModule,int>* erase();
	void clear();
	CAutoPtr<AnimatedObjectDataModule,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<AnimatedObjectDataModule,int>* typed_array();
	CAutoPtr<AnimatedObjectDataModule,int>* typed_array();
	CAutoPtr<AnimatedObjectDataModule,int>* indexed_pointer();
	CAutoPtr<AnimatedObjectDataModule,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<hamster::CAutoPtr<RegionPhysicsDataModule,int>,14,ri::fuz_container_failure_policy> {
private:
	a4 m_array[14];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<RegionPhysicsDataModule,int>,14,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<RegionPhysicsDataModule,int>& at();
	CAutoPtr<RegionPhysicsDataModule,int>& at();
	CAutoPtr<RegionPhysicsDataModule,int>& operator[]();
	CAutoPtr<RegionPhysicsDataModule,int>& operator[]();
	CAutoPtr<RegionPhysicsDataModule,int>* begin();
	CAutoPtr<RegionPhysicsDataModule,int>* begin();
	CAutoPtr<RegionPhysicsDataModule,int>* end();
	CAutoPtr<RegionPhysicsDataModule,int>* end();
	reverse_iterator<hamster::CAutoPtr<RegionPhysicsDataModule,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<RegionPhysicsDataModule,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<RegionPhysicsDataModule,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<RegionPhysicsDataModule,int> *> rend();
	CAutoPtr<RegionPhysicsDataModule,int>& front();
	CAutoPtr<RegionPhysicsDataModule,int>& front();
	CAutoPtr<RegionPhysicsDataModule,int>& back();
	CAutoPtr<RegionPhysicsDataModule,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<RegionPhysicsDataModule,int>,14,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<RegionPhysicsDataModule,int>* erase();
	CAutoPtr<RegionPhysicsDataModule,int>* erase();
	void clear();
	CAutoPtr<RegionPhysicsDataModule,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<RegionPhysicsDataModule,int>* typed_array();
	CAutoPtr<RegionPhysicsDataModule,int>* typed_array();
	CAutoPtr<RegionPhysicsDataModule,int>* indexed_pointer();
	CAutoPtr<RegionPhysicsDataModule,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct DataManagerBase<RegionPhysicsDataModule,14,EFactoryType_RegionPhysicsDataModule> : IChunkDataManager {
protected:
	fixed_vector<hamster::CAutoPtr<RegionPhysicsDataModule,int>,14,ri::fuz_container_failure_policy> m_module;
	
public:
	DataManagerBase<RegionPhysicsDataModule,14,EFactoryType_RegionPhysicsDataModule>& operator=();
	DataManagerBase();
	DataManagerBase();
	/* vtable[1] */ virtual DataManagerBase(DataManagerBase<RegionPhysicsDataModule,14,EFactoryType_RegionPhysicsDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
};

struct RegionPhysicsDataManager : DataManagerBase<RegionPhysicsDataModule,14,EFactoryType_RegionPhysicsDataModule>, DataObservee<1> {
	RegionPhysicsDataManager& operator=();
	RegionPhysicsDataManager();
	RegionPhysicsDataManager();
	/* vtable[1] */ virtual RegionPhysicsDataManager(RegionPhysicsDataManager*, int, void);
	fixed_vector<hamster::CAutoPtr<RegionPhysicsDataModule,int>,14,ri::fuz_container_failure_policy>& GetRegionPhysicsData();
	void RegisterData();
	void UnregisterData();
};

struct fixed_vector<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int>,5,ri::fuz_container_failure_policy> {
private:
	a4 m_array[5];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<SuperRegionPhysicsDataModule,int>& at();
	CAutoPtr<SuperRegionPhysicsDataModule,int>& at();
	CAutoPtr<SuperRegionPhysicsDataModule,int>& operator[]();
	CAutoPtr<SuperRegionPhysicsDataModule,int>& operator[]();
	CAutoPtr<SuperRegionPhysicsDataModule,int>* begin();
	CAutoPtr<SuperRegionPhysicsDataModule,int>* begin();
	CAutoPtr<SuperRegionPhysicsDataModule,int>* end();
	CAutoPtr<SuperRegionPhysicsDataModule,int>* end();
	reverse_iterator<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<SuperRegionPhysicsDataModule,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<SuperRegionPhysicsDataModule,int> *> rend();
	CAutoPtr<SuperRegionPhysicsDataModule,int>& front();
	CAutoPtr<SuperRegionPhysicsDataModule,int>& front();
	CAutoPtr<SuperRegionPhysicsDataModule,int>& back();
	CAutoPtr<SuperRegionPhysicsDataModule,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int>,5,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<SuperRegionPhysicsDataModule,int>* erase();
	CAutoPtr<SuperRegionPhysicsDataModule,int>* erase();
	void clear();
	CAutoPtr<SuperRegionPhysicsDataModule,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<SuperRegionPhysicsDataModule,int>* typed_array();
	CAutoPtr<SuperRegionPhysicsDataModule,int>* typed_array();
	CAutoPtr<SuperRegionPhysicsDataModule,int>* indexed_pointer();
	CAutoPtr<SuperRegionPhysicsDataModule,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct DataManagerBase<SuperRegionPhysicsDataModule,5,EFactoryType_SuperRegionPhysicsDataModule> : IChunkDataManager {
protected:
	fixed_vector<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int>,5,ri::fuz_container_failure_policy> m_module;
	
public:
	DataManagerBase<SuperRegionPhysicsDataModule,5,EFactoryType_SuperRegionPhysicsDataModule>& operator=();
	DataManagerBase();
	DataManagerBase();
	/* vtable[1] */ virtual DataManagerBase(DataManagerBase<SuperRegionPhysicsDataModule,5,EFactoryType_SuperRegionPhysicsDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
};

struct SuperRegionPhysicsDataManager : DataManagerBase<SuperRegionPhysicsDataModule,5,EFactoryType_SuperRegionPhysicsDataModule>, DataObservee<1> {
	SuperRegionPhysicsDataManager& operator=();
	SuperRegionPhysicsDataManager();
	SuperRegionPhysicsDataManager();
	/* vtable[1] */ virtual SuperRegionPhysicsDataManager(SuperRegionPhysicsDataManager*, int, void);
	fixed_vector<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int>,5,ri::fuz_container_failure_policy>& GetSuperRegionPhysicsData();
	MMmodelList* GetModelList();
	void RegisterData();
	void UnregisterData();
};

struct fixed_vector<hamster::CAutoPtr<InstanceDataModule,int>,14,ri::fuz_container_failure_policy> {
private:
	a4 m_array[14];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<InstanceDataModule,int>,14,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<InstanceDataModule,int>& at();
	CAutoPtr<InstanceDataModule,int>& at();
	CAutoPtr<InstanceDataModule,int>& operator[]();
	CAutoPtr<InstanceDataModule,int>& operator[]();
	CAutoPtr<InstanceDataModule,int>* begin();
	CAutoPtr<InstanceDataModule,int>* begin();
	CAutoPtr<InstanceDataModule,int>* end();
	CAutoPtr<InstanceDataModule,int>* end();
	reverse_iterator<hamster::CAutoPtr<InstanceDataModule,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<InstanceDataModule,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<InstanceDataModule,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<InstanceDataModule,int> *> rend();
	CAutoPtr<InstanceDataModule,int>& front();
	CAutoPtr<InstanceDataModule,int>& front();
	CAutoPtr<InstanceDataModule,int>& back();
	CAutoPtr<InstanceDataModule,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<InstanceDataModule,int>,14,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<InstanceDataModule,int>* erase();
	CAutoPtr<InstanceDataModule,int>* erase();
	void clear();
	CAutoPtr<InstanceDataModule,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<InstanceDataModule,int>* typed_array();
	CAutoPtr<InstanceDataModule,int>* typed_array();
	CAutoPtr<InstanceDataModule,int>* indexed_pointer();
	CAutoPtr<InstanceDataModule,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct DataManagerBase<InstanceDataModule,14,EFactoryType_InstanceDataModule> : IChunkDataManager {
protected:
	fixed_vector<hamster::CAutoPtr<InstanceDataModule,int>,14,ri::fuz_container_failure_policy> m_module;
	
public:
	DataManagerBase<InstanceDataModule,14,EFactoryType_InstanceDataModule>& operator=();
	DataManagerBase();
	DataManagerBase();
	/* vtable[1] */ virtual DataManagerBase(DataManagerBase<InstanceDataModule,14,EFactoryType_InstanceDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
};

struct InstanceDataManager : DataManagerBase<InstanceDataModule,14,EFactoryType_InstanceDataModule>, DataObservee<30> {
	InstanceDataManager& operator=();
	InstanceDataManager();
	InstanceDataManager();
	/* vtable[1] */ virtual InstanceDataManager(InstanceDataManager*, int, void);
	fixed_vector<hamster::CAutoPtr<InstanceDataModule,int>,14,ri::fuz_container_failure_policy>& GetInstanceData();
	void RegisterData();
	void UnregisterData();
};

struct fixed_vector<hamster::CAutoPtr<TerrainDataModule,int>,9,ri::fuz_container_failure_policy> {
private:
	a4 m_array[9];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<TerrainDataModule,int>,9,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<TerrainDataModule,int>& at();
	CAutoPtr<TerrainDataModule,int>& at();
	CAutoPtr<TerrainDataModule,int>& operator[]();
	CAutoPtr<TerrainDataModule,int>& operator[]();
	CAutoPtr<TerrainDataModule,int>* begin();
	CAutoPtr<TerrainDataModule,int>* begin();
	CAutoPtr<TerrainDataModule,int>* end();
	CAutoPtr<TerrainDataModule,int>* end();
	reverse_iterator<hamster::CAutoPtr<TerrainDataModule,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<TerrainDataModule,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<TerrainDataModule,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<TerrainDataModule,int> *> rend();
	CAutoPtr<TerrainDataModule,int>& front();
	CAutoPtr<TerrainDataModule,int>& front();
	CAutoPtr<TerrainDataModule,int>& back();
	CAutoPtr<TerrainDataModule,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<TerrainDataModule,int>,9,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<TerrainDataModule,int>* erase();
	CAutoPtr<TerrainDataModule,int>* erase();
	void clear();
	CAutoPtr<TerrainDataModule,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<TerrainDataModule,int>* typed_array();
	CAutoPtr<TerrainDataModule,int>* typed_array();
	CAutoPtr<TerrainDataModule,int>* indexed_pointer();
	CAutoPtr<TerrainDataModule,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct DataManagerBase<TerrainDataModule,9,EFactoryType_TerrainDataModule> : IChunkDataManager {
protected:
	fixed_vector<hamster::CAutoPtr<TerrainDataModule,int>,9,ri::fuz_container_failure_policy> m_module;
	
public:
	DataManagerBase<TerrainDataModule,9,EFactoryType_TerrainDataModule>& operator=();
	DataManagerBase();
	DataManagerBase();
	/* vtable[1] */ virtual DataManagerBase(DataManagerBase<TerrainDataModule,9,EFactoryType_TerrainDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
};

struct TerrainDataManager : DataManagerBase<TerrainDataModule,9,EFactoryType_TerrainDataModule>, DataObservee<1> {
	TerrainDataManager& operator=();
	TerrainDataManager();
	TerrainDataManager();
	/* vtable[1] */ virtual TerrainDataManager(TerrainDataManager*, int, void);
	fixed_vector<hamster::CAutoPtr<TerrainDataModule,int>,9,ri::fuz_container_failure_policy>& GetTerrainData();
	void RegisterData();
	void UnregisterData();
};

struct DataManagerBase<PropDataModule,6,EFactoryType_PropDataModule> : IChunkDataManager {
protected:
	fixed_vector<hamster::CAutoPtr<PropDataModule,int>,6,ri::fuz_container_failure_policy> m_module;
	
public:
	DataManagerBase<PropDataModule,6,EFactoryType_PropDataModule>& operator=();
	DataManagerBase();
	DataManagerBase();
	/* vtable[1] */ virtual DataManagerBase(DataManagerBase<PropDataModule,6,EFactoryType_PropDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
};

struct PropDataManager : DataManagerBase<PropDataModule,6,EFactoryType_PropDataModule>, DataObservee<1> {
	PropDataManager& operator=();
	PropDataManager();
	PropDataManager();
	/* vtable[1] */ virtual PropDataManager(PropDataManager*, int, void);
	fixed_vector<hamster::CAutoPtr<PropDataModule,int>,6,ri::fuz_container_failure_policy>& GetPropData();
	void RegisterData();
	void UnregisterData();
};

struct DataManagerBase<AnimatedObjectDataModule,5,EFactoryType_AnimatedObjectDataModule> : IChunkDataManager {
protected:
	fixed_vector<hamster::CAutoPtr<AnimatedObjectDataModule,int>,5,ri::fuz_container_failure_policy> m_module;
	
public:
	DataManagerBase<AnimatedObjectDataModule,5,EFactoryType_AnimatedObjectDataModule>& operator=();
	DataManagerBase();
	DataManagerBase();
	/* vtable[1] */ virtual DataManagerBase(DataManagerBase<AnimatedObjectDataModule,5,EFactoryType_AnimatedObjectDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
};

struct AnimatedObjectDataManager : DataManagerBase<AnimatedObjectDataModule,5,EFactoryType_AnimatedObjectDataModule>, DataObservee<1> {
	AnimatedObjectDataManager& operator=();
	AnimatedObjectDataManager();
	AnimatedObjectDataManager();
	/* vtable[1] */ virtual AnimatedObjectDataManager(AnimatedObjectDataManager*, int, void);
	fixed_vector<hamster::CAutoPtr<AnimatedObjectDataModule,int>,5,ri::fuz_container_failure_policy>& GetAnimatedObjectData();
	void RegisterData();
	void UnregisterData();
};

struct SpoolDataFactory {
private:
	CAutoPtr<IChunkDataManager,int> m_aRegionDataManagers[8];
	CAutoPtr<IChunkDataManager,int> m_aSuperRegionDataManagers[11];
	CAutoPtr<IChunkDataManager,int> m_aInteriorDataManagers[9];
	CAutoPtr<IChunkDataManager,int> m_aSpooledVehicleDataManagers[6];
	CAutoPtr<IChunkDataManager,int> m_aSpooledMissionDataManagers[3];
	CAutoPtr<IChunkDataManager,int> m_aSpooledCharacterAnimationDataManagers[4];
	CAutoPtr<IChunkDataManager,int> m_aSpooledCharacterSkinDataManagers[2];
	CAutoPtr<IChunkDataManager,int> m_aSpooledAudioDataManagers[2];
	CAutoPtr<IChunkDataManager,int> m_aSpooledTextDataManagers[2];
	CAutoPtr<IChunkDataManager,int> m_aSpooledSubtitleDataManagers[2];
	
public:
	SpoolDataFactory& operator=();
	SpoolDataFactory();
	SpoolDataFactory();
	SpoolDataFactory(SpoolDataFactory*, int, void);
	CAutoPtr<SpoolDataFactory,int> Initialise();
	CAutoPtr<IChunkBuffer,int> CreateChunkBuffer(ESpoolType eSpoolType, size_t buffer_size);
	CAutoPtr<IChunkBuffer,int> CreateChunkerSpoolBuffer(SpooledPackageType package, CAutoPtr<IChunkDataManager,int> spoolLoader, size_t buffer_size);
	void DeleteObject(CAutoPtr<const IChunkBuffer,int> &rpiChunkBuffer);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers> *data;
};

extern __vtbl_ptr_type PropDataManager virtual table[7];
extern __vtbl_ptr_type SuperRegionPhysicsDataManager virtual table[7];
extern __vtbl_ptr_type AnimatedObjectDataManager virtual table[7];
extern __vtbl_ptr_type TerrainDataManager virtual table[7];
extern __vtbl_ptr_type InstanceDataManager virtual table[7];
extern __vtbl_ptr_type RegionPhysicsDataManager virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<SpoolDataFactory,ESingletonType_SpoolDataFactory,ECageType_End> singleton_spoolDataFactory;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

void SpoolDataFactory::~SpoolDataFactory(int __in_chrg);
void VehicleDataManagerBase<IChunkDataManager, 1, IChunkDataModule>::~VehicleDataManagerBase(int __in_chrg);
void VehicleDataManagerBase<IChunkDataManager, 12, IChunkDataModule>::~VehicleDataManagerBase(int __in_chrg);
void fuz::fixed_map<tVehicleModelUID, void *, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::~fixed_map(int __in_chrg);
void TerrainDataManager::~TerrainDataManager(int __in_chrg);
void SuperRegionPhysicsDataManager::~SuperRegionPhysicsDataManager(int __in_chrg);
void RegionPhysicsDataManager::~RegionPhysicsDataManager(int __in_chrg);
void InstanceDataManager::~InstanceDataManager(int __in_chrg);
void PropDataManager::~PropDataManager(int __in_chrg);
void AnimatedObjectDataManager::~AnimatedObjectDataManager(int __in_chrg);
void void hamster::SHamsterDelete::operator()<SceneDataManager>(SceneDataManager *pPointer);
CAutoPtr<IChunkDataModule,int> DataManagerBase<PropDataModule, 6, 51>::CreateModule();
CAutoPtr<PropDataModule,int>* hamster::CAutoPtr<PropDataModule, int> * find<hamster::CAutoPtr<PropDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<PropDataModule,int> *__first, CAutoPtr<PropDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<PropDataModule, 6, 51>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
CAutoPtr<IChunkDataModule,int> DataManagerBase<SuperRegionPhysicsDataModule, 5, 45>::CreateModule();
CAutoPtr<SuperRegionPhysicsDataModule,int>* hamster::CAutoPtr<SuperRegionPhysicsDataModule, int> * find<hamster::CAutoPtr<SuperRegionPhysicsDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<SuperRegionPhysicsDataModule,int> *__first, CAutoPtr<SuperRegionPhysicsDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<SuperRegionPhysicsDataModule, 5, 45>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
CAutoPtr<IChunkDataModule,int> DataManagerBase<AnimatedObjectDataModule, 5, 50>::CreateModule();
CAutoPtr<AnimatedObjectDataModule,int>* hamster::CAutoPtr<AnimatedObjectDataModule, int> * find<hamster::CAutoPtr<AnimatedObjectDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<AnimatedObjectDataModule,int> *__first, CAutoPtr<AnimatedObjectDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<AnimatedObjectDataModule, 5, 50>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
CAutoPtr<IChunkDataModule,int> DataManagerBase<TerrainDataModule, 9, 48>::CreateModule();
CAutoPtr<TerrainDataModule,int>* hamster::CAutoPtr<TerrainDataModule, int> * find<hamster::CAutoPtr<TerrainDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<TerrainDataModule,int> *__first, CAutoPtr<TerrainDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<TerrainDataModule, 9, 48>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
CAutoPtr<IChunkDataModule,int> DataManagerBase<InstanceDataModule, 14, 47>::CreateModule();
CAutoPtr<InstanceDataModule,int>* hamster::CAutoPtr<InstanceDataModule, int> * find<hamster::CAutoPtr<InstanceDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<InstanceDataModule,int> *__first, CAutoPtr<InstanceDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<InstanceDataModule, 14, 47>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
CAutoPtr<IChunkDataModule,int> DataManagerBase<RegionPhysicsDataModule, 14, 46>::CreateModule();
CAutoPtr<RegionPhysicsDataModule,int>* hamster::CAutoPtr<RegionPhysicsDataModule, int> * find<hamster::CAutoPtr<RegionPhysicsDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<RegionPhysicsDataModule,int> *__first, CAutoPtr<RegionPhysicsDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void DataManagerBase<RegionPhysicsDataModule, 14, 46>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
void void hamster::DeleteSingletonObjectVar<SpooledSoundManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IChunkDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CVSCTManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CVO3Manager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IVehicleSpecificationManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<InteriorSceneDataReceiver>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<TerrainDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<ICopRoutefindMap>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IOccluderManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<AttractorRegionDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<ProjectedMeshDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IRoadData>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<AttractorSuperRegionDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<SuperRegionPhysicsDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<RegionPhysicsDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<InstanceDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<PropDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<AnimatedObjectDataManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<SceneDataReceiver>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CGadgetHandler>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CWorldObjectReferencing>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<SceneDataManager>(ESingletonType eSingletonType);
creator_function_return_type hamster::CHamsterObjectCreator<SpoolDataFactory, SpoolDataFactory>::Create();
void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolDataFactory.cppkkbaaa();

#endif // PROJECTS_DRIVER4_SPOOLING_SPOOLDATAFACTORY_H
