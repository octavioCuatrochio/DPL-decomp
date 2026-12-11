// STATUS: NOT STARTED

#include "CharacterPathAttackNode.h"

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	closest = 0,
	farthest = 1,
	numberOf = 2
};

// warning: multiple differing types with the same name (size not equal)
struct Class : BaseLifeNode, PositionCallBackClass, PositionChangePerGameStepCallBackClass, ConstrainPositionChangeCallBackClass, StrafeAndWeaponDrawnCallBackClass, TargetPositionCallBackClass, TargetInaccuracyCallBackClass, HeadingCallBackClass, HeadingChangePerGameStepCallBackClass, PhysicsObjectTypesCallBackClass {
private:
	MAv4 m_delayedAttackPosition;
	MAv4 m_initialActorCharacterPosition;
	MAv4 m_actorCharacterPositionChangePerGameStep;
	MAv4 m_initialActorCharacterTargetPosition;
	MAv4 m_actorCharacterTargetPositionChangePerGameStep;
	Class m_actorPathSection;
	CAutoPtr<CLifeActor_Character,int> m_actorCharacterPtr;
	CAutoPtr<const Life::Actor::Path::Class,int> m_actorPathPtr;
	CAutoPtr<const ILifeActor,int> m_attackActorPtr;
	CActorSetCollection m_attackActorSet;
	Enum m_distanceMode;
	HamsterRandomClass m_hamsterRandom;
	float m_speedMetersPerGameStep;
	float m_speedMetersPerActorCharacterUpdate;
	float m_actorPathParameterIncrementPerActorCharacterUpdate;
	float m_delayDistanceSquared;
	float m_delayedDestinationActorPathParameter;
	unsigned int m_initialGameStepIndex;
	float m_inaccuracy;
	float m_initialActorCharacterHeading;
	EPhysicsObjectTypes m_physicsObjectType;
	ECollisionType m_collisionType;
	bool m_pathLock;
	bool m_loop;
	bool m_delay;
	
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
	/* vtable[1] */ virtual bool lifeActorCharacterStrafeAndWeaponDrawnCallBack();
	/* vtable[1] */ virtual MAv4 lifeActorCharacterTargetPositionCallBack();
	/* vtable[1] */ virtual float lifeActorCharacterTargetInaccuracyCallBack();
	/* vtable[1] */ virtual float lifeActorCharacterHeadingCallBack();
	/* vtable[1] */ virtual float lifeActorCharacterHeadingChangePerGameStepCallBack();
	/* vtable[1] */ virtual EPhysicsObjectTypes lifeActorCharacterPhysicsObjectTypesCallBack();
	EPhysicsObjectTypes physicsObjectType();
	ECollisionType collisionType();
};

struct SHamsterObject_InCage<Life::Node::Character::PathAttack::Class,hamster::EFactoryType,EFactoryType_CharacterPathAttackLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<Life::Node::Character::PathAttack::Class,hamster::EFactoryType,EFactoryType_CharacterPathAttackLifeNode,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Character::PathAttack::Class,hamster::EFactoryType,EFactoryType_CharacterPathAttackLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Character::PathAttack::Class,hamster::EFactoryType,EFactoryType_CharacterPathAttackLifeNode,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<Life::Node::Character::PathAttack::Class,hamster::EFactoryType,EFactoryType_CharacterPathAttackLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<Life::Node::Character::PathAttack::Class,hamster::EFactoryType,EFactoryType_CharacterPathAttackLifeNode,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Character::PathAttack::Class,hamster::EFactoryType,EFactoryType_CharacterPathAttackLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Character::PathAttack::Class,hamster::EFactoryType,EFactoryType_CharacterPathAttackLifeNode,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<Life::Node::Character::PathAttack::Class,EFactoryType_CharacterPathAttackLifeNode,ECageType_MissionNodes_Medium> : CHamsterObject<Life::Node::Character::PathAttack::Class,hamster::EFactoryType,EFactoryType_CharacterPathAttackLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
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

__vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::PhysicsObjectTypesCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -96,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -96,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::lifeActorCharacterPhysicsObjectTypesCallBack,
		/* .__delta2 = */ 21296
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::HeadingChangePerGameStepCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -88,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -88,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::lifeActorCharacterHeadingChangePerGameStepCallBack,
		/* .__delta2 = */ 21280
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::HeadingCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::lifeActorCharacterHeadingCallBack,
		/* .__delta2 = */ 21272
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::TargetInaccuracyCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::lifeActorCharacterTargetInaccuracyCallBack,
		/* .__delta2 = */ 21264
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::TargetPositionCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::lifeActorCharacterTargetPositionCallBack,
		/* .__delta2 = */ -1288
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::lifeActorCharacterStrafeAndWeaponDrawnCallBack,
		/* .__delta2 = */ 21256
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::ConstrainPositionChangeCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::lifeActorCharacterConstrainPositionChangeCallBack,
		/* .__delta2 = */ 21248
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::PositionChangePerGameStepCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::lifeActorCharacterPositionChangePerGameStepCallBack,
		/* .__delta2 = */ 21240
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathAttack::Class::Life::Actor::Character::PositionCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::lifeActorCharacterPositionCallBack,
		/* .__delta2 = */ -1336
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::PathAttack::Class virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::~Class,
		/* .__delta2 = */ -1528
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
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::OnInitialise,
		/* .__delta2 = */ -4856
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::OnEnable,
		/* .__delta2 = */ -3904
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
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::OnDisable,
		/* .__delta2 = */ -3264
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::PathAttack::Class::OnUpdate,
		/* .__delta2 = */ -3056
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

