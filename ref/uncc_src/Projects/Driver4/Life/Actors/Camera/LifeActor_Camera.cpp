// STATUS: NOT STARTED

#include "LifeActor_Camera.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb13322;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeActor_Camera : ILifeActor {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAm4 m_matrix;
	uint64 m_uid;
	bool m_created;
	CAutoPtr<ILifeActor,int> m_pAttachTo;
	CAutoPtr<ILifeActor,int> m_pLookAt;
	CAutoPtr<ICamera,int> m_pCamera;
	
public:
	CLifeActor_Camera& operator=();
	CLifeActor_Camera();
	CLifeActor_Camera();
	/* vtable[1] */ virtual CLifeActor_Camera(CLifeActor_Camera*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> propStream, unsigned int nObjectIndex, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface();
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	MAv4 GetPosition();
	CAutoPtr<ICamera,int> GetCamera();
private:
	CAutoPtr<ICamera,int> CreateCamera();
};

struct SHamsterObject_InCage<CLifeActor_Camera,hamster::EFactoryType,EFactoryType_LifeActor_Camera,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_Camera,hamster::EFactoryType,EFactoryType_LifeActor_Camera,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Camera,hamster::EFactoryType,EFactoryType_LifeActor_Camera,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Camera,hamster::EFactoryType,EFactoryType_LifeActor_Camera,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_Camera,hamster::EFactoryType,EFactoryType_LifeActor_Camera,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_Camera,hamster::EFactoryType,EFactoryType_LifeActor_Camera,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Camera,hamster::EFactoryType,EFactoryType_LifeActor_Camera,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Camera,hamster::EFactoryType,EFactoryType_LifeActor_Camera,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_Camera,EFactoryType_LifeActor_Camera,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_Camera,hamster::EFactoryType,EFactoryType_LifeActor_Camera,ILifeActor,ECageType_LifeSystemActors_Small> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			},
			/* [1] = */ {
				/* .a = */ 0
			},
			/* [2] = */ {
				/* .a = */ 0
			},
			/* [3] = */ {
				/* .a = */ 0
			},
			/* [4] = */ {
				/* .a = */ 0
			},
			/* [5] = */ {
				/* .a = */ 0
			},
			/* [6] = */ {
				/* .a = */ 0
			},
			/* [7] = */ {
				/* .a = */ 0
			},
			/* [8] = */ {
				/* .a = */ 0
			},
			/* [9] = */ {
				/* .a = */ 0
			},
			/* [10] = */ {
				/* .a = */ 0
			},
			/* [11] = */ {
				/* .a = */ 0
			},
			/* [12] = */ {
				/* .a = */ 0
			},
			/* [13] = */ {
				/* .a = */ 0
			},
			/* [14] = */ {
				/* .a = */ 0
			},
			/* [15] = */ {
				/* .a = */ 0
			},
			/* [16] = */ {
				/* .a = */ 0
			},
			/* [17] = */ {
				/* .a = */ 0
			},
			/* [18] = */ {
				/* .a = */ 0
			},
			/* [19] = */ {
				/* .a = */ 0
			},
			/* [20] = */ {
				/* .a = */ 0
			},
			/* [21] = */ {
				/* .a = */ 0
			},
			/* [22] = */ {
				/* .a = */ 0
			},
			/* [23] = */ {
				/* .a = */ 0
			},
			/* [24] = */ {
				/* .a = */ 0
			},
			/* [25] = */ {
				/* .a = */ 0
			},
			/* [26] = */ {
				/* .a = */ 0
			},
			/* [27] = */ {
				/* .a = */ 0
			},
			/* [28] = */ {
				/* .a = */ 0
			},
			/* [29] = */ {
				/* .a = */ 0
			},
			/* [30] = */ {
				/* .a = */ 0
			},
			/* [31] = */ {
				/* .a = */ 0
			},
			/* [32] = */ {
				/* .a = */ 0
			},
			/* [33] = */ {
				/* .a = */ 0
			},
			/* [34] = */ {
				/* .a = */ 0
			},
			/* [35] = */ {
				/* .a = */ 0
			},
			/* [36] = */ {
				/* .a = */ 0
			},
			/* [37] = */ {
				/* .a = */ 0
			},
			/* [38] = */ {
				/* .a = */ 0
			},
			/* [39] = */ {
				/* .a = */ 0
			},
			/* [40] = */ {
				/* .a = */ 0
			},
			/* [41] = */ {
				/* .a = */ 0
			},
			/* [42] = */ {
				/* .a = */ 0
			},
			/* [43] = */ {
				/* .a = */ 0
			},
			/* [44] = */ {
				/* .a = */ 0
			},
			/* [45] = */ {
				/* .a = */ 0
			},
			/* [46] = */ {
				/* .a = */ 0
			},
			/* [47] = */ {
				/* .a = */ 0
			},
			/* [48] = */ {
				/* .a = */ 0
			},
			/* [49] = */ {
				/* .a = */ 0
			},
			/* [50] = */ {
				/* .a = */ 0
			},
			/* [51] = */ {
				/* .a = */ 0
			},
			/* [52] = */ {
				/* .a = */ 0
			},
			/* [53] = */ {
				/* .a = */ 0
			},
			/* [54] = */ {
				/* .a = */ 0
			},
			/* [55] = */ {
				/* .a = */ 0
			},
			/* [56] = */ {
				/* .a = */ 0
			},
			/* [57] = */ {
				/* .a = */ 0
			},
			/* [58] = */ {
				/* .a = */ 0
			},
			/* [59] = */ {
				/* .a = */ 0
			},
			/* [60] = */ {
				/* .a = */ 0
			},
			/* [61] = */ {
				/* .a = */ 0
			},
			/* [62] = */ {
				/* .a = */ 0
			},
			/* [63] = */ {
				/* .a = */ 0
			},
			/* [64] = */ {
				/* .a = */ 0
			}
		}
	}
};

