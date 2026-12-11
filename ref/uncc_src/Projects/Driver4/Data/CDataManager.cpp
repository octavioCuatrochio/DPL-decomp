// STATUS: NOT STARTED

#include "CDataManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9811;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CChunkFile {
private:
	enum { // 0x4
		Empty = 0,
		Loading = 1,
		Unloading = 2,
		Success = 3,
		Failure = 4
	} m_eState;
	CAutoPtr<IChunkBuffer,int> m_piChunkBuffer;
	quick_fixed_string<64> m_strFilename;
	unsigned int m_nChunkNumber;
	static CFileChunker m_cFileChunker;
	
public:
	CChunkFile& operator=();
	CChunkFile();
	CChunkFile();
	CChunkFile* Initialise();
	CChunkFile(CChunkFile*, int, void);
	void Load();
	void Unload();
	bool AreYouDoneYet();
};

struct fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[640];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CChunkFile& at();
	CChunkFile& at();
	CChunkFile& operator[]();
	CChunkFile& operator[]();
	CChunkFile* begin();
	CChunkFile* begin();
	CChunkFile* end();
	CChunkFile* end();
	reverse_iterator<CChunkFile *> rbegin();
	reverse_iterator<const CChunkFile *> rbegin();
	reverse_iterator<CChunkFile *> rend();
	reverse_iterator<const CChunkFile *> rend();
	CChunkFile& front();
	CChunkFile& front();
	CChunkFile& back();
	CChunkFile& back();
	void push_back();
	void pop_back();
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CChunkFile* erase();
	CChunkFile* erase();
	void clear();
	CChunkFile* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CChunkFile* typed_array();
	CChunkFile* typed_array();
	CChunkFile* indexed_pointer();
	CChunkFile* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

// warning: multiple differing types with the same name (size not equal)
struct SLifeEventData {
	EMS_MissionID lifeEventID;
	CChunkFile chunkFile;
};

struct fixed_node<CDataManager::SLifeEventData,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	SLifeEventData value;
};

