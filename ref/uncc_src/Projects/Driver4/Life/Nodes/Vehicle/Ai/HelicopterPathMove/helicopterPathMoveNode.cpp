// STATUS: NOT STARTED

#include "helicopterPathMoveNode.h"

// warning: multiple differing types with the same name (size not equal)
struct Class : BaseLifeNode {
private:
	CAutoPtr<CLifeActor_Helicopter,int> m_actorHelicopterPtr;
	CAutoPtr<const Life::Actor::Path::Class,int> m_actorPathPtr;
	bool m_bSuccessFired;
	MAreal m_rSpeed;
	bool m_bStopAtEnd;
	
public:
	Class& operator=();
	Class();
	Class();
	/* vtable[1] */ virtual Class(Class*, int, void);
	/* vtable[12] */ virtual void OnInitialise();
	/* vtable[13] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate();
	CAutoPtr<const CLifeActor_Helicopter,int> actorHelicopterPtr();
	CAutoPtr<const Life::Actor::Path::Class,int> actorPathPtr();
};

struct CAutoPtr<const CLifeActor_Helicopter,int> {
	CLifeActor_Helicopter *m_pPointer;
	
	CAutoPtr<const CLifeActor_Helicopter,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const CLifeActor_Helicopter,int>& operator=();
	CLifeActor_Helicopter* operator->();
	CLifeActor_Helicopter* operator CLifeActor_Helicopter *();
	bool operator<();
};

struct SHamsterObject_InCage<Life::Node::Helicopter::PathMove::Class,hamster::EFactoryType,EFactoryType_HelicopterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<Life::Node::Helicopter::PathMove::Class,hamster::EFactoryType,EFactoryType_HelicopterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Helicopter::PathMove::Class,hamster::EFactoryType,EFactoryType_HelicopterPathMoveLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Helicopter::PathMove::Class,hamster::EFactoryType,EFactoryType_HelicopterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<Life::Node::Helicopter::PathMove::Class,hamster::EFactoryType,EFactoryType_HelicopterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<Life::Node::Helicopter::PathMove::Class,hamster::EFactoryType,EFactoryType_HelicopterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Helicopter::PathMove::Class,hamster::EFactoryType,EFactoryType_HelicopterPathMoveLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Helicopter::PathMove::Class,hamster::EFactoryType,EFactoryType_HelicopterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<Life::Node::Helicopter::PathMove::Class,EFactoryType_HelicopterPathMoveLifeNode,ECageType_MissionNodes_Small> : CHamsterObject<Life::Node::Helicopter::PathMove::Class,hamster::EFactoryType,EFactoryType_HelicopterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Small> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type Life::Node::Helicopter::PathMove::Class virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Helicopter::PathMove::Class::~Class,
		/* .__delta2 = */ -19168
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Update,
		/* .__delta2 = */ -31008
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Render,
		/* .__delta2 = */ -31016
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Enable,
		/* .__delta2 = */ -32024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Disable,
		/* .__delta2 = */ -31592
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::IsEnabled,
		/* .__delta2 = */ -31048
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Initialise,
		/* .__delta2 = */ -31216
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::SetNodeName,
		/* .__delta2 = */ -30832
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetNodeName,
		/* .__delta2 = */ -30824
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetOwnerID,
		/* .__delta2 = */ -30808
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetUID,
		/* .__delta2 = */ -30768
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Helicopter::PathMove::Class::OnInitialise,
		/* .__delta2 = */ -21896
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Helicopter::PathMove::Class::OnEnable,
		/* .__delta2 = */ -19128
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnEnable,
		/* .__delta2 = */ 19968
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Helicopter::PathMove::Class::OnDisable,
		/* .__delta2 = */ -19072
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Helicopter::PathMove::Class::OnUpdate,
		/* .__delta2 = */ -21696
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnUpdate,
		/* .__delta2 = */ 19992
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<Life::Node::Helicopter::PathMove::Class,EFactoryType_HelicopterPathMoveLifeNode,ECageType_MissionNodes_Small> Life::Node::Helicopter::PathMove::factory;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

void Life::Node::Helicopter::PathMove::Class::OnInitialise(CAutoPtr<CLifePropertyStream,int> lifePropertyStreamPtr, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	CAutoPtr<ILifeActor,int> helicopterLifeActorPtr;
	CAutoPtr<ILifeActor,int> pathLifeActorPtr;
	MAreal rSpeed;
	int flags;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
}

int Life::Node::Helicopter::PathMove::Class::OnUpdate(bool &returnEnabled, eNodeFireWire &returnWireToFire) {
	CAutoPtr<AIHelicopterClass,int> pAIHelicopter;
	MAv4 v4HelicopterPosition;
	AIVector3FloatClass v3HelicopterPosition;
	MAreal rCurrentSpeed;
	MAreal rHelicopterHeading;
	MAv4 v4TargetPosition;
	AIVector3FloatClass v3TargetPosition;
	MAreal helicopterDistanceSquaredToPath;
	MAv4 v4ThisPositionSnappedToPath;
	unsigned char closestAISplineLineIndex;
	float closestAISplineLineParameter;
	MAv4 closestAISplineLineStartPosition;
	MAreal helicopterNearestParameterAlongPath;
	AIVector3FloatClass v3NewPosition;
	AIVector3FloatClass v3NewVelocity;
	MAreal rNewHeading;
	MAreal helicopterDesiredSpeed;
	MAreal desiredSpeed;
	MAreal speedStep;
	MAreal thresholdSquared;
	MAreal desiredNewHeading;
	MAreal desiredHeadingRelativePursuerHeading;
	MAreal newDesiredHeadingRelativePursuerHeading;
	MAreal dontCareAboutDistSquared;
	MAv4 HelicopterNewPositionSnappedToPathMAv4;
	AIVector3FloatClass helicoptersNewPositionSnappedToPath;
	CAutoPtr<CCharacter,int> pCCharacter;
	MAv4 *this;
	float x;
	float y;
	float z;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	AIVector3FloatClass positionDiff;
	MAreal result;
	MAv4 v4PositionSnappedToFakeRoad;
	MAv4 v4FakeRoadVectorUnit;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal dummy;
	float x;
	float y;
	float z;
	MAv4 *this;
	float x;
	float y;
	float z;
	MAreal paramStep;
	MAreal newParam;
	AIVector3FloatClass v3NewHeadingVector;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	MAreal rNewHeading;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

CAutoPtr<const CLifeActor_Helicopter,int> Life::Node::Helicopter::PathMove::Class::actorHelicopterPtr() {}

CAutoPtr<const Life::Actor::Path::Class,int> Life::Node::Helicopter::PathMove::Class::actorPathPtr() {}

Class* Life::Node::Helicopter::PathMove::Class::Class() {}

void Life::Node::Helicopter::PathMove::Class::~Class(int __in_chrg) {}

void Life::Node::Helicopter::PathMove::Class::OnEnable(bool &returnEnabled, eNodeFireWire &returnWireToFire) {}

void Life::Node::Helicopter::PathMove::Class::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Helicopter::PathMove::Class, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_Ai_HelicopterPathMove_helicopterPathMoveNode.cppZAaaaa() {}
