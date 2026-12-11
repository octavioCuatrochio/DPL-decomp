// STATUS: NOT STARTED

#include "CharacterPathMoveNode.h"

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	closest = 0,
	extremity = 1,
	numberOf = 2
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	pingPong = 0,
	loop = 1,
	numberOf = 2
};

// warning: multiple differing types with the same name (size not equal)
struct Class : BaseLifeNode, PositionCallBackClass, PositionChangePerGameStepCallBackClass, ConstrainPositionChangeCallBackClass, HeadingCallBackClass, HeadingChangePerGameStepCallBackClass, StrafeAndWeaponDrawnCallBackClass, TargetPositionCallBackClass, PhysicsObjectTypesCallBackClass {
private:
	CAutoPtr<CLifeActor_Character,int> m_actorCharacterPtr;
	CAutoPtr<const Life::Actor::Path::Class,int> m_actorPathPtr;
	Class m_actorPathSection;
	Enum m_moveToMode;
	bool m_repeat;
	Enum m_repeatMode;
	float m_speedMetersPerGameStep;
	float m_speedMetersPerActorCharacterUpdate;
	float m_actorPathParameterIncrementPerActorCharacterUpdate;
	CAutoPtr<const CLifeActor_Character,int> m_targetStrafeAndDrawWeaponActorCharacterPtr;
	unsigned int m_initialGameStepIndex;
	MAv4 m_initialActorCharacterPosition;
	MAv4 m_actorCharacterPositionChangePerGameStep;
	float m_initialActorCharacterHeading;
	float m_actorCharacterHeadingChangePerGameStep;
	MAv4 m_initialActorCharacterTargetPosition;
	MAv4 m_actorCharacterTargetPositionChangePerGameStep;
	AIDirectionEnum m_direction;
	EPhysicsObjectTypes m_physicsObjectType;
	ECollisionType m_collisionType;
	
public:
	Class& operator=();
	Class();
	Class();
	/* vtable[1] */ virtual Class(Class*, int, void);
	/* vtable[12] */ virtual void OnInitialise();
	/* vtable[13] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate();
	/* vtable[1] */ virtual MAv4 lifeActorCharacterPositionCallBack();
	/* vtable[1] */ virtual MAv4 lifeActorCharacterPositionChangePerGameStepCallBack();
	/* vtable[1] */ virtual bool lifeActorCharacterConstrainPositionChangeCallBack();
	/* vtable[1] */ virtual float lifeActorCharacterHeadingCallBack();
	/* vtable[1] */ virtual float lifeActorCharacterHeadingChangePerGameStepCallBack();
	/* vtable[1] */ virtual bool lifeActorCharacterStrafeAndWeaponDrawnCallBack();
	/* vtable[1] */ virtual MAv4 lifeActorCharacterTargetPositionCallBack();
	/* vtable[1] */ virtual EPhysicsObjectTypes lifeActorCharacterPhysicsObjectTypesCallBack();
	EPhysicsObjectTypes physicsObjectType();
	ECollisionType collisionType();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	path = 0,
	destination = 1,
	numberOf = 2
};

struct SHamsterObject_InCage<Life::Node::Character::PathMove::Class,hamster::EFactoryType,EFactoryType_CharacterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<Life::Node::Character::PathMove::Class,hamster::EFactoryType,EFactoryType_CharacterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Character::PathMove::Class,hamster::EFactoryType,EFactoryType_CharacterPathMoveLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Character::PathMove::Class,hamster::EFactoryType,EFactoryType_CharacterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<Life::Node::Character::PathMove::Class,hamster::EFactoryType,EFactoryType_CharacterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<Life::Node::Character::PathMove::Class,hamster::EFactoryType,EFactoryType_CharacterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Character::PathMove::Class,hamster::EFactoryType,EFactoryType_CharacterPathMoveLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Character::PathMove::Class,hamster::EFactoryType,EFactoryType_CharacterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<Life::Node::Character::PathMove::Class,EFactoryType_CharacterPathMoveLifeNode,ECageType_MissionNodes_Medium> : CHamsterObject<Life::Node::Character::PathMove::Class,hamster::EFactoryType,EFactoryType_CharacterPathMoveLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
};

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

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::PhysicsObjectTypesCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -88,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -88,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::lifeActorCharacterPhysicsObjectTypesCallBack,
		/* .__delta2 = */ 21184
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::TargetPositionCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::lifeActorCharacterTargetPositionCallBack,
		/* .__delta2 = */ -5640
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::lifeActorCharacterStrafeAndWeaponDrawnCallBack,
		/* .__delta2 = */ 21168
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::HeadingChangePerGameStepCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::lifeActorCharacterHeadingChangePerGameStepCallBack,
		/* .__delta2 = */ 21160
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::HeadingCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::lifeActorCharacterHeadingCallBack,
		/* .__delta2 = */ -5688
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::ConstrainPositionChangeCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::lifeActorCharacterConstrainPositionChangeCallBack,
		/* .__delta2 = */ 21152
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::PositionChangePerGameStepCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::lifeActorCharacterPositionChangePerGameStepCallBack,
		/* .__delta2 = */ 21144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathMove::Class::Life::Actor::Character::PositionCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::lifeActorCharacterPositionCallBack,
		/* .__delta2 = */ -5736
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathMove::Class virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::~Class,
		/* .__delta2 = */ -5904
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
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::OnInitialise,
		/* .__delta2 = */ -8992
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::OnEnable,
		/* .__delta2 = */ -8288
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
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::OnDisable,
		/* .__delta2 = */ -7928
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathMove::Class::OnUpdate,
		/* .__delta2 = */ -7728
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<Life::Node::Character::PathMove::Class,EFactoryType_CharacterPathMoveLifeNode,ECageType_MissionNodes_Medium> Life::Node::Character::PathMove::factory;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

