// STATUS: NOT STARTED

#include "CRegionRoutefindManager.h"

struct CRegionRoutefindManager : ICopRoutefindMap {
private:
	CompressedMap RegionMapData[10];
	
public:
	CRegionRoutefindManager& operator=();
	CRegionRoutefindManager();
	/* vtable[1] */ virtual CRegionRoutefindManager(CRegionRoutefindManager*, int, void);
	CRegionRoutefindManager();
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &piRegister);
	ESpoolType GetSpoolType();
	/* vtable[6] */ virtual void LoadRoutefindMaps(SRoutefindData *SRoutefindDataPointer);
	/* vtable[7] */ virtual void RemoveRoutefindMaps(SRoutefindData *SRoutefindDataPointer);
	/* vtable[8] */ virtual CompressedMap* GetMaplistPointer();
};

struct SHamsterObject_OnHeap<CRegionRoutefindManager,hamster::ESingletonType,ESingletonType_RegionRoutefindManager,ICopRoutefindMap> {
	SHamsterObject_OnHeap<CRegionRoutefindManager,hamster::ESingletonType,ESingletonType_RegionRoutefindManager,ICopRoutefindMap>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CRegionRoutefindManager,hamster::ESingletonType,ESingletonType_RegionRoutefindManager,ICopRoutefindMap>,hamster::SHamsterObject_InCage<CRegionRoutefindManager,hamster::ESingletonType,ESingletonType_RegionRoutefindManager,ICopRoutefindMap,ECageType_End> > : SHamsterObject_OnHeap<CRegionRoutefindManager,hamster::ESingletonType,ESingletonType_RegionRoutefindManager,ICopRoutefindMap> {
};

struct CHamsterObject<CRegionRoutefindManager,hamster::ESingletonType,ESingletonType_RegionRoutefindManager,ICopRoutefindMap,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CRegionRoutefindManager,hamster::ESingletonType,ESingletonType_RegionRoutefindManager,ICopRoutefindMap>,hamster::SHamsterObject_InCage<CRegionRoutefindManager,hamster::ESingletonType,ESingletonType_RegionRoutefindManager,ICopRoutefindMap,ECageType_End> > {
};

struct CSingleton<CRegionRoutefindManager,ESingletonType_RegionRoutefindManager,ECageType_End> : CHamsterObject<CRegionRoutefindManager,hamster::ESingletonType,ESingletonType_RegionRoutefindManager,ICopRoutefindMap,ECageType_End> {
};

__vtbl_ptr_type CRegionRoutefindManager virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRegionRoutefindManager::~CRegionRoutefindManager,
		/* .__delta2 = */ -24440
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRegionRoutefindManager::CreateModule,
		/* .__delta2 = */ -3152
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRegionRoutefindManager::DeleteModule,
		/* .__delta2 = */ -3096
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
		/* .__pfn = */ &CRegionRoutefindManager::LoadRoutefindMaps,
		/* .__delta2 = */ -3056
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRegionRoutefindManager::RemoveRoutefindMaps,
		/* .__delta2 = */ -2888
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRegionRoutefindManager::GetMaplistPointer,
		/* .__delta2 = */ -2784
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CRegionRoutefindManager,ESingletonType_RegionRoutefindManager,ECageType_End> singleton_RegionRoutefindManager;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void CRegionRoutefindManager::~CRegionRoutefindManager(int __in_chrg) {
	ICopRoutefindMap *this;
	int __in_chrg;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
}

CRegionRoutefindManager* CRegionRoutefindManager::CRegionRoutefindManager() {
	ICopRoutefindMap *this;
	IChunkDataManager *this;
	IInterface *this;
}

CAutoPtr<IChunkDataModule,int> CRegionRoutefindManager::CreateModule() {
	creator_function_return_type p;
}

void CRegionRoutefindManager::DeleteModule(CAutoPtr<IChunkDataModule,int> &piRegister) {
	SHamsterDelete d;
}

ESpoolType CRegionRoutefindManager::GetSpoolType() {}

void CRegionRoutefindManager::LoadRoutefindMaps(SRoutefindData *SRoutefindDataPointer) {
	int8 arrayIndex;
}

void CRegionRoutefindManager::RemoveRoutefindMaps(SRoutefindData *SRoutefindDataPointer) {
	uint8 arrayIndex;
	CompressedMap *this;
}

CompressedMap* CRegionRoutefindManager::GetMaplistPointer() {}

creator_function_return_type hamster::CHamsterObjectCreator<CRegionRoutefindManager, ICopRoutefindMap>::Create() {}

void void hamster::SHamsterDelete::operator()<IChunkDataModule>(IChunkDataModule *pPointer) {
	ECageType eCage;
	IChunkDataModule *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_Routefind_CRegionRoutefindManager.cppWpaaaa() {}
