// STATUS: NOT STARTED

#include "CLifeInstance_Character.h"

enum EGetPositionFeature {
	EGetPositionFeature_Centre = 0,
	EGetPositionFeature_Base = 1,
	EGetPositionFeature_Interest = 2
};

struct SHamsterObject_InCage<CLifeInstance_Character,hamster::EFactoryType,EFactoryType_LifeInstance_Character,ILifeInstance,ECageType_LifeSystem_CharacterInstances> {
	SHamsterObject_InCage<CLifeInstance_Character,hamster::EFactoryType,EFactoryType_LifeInstance_Character,ILifeInstance,ECageType_LifeSystem_CharacterInstances>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeInstance_Character,hamster::EFactoryType,EFactoryType_LifeInstance_Character,ILifeInstance>,hamster::SHamsterObject_InCage<CLifeInstance_Character,hamster::EFactoryType,EFactoryType_LifeInstance_Character,ILifeInstance,ECageType_LifeSystem_CharacterInstances> > : SHamsterObject_InCage<CLifeInstance_Character,hamster::EFactoryType,EFactoryType_LifeInstance_Character,ILifeInstance,ECageType_LifeSystem_CharacterInstances> {
};

struct CHamsterObject<CLifeInstance_Character,hamster::EFactoryType,EFactoryType_LifeInstance_Character,ILifeInstance,ECageType_LifeSystem_CharacterInstances> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeInstance_Character,hamster::EFactoryType,EFactoryType_LifeInstance_Character,ILifeInstance>,hamster::SHamsterObject_InCage<CLifeInstance_Character,hamster::EFactoryType,EFactoryType_LifeInstance_Character,ILifeInstance,ECageType_LifeSystem_CharacterInstances> > {
};

struct CFactory<CLifeInstance_Character,EFactoryType_LifeInstance_Character,ECageType_LifeSystem_CharacterInstances> : CHamsterObject<CLifeInstance_Character,hamster::EFactoryType,EFactoryType_LifeInstance_Character,ILifeInstance,ECageType_LifeSystem_CharacterInstances> {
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

__vtbl_ptr_type CLifeInstance_Character::ILifeEntity virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::Update,
		/* .__delta2 = */ -8272
	},
	/* [3] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::Render,
		/* .__delta2 = */ 12592
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character::ICharacterObserver virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::Notify,
		/* .__delta2 = */ -13712
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IGetPhysicsObject> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetPhysicsObject,
		/* .__delta2 = */ -3520
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IFelonyRegisteredObject> virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetFelony,
		/* .__delta2 = */ -11008
	},
	/* [3] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::SetFelony,
		/* .__delta2 = */ -10528
	},
	/* [4] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::HasATail,
		/* .__delta2 = */ -3784
	},
	/* [5] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::AdjustFelony,
		/* .__delta2 = */ -10352
	},
	/* [6] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::AddToFelonyManager,
		/* .__delta2 = */ -10840
	},
	/* [7] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::RemoveFromFelonyManager,
		/* .__delta2 = */ -10656
	},
	/* [8] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::SetImmune,
		/* .__delta2 = */ -3896
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetPosition,
		/* .__delta2 = */ -14768
	},
	/* [3] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetPosition,
		/* .__delta2 = */ -4360
	},
	/* [4] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetMatrix,
		/* .__delta2 = */ -4328
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeading,
		/* .__delta2 = */ 30032
	},
	/* [6] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetHeadingVector,
		/* .__delta2 = */ -14624
	},
	/* [7] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetSpeed,
		/* .__delta2 = */ -14288
	},
	/* [8] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetVelocity,
		/* .__delta2 = */ -14440
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetTopSpeed,
		/* .__delta2 = */ -18536
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetBoundingRadius,
		/* .__delta2 = */ 30176
	},
	/* [11] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::movingObjectWidth,
		/* .__delta2 = */ -14144
	},
	/* [12] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::movingObjectLength,
		/* .__delta2 = */ -14000
	},
	/* [13] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::movingObjectHeight,
		/* .__delta2 = */ -13856
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character::CharacterInstanceActorInterfaces virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetPosition,
		/* .__delta2 = */ -14768
	},
	/* [3] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetPosition,
		/* .__delta2 = */ -4360
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetCreationDataSizeAndAlignment,
		/* .__delta2 = */ -4408
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::SaveCreationData,
		/* .__delta2 = */ -4384
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character::ILifeAtom_HasCreationData virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Character virtual table[74] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::~CLifeInstance_Character,
		/* .__delta2 = */ -15280
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::Create,
		/* .__delta2 = */ -14944
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::Delete,
		/* .__delta2 = */ -4536
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::IsCoreCreatePossible,
		/* .__delta2 = */ -4208
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::CoreCreate,
		/* .__delta2 = */ -11624
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::CoreDelete,
		/* .__delta2 = */ -11320
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::SetUnowned,
		/* .__delta2 = */ -4152
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::IsOwned,
		/* .__delta2 = */ -4064
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetOwnerLifeEventID,
		/* .__delta2 = */ 12584
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::SetOwnerLifeEventID,
		/* .__delta2 = */ 12576
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::IsWorldObjectCreated,
		/* .__delta2 = */ -4056
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::IsCreated,
		/* .__delta2 = */ -4168
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetSpoolHandler,
		/* .__delta2 = */ -4160
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Initialise__23CLifeInstance_Character7EPlayerUsRC4MAm4GQ27hamstert8CAutoPtr2Z21ILifeInstance_VehicleZiiUiRC4MAv2RC4MAv4T8bffT10_N210_RC7CWeaponT10_N210_f12EVehicleDoorGQ27hamstert8CAutoPtr2Z20CLifeActor_CharacterZiT8T10_f,
		/* .__delta2 = */ -5064
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetCurrentChaseTarget,
		/* .__delta2 = */ 12512
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::SetCurrentChaseTarget,
		/* .__delta2 = */ 12520
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetPathParameter,
		/* .__delta2 = */ 12528
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::SetPathParameter,
		/* .__delta2 = */ 12536
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetCurrentRecording,
		/* .__delta2 = */ 12544
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::SetCurrentRecording,
		/* .__delta2 = */ 12552
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetCharacter,
		/* .__delta2 = */ 12560
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetCharacter,
		/* .__delta2 = */ 12568
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::Touch,
		/* .__delta2 = */ -4472
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::SetUID,
		/* .__delta2 = */ -4376
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetUID,
		/* .__delta2 = */ -4368
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::SoftSave,
		/* .__delta2 = */ -7176
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::ApplySoftSave,
		/* .__delta2 = */ -6632
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::DoNotUseIdleAnims,
		/* .__delta2 = */ -3576
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::SetArmour,
		/* .__delta2 = */ -3704
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::PlayMissionSpecificAnimation,
		/* .__delta2 = */ -2160
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::KillMissionAnimations,
		/* .__delta2 = */ -2096
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::IsPlayMissionSpecificAnimation,
		/* .__delta2 = */ -2040
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::CreateAtSafePositionNearPoint,
		/* .__delta2 = */ -4040
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetTargettablePosition,
		/* .__delta2 = */ -1984
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetActualTarget,
		/* .__delta2 = */ -4000
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::GetEmbarkationState,
		/* .__delta2 = */ -1912
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::IsExitingMissionTruck,
		/* .__delta2 = */ -1856
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::step,
		/* .__delta2 = */ -10040
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::initialGameStepIndex,
		/* .__delta2 = */ 12600
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::initialPosition,
		/* .__delta2 = */ 12608
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::positionChangePerGameStep,
		/* .__delta2 = */ 12616
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::constrainPositionChange,
		/* .__delta2 = */ 12624
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::position,
		/* .__delta2 = */ -3456
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::initialHeading,
		/* .__delta2 = */ 12632
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::headingChangePerGameStep,
		/* .__delta2 = */ 12640
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::heading,
		/* .__delta2 = */ -3368
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::crouch,
		/* .__delta2 = */ -3288
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::cowerIfCrouched,
		/* .__delta2 = */ -3232
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::strafeAndWeaponDrawn,
		/* .__delta2 = */ -3224
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::weapon,
		/* .__delta2 = */ -8056
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::shootIfWeaponDrawn,
		/* .__delta2 = */ -3168
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::melee,
		/* .__delta2 = */ -3112
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::weaponDrawn,
		/* .__delta2 = */ -3104
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::inaccuracy,
		/* .__delta2 = */ -3048
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::isReloading,
		/* .__delta2 = */ -3040
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::floorPHObjectPtr,
		/* .__delta2 = */ -2984
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::standingOnMissionTruck,
		/* .__delta2 = */ -2928
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::syncVehicleInfoPlayerActorPtr,
		/* .__delta2 = */ 12648
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::inVehicle,
		/* .__delta2 = */ -2872
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::IVehiclePtr,
		/* .__delta2 = */ -2760
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::instanceVehiclePtr,
		/* .__delta2 = */ -2680
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::enteringIVehiclePtr,
		/* .__delta2 = */ -2672
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::vehicleDoor,
		/* .__delta2 = */ -2616
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::targetPosition,
		/* .__delta2 = */ -7728
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::arrested,
		/* .__delta2 = */ -2560
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::health,
		/* .__delta2 = */ -2504
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::setHealth,
		/* .__delta2 = */ -7552
	},
	/* [68] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::speed,
		/* .__delta2 = */ -7344
	},
	/* [69] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::walkSpeed,
		/* .__delta2 = */ -2448
	},
	/* [70] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::runSpeed,
		/* .__delta2 = */ -2376
	},
	/* [71] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::dashSpeed,
		/* .__delta2 = */ -2304
	},
	/* [72] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Character::strafeSpeed,
		/* .__delta2 = */ -2240
	},
	/* [73] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CSpoolableMissionObject virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::~CSpoolableMissionObject,
		/* .__delta2 = */ 10968
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetPosition,
		/* .__delta2 = */ 11016
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetMatrix,
		/* .__delta2 = */ 11416
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetHeading,
		/* .__delta2 = */ 11104
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetHeadingVector,
		/* .__delta2 = */ 11192
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetSpeed,
		/* .__delta2 = */ 11672
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetVelocity,
		/* .__delta2 = */ 11320
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetTopSpeed,
		/* .__delta2 = */ -18536
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetBoundingRadius,
		/* .__delta2 = */ 11752
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::movingObjectWidth,
		/* .__delta2 = */ 11832
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::movingObjectLength,
		/* .__delta2 = */ 11912
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::movingObjectHeight,
		/* .__delta2 = */ 11992
	},
	/* [14] = */ {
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<CLifeInstance_Character,EFactoryType_LifeInstance_Character,ECageType_LifeSystem_CharacterInstances> factory_lifeInstance_Character;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

__vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Character::~ILifeInstance_Character,
		/* .__delta2 = */ 12072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IGetPhysicsObject> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Character::~ILifeInstance_Character,
		/* .__delta2 = */ 12072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Character::~ILifeInstance_Character,
		/* .__delta2 = */ 12072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IFelonyRegisteredObject> virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Character::~ILifeInstance_Character,
		/* .__delta2 = */ 12072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Character::~ILifeInstance_Character,
		/* .__delta2 = */ 12072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Character::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Character::~ILifeInstance_Character,
		/* .__delta2 = */ 12072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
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
		/* .__pfn = */ &IMovingObject::GetHeading,
		/* .__delta2 = */ 30032
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeadingVector,
		/* .__delta2 = */ 30088
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetTopSpeed,
		/* .__delta2 = */ -18536
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetBoundingRadius,
		/* .__delta2 = */ 30176
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Character::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Character::~ILifeInstance_Character,
		/* .__delta2 = */ 12072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Character::CharacterInstanceActorInterfaces virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Character::~ILifeInstance_Character,
		/* .__delta2 = */ 12072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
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
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Character::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Character::~ILifeInstance_Character,
		/* .__delta2 = */ 12072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Character::ILifeAtom_HasCreationData virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Character::~ILifeInstance_Character,
		/* .__delta2 = */ 12072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Character virtual table[74] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Character::~ILifeInstance_Character,
		/* .__delta2 = */ 12072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ISpoolableMissionObject::GetOwnerLifeEventID,
		/* .__delta2 = */ 12944
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ISpoolableMissionObject::SetOwnerLifeEventID,
		/* .__delta2 = */ 12952
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [68] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [69] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [70] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [71] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [72] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [73] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ISpoolableMissionObject virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ISpoolableMissionObject::~ISpoolableMissionObject,
		/* .__delta2 = */ 12896
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ISpoolableMissionObject::GetOwnerLifeEventID,
		/* .__delta2 = */ 12944
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ISpoolableMissionObject::SetOwnerLifeEventID,
		/* .__delta2 = */ 12952
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeAtom_HasCreationData::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeAtom_HasCreationData::~ILifeAtom_HasCreationData,
		/* .__delta2 = */ 12840
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeAtom_HasCreationData virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeAtom_HasCreationData::~ILifeAtom_HasCreationData,
		/* .__delta2 = */ 12840
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

__vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces,
		/* .__delta2 = */ 12960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IGetPhysicsObject> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces,
		/* .__delta2 = */ 12960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces,
		/* .__delta2 = */ 12960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IFelonyRegisteredObject> virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces,
		/* .__delta2 = */ 12960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces,
		/* .__delta2 = */ 12960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CharacterInstanceActorInterfaces::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces,
		/* .__delta2 = */ 12960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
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
		/* .__pfn = */ &IMovingObject::GetHeading,
		/* .__delta2 = */ 30032
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeadingVector,
		/* .__delta2 = */ 30088
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetTopSpeed,
		/* .__delta2 = */ -18536
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetBoundingRadius,
		/* .__delta2 = */ 30176
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CharacterInstanceActorInterfaces::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces,
		/* .__delta2 = */ 12960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CharacterInstanceActorInterfaces virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces,
		/* .__delta2 = */ 12960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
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
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

void CLifeInstance_Character::State::SetState(CAutoPtr<CLifeInstance_Character,int> pMICharacter) {}

void CLifeInstance_Character::State::SaveState(CAutoPtr<CLifeInstance_Character,int> pMICharacter) {}

CLifeInstance_Character* CLifeInstance_Character::CLifeInstance_Character() {
	MAv2 result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t2;
}

void CLifeInstance_Character::~CLifeInstance_Character(int __in_chrg) {
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
}

bool CLifeInstance_Character::Create() {
	CLifeInstance_Character *this;
	CLifeInstance_Character *p;
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	ISpoolableMissionObject *from;
	CLifeInstance_Character *this;
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	ISpoolableMissionObject *from;
}

MAv4 CLifeInstance_Character::GetPosition(EGetPositionFeature eFeature) {
	MAv4 v4Position;
	uint128_t t1;
	uint128_t t2;
}

MAv4 CLifeInstance_Character::GetHeadingVector() {
	SDependentObjectReference r;
	CDependencyList *this;
	MAreal x;
	int128_t vec1;
	float result;
	int128_t vec1;
	float result;
	uint128_t t2;
	uint128_t t1;
}

MAv4 CLifeInstance_Character::GetVelocity() {
	SDependentObjectReference r;
	CDependencyList *this;
	uint128_t t2;
	uint128_t t1;
}

MAreal CLifeInstance_Character::GetSpeed() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CLifeInstance_Character::movingObjectWidth() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CLifeInstance_Character::movingObjectLength() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CLifeInstance_Character::movingObjectHeight() {
	SDependentObjectReference r;
	CDependencyList *this;
}

void CLifeInstance_Character::Notify(ENotification eNotification, CAutoPtr<ICharacter,int> characterPtr) {
	CAutoPtr<IVehicle,int> piVehicle;
	CAutoPtr<ILifeInstance_Vehicle,int> piVehicleInstance;
	CLifeInstance_Character *this;
	tVehicleModelUID vehicleModelUID;
	CAutoPtr<IVehicle,int> piVehicle;
	CAutoPtr<ILifeInstance_Vehicle,int> piVehicleInstance;
	CLifeInstance_Character *this;
	CLifeInstance_Character *this;
	CAutoPtr<IVehicle,int> vehiclePtr;
	CLifeInstance_Character *this;
	LifeAcquirableVehicleManagerAutoPtrClass missionvehman;
	CLifeInstance_Character *this;
	tVehicleModelUID vehicleModelUID;
}

void CLifeInstance_Character::CreatePlayer() {
	creator_function_return_type p;
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	ILifeInstance_Character *from;
}

void CLifeInstance_Character::CreateCharacterAndDriver() {
	ePartSubType fxPos;
	EVehicleDoor seatingDoor;
	MAv4 v4DrivePosition;
	sCosmeticInfo cosmeticInfo;
	CAutoPtr<IWeapon,int> weaponPtr;
	uint128_t t2;
	uint128_t t1;
	float fHeading;
	CAutoPtr<IWeapon,int> weaponPtr;
	SDependentObjectReference r;
	CDependencyList *this;
	SDependentObjectReference r;
	CDependencyList *this;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
}

void CLifeInstance_Character::CoreCreate() {
	CLifeInstance_Character *this;
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	CLifeInstance_Character *from;
	CLifeInstance_Character *this;
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	CLifeInstance_Character *from;
}

void CLifeInstance_Character::CoreDelete() {
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	CLifeInstance_Character *from;
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	CLifeInstance_Character *from;
	CLifeInstance_Character *this;
	CLifeInstance_Character *this;
	SHamsterDelete d;
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	CAutoPtr<const ICharacter,int> piToDelete1;
	CCharacter *p;
	ICharacter *from;
}

float CLifeInstance_Character::GetFelony(AIFelonySystemPatrolCarTypeEnum eFelonyType) {}

void CLifeInstance_Character::AddToFelonyManager() {}

void CLifeInstance_Character::RemoveFromFelonyManager() {}

void CLifeInstance_Character::SetFelony(float fFelony, AIFelonySystemPatrolCarTypeEnum eFelonyType) {}

void CLifeInstance_Character::AdjustFelony(float fAmount, AIFelonySystemPatrolCarTypeEnum eFelonyType) {}

void CLifeInstance_Character::step(unsigned int initialGameStepIndex, MAv4 &initialPosition, MAv4 &positionChangePerGameStep, bool constrainPositionChange, EPhysicsObjectTypes physicsObjectTypes, ECollisionType collisionType, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool strafeAndWeaponDrawn, bool shootIfWeaponDrawn, bool melee, bool weaponDrawn, float inaccuracy, CAutoPtr<ILifeInstance_Vehicle,int> vehiclePtr, EVehicleDoor vehicleDoor, MAv4 &targetPosition, bool arrested, CWeapon &returnWeapon, unsigned int AIColliderArraySize, Class *AIColliderArray) {
	bool cowerIfCrouched;
	bool strafeAndWeaponDrawn;
	bool shootIfWeaponDrawn;
	bool melee;
	bool weaponDrawn;
	bool arrested;
	unsigned int AIColliderArraySize;
	Class *AIColliderArray;
	MAv4 beforeStepPosition;
	float positionChangePerGameStepDistanceSquared;
	float positionChangePerGameStepDistance;
	float reciprocalPositionChangePerGameStepDistance;
	MAv4 positionChangeDirectionUnit;
	bool onMissionTruckBeforeStep;
	bool angry;
	bool lyingOnTheGround;
	MAv4 stuckPositionChangePerGameStep;
	bool collidedWithObject;
	PHCharacterWorldCollisionResult characterWorldCollisionResult;
	Class *collidedColliderPtr;
	MAv2 colliderCollisionNormalDirectionUnit2d;
	MAv4 *this;
	MAv4 &rhs;
	MAreal result;
	MAv4 *this;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAv2 result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	bool possiblyStuck;
	MAreal result;
	MAm4 afterStepCCharacterMatrix;
	MAreal dummy;
	MAreal result;
}

int CLifeInstance_Character::Update() {}

CWeapon CLifeInstance_Character::weapon() {
	CWeapon *this;
	IWeapon *this;
	IInterface *this;
	CWeapon *this;
	IWeapon *this;
	IInterface *this;
}

MAv4 CLifeInstance_Character::targetPosition() {
	CAutoPtr<CTarget,int> p_target;
}

void CLifeInstance_Character::setHealth(float health) {}

float CLifeInstance_Character::speed(Enum AICharacterSpeed) {}

void CLifeInstance_Character::SoftSave(SSoftSave &softSave) {
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	CLifeInstance_Character *from;
	SSoftSave *this;
	CAutoPtr<ILifeActor,int> pActor;
	CLifeInstance_Character *this;
	EDriverEmbarkationState eState;
	CAutoPtr<IVehicle,int> pVehicle;
	SSizeAndAlignment size;
}

bool CLifeInstance_Character::ApplySoftSave(SSoftSave &softSave) {
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	CLifeInstance_Character *from;
	CLifeInstance_Character *this;
	EDriverEmbarkationState eState;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 v4;
	MAreal heading;
	CAutoPtr<IVehicle,int> pNewVehicle;
	MAm4 *this;
	MAm4 *this;
	CLifeInstance_Character *this;
	EDriverEmbarkationState eState;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 v4;
	MAreal heading;
	MAm4 *this;
	MAm4 *this;
	CLifeInstance_Character *this;
	EDriverEmbarkationState eState;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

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

MAv4 IGetPosition::GetPosition() {}

MAreal IMovingObject::GetHeading() {
	MAv4 fHeadingVector;
}

MAreal IMovingObject::GetTopSpeed() {}

MAreal IMovingObject::GetBoundingRadius() {}

void HamsterRandomClass::seed(int seed) {
	int i;
}

void CSpoolableMissionObject::~CSpoolableMissionObject(int __in_chrg) {
	IMovingObject *this;
	IGetMatrix *this;
	IGetPosition *this;
	IInterface *this;
}

MAv4 CSpoolableMissionObject::GetPosition() {
	SDependentObjectReference r;
	CDependencyList *this;
}

MAreal CSpoolableMissionObject::GetHeading() {
	SDependentObjectReference r;
	CDependencyList *this;
}

MAv4 CSpoolableMissionObject::GetHeadingVector() {
	SDependentObjectReference r;
	CDependencyList *this;
	MAreal x;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
}

MAv4 CSpoolableMissionObject::GetVelocity() {
	SDependentObjectReference r;
	CDependencyList *this;
	uint128_t t1;
	uint128_t t2;
}

MAm4 CSpoolableMissionObject::GetMatrix() {
	SDependentObjectReference r;
	CDependencyList *this;
	MAm4 m4;
	CSpoolableMissionObject *this;
	SDependentObjectReference r;
	CDependencyList *this;
}

MAreal CSpoolableMissionObject::GetSpeed() {
	SDependentObjectReference r;
	CDependencyList *this;
}

MAreal CSpoolableMissionObject::GetBoundingRadius() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CSpoolableMissionObject::movingObjectWidth() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CSpoolableMissionObject::movingObjectLength() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CSpoolableMissionObject::movingObjectHeight() {
	SDependentObjectReference r;
	CDependencyList *this;
}

void SLifeEventDebugging::Reset() {}

void ILifeInstance_Character::~ILifeInstance_Character(int __in_chrg) {
	ISpoolableMissionObject *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

ILifeInstance_Character* ILifeInstance_Character::ILifeInstance_Character() {
	ISpoolableMissionObject *this;
	IInterface *this;
}

TTargetPointer CLifeInstance_Character::GetCurrentChaseTarget() {}

void CLifeInstance_Character::SetCurrentChaseTarget(TTargetPointer target) {}

TPathParameterPointer CLifeInstance_Character::GetPathParameter() {}

void CLifeInstance_Character::SetPathParameter(TPathParameterPointer pi) {}

TRecordingPointer CLifeInstance_Character::GetCurrentRecording() {}

void CLifeInstance_Character::SetCurrentRecording(TRecordingPointer pi) {}

CCharacter* CLifeInstance_Character::GetCharacter() {}

CCharacter* CLifeInstance_Character::GetCharacter() {}

bool CLifeInstance_Character::Created() {}

bool CLifeInstance_Character::IsPlayer() {}

void CLifeInstance_Character::SetOwnerLifeEventID(int eID) {}

int CLifeInstance_Character::GetOwnerLifeEventID() {}

void CLifeInstance_Character::Render() {}

unsigned int CLifeInstance_Character::initialGameStepIndex() {}

MAv4& CLifeInstance_Character::initialPosition() {}

MAv4& CLifeInstance_Character::positionChangePerGameStep() {}

bool CLifeInstance_Character::constrainPositionChange() {}

float CLifeInstance_Character::initialHeading() {}

float CLifeInstance_Character::headingChangePerGameStep() {}

CAutoPtr<CLifeActor_Character,int> CLifeInstance_Character::syncVehicleInfoPlayerActorPtr() {}

State* CLifeInstance_Character::State::State() {
	MAm4 *this;
}

unsigned int getNumberOfStepsUntilAngrySound(HamsterRandomClass &hamsterRandom) {
	HamsterRandomClass *this;
	HamsterRandomClass *this;
}

CAutoPtr<ILifeInstance_Character,int> Initialise__23CLifeInstance_Character7EPlayerUsRC4MAm4GQ27hamstert8CAutoPtr2Z21ILifeInstance_VehicleZiiUiRC4MAv2RC4MAv4T8bffT10_N210_RC7CWeaponT10_N210_f12EVehicleDoorGQ27hamstert8CAutoPtr2Z20CLifeActor_CharacterZiT8T10_f(EPlayer ePlayer, SpooledEntryID skin, MAm4ref creationMatrix, CAutoPtr<ILifeInstance_Vehicle,int> pVehicleInstance, int seatingPosition, unsigned int initialGameStepIndex, MAv2 &requestPosition, MAv4 &initialPosition, MAv4 &positionChangePerGameStep, bool constrainPositionChange, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool strafeAndWeaponDrawn, CWeapon &weapon, bool shootIfWeaponDrawn, bool melee, bool weaponDrawn, float inaccuracy, EVehicleDoor vehicleDoor, CAutoPtr<CLifeActor_Character,int> syncVehicleInfoPlayerActorPtr, MAv4 &targetPosition, bool arrested, float health) {
	MAv4 &initialPosition;
	MAv4 &positionChangePerGameStep;
	CWeapon &weapon;
	EVehicleDoor vehicleDoor;
	MAv4 &targetPosition;
	ECharacterType eCharacterType;
	uint128_t t1;
	uint128_t t2;
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	ILifeInstance_Character *from;
}

void CLifeInstance_Character::Delete() {}

void CLifeInstance_Character::Touch() {}

SSizeAndAlignment CLifeInstance_Character::GetCreationDataSizeAndAlignment() {
	SSizeAndAlignment *this;
}

void CLifeInstance_Character::SaveCreationData(void *pBuffer, unsigned int nSize) {}

void CLifeInstance_Character::SetUID(uint64 uid) {}

uint64 CLifeInstance_Character::GetUID() {}

MAv4 CLifeInstance_Character::GetPosition() {}

MAm4 CLifeInstance_Character::GetMatrix() {}

void CLifeInstance_Character::CoreInitialise(CAutoPtr<ILifeEventCreationData,int> piData, ECharacterType eCharacterType, CAutoPtr<ILifeInstance_Vehicle,int> piVehicleInstance) {}

bool CLifeInstance_Character::IsCoreCreatePossible() {}

bool CLifeInstance_Character::IsCreated() {}

CSpoolableMissionObject* CLifeInstance_Character::GetSpoolHandler() {}

void CLifeInstance_Character::SetUnowned() {
	CLifeInstance_Character *pToCopy;
	CLifeInstance_Character *from;
	CLifeInstance_Character *p;
	ISpoolableMissionObject *from;
}

bool CLifeInstance_Character::IsOwned() {}

bool CLifeInstance_Character::IsWorldObjectCreated() {}

bool CLifeInstance_Character::CreateAtSafePositionNearPoint(MAv4 point, float heading) {
	uint128_t t1;
	uint128_t t2;
}

CAutoPtr<CTarget,int> CLifeInstance_Character::GetActualTarget() {}

void CLifeInstance_Character::SetImmune(bool isImmune, AIFelonySystemPatrolCarTypeEnum eFelonyType) {}

bool CLifeInstance_Character::HasATail(AIFelonySystemPatrolCarTypeEnum ePatrolCarType) {}

float CLifeInstance_Character::GetArmour() {}

void CLifeInstance_Character::SetArmour(float fArmour) {}

bool CLifeInstance_Character::IsDriving() {
	EDriverEmbarkationState eState;
}

bool CLifeInstance_Character::IsOnFoot() {}

void CLifeInstance_Character::DoNotUseIdleAnims(bool bYesNo) {}

PHbaseObj* CLifeInstance_Character::GetPhysicsObject() {}

MAv4 CLifeInstance_Character::position(unsigned int gameStepIndex) {
	MAm4 characterMatrix;
}

float CLifeInstance_Character::heading(unsigned int gameStepIndex) {}

bool CLifeInstance_Character::crouch() {}

bool CLifeInstance_Character::cowerIfCrouched() {}

bool CLifeInstance_Character::strafeAndWeaponDrawn() {}

bool CLifeInstance_Character::shootIfWeaponDrawn() {}

bool CLifeInstance_Character::melee() {}

bool CLifeInstance_Character::weaponDrawn() {}

float CLifeInstance_Character::inaccuracy() {}

bool CLifeInstance_Character::isReloading() {}

PHobject* CLifeInstance_Character::floorPHObjectPtr() {}

bool CLifeInstance_Character::standingOnMissionTruck() {}

bool CLifeInstance_Character::inVehicle() {}

CAutoPtr<IVehicle,int> CLifeInstance_Character::IVehiclePtr() {}

CAutoPtr<ILifeInstance_Vehicle,int> CLifeInstance_Character::instanceVehiclePtr() {}

CAutoPtr<const IVehicle,int> CLifeInstance_Character::enteringIVehiclePtr() {}

EVehicleDoor CLifeInstance_Character::vehicleDoor() {}

bool CLifeInstance_Character::arrested() {}

float CLifeInstance_Character::health() {}

float CLifeInstance_Character::walkSpeed() {}

float CLifeInstance_Character::runSpeed() {}

float CLifeInstance_Character::dashSpeed() {}

float CLifeInstance_Character::strafeSpeed() {}

void CLifeInstance_Character::MoveCharacter(MAv4ref position) {
	MAm4 matrix;
}

bool CLifeInstance_Character::PlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot, bool startnow) {}

void CLifeInstance_Character::KillMissionAnimations() {}

eMissionAnimationPlayingState CLifeInstance_Character::IsPlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot) {}

MAv4 CLifeInstance_Character::GetTargettablePosition() {}

EDriverEmbarkationState CLifeInstance_Character::GetEmbarkationState() {}

bool CLifeInstance_Character::IsExitingMissionTruck() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

void void hamster::SHamsterDelete::operator()<ILifePlayer>(ILifePlayer *pPointer) {
	ECageType eCage;
	ILifePlayer *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CCagedObjectCreator<CLifeInstance_Character, ILifeInstance, 33>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

void ILifeAtom_HasCreationData::~ILifeAtom_HasCreationData(int __in_chrg) {
	ILifeInstance *this;
	IQueryActorInterface *this;
	IInterface *this;
}

MAv4 IMovingObject::GetHeadingVector() {
	MAreal fHeading;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
}

int32 HamsterRandomClass::asInt32() {}

void ISpoolableMissionObject::~ISpoolableMissionObject(int __in_chrg) {
	IInterface *this;
}

int ISpoolableMissionObject::GetOwnerLifeEventID() {}

void ISpoolableMissionObject::SetOwnerLifeEventID() {}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces(int __in_chrg) {
	QueryGameInterface<IGetPosition> *this;
	IGetPosition *this;
	IInterface *this;
}

CharacterInstanceActorInterfaces* CharacterInstanceActorInterfaces::CharacterInstanceActorInterfaces() {
	QueryGameInterface<IGetPosition> *this;
	IGetPosition *this;
	IInterface *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Character.cppGEaaaa() {}
