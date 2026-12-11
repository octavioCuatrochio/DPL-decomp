// STATUS: NOT STARTED

#include "CharacterSoundControlNode.h"

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	disable = 0,
	enable = 1,
	numberOf = 2
};

// warning: multiple differing types with the same name (size not equal)
struct Class : BaseLifeNode {
private:
	Enum m_activity;
	
public:
	Class& operator=();
	Class();
	Class();
	/* vtable[1] */ virtual Class(Class*, int, void);
	/* vtable[12] */ virtual void OnInitialise();
	/* vtable[13] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate();
	Enum activity();
};

struct SHamsterObject_InCage<Life::Node::Character::SoundControl::Class,hamster::EFactoryType,EFactoryType_CharacterSoundControlLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<Life::Node::Character::SoundControl::Class,hamster::EFactoryType,EFactoryType_CharacterSoundControlLifeNode,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Character::SoundControl::Class,hamster::EFactoryType,EFactoryType_CharacterSoundControlLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Character::SoundControl::Class,hamster::EFactoryType,EFactoryType_CharacterSoundControlLifeNode,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<Life::Node::Character::SoundControl::Class,hamster::EFactoryType,EFactoryType_CharacterSoundControlLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<Life::Node::Character::SoundControl::Class,hamster::EFactoryType,EFactoryType_CharacterSoundControlLifeNode,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Character::SoundControl::Class,hamster::EFactoryType,EFactoryType_CharacterSoundControlLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Character::SoundControl::Class,hamster::EFactoryType,EFactoryType_CharacterSoundControlLifeNode,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<Life::Node::Character::SoundControl::Class,EFactoryType_CharacterSoundControlLifeNode,ECageType_MissionNodes_Medium> : CHamsterObject<Life::Node::Character::SoundControl::Class,hamster::EFactoryType,EFactoryType_CharacterSoundControlLifeNode,ILifeNode,ECageType_MissionNodes_Medium> {
};

__vtbl_ptr_type Life::Node::Character::SoundControl::Class virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::SoundControl::Class::~Class,
		/* .__delta2 = */ 8144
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
		/* .__pfn = */ &Life::Node::Character::SoundControl::Class::OnInitialise,
		/* .__delta2 = */ 8216
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::SoundControl::Class::OnEnable,
		/* .__delta2 = */ 8296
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
		/* .__pfn = */ &Life::Node::Character::SoundControl::Class::OnDisable,
		/* .__delta2 = */ 8448
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Character::SoundControl::Class::OnUpdate,
		/* .__delta2 = */ 8488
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

CFactory<Life::Node::Character::SoundControl::Class,EFactoryType_CharacterSoundControlLifeNode,ECageType_MissionNodes_Medium> Life::Node::Character::SoundControl::factory;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

Enum Life::Node::Character::SoundControl::Class::activity() {}

Class* Life::Node::Character::SoundControl::Class::Class() {}

void Life::Node::Character::SoundControl::Class::~Class(int __in_chrg) {}

void Life::Node::Character::SoundControl::Class::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertyStreamPtr, CAutoPtr<CLifeEventData,int> pOwningEvent) {
	int activity;
}

void Life::Node::Character::SoundControl::Class::OnEnable(bool &returnEnabled, eNodeFireWire &returnWireToFire) {}

void Life::Node::Character::SoundControl::Class::OnDisable() {}

int Life::Node::Character::SoundControl::Class::OnUpdate(eNodeFireWire &returnWireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Character::SoundControl::Class, ILifeNode, 39>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_SoundControl_CharacterSoundControlNode.cppOGaaaa() {}
