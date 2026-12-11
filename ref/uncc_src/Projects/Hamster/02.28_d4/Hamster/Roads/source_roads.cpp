// STATUS: NOT STARTED

#include "source_roads.h"

struct CRoadData : IRoadData {
	CRoadData& operator=();
	CRoadData();
	/* vtable[1] */ virtual CRoadData(CRoadData*, int, void);
	CRoadData();
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
	uint32 GetChunkVersion();
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	ESpoolType GetSpoolType();
};

struct SHamsterObject_OnHeap<CRoadData,hamster::ESingletonType,ESingletonType_RoadData,IRoadData> {
	SHamsterObject_OnHeap<CRoadData,hamster::ESingletonType,ESingletonType_RoadData,IRoadData>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CRoadData,hamster::ESingletonType,ESingletonType_RoadData,IRoadData>,hamster::SHamsterObject_InCage<CRoadData,hamster::ESingletonType,ESingletonType_RoadData,IRoadData,ECageType_End> > : SHamsterObject_OnHeap<CRoadData,hamster::ESingletonType,ESingletonType_RoadData,IRoadData> {
};

struct CHamsterObject<CRoadData,hamster::ESingletonType,ESingletonType_RoadData,IRoadData,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CRoadData,hamster::ESingletonType,ESingletonType_RoadData,IRoadData>,hamster::SHamsterObject_InCage<CRoadData,hamster::ESingletonType,ESingletonType_RoadData,IRoadData,ECageType_End> > {
};

struct CSingleton<CRoadData,ESingletonType_RoadData,ECageType_End> : CHamsterObject<CRoadData,hamster::ESingletonType,ESingletonType_RoadData,IRoadData,ECageType_End> {
};

__vtbl_ptr_type CRoadData virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRoadData::~CRoadData,
		/* .__delta2 = */ -18232
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRoadData::CreateModule,
		/* .__delta2 = */ 29808
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRoadData::DeleteModule,
		/* .__delta2 = */ 29824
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
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CRoadData::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CRoadData::RegisterData,
		/* .__delta2 = */ 29672
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CRoadData::UnRegisterData,
		/* .__delta2 = */ 29776
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CRoadData::AreYouDoneYet,
		/* .__delta2 = */ 29784
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CRoadData::GetChunkID,
		/* .__delta2 = */ 29792
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CRoadData::~CRoadData,
		/* .__delta2 = */ -18232
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CRoadData,ESingletonType_RoadData,ECageType_End> singleton_RoadData;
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

void IChunkDataModule::RegisterData() {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void CRoadData::~CRoadData(int __in_chrg) {
	IRoadData *this;
	IChunkDataManager *this;
	IInterface *this;
}

CRoadData* CRoadData::CRoadData() {
	IRoadData *this;
	IChunkDataManager *this;
	IInterface *this;
}

void CRoadData::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

void CRoadData::UnRegisterData() {}

bool CRoadData::AreYouDoneYet() {}

uint32 CRoadData::GetChunkID() {}

CAutoPtr<IChunkDataModule,int> CRoadData::CreateModule() {}

void CRoadData::DeleteModule() {}

ESpoolType CRoadData::GetSpoolType() {}

creator_function_return_type hamster::CHamsterObjectCreator<CRoadData, IRoadData>::Create() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Roads_source_roads.cppWIaaaa() {}
