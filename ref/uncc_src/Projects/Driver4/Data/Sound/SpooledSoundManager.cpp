// STATUS: NOT STARTED

#include "SpooledSoundManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9619;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<SpooledSoundManager,hamster::ESingletonType,ESingletonType_SpooledSoundManager,SpooledSoundManager> {
	SHamsterObject_OnHeap<SpooledSoundManager,hamster::ESingletonType,ESingletonType_SpooledSoundManager,SpooledSoundManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SpooledSoundManager,hamster::ESingletonType,ESingletonType_SpooledSoundManager,SpooledSoundManager>,hamster::SHamsterObject_InCage<SpooledSoundManager,hamster::ESingletonType,ESingletonType_SpooledSoundManager,SpooledSoundManager,ECageType_End> > : SHamsterObject_OnHeap<SpooledSoundManager,hamster::ESingletonType,ESingletonType_SpooledSoundManager,SpooledSoundManager> {
};

struct CHamsterObject<SpooledSoundManager,hamster::ESingletonType,ESingletonType_SpooledSoundManager,SpooledSoundManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SpooledSoundManager,hamster::ESingletonType,ESingletonType_SpooledSoundManager,SpooledSoundManager>,hamster::SHamsterObject_InCage<SpooledSoundManager,hamster::ESingletonType,ESingletonType_SpooledSoundManager,SpooledSoundManager,ECageType_End> > {
};

struct CSingleton<SpooledSoundManager,ESingletonType_SpooledSoundManager,ECageType_End> : CHamsterObject<SpooledSoundManager,hamster::ESingletonType,ESingletonType_SpooledSoundManager,SpooledSoundManager,ECageType_End> {
};

__vtbl_ptr_type SpooledSoundManager::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSoundManager::RegisterData,
		/* .__delta2 = */ 21400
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
		/* .__pfn = */ &SpooledSoundManager::UnRegisterData,
		/* .__delta2 = */ 21624
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSoundManager::AreYouDoneYet,
		/* .__delta2 = */ 21160
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID,
		/* .__delta2 = */ -17408
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSoundManager::~SpooledSoundManager,
		/* .__delta2 = */ 18768
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type SpooledSoundManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpooledSoundManager::~SpooledSoundManager,
		/* .__delta2 = */ 18768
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

CSingleton<SpooledSoundManager,ESingletonType_SpooledSoundManager,ECageType_End> singleton_SpooledSoundManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

SpooledSoundManager* SpooledSoundManager::SpooledSoundManager(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
	int i;
}

void SpooledSoundManager::~SpooledSoundManager(int __in_chrg) {
	int i;
	int i;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

bool SpooledSoundManager::RegisterMissionBank(int bankID, MAv2ref position) {}

bool SpooledSoundManager::RegisterBank(int bankID) {}

void SpooledSoundManager::UnregisterBank(int bankID) {
	int i;
}

bool SpooledSoundManager::IsBankLoaded(int bankID) {
	int i;
}

bool SpooledSoundManager::ActivateSubtitle(int bankID, int sample) {
	int i;
	SpooledSoundModule *this;
	int sample;
	SpooledSoundModule *this;
	int sample;
	void *pTXT;
	void *pSBN;
	int i;
	SpooledSoundModule *this;
	int sample;
	SpooledSoundModule *this;
	int sample;
	void *pTXT;
	void *pSBN;
}

void SpooledSoundManager::DeactivateSubtitle(int bankID, int sample) {
	int i;
}

bool SpooledSoundManager::AreYouDoneYet() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void* SpooledSoundModule::MakePointer(uint32 offset) {}

bool SpooledSoundManager::HasRegistrationCompleted() {}

void SpooledSoundManager::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

void SpooledSoundManager::UnRegisterData() {}

void SpooledSoundManager::Resurrect(int bankID) {
	int i;
	SpooledMissionSoundModule *this;
	int i;
	SpooledSpeechSoundModule *this;
}

SpooledSoundModule* SpooledSoundManager::FindMissionModule() {
	int i;
	SpooledMissionSoundModule *this;
}

SpooledSoundModule* SpooledSoundManager::FindSpeechModule() {
	int i;
	SpooledSpeechSoundModule *this;
}

void SpooledSoundManager::DeactivateSubtitle(SpooledSoundModule *pModule) {
	SpooledSoundModule *this;
}

uint32 IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID() {
	CChunkDataReceiver *this;
}

CAutoPtr<IChunkDataModule,int> IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule() {}

void IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule() {}

creator_function_return_type hamster::CHamsterObjectCreator<SpooledSoundManager, SpooledSoundManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Data_Sound_SpooledSoundManager.cppwyaaaa() {}
