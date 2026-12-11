// STATUS: NOT STARTED

#include "CSpooledVehicleSoundModule.h"

struct SVehicleSpoolHeader {
	uint32 headerID;
	uint32 offsetVSS;
	uint32 offsetSBK;
	uint32 sizeSBK;
};

struct SHamsterObject_OnHeap<CSpooledVehicleSoundModule,hamster::EFactoryType,EFactoryType_SpooledVehicleSoundModule,IChunkDataModule> {
	SHamsterObject_OnHeap<CSpooledVehicleSoundModule,hamster::EFactoryType,EFactoryType_SpooledVehicleSoundModule,IChunkDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSpooledVehicleSoundModule,hamster::EFactoryType,EFactoryType_SpooledVehicleSoundModule,IChunkDataModule>,hamster::SHamsterObject_InCage<CSpooledVehicleSoundModule,hamster::EFactoryType,EFactoryType_SpooledVehicleSoundModule,IChunkDataModule,ECageType_End> > : SHamsterObject_OnHeap<CSpooledVehicleSoundModule,hamster::EFactoryType,EFactoryType_SpooledVehicleSoundModule,IChunkDataModule> {
};

struct CHamsterObject<CSpooledVehicleSoundModule,hamster::EFactoryType,EFactoryType_SpooledVehicleSoundModule,IChunkDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSpooledVehicleSoundModule,hamster::EFactoryType,EFactoryType_SpooledVehicleSoundModule,IChunkDataModule>,hamster::SHamsterObject_InCage<CSpooledVehicleSoundModule,hamster::EFactoryType,EFactoryType_SpooledVehicleSoundModule,IChunkDataModule,ECageType_End> > {
};

struct CFactory<CSpooledVehicleSoundModule,EFactoryType_SpooledVehicleSoundModule,ECageType_End> : CHamsterObject<CSpooledVehicleSoundModule,hamster::EFactoryType,EFactoryType_SpooledVehicleSoundModule,IChunkDataModule,ECageType_End> {
};

__vtbl_ptr_type CSpooledVehicleSoundModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpooledVehicleSoundModule::RegisterData,
		/* .__delta2 = */ 16232
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpooledVehicleSoundModule::RegisterData,
		/* .__delta2 = */ 16848
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpooledVehicleSoundModule::UnRegisterData,
		/* .__delta2 = */ 16488
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpooledVehicleSoundModule::AreYouDoneYet,
		/* .__delta2 = */ 16896
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpooledVehicleSoundModule::GetChunkID,
		/* .__delta2 = */ 17032
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpooledVehicleSoundModule::~CSpooledVehicleSoundModule,
		/* .__delta2 = */ 16728
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CSpooledVehicleSoundModule,EFactoryType_SpooledVehicleSoundModule,ECageType_End> factory_SpooledVehicleSoundModule;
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

void CSpooledVehicleSoundModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	SVehicleSpoolHeader *pHeader;
	CSpooledVehicleSoundModule *pOther;
}

void CSpooledVehicleSoundModule::UnRegisterData() {
	CSpooledVehicleSoundModule *pOther;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CSpooledVehicleSoundModule* CSpooledVehicleSoundModule::CSpooledVehicleSoundModule() {
	IChunkDataModule *this;
}

void CSpooledVehicleSoundModule::~CSpooledVehicleSoundModule(int __in_chrg) {
	IChunkDataModule *this;
	int __in_chrg;
	int __in_chrg;
	SDataModule *this;
}

void CSpooledVehicleSoundModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

bool CSpooledVehicleSoundModule::AreYouDoneYet() {}

int CSpooledVehicleSoundModule::GetBankID(bool bScanAll) {}

int CSpooledVehicleSoundModule::SwapAddress(int address, bool bSetSwappedTo) {
	int old;
}

uint32 CSpooledVehicleSoundModule::GetChunkID() {}

creator_function_return_type hamster::CHamsterObjectCreator<CSpooledVehicleSoundModule, IChunkDataModule>::Create() {}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_Sound_CSpooledVehicleSoundModule.cppGwaaaa() {}
