// STATUS: NOT STARTED

#include "characterFaceDrawTargetShootNode.h"

// warning: multiple differing types with the same name (size not equal)
struct Class : BaseLifeNode, TargetPositionCallBackClass, HeadingCallBackClass, HeadingChangePerGameStepCallBackClass, ShootIfWeaponDrawnCallBackClass, WeaponDrawnCallBackClass, TargetInaccuracyCallBackClass {
private:
	CAutoPtr<CLifeActor_Character,int> m_lifeActor_CharacterPtr;
	float m_shootSpeed;
	HamsterRandomClass m_hamsterRandom;
	unsigned int m_numberOfLifeActorCharacterStepsUntilShoot;
	bool m_actorCharacterShoot;
	TargetType targetType;
	CAutoPtr<ILifeActor,int> m_targetActor;
	CAutoPtr<CLifeActor_Character,int> m_lifeActor_targetCharacterPtr;
	CAutoPtr<CLifeActor_Vehicle,int> m_lifeActor_targetVehiclePtr;
	CAutoPtr<ILifeActor_Prop,int> m_lifeActor_targetPropPtr;
	CAutoPtr<CLifeActor_Marker,int> m_lifeActor_targetMarkerPtr;
	MAv4 m_actorCharacterTargetPosition;
	CActorSetCollection m_actorSet;
	int m_currentTargetInSet;
	unsigned int m_initialGameStepIndex;
	float m_initialActorCharacterHeading;
	float m_actorCharacterHeadingChangePerGameStep;
	float m_inaccuracy;
	
public:
	Class& operator=();
	Class();
	Class();
	/* vtable[1] */ virtual Class(Class*, int, void);
	/* vtable[12] */ virtual void OnInitialise();
	/* vtable[13] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate();
	CAutoPtr<CLifeActor_Character,int> lifeActor_CharacterPtr();
	CAutoPtr<CLifeActor_Character,int> lifeActor_targetCharacterPtr();
	/* vtable[1] */ virtual MAv4 lifeActorCharacterTargetPositionCallBack();
	/* vtable[1] */ virtual float lifeActorCharacterHeadingCallBack();
	/* vtable[1] */ virtual float lifeActorCharacterHeadingChangePerGameStepCallBack();
	unsigned int numberOfLifeActorCharacterStepsUntilShoot();
	/* vtable[1] */ virtual bool lifeActorCharacterShootIfWeaponDrawnCallBack();
	/* vtable[1] */ virtual bool lifeActorCharacterWeaponDrawnCallBack();
	/* vtable[1] */ virtual float lifeActorCharacterTargetInaccuracyCallBack();
};

struct SHamsterObject_InCage<Life::Node::Character::FaceDrawTargetShoot::Class,hamster::EFactoryType,EFactoryType_CharacterFaceDrawTargetShootLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<Life::Node::Character::FaceDrawTargetShoot::Class,hamster::EFactoryType,EFactoryType_CharacterFaceDrawTargetShootLifeNode,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Character::FaceDrawTargetShoot::Class,hamster::EFactoryType,EFactoryType_CharacterFaceDrawTargetShootLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Character::FaceDrawTargetShoot::Class,hamster::EFactoryType,EFactoryType_CharacterFaceDrawTargetShootLifeNode,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<Life::Node::Character::FaceDrawTargetShoot::Class,hamster::EFactoryType,EFactoryType_CharacterFaceDrawTargetShootLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<Life::Node::Character::FaceDrawTargetShoot::Class,hamster::EFactoryType,EFactoryType_CharacterFaceDrawTargetShootLifeNode,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Character::FaceDrawTargetShoot::Class,hamster::EFactoryType,EFactoryType_CharacterFaceDrawTargetShootLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Character::FaceDrawTargetShoot::Class,hamster::EFactoryType,EFactoryType_CharacterFaceDrawTargetShootLifeNode,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<Life::Node::Character::FaceDrawTargetShoot::Class,EFactoryType_CharacterFaceDrawTargetShootLifeNode,ECageType_MissionNodes_Medium> : CHamsterObject<Life::Node::Character::FaceDrawTargetShoot::Class,hamster::EFactoryType,EFactoryType_CharacterFaceDrawTargetShootLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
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

