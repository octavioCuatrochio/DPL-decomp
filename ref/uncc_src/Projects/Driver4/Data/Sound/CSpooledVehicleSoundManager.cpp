// STATUS: NOT STARTED

#include "CSpooledVehicleSoundManager.h"

struct CSpooledVehicleSoundManager : IChunkDataManager {
	CSpooledVehicleSoundManager& operator=();
	CSpooledVehicleSoundManager();
	CSpooledVehicleSoundManager();
	/* vtable[1] */ virtual CSpooledVehicleSoundManager(CSpooledVehicleSoundManager*, int, void);
private:
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule);
};

struct SHamsterObject_OnHeap<CSpooledVehicleSoundManager,hamster::ESingletonType,ESingletonType_SpooledVehicleSoundManager,IChunkDataManager> {
	SHamsterObject_OnHeap<CSpooledVehicleSoundManager,hamster::ESingletonType,ESingletonType_SpooledVehicleSoundManager,IChunkDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSpooledVehicleSoundManager,hamster::ESingletonType,ESingletonType_SpooledVehicleSoundManager,IChunkDataManager>,hamster::SHamsterObject_InCage<CSpooledVehicleSoundManager,hamster::ESingletonType,ESingletonType_SpooledVehicleSoundManager,IChunkDataManager,ECageType_End> > : SHamsterObject_OnHeap<CSpooledVehicleSoundManager,hamster::ESingletonType,ESingletonType_SpooledVehicleSoundManager,IChunkDataManager> {
};

struct CHamsterObject<CSpooledVehicleSoundManager,hamster::ESingletonType,ESingletonType_SpooledVehicleSoundManager,IChunkDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSpooledVehicleSoundManager,hamster::ESingletonType,ESingletonType_SpooledVehicleSoundManager,IChunkDataManager>,hamster::SHamsterObject_InCage<CSpooledVehicleSoundManager,hamster::ESingletonType,ESingletonType_SpooledVehicleSoundManager,IChunkDataManager,ECageType_End> > {
};

struct CSingleton<CSpooledVehicleSoundManager,ESingletonType_SpooledVehicleSoundManager,ECageType_End> : CHamsterObject<CSpooledVehicleSoundManager,hamster::ESingletonType,ESingletonType_SpooledVehicleSoundManager,IChunkDataManager,ECageType_End> {
};

__vtbl_ptr_type CSpooledVehicleSoundManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpooledVehicleSoundManager::~CSpooledVehicleSoundManager,
		/* .__delta2 = */ -18072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpooledVehicleSoundManager::CreateModule,
		/* .__delta2 = */ 16104
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpooledVehicleSoundManager::DeleteModule,
		/* .__delta2 = */ 16160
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

CSingleton<CSpooledVehicleSoundManager,ESingletonType_SpooledVehicleSoundManager,ECageType_End> singleton_SpooledVehicleSoundManager;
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

void CSpooledVehicleSoundManager::~CSpooledVehicleSoundManager(int __in_chrg) {
	IChunkDataManager *this;
	IInterface *this;
}

CAutoPtr<IChunkDataModule,int> CSpooledVehicleSoundManager::CreateModule() {
	creator_function_return_type p;
}

void CSpooledVehicleSoundManager::DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule) {
	SHamsterDelete d;
}

creator_function_return_type hamster::CHamsterObjectCreator<CSpooledVehicleSoundManager, IChunkDataManager>::Create() {}

void void hamster::SHamsterDelete::operator()<IChunkDataModule>(IChunkDataModule *pPointer) {
	ECageType eCage;
	IChunkDataModule *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_Sound_CSpooledVehicleSoundManager.cppGxaaaa() {}
