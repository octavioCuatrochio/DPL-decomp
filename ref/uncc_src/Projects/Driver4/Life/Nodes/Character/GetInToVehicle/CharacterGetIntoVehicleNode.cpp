// STATUS: NOT STARTED

#include "CharacterGetIntoVehicleNode.h"

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	translate = 0,
	enter = 1,
	numberOf = 2
};

// warning: multiple differing types with the same name (size not equal)
struct Class : BaseLifeNode, PositionCallBackClass, PositionChangePerGameStepCallBackClass, ConstrainPositionChangeCallBackClass, HeadingCallBackClass, HeadingChangePerGameStepCallBackClass, VehiclePtrCallBackClass, VehicleDoorCallBackClass, PhysicsObjectTypesCallBackClass {
private:
	CAutoPtr<CLifeActor_Character,int> m_actorCharacterPtr;
	CAutoPtr<CLifeActor_Vehicle,int> m_lifeActor_VehiclePtr;
	EVehicleDoor m_vehicleDoor;
	float m_speedMetersPerGameStep;
	float m_speedMetersPerActorCharacterUpdate;
	bool m_usingPlayersCar;
	Enum m_state;
	MAv2 m_previousPosition;
	unsigned int m_numberOfTranslateStepsAtPreviousPosition;
	unsigned int m_numberOfEnterSteps;
	unsigned int m_initialGameStepIndex;
	MAv4 m_initialActorCharacterPosition;
	MAv4 m_actorCharacterPositionChangePerGameStep;
	float m_initialActorCharacterHeading;
	float m_actorCharacterHeadingChangePerGameStep;
	CAutoPtr<CLifeActor_Vehicle,int> m_actorCharacterVehiclePtr;
	EVehicleDoor m_actorCharacterVehicleDoor;
	MAv4 m_carPositionOnEnable;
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
private:
	void translate(unsigned int gameStepIndex, MAv4 &targetPosition, MAv4 &characterPosition, float characterHeading);
public:
	/* vtable[1] */ virtual MAv4 lifeActorCharacterPositionCallBack(unsigned int gameStepIndex);
	/* vtable[1] */ virtual MAv4 lifeActorCharacterPositionChangePerGameStepCallBack();
	/* vtable[1] */ virtual bool lifeActorCharacterConstrainPositionChangeCallBack();
	/* vtable[1] */ virtual float lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex);
	/* vtable[1] */ virtual float lifeActorCharacterHeadingChangePerGameStepCallBack(unsigned int gameStepIndex);
	/* vtable[1] */ virtual CAutoPtr<CLifeActor_Vehicle,int> lifeActorCharacterVehiclePtrCallBack(unsigned int gameStepIndex);
	/* vtable[1] */ virtual EVehicleDoor lifeActorCharacterVehicleDoorCallBack(unsigned int gameStepIndex);
	/* vtable[1] */ virtual EPhysicsObjectTypes lifeActorCharacterPhysicsObjectTypesCallBack(ECollisionType &returnCollisionType);
	CAutoPtr<CLifeActor_Character,int> actorCharacterPtr();
	CAutoPtr<CLifeActor_Vehicle,int> lifeActor_VehiclePtr();
	EVehicleDoor vehicleDoor();
	Enum state();
	MAv2& previousPosition();
	unsigned int numberOfTranslateStepsAtPreviousPosition();
	unsigned int numberOfEnterSteps();
	unsigned int initialGameStepIndex();
	MAv4& initialActorCharacterPosition();
	MAv4& actorCharacterPositionChangePerGameStep();
	float initialActorCharacterHeading();
	float actorCharacterHeadingChangePerGameStep();
	CAutoPtr<CLifeActor_Vehicle,int> actorCharacterVehiclePtr();
	EVehicleDoor actorCharacterVehicleDoor();
	EPhysicsObjectTypes physicsObjectType();
	ECollisionType collisionType();
};

