// STATUS: NOT STARTED

#include "CVehicleSpecificationManager.h"

enum EVehicleSpecificationDataEvent {
	EVehicleSpecificationDataEvent_Registered = 0,
	EVehicleSpecificationDataEvent_Unregistered = 1
};

struct VehicleSpecificationDataEvent {
	EVehicleSpecificationDataEvent m_event;
	uint m_container_id;
};

struct IVehicleSpecificationManager_Data : IVehicleSpecificationManager, DataObservee<1> {
	IVehicleSpecificationManager_Data& operator=();
	IVehicleSpecificationManager_Data();
	IVehicleSpecificationManager_Data();
	/* vtable[1] */ virtual IVehicleSpecificationManager_Data(IVehicleSpecificationManager_Data*, int, void);
	/* vtable[22] */ virtual void RegisterSpoolableVehicleSet();
	/* vtable[23] */ virtual void AddVehicleType();
	/* vtable[24] */ virtual void AddVehicleType();
	/* vtable[25] */ virtual void RemoveVehicleType();
};

struct VehicleDataManagerBase<IVehicleSpecificationManager_Data,12,IChunkDataModule> : IVehicleSpecificationManager_Data {
private:
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> m_lModules;
	EFactoryType m_eModuleType;
	ESpoolType m_eSpoolType;
	
public:
	VehicleDataManagerBase<IVehicleSpecificationManager_Data,12,IChunkDataModule>& operator=();
	VehicleDataManagerBase();
	/* vtable[1] */ virtual VehicleDataManagerBase(VehicleDataManagerBase<IVehicleSpecificationManager_Data,12,IChunkDataModule>*, int, void);
	VehicleDataManagerBase();
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	ESpoolType GetSpoolType();
};

struct CAutoPtr<IVehicleSpecification,int> {
	IVehicleSpecification *m_pPointer;
	
	CAutoPtr<IVehicleSpecification,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IVehicleSpecification,int>& operator=();
	IVehicleSpecification* operator->();
	IVehicleSpecification* operator IVehicleSpecification *();
	bool operator<();
};

struct sSpecificationInfo {
	CAutoPtr<IVehicleSpecification,int> piSpec;
	int outgoing;
	bool spooled;
	bool available;
};

struct pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo> {
	tVehicleModelUID first;
	sSpecificationInfo second;
};

struct fixed_node<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo> value;
};

struct fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[72];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>& get_node_value(/* parameters unknown */);
	static pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>& front();
	pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>& front();
	pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>& back();
	pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> m_list;
	less<tVehicleModelUID> m_compare;
	
public:
	fixed_map(fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	sSpecificationInfo& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<tVehicleModelUID> key_comp();
	value_compare value_comp();
};

