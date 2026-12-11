// STATUS: NOT STARTED

#include "WorldObjectReferencing.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9596;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<CWorldObjectReferencing,hamster::ESingletonType,ESingletonType_WorldObjectReferencingHandler,CWorldObjectReferencing> {
	SHamsterObject_OnHeap<CWorldObjectReferencing,hamster::ESingletonType,ESingletonType_WorldObjectReferencingHandler,CWorldObjectReferencing>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CWorldObjectReferencing,hamster::ESingletonType,ESingletonType_WorldObjectReferencingHandler,CWorldObjectReferencing>,hamster::SHamsterObject_InCage<CWorldObjectReferencing,hamster::ESingletonType,ESingletonType_WorldObjectReferencingHandler,CWorldObjectReferencing,ECageType_End> > : SHamsterObject_OnHeap<CWorldObjectReferencing,hamster::ESingletonType,ESingletonType_WorldObjectReferencingHandler,CWorldObjectReferencing> {
};

struct CHamsterObject<CWorldObjectReferencing,hamster::ESingletonType,ESingletonType_WorldObjectReferencingHandler,CWorldObjectReferencing,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CWorldObjectReferencing,hamster::ESingletonType,ESingletonType_WorldObjectReferencingHandler,CWorldObjectReferencing>,hamster::SHamsterObject_InCage<CWorldObjectReferencing,hamster::ESingletonType,ESingletonType_WorldObjectReferencingHandler,CWorldObjectReferencing,ECageType_End> > {
};

struct CSingleton<CWorldObjectReferencing,ESingletonType_WorldObjectReferencingHandler,ECageType_End> : CHamsterObject<CWorldObjectReferencing,hamster::ESingletonType,ESingletonType_WorldObjectReferencingHandler,CWorldObjectReferencing,ECageType_End> {
};

__vtbl_ptr_type CWorldObjectReferencing virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWorldObjectReferencing::~CWorldObjectReferencing,
		/* .__delta2 = */ -15896
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -17392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -17376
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

__vtbl_ptr_type CWorldObjectReferencing::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CWorldObjectReferencing::RegisterData,
		/* .__delta2 = */ 24824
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
		/* .__pfn = */ &CWorldObjectReferencing::UnRegisterData,
		/* .__delta2 = */ 24936
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CWorldObjectReferencing::AreYouDoneYet,
		/* .__delta2 = */ -15824
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CWorldObjectReferencing::GetChunkID,
		/* .__delta2 = */ -15816
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CWorldObjectReferencing::~CWorldObjectReferencing,
		/* .__delta2 = */ -15896
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CWorldObjectReferencing,ESingletonType_WorldObjectReferencingHandler,ECageType_End> singleton_worms;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
SWORMSData *WORMSLookup::SWORMSLookup::m_paWORMSLookupData;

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

void CWorldObjectReferencing::~CWorldObjectReferencing(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

CWorldObjectReferencing* CWorldObjectReferencing::CWorldObjectReferencing(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

bool CWorldObjectReferencing::AreYouDoneYet() {}

uint32_t CWorldObjectReferencing::GetChunkID() {}

uint32_t CWorldObjectReferencing::GetChunkVersion() {}

void CWorldObjectReferencing::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

void CWorldObjectReferencing::UnRegisterData() {}

SWORMSData* CWorldObjectReferencing::GetWorldObjectInfo(SMD5Key &key) {
	SMD5Key &nKey;
	unsigned int nLoop;
	SMD5Key theKey;
	SMD5Key *this;
	int i;
	SMD5Key &rhs;
}

CAutoPtr<IChunkDataModule,int> IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule() {}

void IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule() {}

creator_function_return_type hamster::CHamsterObjectCreator<CWorldObjectReferencing, CWorldObjectReferencing>::Create() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_WorldObjectReferencing_WorldObjectReferencing.cppfPaaaa() {}