__vtbl_ptr_type CLifeActor_Camera virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Camera::~CLifeActor_Camera,
		/* .__delta2 = */ 31168
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Camera::Initialise,
		/* .__delta2 = */ 31216
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Camera::GetUID,
		/* .__delta2 = */ 8208
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeActor::CreateInstance,
		/* .__delta2 = */ 7160
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Camera::Create,
		/* .__delta2 = */ 31336
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Camera::Delete,
		/* .__delta2 = */ 31424
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Camera::hamsterFactoryType,
		/* .__delta2 = */ 8216
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Camera::QueryInterface,
		/* .__delta2 = */ 31528
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Camera::QueryInterface,
		/* .__delta2 = */ 31536
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<CLifeActor_Camera,EFactoryType_LifeActor_Camera,ECageType_LifeSystemActors_Small> factory_lifeActor_camera;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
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

SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

CAutoPtr<ICamera,int> CLifeActor_Camera::CreateCamera() {
	CAutoPtr<ICamera,int> piCamera;
	creator_function_return_type p;
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> pLookAtPosition;
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> piGetObject;
	MAv4 voffset;
	QueryGameInterface<IGetPosition> *result;
	QueryGameInterface<IMovingObject> *result;
	MAv4 *this;
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> piGetObject;
	MAv4 voffset;
	MAm4 moffset;
	QueryGameInterface<IMovingObject> *result;
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> pGetPosition;
	MAreal offset;
	EFactoryType factoryType;
	int nCameraStepsPerUpdate;
	QueryGameInterface<IGetPosition> *result;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	creator_function_return_type p;
	creator_function_return_type p;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

CAutoPtr<ISpoolableMissionObject,int> ILifeActor::CreateInstance() {}

void SLifeEventDebugging::Reset() {}

uint64 CLifeActor_Camera::GetUID() {}

EFactoryType CLifeActor_Camera::hamsterFactoryType() {}

CLifeActor_Camera* CLifeActor_Camera::CLifeActor_Camera() {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
}

void CLifeActor_Camera::~CLifeActor_Camera(int __in_chrg) {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
}

CAutoPtr<ILifeActor,int> CLifeActor_Camera::Initialise(CAutoPtr<CLifePropertyStream,int> propStream, unsigned int nObjectIndex, uint64 uid, SLifeDataObjects *pDataObjects) {
	CLifeActor_Camera *pToCopy;
	CLifeActor_Camera *from;
	CLifeActor_Camera *p;
	ILifeActor *from;
}

bool CLifeActor_Camera::Create() {}

void CLifeActor_Camera::Delete() {
	SHamsterDelete d;
}

CAutoPtr<IQueryActorInterface,int> CLifeActor_Camera::QueryInterface() {}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_Camera::QueryInterface() {}

MAv4 CLifeActor_Camera::GetPosition() {}

CAutoPtr<ICamera,int> CLifeActor_Camera::GetCamera() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Camera, ILifeActor, 30>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void void hamster::SHamsterDelete::operator()<ICamera>(ICamera *pPointer) {
	ECageType eCage;
	ICamera *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Camera_LifeActor_Camera.cppixaaaa() {}
