// STATUS: NOT STARTED

#include "VehicleSoundSpecManager.h"

struct SVehicleSoundHeader {
	uint32 headerID;
	uint32 offVehicleBankList;
	uint32 offVehicleDefSound;
	uint32 unused;
};

struct SVehicleBankList {
	uint16 nSampleBanks;
	short int sampleBanks[1];
};

struct fixed_vector<const SVehicleSoundSpec *,12,ri::fuz_container_failure_policy> {
private:
	a4 m_array[12];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<const SVehicleSoundSpec *,12,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SVehicleSoundSpec*& at();
	SVehicleSoundSpec*& at();
	SVehicleSoundSpec*& operator[]();
	SVehicleSoundSpec*& operator[]();
	SVehicleSoundSpec** begin();
	SVehicleSoundSpec** begin();
	SVehicleSoundSpec** end();
	SVehicleSoundSpec** end();
	reverse_iterator<const SVehicleSoundSpec **> rbegin();
	reverse_iterator<const SVehicleSoundSpec *const *> rbegin();
	reverse_iterator<const SVehicleSoundSpec **> rend();
	reverse_iterator<const SVehicleSoundSpec *const *> rend();
	SVehicleSoundSpec*& front();
	SVehicleSoundSpec*& front();
	SVehicleSoundSpec*& back();
	SVehicleSoundSpec*& back();
	void push_back();
	void pop_back();
	fixed_vector<const SVehicleSoundSpec *,12,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SVehicleSoundSpec** erase();
	SVehicleSoundSpec** erase();
	void clear();
	SVehicleSoundSpec** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SVehicleSoundSpec** typed_array();
	SVehicleSoundSpec** typed_array();
	SVehicleSoundSpec** indexed_pointer();
	SVehicleSoundSpec** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CVehicleSoundSpecManager : IVehicleSoundSpecManager, ITask {
private:
	RI_HFILE m_hFile;
	SVehicleSoundHeader *m_pHeader;
	SVehicleBankList *m_pVBList;
	SVehicleSoundSpec *m_pVSSpec;
	fixed_vector<const SVehicleSoundSpec *,12,ri::fuz_container_failure_policy> m_vSoundSpecs;
	
public:
	CVehicleSoundSpecManager& operator=();
	CVehicleSoundSpecManager();
	CVehicleSoundSpecManager();
	/* vtable[1] */ virtual CVehicleSoundSpecManager(CVehicleSoundSpecManager*, int, void);
	/* vtable[2] */ virtual bool Initialise(char *szFilename);
	/* vtable[3] */ virtual void RegisterVehicleSoundSpec(SVehicleSoundSpec *pSpec);
	/* vtable[4] */ virtual void UnregisterVehicleSoundSpec(SVehicleSoundSpec *pSpec);
	/* vtable[5] */ virtual SVehicleSoundSpec* GetVehicleSoundSpec(tVehicleModelUID tVehicleModelUID);
	/* vtable[2] */ virtual bool AreYouDoneYet();
};

struct SHamsterObject_OnHeap<CVehicleSoundSpecManager,hamster::ESingletonType,ESingletonType_VehicleSoundSpecManager,IVehicleSoundSpecManager> {
	SHamsterObject_OnHeap<CVehicleSoundSpecManager,hamster::ESingletonType,ESingletonType_VehicleSoundSpecManager,IVehicleSoundSpecManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CVehicleSoundSpecManager,hamster::ESingletonType,ESingletonType_VehicleSoundSpecManager,IVehicleSoundSpecManager>,hamster::SHamsterObject_InCage<CVehicleSoundSpecManager,hamster::ESingletonType,ESingletonType_VehicleSoundSpecManager,IVehicleSoundSpecManager,ECageType_End> > : SHamsterObject_OnHeap<CVehicleSoundSpecManager,hamster::ESingletonType,ESingletonType_VehicleSoundSpecManager,IVehicleSoundSpecManager> {
};

struct CHamsterObject<CVehicleSoundSpecManager,hamster::ESingletonType,ESingletonType_VehicleSoundSpecManager,IVehicleSoundSpecManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CVehicleSoundSpecManager,hamster::ESingletonType,ESingletonType_VehicleSoundSpecManager,IVehicleSoundSpecManager>,hamster::SHamsterObject_InCage<CVehicleSoundSpecManager,hamster::ESingletonType,ESingletonType_VehicleSoundSpecManager,IVehicleSoundSpecManager,ECageType_End> > {
};

struct CSingleton<CVehicleSoundSpecManager,ESingletonType_VehicleSoundSpecManager,ECageType_End> : CHamsterObject<CVehicleSoundSpecManager,hamster::ESingletonType,ESingletonType_VehicleSoundSpecManager,IVehicleSoundSpecManager,ECageType_End> {
};

__vtbl_ptr_type CVehicleSoundSpecManager::ITask virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpecManager::~CVehicleSoundSpecManager,
		/* .__delta2 = */ 15632
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpecManager::AreYouDoneYet,
		/* .__delta2 = */ 16240
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicleSoundSpecManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpecManager::~CVehicleSoundSpecManager,
		/* .__delta2 = */ 15632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpecManager::Initialise,
		/* .__delta2 = */ 15856
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpecManager::RegisterVehicleSoundSpec,
		/* .__delta2 = */ 16520
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpecManager::UnregisterVehicleSoundSpec,
		/* .__delta2 = */ 16048
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSoundSpecManager::GetVehicleSoundSpec,
		/* .__delta2 = */ 16568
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

CSingleton<CVehicleSoundSpecManager,ESingletonType_VehicleSoundSpecManager,ECageType_End> singleton_VehicleSoundSpecManager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CVehicleSoundSpecManager::~CVehicleSoundSpecManager(int __in_chrg) {
	uint i;
	IVehicleSoundSpecManager *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool CVehicleSoundSpecManager::Initialise(char *szFilename) {
	int size;
	CVehicleSoundSpecManager *pToCopy;
	CVehicleSoundSpecManager *from;
	CVehicleSoundSpecManager *p;
}

void CVehicleSoundSpecManager::UnregisterVehicleSoundSpec(SVehicleSoundSpec *pSpec) {
	fixed_vector<const SVehicleSoundSpec *,12,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<const SVehicleSoundSpec *,12,ri::fuz_container_failure_policy> *this;
	size_t index;
	SVehicleSoundSpec **from;
	size_t size;
}

bool CVehicleSoundSpecManager::AreYouDoneYet() {
	uint i;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CVehicleSoundSpecManager* CVehicleSoundSpecManager::CVehicleSoundSpecManager() {
	IVehicleSoundSpecManager *this;
	IInterface *this;
}

void CVehicleSoundSpecManager::RegisterVehicleSoundSpec(SVehicleSoundSpec *pSpec) {
	fixed_vector<const SVehicleSoundSpec *,12,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<const SVehicleSoundSpec *,12,ri::fuz_container_failure_policy> *this;
}

SVehicleSoundSpec* CVehicleSoundSpecManager::GetVehicleSoundSpec(tVehicleModelUID tVehicleModelUID) {
	int32 uid;
	uint i;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
}

SVehicleSoundSpec** SVehicleSoundSpec ** find<SVehicleSoundSpec **, SVehicleSoundSpec *>(SVehicleSoundSpec **__first, SVehicleSoundSpec **__last, SVehicleSoundSpec *&__val) {
	ptrdiff_t __trip_count;
}

creator_function_return_type hamster::CHamsterObjectCreator<CVehicleSoundSpecManager, IVehicleSoundSpecManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_VehicleSoundSpecManager.cppnNaaaa() {}