CFactory<Life::Node::Character::PathAttack::Class,EFactoryType_CharacterPathAttackLifeNode,ECageType_MissionNodes_Medium> Life::Node::Character::PathAttack::factory;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void Life::Node::Character::PathAttack::getAttackPosition(Enum distanceMode, MAv4 &actorCharacterPosition, MAv4 &attackActorCharacterPosition, Class &actorPath, Class &actorPathSection, MAv4 &returnAttackPosition, float &returnAttackActorPathParameter) {
	float farthestActorPathParameterWithinSection;
	MAv4 farthestActorPathPositionWithinSection;
	MAv4 toFarthestActorPathPositionWithinSectionDirection;
	MAv4 toFarthestActorPathPositionWithinSectionDirectionUnit;
	float toFarthestActorPathPositionWithinSectionDistanceSquared;
	float toFarthestActorPathPositionWithinSectionDistance;
	float reciprocalToFarthestActorPathPositionWithinSectionDistance;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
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
}

Class* Life::Node::Character::PathAttack::Class::Class() {
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
}

void Life::Node::Character::PathAttack::Class::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertyStreamPtr, CAutoPtr<CLifeEventData,int> pOwningEvent) {
	CAutoPtr<ILifeActor,int> characterActorPtr;
	CAutoPtr<ILifeActor,int> pathActorPtr;
	float actorPathParameterArray[2];
	CAutoPtr<ILifeActor,int> attackActorPtr;
	int distanceMode;
	int pathLock;
	int loop;
	float accuracy;
	int flags;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *from;
	MAv4 actorPathStartPosition;
	MAreal result;
	uint32 t;
	HamsterRandomClass *this;
	int seed;
	int i;
	float result;
	int128_t vec1;
}

void Life::Node::Character::PathAttack::Class::OnEnable(eNodeFireWire &returnWireToFire) {
	MAv4 actorCharacterPosition;
	MAv4 attackActorCharacterPosition;
	bool attackActorCharacterPositionSet;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	CAutoPtr<const ILifeActor,int> closestAliveActorPtr;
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
	Class *pToCopy;
	Class *from;
	Class *p;
}

void Life::Node::Character::PathAttack::Class::OnDisable() {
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
	Class *pToCopy;
	Class *from;
	Class *p;
}

int Life::Node::Character::PathAttack::Class::OnUpdate(eNodeFireWire &returnWireToFire) {
	MAv4 actorCharacterPosition;
	MAv4 attackActorCharacterPosition;
	bool attackActorCharacterPositionSet;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	CAutoPtr<const ILifeActor,int> closestAliveActorPtr;
	MAv4 attackPosition;
	float attackActorPathParameter;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAv4 destinationPosition;
	MAv4 toDestinationDirection;
	float toDestinationDistanceSquared;
	float toDestinationDistance;
	float reciprocalToDestinationDistance;
	MAv4 toDestinationDirectionUnit;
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
	bool needToLoop;
	bool needToLoop;
	uint128_t t1;
	uint128_t t2;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void HamsterRandomClass::seed(int seed) {
	int i;
}

int32 HamsterRandomClass::asInt32() {}

void SLifeEventDebugging::Reset() {}

MAv4 Life::Node::Character::PathAttack::Class::lifeActorCharacterPositionChangePerGameStepCallBack() {}

bool Life::Node::Character::PathAttack::Class::lifeActorCharacterConstrainPositionChangeCallBack(unsigned int gameStepIndex) {}

bool Life::Node::Character::PathAttack::Class::lifeActorCharacterStrafeAndWeaponDrawnCallBack() {}

float Life::Node::Character::PathAttack::Class::lifeActorCharacterTargetInaccuracyCallBack() {}

float Life::Node::Character::PathAttack::Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {}

float Life::Node::Character::PathAttack::Class::lifeActorCharacterHeadingChangePerGameStepCallBack() {}

EPhysicsObjectTypes Life::Node::Character::PathAttack::Class::lifeActorCharacterPhysicsObjectTypesCallBack(ECollisionType &returnCollisionType) {}

EPhysicsObjectTypes Life::Node::Character::PathAttack::Class::physicsObjectType() {}

ECollisionType Life::Node::Character::PathAttack::Class::collisionType() {}

float Life::Node::Character::PathAttack::randomDelayDistanceSquared(HamsterRandomClass &hamsterRandom) {
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
}

void Life::Node::Character::PathAttack::Class::~Class(int __in_chrg) {}

MAv4 Life::Node::Character::PathAttack::Class::lifeActorCharacterPositionCallBack(unsigned int gameStepIndex) {}

MAv4 Life::Node::Character::PathAttack::Class::lifeActorCharacterTargetPositionCallBack(unsigned int gameStepIndex) {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Character::PathAttack::Class, ILifeNode, 39>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Path_Attack_CharacterPathAttackNode.cpphFaaaa() {}