struct SHamsterObject_InCage<Life::Node::Character::GetInToVehicle::Class,hamster::EFactoryType,EFactoryType_CharacterGetInToVehicleLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<Life::Node::Character::GetInToVehicle::Class,hamster::EFactoryType,EFactoryType_CharacterGetInToVehicleLifeNode,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Character::GetInToVehicle::Class,hamster::EFactoryType,EFactoryType_CharacterGetInToVehicleLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Character::GetInToVehicle::Class,hamster::EFactoryType,EFactoryType_CharacterGetInToVehicleLifeNode,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<Life::Node::Character::GetInToVehicle::Class,hamster::EFactoryType,EFactoryType_CharacterGetInToVehicleLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<Life::Node::Character::GetInToVehicle::Class,hamster::EFactoryType,EFactoryType_CharacterGetInToVehicleLifeNode,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Character::GetInToVehicle::Class,hamster::EFactoryType,EFactoryType_CharacterGetInToVehicleLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Character::GetInToVehicle::Class,hamster::EFactoryType,EFactoryType_CharacterGetInToVehicleLifeNode,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<Life::Node::Character::GetInToVehicle::Class,EFactoryType_CharacterGetInToVehicleLifeNode,ECageType_MissionNodes_Medium> : CHamsterObject<Life::Node::Character::GetInToVehicle::Class,hamster::EFactoryType,EFactoryType_CharacterGetInToVehicleLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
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

__vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::PhysicsObjectTypesCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -88,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -88,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterPhysicsObjectTypesCallBack,
		/* .__delta2 = */ 20744
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::VehicleDoorCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterVehicleDoorCallBack,
		/* .__delta2 = */ -15944
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::VehiclePtrCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterVehiclePtrCallBack,
		/* .__delta2 = */ -15952
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::HeadingChangePerGameStepCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterHeadingChangePerGameStepCallBack,
		/* .__delta2 = */ -15960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::HeadingCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterHeadingCallBack,
		/* .__delta2 = */ -16008
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::ConstrainPositionChangeCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterConstrainPositionChangeCallBack,
		/* .__delta2 = */ 20736
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::PositionChangePerGameStepCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterPositionChangePerGameStepCallBack,
		/* .__delta2 = */ -16016
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class::Life::Actor::Character::PositionCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterPositionCallBack,
		/* .__delta2 = */ -16064
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::GetInToVehicle::Class virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::~Class,
		/* .__delta2 = */ -16200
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
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::OnInitialise,
		/* .__delta2 = */ -21128
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::OnEnable,
		/* .__delta2 = */ -20752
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
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::OnDisable,
		/* .__delta2 = */ -20320
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::GetInToVehicle::Class::OnUpdate,
		/* .__delta2 = */ -20128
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
CFactory<Life::Node::Character::GetInToVehicle::Class,EFactoryType_CharacterGetInToVehicleLifeNode,ECageType_MissionNodes_Medium> Life::Node::Character::GetInToVehicle::factory;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void Life::Node::Character::GetInToVehicle::wedge(MAv2 &position, float gradient, Enum &returnRelativeToLineA, Enum &returnRelativeToLineB, Enum &returnRelativeToXAxis, Enum &returnRelativeToZAxis, Enum &returnOctant) {
	MAv2 projectedPositionOnToLineA;
	MAv2 projectedPositionOnToLineB;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
}

float Life::Node::Character::GetInToVehicle::distanceFromBox(MAv2 &position, MAv2 &halfSize) {
	MAv2 positivePosition;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 *this;
	MAv2 direction;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
}

bool Life::Node::Character::GetInToVehicle::intersects(MAv2 &positionA, MAv2 &positionB, MAv2 &size) {
	bool returnValue;
	MAv2 halfSize;
	MAv2 position0;
	MAv2 position1;
	MAv2 position2;
	MAv2 position3;
	MAv2 direction;
	float returnIntersectionParameter;
	float returnOtherIntersectionParameter;
	MAv2 *this;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 *this;
	MAv2 &rhs;
	MAv2 result;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	MAv2 result;
}

Class* Life::Node::Character::GetInToVehicle::Class::Class() {
	MAv2 result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
}

void Life::Node::Character::GetInToVehicle::Class::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertyStreamPtr, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	CAutoPtr<ILifeActor,int> characterLifeActorPtr;
	int door;
	int flags;
	int speedType;
	float speedMetersPerSecond;
	ILifeActor *p;
	ILifeActor *p;
	CAutoPtr<ILifeActor,int> vehicleLifeActorPtr;
	ILifeActor *p;
	ILifeActor *p;
}

void Life::Node::Character::GetInToVehicle::Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	MAv4 characterPosition;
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
	MAreal result;
	MAreal result;
	MAv2 result;
	uint128_t t1;
	uint128_t t2;
}

