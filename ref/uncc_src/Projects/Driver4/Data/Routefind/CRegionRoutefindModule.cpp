// STATUS: NOT STARTED

#include "CRegionRoutefindModule.h"

struct CRegionRoutefindModule : IChunkDataModule {
	SRoutefindData *pRoutefindData;
private:
	CAutoPtr<ICopRoutefindMap,int> m_piCopRoutefindMap;
	
public:
	CRegionRoutefindModule& operator=();
	CRegionRoutefindModule();
	CRegionRoutefindModule();
	/* vtable[6] */ virtual CRegionRoutefindModule(CRegionRoutefindModule*, int, void);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
	uint32 GetChunkVersion();
};

struct SHamsterObject_OnHeap<CRegionRoutefindModule,hamster::EFactoryType,EFactoryType_RegionRoutefindModule,IChunkDataModule> {
	SHamsterObject_OnHeap<CRegionRoutefindModule,hamster::EFactoryType,EFactoryType_RegionRoutefindModule,IChunkDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CRegionRoutefindModule,hamster::EFactoryType,EFactoryType_RegionRoutefindModule,IChunkDataModule>,hamster::SHamsterObject_InCage<CRegionRoutefindModule,hamster::EFactoryType,EFactoryType_RegionRoutefindModule,IChunkDataModule,ECageType_End> > : SHamsterObject_OnHeap<CRegionRoutefindModule,hamster::EFactoryType,EFactoryType_RegionRoutefindModule,IChunkDataModule> {
};

struct CHamsterObject<CRegionRoutefindModule,hamster::EFactoryType,EFactoryType_RegionRoutefindModule,IChunkDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CRegionRoutefindModule,hamster::EFactoryType,EFactoryType_RegionRoutefindModule,IChunkDataModule>,hamster::SHamsterObject_InCage<CRegionRoutefindModule,hamster::EFactoryType,EFactoryType_RegionRoutefindModule,IChunkDataModule,ECageType_End> > {
};

struct CFactory<CRegionRoutefindModule,EFactoryType_RegionRoutefindModule,ECageType_End> : CHamsterObject<CRegionRoutefindModule,hamster::EFactoryType,EFactoryType_RegionRoutefindModule,IChunkDataModule,ECageType_End> {
};

__vtbl_ptr_type CRegionRoutefindModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRegionRoutefindModule::RegisterData,
		/* .__delta2 = */ -2640
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRegionRoutefindModule::UnRegisterData,
		/* .__delta2 = */ -2504
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRegionRoutefindModule::AreYouDoneYet,
		/* .__delta2 = */ -2440
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRegionRoutefindModule::GetChunkID,
		/* .__delta2 = */ -2456
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRegionRoutefindModule::~CRegionRoutefindModule,
		/* .__delta2 = */ -2696
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CRegionRoutefindModule,EFactoryType_RegionRoutefindModule,ECageType_End> factory_RegionRoutefindModule;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IChunkDataModule virtual table[8] = {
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
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::~IChunkDataModule,
		/* .__delta2 = */ -28008
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataModule::RegisterData() {}

CRegionRoutefindModule* CRegionRoutefindModule::CRegionRoutefindModule() {
	IChunkDataModule *this;
}

void CRegionRoutefindModule::~CRegionRoutefindModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

void CRegionRoutefindModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	void *pData;
}

void CRegionRoutefindModule::UnRegisterData() {}

uint32 CRegionRoutefindModule::GetChunkID() {}

bool CRegionRoutefindModule::AreYouDoneYet() {}

uint32 CRegionRoutefindModule::GetChunkVersion() {}

creator_function_return_type hamster::CHamsterObjectCreator<CRegionRoutefindModule, IChunkDataModule>::Create() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_Routefind_CRegionRoutefindModule.cpp1waaaa() {}
