// STATUS: NOT STARTED

#include "GadgetHandler.h"

struct SHamsterObject_OnHeap<CGadgetHandler,hamster::ESingletonType,ESingletonType_GadgetHandler,CGadgetHandler> {
	SHamsterObject_OnHeap<CGadgetHandler,hamster::ESingletonType,ESingletonType_GadgetHandler,CGadgetHandler>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGadgetHandler,hamster::ESingletonType,ESingletonType_GadgetHandler,CGadgetHandler>,hamster::SHamsterObject_InCage<CGadgetHandler,hamster::ESingletonType,ESingletonType_GadgetHandler,CGadgetHandler,ECageType_End> > : SHamsterObject_OnHeap<CGadgetHandler,hamster::ESingletonType,ESingletonType_GadgetHandler,CGadgetHandler> {
};

struct CHamsterObject<CGadgetHandler,hamster::ESingletonType,ESingletonType_GadgetHandler,CGadgetHandler,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGadgetHandler,hamster::ESingletonType,ESingletonType_GadgetHandler,CGadgetHandler>,hamster::SHamsterObject_InCage<CGadgetHandler,hamster::ESingletonType,ESingletonType_GadgetHandler,CGadgetHandler,ECageType_End> > {
};

struct CSingleton<CGadgetHandler,ESingletonType_GadgetHandler,ECageType_End> : CHamsterObject<CGadgetHandler,hamster::ESingletonType,ESingletonType_GadgetHandler,CGadgetHandler,ECageType_End> {
};

__vtbl_ptr_type CGadgetHandler::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CGadgetHandler::RegisterData,
		/* .__delta2 = */ 24624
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
		/* .__pfn = */ &CGadgetHandler::UnRegisterData,
		/* .__delta2 = */ 24736
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CGadgetHandler::AreYouDoneYet,
		/* .__delta2 = */ -16008
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CGadgetHandler::GetChunkID,
		/* .__delta2 = */ -16000
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CGadgetHandler::~CGadgetHandler,
		/* .__delta2 = */ -16080
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CGadgetHandler virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGadgetHandler::~CGadgetHandler,
		/* .__delta2 = */ -16080
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGadgetHandler::CreateModule,
		/* .__delta2 = */ 24600
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGadgetHandler::DeleteModule,
		/* .__delta2 = */ 24616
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

static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CSingleton<CGadgetHandler,ESingletonType_GadgetHandler,ECageType_End> singleton_gadgetHandler;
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

void CGadgetHandler::~CGadgetHandler(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

CGadgetHandler* CGadgetHandler::CGadgetHandler(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

ESpoolType CGadgetHandler::GetSpoolType() {}

bool CGadgetHandler::AreYouDoneYet() {}

uint32_t CGadgetHandler::GetChunkID() {}

uint32_t CGadgetHandler::GetChunkVersion() {}

PI_HANDLE CGadgetHandler::GetGadgetModelHandle(uint assetID) {
	PI_HANDLE handle;
	SGadgetLookup *this;
	unsigned int nGadgetID;
	unsigned int nLoop;
}

CAutoPtr<IChunkDataModule,int> CGadgetHandler::CreateModule() {}

void CGadgetHandler::DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule) {}

void CGadgetHandler::RegisterData(CAutoPtr<IChunkDataModule,int> &piModule) {}

void CGadgetHandler::UnregisterData(CAutoPtr<IChunkDataModule,int> &piModule) {}

void CGadgetHandler::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

void CGadgetHandler::UnRegisterData() {}

creator_function_return_type hamster::CHamsterObjectCreator<CGadgetHandler, CGadgetHandler>::Create() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_Gadgets_GadgetHandler.cppyqaaaa() {}