void Life::Node::Character::GetInToVehicle::Class::OnDisable() {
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

int Life::Node::Character::GetInToVehicle::Class::OnUpdate(eNodeFireWire &returnWireToFire) {
	bool failed;
	EDriverEmbarkationState embarkationstate;
	MAm4 vehicleMatrix;
	MAv4 characterPosition;
	float characterHeading;
	MAreal result;
	MAv2 positionChange;
	MAm4 inverseVehicleMatrix;
	float vehicleWidth;
	float halfVehicleWidth;
	float vehicleLength;
	float halfVehicleLength;
	MAv4 vehicleDoorAnimStartVehicleSpacePosition;
	float vehicleDoorAnimStartVehicleSpaceDistanceFromVehicle;
	float groundHeight;
	MAv4 targetPosition;
	Enum vehicleDoorAnimStartRelativeToLineA;
	Enum vehicleDoorAnimStartRelativeToLineB;
	Enum vehicleDoorAnimStartRelativeToXAxis;
	Enum vehicleDoorAnimStartRelativeToZAxis;
	Enum vehicleDoorAnimStartOctant;
	Enum vehicleSpaceCharacterPositionRelativeToLineA;
	Enum vehicleSpaceCharacterPositionRelativeToLineB;
	Enum vehicleSpaceCharacterPositionRelativeToXAxis;
	Enum vehicleSpaceCharacterPositionRelativeToZAxis;
	Enum vehicleSpaceCharacterPositionOctant;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr;
	uint128_t t1;
	uint128_t t2;
	MAv4 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 characterToDoorAnimStartWorldSpaceDirection;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv2 result;
	float smallestAngleFromCharacterHeadingToVehicleDoorAnimStartHeading;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	float headingChangePerGameStep;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 extremityPointVehicleSpacePositionArray[4];
	static Enum prioritisedExtremityPointArrayArray[8][4] = {
		/* [0] = */ {
			/* [0] = */ lineAAboveB,
			/* [1] = */ lineBBelowA,
			/* [2] = */ lineBAboveA,
			/* [3] = */ lineABelowB
		},
		/* [1] = */ {
			/* [0] = */ lineAAboveB,
			/* [1] = */ lineBAboveA,
			/* [2] = */ lineBBelowA,
			/* [3] = */ lineABelowB
		},
		/* [2] = */ {
			/* [0] = */ lineBAboveA,
			/* [1] = */ lineAAboveB,
			/* [2] = */ lineABelowB,
			/* [3] = */ lineBBelowA
		},
		/* [3] = */ {
			/* [0] = */ lineBAboveA,
			/* [1] = */ lineABelowB,
			/* [2] = */ lineAAboveB,
			/* [3] = */ lineBBelowA
		},
		/* [4] = */ {
			/* [0] = */ lineABelowB,
			/* [1] = */ lineBAboveA,
			/* [2] = */ lineBBelowA,
			/* [3] = */ lineAAboveB
		},
		/* [5] = */ {
			/* [0] = */ lineABelowB,
			/* [1] = */ lineBBelowA,
			/* [2] = */ lineBAboveA,
			/* [3] = */ lineAAboveB
		},
		/* [6] = */ {
			/* [0] = */ lineBBelowA,
			/* [1] = */ lineABelowB,
			/* [2] = */ lineAAboveB,
			/* [3] = */ lineBAboveA
		},
		/* [7] = */ {
			/* [0] = */ lineBBelowA,
			/* [1] = */ lineAAboveB,
			/* [2] = */ lineABelowB,
			/* [3] = */ lineBAboveA
		}
	};
	Enum vehicleSpaceCharacterPositionXRegion;
	Enum vehicleSpaceCharacterPositionZRegion;
	static bool extremityPointVisibleArrayArrayArray[3][3][4] = {
		/* [0] = */ {
			/* [0] = */ {
				/* [0] = */ true,
				/* [1] = */ false,
				/* [2] = */ true,
				/* [3] = */ true
			},
			/* [1] = */ {
				/* [0] = */ true,
				/* [1] = */ false,
				/* [2] = */ true,
				/* [3] = */ false
			},
			/* [2] = */ {
				/* [0] = */ true,
				/* [1] = */ true,
				/* [2] = */ true,
				/* [3] = */ false
			}
		},
		/* [1] = */ {
			/* [0] = */ {
				/* [0] = */ true,
				/* [1] = */ false,
				/* [2] = */ false,
				/* [3] = */ true
			},
			/* [1] = */ {
				/* [0] = */ true,
				/* [1] = */ true,
				/* [2] = */ true,
				/* [3] = */ true
			},
			/* [2] = */ {
				/* [0] = */ false,
				/* [1] = */ true,
				/* [2] = */ true,
				/* [3] = */ false
			}
		},
		/* [2] = */ {
			/* [0] = */ {
				/* [0] = */ true,
				/* [1] = */ true,
				/* [2] = */ false,
				/* [3] = */ true
			},
			/* [1] = */ {
				/* [0] = */ false,
				/* [1] = */ true,
				/* [2] = */ false,
				/* [3] = */ true
			},
			/* [2] = */ {
				/* [0] = */ false,
				/* [1] = */ true,
				/* [2] = */ true,
				/* [3] = */ true
			}
		}
	};
	Enum targetExtremityPoint;
	unsigned int extremityPointArrayIndex;
	MAv4 targetPosition;
	MAv2 toTargetPosition;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 result;
	Enum &returnZRegion;
	Enum thisTargetExtremityPoint;
	MAv4 &v0;
	MAreal result;
	MAreal result;
	MAv2 result;
	Enum higherPriorityTargetExtremityPoint;
	Enum extremityPoint;
	Enum possiblyHigherPriorityTargetExtremityPoint;
	Enum extremityPoint;
	MAv4 &v0;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAv2 result;
}

void Life::Node::Character::GetInToVehicle::Class::translate(unsigned int gameStepIndex, MAv4 &targetPosition, MAv4 &characterPosition, float characterHeading) {
	float smallestAngleFromCharacterHeadingToLineHeading;
	float headingChangePerGameStep;
	MAv4 &rhs;
	MAreal result;
	MAreal dummy;
	MAv4 result;
	MAreal x;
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

bool Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterConstrainPositionChangeCallBack(unsigned int gameStepIndex) {}

EPhysicsObjectTypes Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterPhysicsObjectTypesCallBack(ECollisionType &returnCollisionType) {}

CAutoPtr<CLifeActor_Character,int> Life::Node::Character::GetInToVehicle::Class::actorCharacterPtr() {}

CAutoPtr<CLifeActor_Vehicle,int> Life::Node::Character::GetInToVehicle::Class::lifeActor_VehiclePtr() {}

EVehicleDoor Life::Node::Character::GetInToVehicle::Class::vehicleDoor() {}

Enum Life::Node::Character::GetInToVehicle::Class::state() {}

MAv2& Life::Node::Character::GetInToVehicle::Class::previousPosition() {}

unsigned int Life::Node::Character::GetInToVehicle::Class::numberOfTranslateStepsAtPreviousPosition() {}

unsigned int Life::Node::Character::GetInToVehicle::Class::numberOfEnterSteps() {}

unsigned int Life::Node::Character::GetInToVehicle::Class::initialGameStepIndex() {}

MAv4& Life::Node::Character::GetInToVehicle::Class::initialActorCharacterPosition() {}

MAv4& Life::Node::Character::GetInToVehicle::Class::actorCharacterPositionChangePerGameStep() {}

float Life::Node::Character::GetInToVehicle::Class::initialActorCharacterHeading() {}

float Life::Node::Character::GetInToVehicle::Class::actorCharacterHeadingChangePerGameStep() {}

CAutoPtr<CLifeActor_Vehicle,int> Life::Node::Character::GetInToVehicle::Class::actorCharacterVehiclePtr() {}

EVehicleDoor Life::Node::Character::GetInToVehicle::Class::actorCharacterVehicleDoor() {}

EPhysicsObjectTypes Life::Node::Character::GetInToVehicle::Class::physicsObjectType() {}

ECollisionType Life::Node::Character::GetInToVehicle::Class::collisionType() {}

Enum Life::Node::Character::GetInToVehicle::Line::fromExtremityPoint(Enum extremityPoint) {}

void Life::Node::Character::GetInToVehicle::region(MAv2 &position, MAv2 &halfSize, Enum &returnXRegion, Enum &returnZRegion) {
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
}

void Life::Node::Character::GetInToVehicle::Class::~Class(int __in_chrg) {}

MAv4 Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterPositionCallBack(unsigned int gameStepIndex) {}

MAv4 Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterPositionChangePerGameStepCallBack(unsigned int gameStepIndex) {}

float Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {}

float Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterHeadingChangePerGameStepCallBack(unsigned int gameStepIndex) {}

CAutoPtr<CLifeActor_Vehicle,int> Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterVehiclePtrCallBack() {}

EVehicleDoor Life::Node::Character::GetInToVehicle::Class::lifeActorCharacterVehicleDoorCallBack() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Character::GetInToVehicle::Class, ILifeNode, 39>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_GetInToVehicle_CharacterGetIntoVehicleNode.cppwFaaaa() {}