struct fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[736];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static SLifeEventData& get_node_value(/* parameters unknown */);
	static SLifeEventData& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<CDataManager::SLifeEventData,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<CDataManager::SLifeEventData,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<CDataManager::SLifeEventData,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<CDataManager::SLifeEventData,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	SLifeEventData& front();
	SLifeEventData& front();
	SLifeEventData& back();
	SLifeEventData& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<CDataManager::SLifeEventData,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	SLifeEventData& operator*();
	SLifeEventData* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_vector<hamster::CAutoPtr<IChunkDataManager,int>,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[32];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<IChunkDataManager,int>,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<IChunkDataManager,int>& at();
	CAutoPtr<IChunkDataManager,int>& at();
	CAutoPtr<IChunkDataManager,int>& operator[]();
	CAutoPtr<IChunkDataManager,int>& operator[]();
	CAutoPtr<IChunkDataManager,int>* begin();
	CAutoPtr<IChunkDataManager,int>* begin();
	CAutoPtr<IChunkDataManager,int>* end();
	CAutoPtr<IChunkDataManager,int>* end();
	reverse_iterator<hamster::CAutoPtr<IChunkDataManager,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<IChunkDataManager,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<IChunkDataManager,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<IChunkDataManager,int> *> rend();
	CAutoPtr<IChunkDataManager,int>& front();
	CAutoPtr<IChunkDataManager,int>& front();
	CAutoPtr<IChunkDataManager,int>& back();
	CAutoPtr<IChunkDataManager,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<IChunkDataManager,int>,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<IChunkDataManager,int>* erase();
	CAutoPtr<IChunkDataManager,int>* erase();
	void clear();
	CAutoPtr<IChunkDataManager,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<IChunkDataManager,int>* typed_array();
	CAutoPtr<IChunkDataManager,int>* typed_array();
	CAutoPtr<IChunkDataManager,int>* indexed_pointer();
	CAutoPtr<IChunkDataManager,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CDataManager : IDataManager {
private:
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> m_vFiles;
	CChunkFile *m_iLoading;
	fixed_list<CDataManager::SLifeEventData,32,ri::fuz_container_failure_policy> m_lifeEvents;
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > m_iterLifeEventLoading;
	
public:
	CDataManager& operator=();
	CDataManager();
	CDataManager();
	/* vtable[1] */ virtual CDataManager(CDataManager*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void Load();
	/* vtable[4] */ virtual void Unload();
	/* vtable[5] */ virtual bool AreYouDoneYet();
private:
	void AddChunkBuffer(CAutoPtr<IChunkDataManager,int> &rManager, bool bRenderer, char *szFilename);
	void AddChunkBuffer();
};

struct SHamsterObject_OnHeap<CDataManager,hamster::ESingletonType,ESingletonType_DataManager,IDataManager> {
	SHamsterObject_OnHeap<CDataManager,hamster::ESingletonType,ESingletonType_DataManager,IDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CDataManager,hamster::ESingletonType,ESingletonType_DataManager,IDataManager>,hamster::SHamsterObject_InCage<CDataManager,hamster::ESingletonType,ESingletonType_DataManager,IDataManager,ECageType_End> > : SHamsterObject_OnHeap<CDataManager,hamster::ESingletonType,ESingletonType_DataManager,IDataManager> {
};

struct CHamsterObject<CDataManager,hamster::ESingletonType,ESingletonType_DataManager,IDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CDataManager,hamster::ESingletonType,ESingletonType_DataManager,IDataManager>,hamster::SHamsterObject_InCage<CDataManager,hamster::ESingletonType,ESingletonType_DataManager,IDataManager,ECageType_End> > {
};

struct CSingleton<CDataManager,ESingletonType_DataManager,ECageType_End> : CHamsterObject<CDataManager,hamster::ESingletonType,ESingletonType_DataManager,IDataManager,ECageType_End> {
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	SLifeEventData& operator*();
	SLifeEventData* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

MAreal g_PlayerVehicleBulletScaler = 0.35f;
bool VehicleDayNightCycleStubs::g_bNightLightsOn = false;
bool VehicleDayNightCycleStubs::g_bLitInstancesRequired = false;
bool VehicleDayNightCycleStubs::g_bShadowsRequired = true;
bool VehicleDayNightCycleStubs::g_bBlobShadowsRequired = true;
bool VehicleDayNightCycleStubs::g_bHeadlightFlaresRequired = false;
bool VehicleDayNightCycleStubs::g_bHeadlightBeamsRequired = false;
bool VehicleDayNightCycleStubs::g_bLampBlursRequired = false;
float VehicleDayNightCycleStubs::g_dimLights = 0.f;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDataManager::~CDataManager,
		/* .__delta2 = */ -12952
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDataManager::Initialise,
		/* .__delta2 = */ -6616
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDataManager::Load,
		/* .__delta2 = */ -12544
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDataManager::Unload,
		/* .__delta2 = */ -11536
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDataManager::AreYouDoneYet,
		/* .__delta2 = */ -11312
	},
	/* [6] = */ {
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
CFileChunker CChunkFile::m_cFileChunker;
CSingleton<CDataManager,ESingletonType_DataManager,ECageType_End> singleton_dataManager;
PHengine *g_physics_engine;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

void CDataManager::~CDataManager(int __in_chrg) {
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	size_t size;
	SHamsterDelete d;
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to;
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	SHamsterDelete d;
	size_t size;
	SHamsterDelete d;
	IDataManager *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CDataManager::Load() {
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkDataManager,int>,32,ri::fuz_container_failure_policy> vManagers;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	size_t index;
	char hudname[128];
	creator_function_return_type p;
	size_t index;
	quick_fixed_string<64> *this;
	size_t size;
}

void CDataManager::Unload() {
	CChunkFile *iFile;
	size_t index;
}

bool CDataManager::AreYouDoneYet() {
	bool bDone;
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	bool bDone;
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	quick_fixed_string<64> *this;
	CChunkFile *i;
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	CChunkFile *this;
	bool bDone;
	SLifeEventData led;
	quick_fixed_string<64> *this;
	bool bDone;
	SHamsterDelete d;
	fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	bool bDone;
}

void CDataManager::AddChunkBuffer(CAutoPtr<IChunkDataManager,int> *iManagerBegin, CAutoPtr<IChunkDataManager,int> *iManagerEnd, bool bRenderer, char *szFilename, bool bMayHaveMultipleChunks, bool bReverseLoadingOrder) {
	unsigned int nChunks;
	int n;
	int nChunk;
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	SHamsterDelete d;
	size_t index;
	char *str;
	creator_function_return_type p;
	unsigned int n;
}

tVehicleModelUID nVehicleGameSpoolingStubs::GameNominateVehicleToPush(tVehicleModelUID *pLoadedList, uint loadednum, tVehicleModelUID notthisone) {
	uint8 numPreferredVehicles;
	SpooledEntryID *preferredVehiclesIDArray;
	uint8 *preferredVehiclesWeightsArray;
	unsigned int AInumbers[20];
	uint AImax;
	float AIfrac;
	tVehicleModelUID picked;
	float pickedval;
	uint i;
	uint j;
	uint i;
	uint i;
	float weight;
}

void nVehicleWeaponStubs::FireTankGun(MAv4ref point, MAv4ref direction, PHobject *pObj) {
	MAreal dummy;
}

tVehicleModelUID FindBestSwapMatchBySize(tVehicleModelUID matchme) {
	tVSCTEntry *pVSCTMatchme;
	bool tryingToMatchRare;
	bool tryingToMatchTintable;
	bool tryingToMatchTrailer;
	bool tryingToMatchParkable;
	CAutoPtr<const IVehicleSpecification,int> piSpec;
	float X;
	float Y;
	float Z;
	tVehicleModelUID vehicles[12];
	uint num;
	float bestweight;
	tVehicleModelUID best;
	uint i;
	tVSCTEntry *pVSCTCurrent;
	bool istrailer;
	uint vehicle_UID;
	CAutoPtr<const IVehicleSpecification,int> piSpecOut;
	float weight;
}

uint FindMatchingTint(tVehicleModelUID typein, uint tintin, tVehicleModelUID typeout) {
	cVehicleProperties *pOut;
	float R;
	float G;
	float B;
	float wR;
	float wG;
	float wB;
	float best;
	uint select;
	eVPropID id;
	MAreal x;
	MAreal y;
	MAreal x;
	uint i;
	float tR;
	float tG;
	float weight;
	cVehicleProperties *this;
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

void CDataManager::Initialise() {
	creator_function_return_type p;
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CChunkFile,32,ri::fuz_container_failure_policy> *this;
}

void CDataManager::AddChunkBuffer(CAutoPtr<IChunkDataManager,int> &rManager, bool bRenderer, char *szFilename) {}

MAreal GetPlayerVehicleBulletImmunity() {}

eVehicleType nVSpecTemporaryHacks::GetVehicleType(CAutoPtr<const IVehicleSpecification,int> piSpec) {
	tVSCTEntry *pVSCT;
}

void GetVehicleNameFromID(tVehicleModelUID muid, char *buffer, size_t buffer_size) {
	tVSCTEntry *pVSCT;
}

tVehicleModelUID GetVehicleIDFromPartialNameInsensitive(char *in) {
	uint max;
	uint i;
	tVSCTEntry *pVSCT;
}

bool nVehicleGameSpoolingStubs::GameHasNoInstancesRemaining(tVehicleModelUID t) {}

bool nVehicleGameSpoolingStubs::AnyRareVehicleIsLoadedAsPreferred() {}

void nVehicleGameSpoolingStubs::SignalReadyForPreferredLoad() {}

tVehicleModelUID nVehicleGameSpoolingStubs::Game_NominateReleaseEntryID_Vehicle(uint16_t type, ESpoolPriority pri, bool immediate) {}

void nVehicleGameSpoolingStubs::Game_CancelNominatedRelease_Vehicle() {}

bool nVehicleGameSpoolingStubs::Game_EmergencyGetRidOfVehicle(CAutoPtr<IVehicle,int> piVehicle) {
	uint n;
}

void nVehicleGameSpoolingStubs::Game_EmergencyGetRidOfVehicle(uint16_t type) {}

void nVehicleRumbleStubs::BumpySurfaceRumble(MAreal bumpiness) {}

void VehicleDayNightCycleStubs::SetNightLightsDefaultOn(bool b) {}

bool VehicleDayNightCycleStubs::NightLightsDefaultOn() {}

void VehicleDayNightCycleStubs::SetLitInstancesRequired(bool b) {}

bool VehicleDayNightCycleStubs::LitInstancesRequired() {}

void VehicleDayNightCycleStubs::SetShadowsRequired(bool b) {}

bool VehicleDayNightCycleStubs::ShadowsRequired() {}

void VehicleDayNightCycleStubs::SetBlobShadowsRequired(bool b) {}

bool VehicleDayNightCycleStubs::BlobShadowsRequired() {}

void VehicleDayNightCycleStubs::SetHeadlightFlaresRequired(bool b) {}

bool VehicleDayNightCycleStubs::HeadlightFlaresRequired() {}

void VehicleDayNightCycleStubs::SetHeadlightBeamsRequired(bool b) {}

bool VehicleDayNightCycleStubs::HeadlightBeamsRequired() {}

void VehicleDayNightCycleStubs::SetLampBlursRequired(bool b) {}

bool VehicleDayNightCycleStubs::LampBlursRequired() {}

void VehicleDayNightCycleStubs::SetDimLightsValue(MAreal value) {}

float VehicleDayNightCycleStubs::DimLightValue() {}

void VehicleDayNightCycleStubs::Reset() {}

bool VehicleDayNightCycleStubs::TimeIsDay() {}

bool VehicleDayNightCycleStubs::TimeIsDusk() {}

bool VehicleDayNightCycleStubs::TimeIsNight() {}

bool VehicleDayNightCycleStubs::TimeIsDawn() {}

MAm4 Game_GetCameraMatrix() {}

void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer) {
	ECageType eCage;
	IChunkBuffer *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CGameSoundManager>(ESingletonType eSingletonType) {
	void *&r;
	CGameSoundManager *p;
	CGameSoundManager *pPointer;
	ECageType eCage;
	CGameSoundManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CGameOverlayManager>(ESingletonType eSingletonType) {
	void *&r;
	CGameOverlayManager *p;
	CGameOverlayManager *pPointer;
	ECageType eCage;
	CGameOverlayManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IDriveTypeLookup>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IDriveTypeLookup *p;
	IDriveTypeLookup *pPointer;
	ECageType eCage;
	IDriveTypeLookup *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<Id3phys>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	Id3phys *p;
	Id3phys *pPointer;
	ECageType eCage;
	Id3phys *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<LitterManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	LitterManager *p;
	LitterManager *pPointer;
	ECageType eCage;
	LitterManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CSkyManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CSkyManager *p;
	CSkyManager *pPointer;
	ECageType eCage;
	CSkyManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CParticleEffectManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CParticleEffectManager *p;
	CParticleEffectManager *pPointer;
	ECageType eCage;
	CParticleEffectManager *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CDataManager, IDataManager>::Create() {
	fixed_list<CDataManager::SLifeEventData,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CDataManager::SLifeEventData,32,ri::fuz_container_failure_policy> *this;
	fixed_list<CDataManager::SLifeEventData,32,ri::fuz_container_failure_policy> *this;
	fixed_list<CDataManager::SLifeEventData,32,ri::fuz_container_failure_policy> *this;
	fixed_list<CDataManager::SLifeEventData,32,ri::fuz_container_failure_policy> *this;
	fixed_list<CDataManager::SLifeEventData,32,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_CDataManager.cpp8Kaaaa() {}
