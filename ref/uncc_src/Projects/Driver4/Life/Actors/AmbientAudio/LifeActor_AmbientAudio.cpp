// STATUS: NOT STARTED

#include "LifeActor_AmbientAudio.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10398;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeActor_AmbientAudio : ILifeActor, ILifeEntity {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAm4 m_matrix;
	SAudioClipProperty m_audioClip;
	CAutoPtr<ISound2D,int> m_piChannel;
	MAreal m_fullVolumeRadius;
	MAreal m_fadeOutRadius;
	bool m_bCreated;
	bool m_bInside;
	uint64 m_uid;
	
public:
	CLifeActor_AmbientAudio& operator=();
	CLifeActor_AmbientAudio();
	CLifeActor_AmbientAudio();
	/* vtable[1] */ virtual CLifeActor_AmbientAudio(CLifeActor_AmbientAudio*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface();
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[4] */ virtual CAutoPtr<ISpoolableMissionObject,int> CreateInstance();
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[2] */ virtual int Update();
	/* vtable[3] */ virtual void Render();
private:
	void PlaySound();
	void StopSound();
	static void SoundCallback(/* parameters unknown */);
};

struct SHamsterObject_InCage<CLifeActor_AmbientAudio,hamster::EFactoryType,EFactoryType_LifeActor_AmbientAudio,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_AmbientAudio,hamster::EFactoryType,EFactoryType_LifeActor_AmbientAudio,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_AmbientAudio,hamster::EFactoryType,EFactoryType_LifeActor_AmbientAudio,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_AmbientAudio,hamster::EFactoryType,EFactoryType_LifeActor_AmbientAudio,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_AmbientAudio,hamster::EFactoryType,EFactoryType_LifeActor_AmbientAudio,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_AmbientAudio,hamster::EFactoryType,EFactoryType_LifeActor_AmbientAudio,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_AmbientAudio,hamster::EFactoryType,EFactoryType_LifeActor_AmbientAudio,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_AmbientAudio,hamster::EFactoryType,EFactoryType_LifeActor_AmbientAudio,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_AmbientAudio,EFactoryType_LifeActor_AmbientAudio,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_AmbientAudio,hamster::EFactoryType,EFactoryType_LifeActor_AmbientAudio,ILifeActor,ECageType_LifeSystemActors_Small> {
};

__vtbl_ptr_type CLifeActor_AmbientAudio::ILifeEntity virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::~CLifeActor_AmbientAudio,
		/* .__delta2 = */ 9760
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::Update,
		/* .__delta2 = */ -27144
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::Render,
		/* .__delta2 = */ -26224
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_AmbientAudio virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::~CLifeActor_AmbientAudio,
		/* .__delta2 = */ 9760
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::Initialise,
		/* .__delta2 = */ -26656
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::GetUID,
		/* .__delta2 = */ 9824
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::CreateInstance,
		/* .__delta2 = */ 9816
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::Create,
		/* .__delta2 = */ -26456
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::Delete,
		/* .__delta2 = */ -26344
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::hamsterFactoryType,
		/* .__delta2 = */ 9832
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::QueryInterface,
		/* .__delta2 = */ -26240
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_AmbientAudio::QueryInterface,
		/* .__delta2 = */ -26232
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeActor_AmbientAudio,EFactoryType_LifeActor_AmbientAudio,ECageType_LifeSystemActors_Small> factorytype_lifeactor_AmbientAudio;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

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

int CLifeActor_AmbientAudio::Update() {
	int sleep;
	MAv4 v4PlayerPos;
	float dx;
	float dz;
	float fDistance;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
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

void CLifeActor_AmbientAudio::~CLifeActor_AmbientAudio(int __in_chrg) {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
}

CAutoPtr<ISpoolableMissionObject,int> CLifeActor_AmbientAudio::CreateInstance() {}

uint64 CLifeActor_AmbientAudio::GetUID() {}

EFactoryType CLifeActor_AmbientAudio::hamsterFactoryType() {}

CAutoPtr<ILifeActor,int> CLifeActor_AmbientAudio::Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects) {
	int flags;
	CLifeActor_AmbientAudio *pToCopy;
	CLifeActor_AmbientAudio *from;
	CLifeActor_AmbientAudio *p;
	ILifeActor *from;
}

bool CLifeActor_AmbientAudio::Create() {
	CLifeActor_AmbientAudio *pToCopy;
	CLifeActor_AmbientAudio *from;
	CLifeActor_AmbientAudio *p;
}

void CLifeActor_AmbientAudio::Delete() {
	CLifeActor_AmbientAudio *pToCopy;
	CLifeActor_AmbientAudio *from;
	CLifeActor_AmbientAudio *p;
}

CAutoPtr<IQueryActorInterface,int> CLifeActor_AmbientAudio::QueryInterface() {}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_AmbientAudio::QueryInterface() {}

void CLifeActor_AmbientAudio::Render() {}

void CLifeActor_AmbientAudio::PlaySound() {}

void CLifeActor_AmbientAudio::StopSound() {}

void CLifeActor_AmbientAudio::SoundCallback(ESoundCallbackCause cause, int param) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_AmbientAudio, ILifeActor, 30>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_AmbientAudio_LifeActor_AmbientAudio.cppvraaaa() {}
