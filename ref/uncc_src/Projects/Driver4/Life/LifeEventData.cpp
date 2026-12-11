// STATUS: NOT STARTED

#include "LifeEventData.h"

struct FLifeLogicChunkDistributor {
	FLifeLogicChunkDistributor& operator=();
	FLifeLogicChunkDistributor();
	FLifeLogicChunkDistributor();
	void operator()(CChunk &chunk, SLifeDataObjects *pCreatedData);
};

struct SHamsterObject_OnHeap<CLifeEventData,hamster::EFactoryType,EFactoryType_LifeEventDataModule,CLifeEventData> {
	SHamsterObject_OnHeap<CLifeEventData,hamster::EFactoryType,EFactoryType_LifeEventDataModule,CLifeEventData>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeEventData,hamster::EFactoryType,EFactoryType_LifeEventDataModule,CLifeEventData>,hamster::SHamsterObject_InCage<CLifeEventData,hamster::EFactoryType,EFactoryType_LifeEventDataModule,CLifeEventData,ECageType_End> > : SHamsterObject_OnHeap<CLifeEventData,hamster::EFactoryType,EFactoryType_LifeEventDataModule,CLifeEventData> {
};

struct CHamsterObject<CLifeEventData,hamster::EFactoryType,EFactoryType_LifeEventDataModule,CLifeEventData,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeEventData,hamster::EFactoryType,EFactoryType_LifeEventDataModule,CLifeEventData>,hamster::SHamsterObject_InCage<CLifeEventData,hamster::EFactoryType,EFactoryType_LifeEventDataModule,CLifeEventData,ECageType_End> > {
};

struct CFactory<CLifeEventData,EFactoryType_LifeEventDataModule,ECageType_End> : CHamsterObject<CLifeEventData,hamster::EFactoryType,EFactoryType_LifeEventDataModule,CLifeEventData,ECageType_End> {
};

uint ls_s_n_free = 0;
uint ls_m_n_free = 0;
uint ls_s_ac_free = 0;
uint ls_m_ac_free = 0;
uint ls_l_ac_free;
uint ls_v_i_free = 0;
uint ls_c_i_free = 0;
uint ls_s_i_free = 0;

__vtbl_ptr_type CLifeEventData::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventData::RegisterData,
		/* .__delta2 = */ 22880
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
		/* .__pfn = */ &CLifeEventData::UnRegisterData,
		/* .__delta2 = */ 23200
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet,
		/* .__delta2 = */ -72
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
		/* .__pfn = */ &CLifeEventData::~CLifeEventData,
		/* .__delta2 = */ 22528
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeEventData virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventData::~CLifeEventData,
		/* .__delta2 = */ 22528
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

CFactory<CLifeEventData,EFactoryType_LifeEventDataModule,ECageType_End> factory_lifeEventDataModule;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

CLifeEventData* CLifeEventData::CLifeEventData(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
}

void CLifeEventData::~CLifeEventData(int __in_chrg) {
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void CLifeEventData::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	MAv2 position;
	CLifeEventData *rhs;
	CLifeEventData *from;
	CLifeEventData *p;
	CLifeEventData *from;
}

void CLifeEventData::UnRegisterData() {}

void CLifeEventData::Initialise() {
	CLifeEventData *pToCopy;
	CLifeEventData *from;
	CLifeEventData *p;
	CLifeEventData *from;
}

void CLifeEventData::EndLifeEvent(bool restarting) {
	MAv2 position;
}

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

SLifeDataObjects& CLifeEventData::dataObjects() {}

CAutoPtr<CLifeLogic,int> CLifeEventData::GetLogic() {}

void CLifeEventData::End(kMissionResult result, LocalisedString &message, float fDelay) {}

bool CLifeEventData::HasSucceeded() {}

bool CLifeEventData::HasFailed() {}

void CLifeEventData::Step() {}

void CLifeEventData::Draw(CAutoPtr<IViewport_Draw,int> pViewport) {}

bool CLifeEventData::Initialised() {}

bool CLifeEventData::DataLoaded() {}

CAutoPtr<CActiveNodeCollectionManager,int> CLifeEventData::GetActiveNodeManager() {}

EMS_MissionID CLifeEventData::GetLifeEventID() {}

bool CLifeEventData::IsAudioLoaded() {}

void void hamster::SHamsterDelete::operator()<CActiveNodeCollectionManager>(CActiveNodeCollectionManager *pPointer) {
	ECageType eCage;
	CActiveNodeCollectionManager *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CLifeLogic>(CLifeLogic *pPointer) {
	ECageType eCage;
	CLifeLogic *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CActorSets>(CActorSets *pPointer) {
	ECageType eCage;
	CActorSets *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CLifePropertyStream>(CLifePropertyStream *pPointer) {
	ECageType eCage;
	CLifePropertyStream *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CWireCollectionManager>(CWireCollectionManager *pPointer) {
	ECageType eCage;
	CWireCollectionManager *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CLifeNodeFactory>(CLifeNodeFactory *pPointer) {
	ECageType eCage;
	CLifeNodeFactory *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CLifeActorFactory>(CLifeActorFactory *pPointer) {
	ECageType eCage;
	CLifeActorFactory *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CLifeSpooledSoundBankTable>(CLifeSpooledSoundBankTable *pPointer) {
	ECageType eCage;
	CLifeSpooledSoundBankTable *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CLifePermanentSoundBankTable>(CLifePermanentSoundBankTable *pPointer) {
	ECageType eCage;
	CLifePermanentSoundBankTable *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CStringCollection>(CStringCollection *pPointer) {
	ECageType eCage;
	CStringCollection *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CScriptCounterCollection>(CScriptCounterCollection *pPointer) {
	ECageType eCage;
	CScriptCounterCollection *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CNetworkDataCollection>(CNetworkDataCollection *pPointer) {
	ECageType eCage;
	CNetworkDataCollection *ptr;
	ECageType eCage;
}

FMainLifeChunkDistributor FMainLifeChunkDistributor DistributeLifeChunks<FMainLifeChunkDistributor>(CChunk &chunk, FMainLifeChunkDistributor distributor, SLifeDataObjects *pCreatedData) {
	CChunk *this;
	SLifeDataObjects *pCreatedData;
	int nNumberOfTastyNutritiousChunks;
	CFileChunker chunky;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
	uint32 nChunkFlavour;
}

bool IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet() {}

uint32 IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID() {
	CChunkDataReceiver *this;
}

CAutoPtr<IChunkDataModule,int> IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule() {}

void IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule() {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeEventData, CLifeEventData>::Create() {}

FLifeLogicChunkDistributor FLifeLogicChunkDistributor DistributeLifeChunks<FLifeLogicChunkDistributor>(CChunk &chunk, FLifeLogicChunkDistributor distributor, SLifeDataObjects *pCreatedData) {
	CChunk *this;
	FLifeLogicChunkDistributor distributor;
	SLifeDataObjects *pCreatedData;
	int nNumberOfTastyNutritiousChunks;
	CFileChunker chunky;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
}

void FLifeLogicChunkDistributor::operator()(CChunk &chunk, SLifeDataObjects *pCreatedData) {
	uint32 nChunkFlavour;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	int num;
	CChunk *this;
	CChunk *this;
}

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(CChunk &chunk, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CChunk *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_LifeEventData.cppwLaaaa() {}