Class* Life::Node::Character::PathMove::Class::Class() {
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
}

void Life::Node::Character::PathMove::Class::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertyStreamPtr, CAutoPtr<CLifeEventData,int> pOwningEvent) {
	CAutoPtr<ILifeActor,int> characterActorPtr;
	CAutoPtr<ILifeActor,int> pathActorPtr;
	float actorPathParameterArray[2];
	int initiallyMoveTo;
	int repeat;
	int speedType;
	float speedMetersPerSecond;
	CAutoPtr<ILifeActor,int> targetStrafeAndDrawWeaponActorPtr;
	int flags;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
}

void Life::Node::Character::PathMove::Class::OnEnable(eNodeFireWire &returnWireToFire) {
	MAv4 characterPosition;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
}

void Life::Node::Character::PathMove::Class::OnDisable() {
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *pToCopy;
	Class *from;
	Class *p;
}

int Life::Node::Character::PathMove::Class::OnUpdate(eNodeFireWire &returnWireToFire) {
	MAv4 actorCharacterPosition;
	float actorCharacterHeading;
	bool isMeleed;
	uint128_t t1;
	uint128_t t2;
	MAv4 destinationPosition;
	Enum headingMode;
	unsigned char headingActorPathAISplineLineIndex;
	MAv4 toDestinationDirection;
	float toDestinationDistanceSquared;
	float toDestinationDistance;
	float reciprocalToDestinationDistance;
	MAv4 toDestinationDirectionUnit;
	float idealHeading;
	float smallestAngleFromActorCharacterHeadingToIdealHeading;
	MAv4 extremityActorPathPosition;
	MAv4 actorCharacterToActorPathExtremityDirection;
	float actorCharacterToActorPathExtremityDistanceSquared;
	float actorCharacterToActorPathExtremityDistance;
	float reciprocalActorCharacterToActorPathExtremityDistance;
	Class *this;
	uint128_t t1;
	uint128_t t2;
	float headingActorPathAISplineLineParameter;
	MAv4 headingActorPathAISplineLineStartPosition;
	uint128_t t2;
	float closestActorPathParameterWithinSection;
	MAv4 closestActorPathPositionWithinSection;
	MAv4 toClosestActorPathPositionWithinSectionDirection;
	MAv4 toClosestActorPathPositionWithinSectionDirectionUnit;
	float toClosestActorPathPositionWithinSectionDistanceSquared;
	float toClosestActorPathPositionWithinSectionDistance;
	float reciprocalToClosestActorPathPositionWithinSectionDistance;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t2;
	float destinationActorPathParameter;
	float headingActorPathAISplineLineParameter;
	MAv4 headingActorPathAISplineLineStartPosition;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 headingActorPathAISplineLineDirectionUnit;
	unsigned char index;
	MAreal x;
	MAreal dummy;
	MAreal dummy;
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

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void SLifeEventDebugging::Reset() {}

MAv4 Life::Node::Character::PathMove::Class::lifeActorCharacterPositionChangePerGameStepCallBack() {}

bool Life::Node::Character::PathMove::Class::lifeActorCharacterConstrainPositionChangeCallBack(unsigned int gameStepIndex) {}

float Life::Node::Character::PathMove::Class::lifeActorCharacterHeadingChangePerGameStepCallBack() {}

bool Life::Node::Character::PathMove::Class::lifeActorCharacterStrafeAndWeaponDrawnCallBack() {}

EPhysicsObjectTypes Life::Node::Character::PathMove::Class::lifeActorCharacterPhysicsObjectTypesCallBack(ECollisionType &returnCollisionType) {}

EPhysicsObjectTypes Life::Node::Character::PathMove::Class::physicsObjectType() {}

ECollisionType Life::Node::Character::PathMove::Class::collisionType() {}

void Life::Node::Character::PathMove::Class::~Class(int __in_chrg) {}

MAv4 Life::Node::Character::PathMove::Class::lifeActorCharacterPositionCallBack(unsigned int gameStepIndex) {}

float Life::Node::Character::PathMove::Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {}

MAv4 Life::Node::Character::PathMove::Class::lifeActorCharacterTargetPositionCallBack(unsigned int gameStepIndex) {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Character::PathMove::Class, ILifeNode, 39>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Path_Move_CharacterPathMoveNode.cpperaaaa() {}
