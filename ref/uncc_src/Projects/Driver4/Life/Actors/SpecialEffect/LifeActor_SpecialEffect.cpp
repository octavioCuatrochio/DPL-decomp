// STATUS: NOT STARTED

#include "LifeActor_SpecialEffect.h"

struct CLifeActor_SpecialEffect : ILifeActor, ILifeEntity {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAm4 m_matrix;
	MAv4 m_offset;
	bool m_offsetSet;
	PARTICLE_EFFECT_HANDLE m_particleEffectHandle;
	int m_assetID;
	bool m_bCreated;
	uint64 m_uid;
	CAutoPtr<ILifeActor,int> m_pAttachedToActor;
	
public:
	CLifeActor_SpecialEffect& operator=();
	CLifeActor_SpecialEffect();
	CLifeActor_SpecialEffect();
	/* vtable[1] */ virtual CLifeActor_SpecialEffect(CLifeActor_SpecialEffect*, int, void);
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
	MAm4 GetAttachedMatrix();
};

struct SHamsterObject_InCage<CLifeActor_SpecialEffect,hamster::EFactoryType,EFactoryType_LifeActor_SpecialEffect,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_SpecialEffect,hamster::EFactoryType,EFactoryType_LifeActor_SpecialEffect,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_SpecialEffect,hamster::EFactoryType,EFactoryType_LifeActor_SpecialEffect,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_SpecialEffect,hamster::EFactoryType,EFactoryType_LifeActor_SpecialEffect,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_SpecialEffect,hamster::EFactoryType,EFactoryType_LifeActor_SpecialEffect,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_SpecialEffect,hamster::EFactoryType,EFactoryType_LifeActor_SpecialEffect,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_SpecialEffect,hamster::EFactoryType,EFactoryType_LifeActor_SpecialEffect,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_SpecialEffect,hamster::EFactoryType,EFactoryType_LifeActor_SpecialEffect,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_SpecialEffect,EFactoryType_LifeActor_SpecialEffect,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_SpecialEffect,hamster::EFactoryType,EFactoryType_LifeActor_SpecialEffect,ILifeActor,ECageType_LifeSystemActors_Small> {
};

__vtbl_ptr_type CLifeActor_SpecialEffect::ILifeEntity virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::~CLifeActor_SpecialEffect,
		/* .__delta2 = */ -19744
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::Update,
		/* .__delta2 = */ -20192
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::Render,
		/* .__delta2 = */ 10216
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_SpecialEffect virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::~CLifeActor_SpecialEffect,
		/* .__delta2 = */ -19744
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::Initialise,
		/* .__delta2 = */ -19640
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::GetUID,
		/* .__delta2 = */ 10200
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::CreateInstance,
		/* .__delta2 = */ 10192
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::Create,
		/* .__delta2 = */ -20904
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::Delete,
		/* .__delta2 = */ -20392
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::hamsterFactoryType,
		/* .__delta2 = */ 10208
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::QueryInterface,
		/* .__delta2 = */ -19480
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_SpecialEffect::QueryInterface,
		/* .__delta2 = */ -19472
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeActor_SpecialEffect,EFactoryType_LifeActor_SpecialEffect,ECageType_LifeSystemActors_Small> factorytype_lifeactor_SpecialEffect;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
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

bool CLifeActor_SpecialEffect::Create() {
	MAm4 matrix;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	CLifeActor_SpecialEffect *pToCopy;
	CLifeActor_SpecialEffect *from;
	CLifeActor_SpecialEffect *p;
}

void CLifeActor_SpecialEffect::Delete() {
	CLifeActor_SpecialEffect *pToCopy;
	CLifeActor_SpecialEffect *from;
	CLifeActor_SpecialEffect *p;
}

int CLifeActor_SpecialEffect::Update() {
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IGetPosition> *result;
	QueryGameInterface<IMovingObject> *result;
	MAm4 m4Transform;
}

MAm4 CLifeActor_SpecialEffect::GetAttachedMatrix() {
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> piMovingObject;
	MAm4 rotMatrix;
	MAm4 mat;
	QueryGameInterface<IMovingObject> *result;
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

MAm4 MAm4::operator*(MAm4 &rhs) {
	MAm4 *result;
	MAm4 *this;
	uint128_t m0;
	uint128_t m1;
	uint128_t m2;
	uint128_t m3;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

CAutoPtr<ISpoolableMissionObject,int> CLifeActor_SpecialEffect::CreateInstance() {}

uint64 CLifeActor_SpecialEffect::GetUID() {}

EFactoryType CLifeActor_SpecialEffect::hamsterFactoryType() {}

void CLifeActor_SpecialEffect::Render() {}

void CLifeActor_SpecialEffect::~CLifeActor_SpecialEffect(int __in_chrg) {
	ILifeActor *this;
	int __in_chrg;
	int __in_chrg;
	IQueryActorInterface *this;
	IInterface *this;
	int __in_chrg;
}

CAutoPtr<ILifeActor,int> CLifeActor_SpecialEffect::Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects) {
	uint128_t t1;
	uint128_t t2;
	CLifeActor_SpecialEffect *pToCopy;
	CLifeActor_SpecialEffect *from;
	CLifeActor_SpecialEffect *p;
	ILifeActor *from;
}

CAutoPtr<IQueryActorInterface,int> CLifeActor_SpecialEffect::QueryInterface() {}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_SpecialEffect::QueryInterface() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_SpecialEffect, ILifeActor, 30>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_SpecialEffect_LifeActor_SpecialEffect.cppHJaaaa() {}