struct CVehicleSpecificationManager_Proper : VehicleDataManagerBase<IVehicleSpecificationManager_Data,12,IChunkDataModule> {
private:
	CFileChunker *m_pSpoolableChunkSet;
	fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> m_mVehicleSpecifications;
	
public:
	CVehicleSpecificationManager_Proper& operator=();
	CVehicleSpecificationManager_Proper();
	CVehicleSpecificationManager_Proper();
	/* vtable[1] */ virtual CVehicleSpecificationManager_Proper(CVehicleSpecificationManager_Proper*, int, void);
	/* vtable[22] */ virtual void RegisterSpoolableVehicleSet(CFileChunker *pChunkSet);
	/* vtable[23] */ virtual void AddVehicleType(SOldVehicleHierarchyHeader *pHeader, uint nContainerID);
	/* vtable[24] */ virtual void AddVehicleType();
private:
	void CoreAddVehicleType(tVehicleModelUID tVehicleModelUID, SOldVehicleHierarchyHeader *pHeader, uint nContainerID);
public:
	/* vtable[25] */ virtual void RemoveVehicleType(SOldVehicleHierarchyHeader *pHeader);
	void SortOfUnloadVehicleType(tVehicleModelUID tVehicleModelUID);
	/* vtable[10] */ virtual int FindSpoolableVehicleChunk(tVehicleModelUID type);
	/* vtable[6] */ virtual bool IsVehicleLoaded(tVehicleModelUID type);
	/* vtable[7] */ virtual bool IsVehicleSpoolable(tVehicleModelUID type);
	/* vtable[8] */ virtual CAutoPtr<const IVehicleSpecification,int> GetVehicleSpecification(tVehicleModelUID tVehicleModelUID);
	/* vtable[9] */ virtual uint GetLoadedVehiclesList(tVehicleModelUID *pList, uint maxListSize);
	/* vtable[11] */ virtual tVehicleModelUID GetVehicleType(CAutoPtr<const IVehicleSpecification,int> piSpecification);
	/* vtable[12] */ virtual uint NumSpoolableVehicles();
	/* vtable[13] */ virtual uint GetSpoolableVehiclesList(tVehicleModelUID *pList, uint maxnum);
	/* vtable[14] */ virtual void UpdateSpoolingList();
	/* vtable[15] */ virtual void DeprecateSpoolableVehicle(tVehicleModelUID type);
	/* vtable[16] */ virtual void UnDeprecateSpoolableVehicle(tVehicleModelUID type);
	/* vtable[17] */ virtual float SwapSpoolableVehicle(tVehicleModelUID out, tVehicleModelUID in, bool &berror, bool bhurryitup);
	/* vtable[18] */ virtual float StartupSpoolVehicleIn(tVehicleModelUID in, bool &berror);
	/* vtable[19] */ virtual void ShutdownSpoolVehicleOut(tVehicleModelUID out, bool &berror);
	/* vtable[20] */ virtual void BlockIfNotLoaded(tVehicleModelUID in, bool &berror);
	CAutoPtr<IVehicleSpecification,int> GetNonConstVehicleSpecification();
	/* vtable[21] */ virtual void FillConfigValues(tVehicleModelUID vehicle, cVehicleProperties *pParams);
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>& operator*();
	pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<tVehicleModelUID, CVehicleSpecificationManager_Proper::sSpecificationInfo>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>& operator*();
	pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct SHamsterObject_OnHeap<CVehicleSpecificationManager_Proper,hamster::ESingletonType,ESingletonType_VehicleSpecificationManager,IVehicleSpecificationManager> {
	SHamsterObject_OnHeap<CVehicleSpecificationManager_Proper,hamster::ESingletonType,ESingletonType_VehicleSpecificationManager,IVehicleSpecificationManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CVehicleSpecificationManager_Proper,hamster::ESingletonType,ESingletonType_VehicleSpecificationManager,IVehicleSpecificationManager>,hamster::SHamsterObject_InCage<CVehicleSpecificationManager_Proper,hamster::ESingletonType,ESingletonType_VehicleSpecificationManager,IVehicleSpecificationManager,ECageType_End> > : SHamsterObject_OnHeap<CVehicleSpecificationManager_Proper,hamster::ESingletonType,ESingletonType_VehicleSpecificationManager,IVehicleSpecificationManager> {
};

struct CHamsterObject<CVehicleSpecificationManager_Proper,hamster::ESingletonType,ESingletonType_VehicleSpecificationManager,IVehicleSpecificationManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CVehicleSpecificationManager_Proper,hamster::ESingletonType,ESingletonType_VehicleSpecificationManager,IVehicleSpecificationManager>,hamster::SHamsterObject_InCage<CVehicleSpecificationManager_Proper,hamster::ESingletonType,ESingletonType_VehicleSpecificationManager,IVehicleSpecificationManager,ECageType_End> > {
};

struct CSingleton<CVehicleSpecificationManager_Proper,ESingletonType_VehicleSpecificationManager,ECageType_End> : CHamsterObject<CVehicleSpecificationManager_Proper,hamster::ESingletonType,ESingletonType_VehicleSpecificationManager,IVehicleSpecificationManager,ECageType_End> {
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

__vtbl_ptr_type CVehicleSpecificationManager_Proper virtual table[27] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::~CVehicleSpecificationManager_Proper,
		/* .__delta2 = */ 128
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -432
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -256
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
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::IsVehicleLoaded,
		/* .__delta2 = */ -15584
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::IsVehicleSpoolable,
		/* .__delta2 = */ 248
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::GetVehicleSpecification,
		/* .__delta2 = */ -15104
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::GetLoadedVehiclesList,
		/* .__delta2 = */ -15296
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::FindSpoolableVehicleChunk,
		/* .__delta2 = */ -14296
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::GetVehicleType,
		/* .__delta2 = */ -14216
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::NumSpoolableVehicles,
		/* .__delta2 = */ -14448
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::GetSpoolableVehiclesList,
		/* .__delta2 = */ -14440
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::UpdateSpoolingList,
		/* .__delta2 = */ -14224
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::DeprecateSpoolableVehicle,
		/* .__delta2 = */ -14432
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::UnDeprecateSpoolableVehicle,
		/* .__delta2 = */ -15440
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::SwapSpoolableVehicle,
		/* .__delta2 = */ -14288
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::StartupSpoolVehicleIn,
		/* .__delta2 = */ -14272
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::ShutdownSpoolVehicleOut,
		/* .__delta2 = */ -14256
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::BlockIfNotLoaded,
		/* .__delta2 = */ -14240
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::FillConfigValues,
		/* .__delta2 = */ -14184
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::RegisterSpoolableVehicleSet,
		/* .__delta2 = */ -14856
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::AddVehicleType,
		/* .__delta2 = */ -14848
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::AddVehicleType,
		/* .__delta2 = */ -14736
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecificationManager_Proper::RemoveVehicleType,
		/* .__delta2 = */ -16056
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CVehicleSpecificationManager_Proper,ESingletonType_VehicleSpecificationManager,ECageType_End> singleton_vehicleSpecificationManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule> virtual table[27] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::~VehicleDataManagerBase,
		/* .__delta2 = */ 896
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -432
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -256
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IVehicleSpecificationManager_Data virtual table[27] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicleSpecificationManager_Data::~IVehicleSpecificationManager_Data,
		/* .__delta2 = */ 1072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [26] = */ {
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

void CVehicleSpecificationManager_Proper::RemoveVehicleType(SOldVehicleHierarchyHeader *pHeader) {
	tVehicleModelUID VMUID;
	VehicleSpecificationDataEvent event;
	fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &key;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CVehicleSpecificationManager_Proper *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	uint vehicle_UID;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
	IVehicleSpecification *p;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
}

bool CVehicleSpecificationManager_Proper::IsVehicleLoaded(tVehicleModelUID type) {
	fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &key;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

void CVehicleSpecificationManager_Proper::UnDeprecateSpoolableVehicle(tVehicleModelUID type) {
	fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &key;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

uint CVehicleSpecificationManager_Proper::GetLoadedVehiclesList(tVehicleModelUID *pList, uint maxListSize) {
	uint temp;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	tVehicleModelUID vID;
}

CAutoPtr<const IVehicleSpecification,int> CVehicleSpecificationManager_Proper::GetVehicleSpecification(tVehicleModelUID tVehicleModelUID) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_node_pointers *ptrs;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

CAutoPtr<IChunkDataModule,int> VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::CreateModule() {
	EFactoryType eFactoryType;
	creator_function_return_type p;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
}

void VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::DeleteModule(CAutoPtr<IChunkDataModule,int> &rpiModule) {
	CAutoPtr<IChunkDataModule,int> &__val;
	CAutoPtr<IChunkDataModule,int> &__val;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	CAutoPtr<IChunkDataModule,int> &rhs;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	CAutoPtr<IChunkDataModule,int> &r;
	IChunkDataModule *pPointer;
	ECageType eCage;
	ECageType eCage;
	IChunkDataModule *ptr;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

CVehicleSpecificationManager_Proper* CVehicleSpecificationManager_Proper::CVehicleSpecificationManager_Proper() {
	VehicleDataManagerBase<IVehicleSpecificationManager_Data,12,IChunkDataModule> *this;
	IVehicleSpecificationManager_Data *this;
	IVehicleSpecificationManager *this;
	IChunkDataManager *this;
	IInterface *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IChunkDataModule,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
}

void CVehicleSpecificationManager_Proper::~CVehicleSpecificationManager_Proper(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

bool CVehicleSpecificationManager_Proper::IsVehicleSpoolable(tVehicleModelUID type) {}

void CVehicleSpecificationManager_Proper::RegisterSpoolableVehicleSet(CFileChunker *pChunkSet) {}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, CVehicleSpecificationManager_Proper::sSpecificationInfo, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &__y;
	tVehicleModelUID &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void CVehicleSpecificationManager_Proper::AddVehicleType(SOldVehicleHierarchyHeader *pHeader) {
	tVehicleModelUID VMUID;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

void CVehicleSpecificationManager_Proper::AddVehicleType(SOldVehicleHierarchyHeader *pHeader, uint nContainerID) {
	tVehicleModelUID VMUID;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, CVehicleSpecificationManager_Proper::sSpecificationInfo, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &__y;
	tVehicleModelUID &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

sSpecificationInfo& fuz::fixed_map<tVehicleModelUID, CVehicleSpecificationManager_Proper::sSpecificationInfo, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[](tVehicleModelUID &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	tVehicleModelUID &__a;
	fixed_list<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void CVehicleSpecificationManager_Proper::CoreAddVehicleType(tVehicleModelUID tVehicleModelUID, SOldVehicleHierarchyHeader *pHeader, uint nContainerID) {
	CVehicleSpecificationManager_Proper *pToCopy;
	CVehicleSpecificationManager_Proper *from;
	CVehicleSpecificationManager_Proper *p;
	IVehicleSpecificationManager *from;
	uint nContainerID;
}

void CVehicleSpecificationManager_Proper::SortOfUnloadVehicleType(tVehicleModelUID tVehicleModelUID) {}

uint CVehicleSpecificationManager_Proper::NumSpoolableVehicles() {}

uint CVehicleSpecificationManager_Proper::GetSpoolableVehiclesList(tVehicleModelUID *pList, uint maxnum) {}

void CVehicleSpecificationManager_Proper::DeprecateSpoolableVehicle(tVehicleModelUID type) {
	fixed_map<tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo,12,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &key;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

int CVehicleSpecificationManager_Proper::FindSpoolableVehicleChunk(tVehicleModelUID type) {}

float CVehicleSpecificationManager_Proper::SwapSpoolableVehicle(tVehicleModelUID out, tVehicleModelUID in, bool &berror, bool bhurryitup) {}

float CVehicleSpecificationManager_Proper::StartupSpoolVehicleIn(tVehicleModelUID in, bool &berror) {}

void CVehicleSpecificationManager_Proper::ShutdownSpoolVehicleOut(tVehicleModelUID out, bool &berror) {}

void CVehicleSpecificationManager_Proper::BlockIfNotLoaded(tVehicleModelUID in, bool &berror) {}

void CVehicleSpecificationManager_Proper::UpdateSpoolingList() {}

tVehicleModelUID CVehicleSpecificationManager_Proper::GetVehicleType(CAutoPtr<const IVehicleSpecification,int> piSpecification) {}

CAutoPtr<IVehicleSpecification,int> CVehicleSpecificationManager_Proper::GetNonConstVehicleSpecification() {}

void CVehicleSpecificationManager_Proper::FillConfigValues(tVehicleModelUID vehicle, cVehicleProperties *pParams) {}

creator_function_return_type hamster::CHamsterObjectCreator<CVehicleSpecificationManager_Proper, IVehicleSpecificationManager>::Create() {}

void VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::~VehicleDataManagerBase(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IVehicleSpecificationManager_Data *this;
	int __in_chrg;
	size_t size;
	int __in_chrg;
	IVehicleSpecificationManager *this;
	IChunkDataManager *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void IVehicleSpecificationManager_Data::~IVehicleSpecificationManager_Data(int __in_chrg) {
	size_t size;
	IVehicleSpecificationManager *this;
	int __in_chrg;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
}

void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Data_CVehicleSpecificationManager.cppjLaaaa() {}
