// STATUS: NOT STARTED

#include "SpoolingTextManager.h"

struct ISpoolingTextManager : IChunkDataManager {
	ISpoolingTextManager& operator=();
	ISpoolingTextManager();
	ISpoolingTextManager();
	/* vtable[1] */ virtual ISpoolingTextManager(ISpoolingTextManager*, int, void);
	/* vtable[6] */ virtual RI_HTEXT GetTextHandle();
};

struct STextModule {
	bool bInUse;
	SpoolingTextModule module;
};

struct SpoolingTextManager : ISpoolingTextManager {
private:
	STextModule m_modules[6];
	
public:
	SpoolingTextManager& operator=();
	SpoolingTextManager();
	SpoolingTextManager();
	/* vtable[1] */ virtual SpoolingTextManager(SpoolingTextManager*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule);
	/* vtable[6] */ virtual RI_HTEXT GetTextHandle(uint16 textID);
};

struct SHamsterObject_OnHeap<SpoolingTextManager,hamster::ESingletonType,ESingletonType_SpoolingTextManager,IChunkDataManager> {
	SHamsterObject_OnHeap<SpoolingTextManager,hamster::ESingletonType,ESingletonType_SpoolingTextManager,IChunkDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SpoolingTextManager,hamster::ESingletonType,ESingletonType_SpoolingTextManager,IChunkDataManager>,hamster::SHamsterObject_InCage<SpoolingTextManager,hamster::ESingletonType,ESingletonType_SpoolingTextManager,IChunkDataManager,ECageType_End> > : SHamsterObject_OnHeap<SpoolingTextManager,hamster::ESingletonType,ESingletonType_SpoolingTextManager,IChunkDataManager> {
};

struct CHamsterObject<SpoolingTextManager,hamster::ESingletonType,ESingletonType_SpoolingTextManager,IChunkDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SpoolingTextManager,hamster::ESingletonType,ESingletonType_SpoolingTextManager,IChunkDataManager>,hamster::SHamsterObject_InCage<SpoolingTextManager,hamster::ESingletonType,ESingletonType_SpoolingTextManager,IChunkDataManager,ECageType_End> > {
};

struct CSingleton<SpoolingTextManager,ESingletonType_SpoolingTextManager,ECageType_End> : CHamsterObject<SpoolingTextManager,hamster::ESingletonType,ESingletonType_SpoolingTextManager,IChunkDataManager,ECageType_End> {
};

__vtbl_ptr_type SpoolingTextManager virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolingTextManager::~SpoolingTextManager,
		/* .__delta2 = */ 23232
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolingTextManager::CreateModule,
		/* .__delta2 = */ 23392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolingTextManager::DeleteModule,
		/* .__delta2 = */ 23464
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
		/* .__pfn = */ &SpoolingTextManager::GetTextHandle,
		/* .__delta2 = */ 23528
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<SpoolingTextManager,ESingletonType_SpoolingTextManager,ECageType_End> singleton_SpoolingTextManager;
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

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

SpoolingTextManager* SpoolingTextManager::SpoolingTextManager() {
	ISpoolingTextManager *this;
	IChunkDataManager *this;
	IInterface *this;
	int i;
}

void SpoolingTextManager::~SpoolingTextManager(int __in_chrg) {
	int i;
	STextModule *this;
	ISpoolingTextManager *this;
	int __in_chrg;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
}

CAutoPtr<IChunkDataModule,int> SpoolingTextManager::CreateModule() {}

void SpoolingTextManager::DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule) {
	int i;
	CAutoPtr<IChunkDataModule,int> &rhs;
}

RI_HTEXT SpoolingTextManager::GetTextHandle(uint16 textID) {
	int i;
}

creator_function_return_type hamster::CHamsterObjectCreator<SpoolingTextManager, IChunkDataManager>::Create() {
	int i;
}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_Text_SpoolingTextManager.cppBCaaaa() {}