__vtbl_ptr_type Life::Node::Character::FaceDrawTargetShoot::Class::Life::Actor::Character::TargetInaccuracyCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterTargetInaccuracyCallBack,
		/* .__delta2 = */ 21376
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::FaceDrawTargetShoot::Class::Life::Actor::Character::WeaponDrawnCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterWeaponDrawnCallBack,
		/* .__delta2 = */ 21368
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::FaceDrawTargetShoot::Class::Life::Actor::Character::ShootIfWeaponDrawnCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterShootIfWeaponDrawnCallBack,
		/* .__delta2 = */ 21360
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::FaceDrawTargetShoot::Class::Life::Actor::Character::HeadingChangePerGameStepCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterHeadingChangePerGameStepCallBack,
		/* .__delta2 = */ 1792
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::FaceDrawTargetShoot::Class::Life::Actor::Character::HeadingCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterHeadingCallBack,
		/* .__delta2 = */ 1744
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::FaceDrawTargetShoot::Class::Life::Actor::Character::TargetPositionCallBackClass virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterTargetPositionCallBack,
		/* .__delta2 = */ 21352
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type Life::Node::Character::FaceDrawTargetShoot::Class virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::FaceDrawTargetShoot::Class::~Class,
		/* .__delta2 = */ 1592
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
		/* .__pfn = */ &Life::Node::Character::FaceDrawTargetShoot::Class::OnInitialise,
		/* .__delta2 = */ -1000
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::FaceDrawTargetShoot::Class::OnEnable,
		/* .__delta2 = */ -88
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
		/* .__pfn = */ &Life::Node::Character::FaceDrawTargetShoot::Class::OnDisable,
		/* .__delta2 = */ 272
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::FaceDrawTargetShoot::Class::OnUpdate,
		/* .__delta2 = */ 432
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

CFactory<Life::Node::Character::FaceDrawTargetShoot::Class,EFactoryType_CharacterFaceDrawTargetShootLifeNode,ECageType_MissionNodes_Medium> Life::Node::Character::FaceDrawTargetShoot::factory;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

Class* Life::Node::Character::FaceDrawTargetShoot::Class::Class() {
	uint128_t t1;
	uint128_t t2;
}

void Life::Node::Character::FaceDrawTargetShoot::Class::OnInitialise(CAutoPtr<CLifePropertyStream,int> lifePropertyStreamPtr, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	CAutoPtr<ILifeActor,int> characterLifeActorPtr;
	float shootSpeed;
	CAutoPtr<ILifeActor,int> targetActor;
	float accuracy;
	ILifeActor *p;
	ILifeActor *p;
	HamsterRandomClass *this;
	int seed;
	int i;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	float result;
	int128_t vec1;
}

void Life::Node::Character::FaceDrawTargetShoot::Class::OnEnable(eNodeFireWire &returnWireToFire) {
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

void Life::Node::Character::FaceDrawTargetShoot::Class::OnDisable() {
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

int Life::Node::Character::FaceDrawTargetShoot::Class::OnUpdate(eNodeFireWire &returnWireToFire) {
	bool targetIsDead;
	float characterHeading;
	MAv4 characterPosition;
	MAv2 charcaterToFaceCharacterDirection;
	float smallestAngleFromCharacterHeadingToCharcaterToFaceCharacterHeading;
	CAutoPtr<ILifeInstance_Vehicle,int> piVehicleInstance;
	ILifeInstance_Vehicle *result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal x;
	float framesStepsPerSecond;
	float framesBetweenShotsAverage;
	float minTimeBetweenShots;
	float halfTimeBetweenShots;
	unsigned int minimumNumberOfLifeActorCharacterStepsUntilShoot;
	unsigned int numberOfLifeActorCharacterStepsUntilShootRange;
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

CAutoPtr<CLifeActor_Character,int> Life::Node::Character::FaceDrawTargetShoot::Class::lifeActor_CharacterPtr() {}

CAutoPtr<CLifeActor_Character,int> Life::Node::Character::FaceDrawTargetShoot::Class::lifeActor_targetCharacterPtr() {}

MAv4 Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterTargetPositionCallBack() {}

unsigned int Life::Node::Character::FaceDrawTargetShoot::Class::numberOfLifeActorCharacterStepsUntilShoot() {}

bool Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterShootIfWeaponDrawnCallBack() {}

bool Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterWeaponDrawnCallBack(unsigned int gameStepIndex) {}

float Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterTargetInaccuracyCallBack() {}

void Life::Node::Character::FaceDrawTargetShoot::Class::~Class(int __in_chrg) {}

float Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {}

float Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterHeadingChangePerGameStepCallBack(unsigned int gameStepIndex) {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Character::FaceDrawTargetShoot::Class, ILifeNode, 39>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_FaceDrawTargetShoot_characterFaceDrawTargetShootNode.cppLzaaaa() {}
