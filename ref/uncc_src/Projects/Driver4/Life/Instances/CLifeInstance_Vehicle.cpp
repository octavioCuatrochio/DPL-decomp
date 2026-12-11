// STATUS: NOT STARTED

#include "CLifeInstance_Vehicle.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb21861;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct sSimpleInstruction<eMsgSetVehicleDoesntBlowUpWhenShotUp> : sVehicleMessage {
};

struct PossiblyStealable : CLifeInstance_Vehicle {
private:
	bool m_bStealable;
	
public:
	PossiblyStealable& operator=();
	PossiblyStealable();
	PossiblyStealable();
	/* vtable[1] */ virtual PossiblyStealable(PossiblyStealable*, int, void);
	/* vtable[5] */ virtual void CoreCreate();
	/* vtable[6] */ virtual void CoreDelete();
	/* vtable[4] */ virtual void SetStealable(bool bStealable);
	/* vtable[3] */ virtual bool GetStealable();
};

struct SHamsterObject_InCage<LifeInstance_Vehicle::PossiblyStealable,hamster::EFactoryType,EFactoryType_LifeInstance_Vehicle,ILifeInstance,ECageType_LifeSystem_VehicleInstances> {
	SHamsterObject_InCage<LifeInstance_Vehicle::PossiblyStealable,hamster::EFactoryType,EFactoryType_LifeInstance_Vehicle,ILifeInstance,ECageType_LifeSystem_VehicleInstances>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<LifeInstance_Vehicle::PossiblyStealable,hamster::EFactoryType,EFactoryType_LifeInstance_Vehicle,ILifeInstance>,hamster::SHamsterObject_InCage<LifeInstance_Vehicle::PossiblyStealable,hamster::EFactoryType,EFactoryType_LifeInstance_Vehicle,ILifeInstance,ECageType_LifeSystem_VehicleInstances> > : SHamsterObject_InCage<LifeInstance_Vehicle::PossiblyStealable,hamster::EFactoryType,EFactoryType_LifeInstance_Vehicle,ILifeInstance,ECageType_LifeSystem_VehicleInstances> {
};

struct CHamsterObject<LifeInstance_Vehicle::PossiblyStealable,hamster::EFactoryType,EFactoryType_LifeInstance_Vehicle,ILifeInstance,ECageType_LifeSystem_VehicleInstances> : iif_c<false,hamster::SHamsterObject_OnHeap<LifeInstance_Vehicle::PossiblyStealable,hamster::EFactoryType,EFactoryType_LifeInstance_Vehicle,ILifeInstance>,hamster::SHamsterObject_InCage<LifeInstance_Vehicle::PossiblyStealable,hamster::EFactoryType,EFactoryType_LifeInstance_Vehicle,ILifeInstance,ECageType_LifeSystem_VehicleInstances> > {
};

struct CFactory<LifeInstance_Vehicle::PossiblyStealable,EFactoryType_LifeInstance_Vehicle,ECageType_LifeSystem_VehicleInstances> : CHamsterObject<LifeInstance_Vehicle::PossiblyStealable,hamster::EFactoryType,EFactoryType_LifeInstance_Vehicle,ILifeInstance,ECageType_LifeSystem_VehicleInstances> {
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

__vtbl_ptr_type CLifeInstance_Vehicle::IHookupCallbackHandler virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -84,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -84,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ -84,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::HookupCallback,
		/* .__delta2 = */ 6912
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IFelonyRegisteredObject> virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetFelony,
		/* .__delta2 = */ 7328
	},
	/* [3] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetFelony,
		/* .__delta2 = */ 7408
	},
	/* [4] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::HasATail,
		/* .__delta2 = */ 7496
	},
	/* [5] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::AdjustFelony,
		/* .__delta2 = */ 2560
	},
	/* [6] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::AddToFelonyManager,
		/* .__delta2 = */ 7504
	},
	/* [7] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::RemoveFromFelonyManager,
		/* .__delta2 = */ 7512
	},
	/* [8] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetImmune,
		/* .__delta2 = */ 7520
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetUID>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetUID> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetUID,
		/* .__delta2 = */ 7304
	},
	/* [3] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetUID,
		/* .__delta2 = */ 7312
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<ISetMatrix>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<ISetMatrix> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -60,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -60,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ -60,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetMatrix,
		/* .__delta2 = */ -256
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetPhysicsObject> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -52,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -52,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ -52,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetPhysicsObject,
		/* .__delta2 = */ 6832
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<ILightable>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<ILightable> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetLights,
		/* .__delta2 = */ 6576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IVehicleStats>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IVehicleStats> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IsImmobilised,
		/* .__delta2 = */ 6376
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
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SendVehicleMessage,
		/* .__delta2 = */ 6432
	},
	/* [6] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Explode,
		/* .__delta2 = */ 6488
	},
	/* [7] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetISoftness,
		/* .__delta2 = */ 4688
	},
	/* [8] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetESoftness,
		/* .__delta2 = */ 4752
	},
	/* [9] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetBulletSoftness,
		/* .__delta2 = */ 4816
	},
	/* [10] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetIFragility,
		/* .__delta2 = */ 4880
	},
	/* [11] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetTintValue,
		/* .__delta2 = */ 4944
	},
	/* [12] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetInvincibleTyres,
		/* .__delta2 = */ 5016
	},
	/* [13] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::CreateDamaged,
		/* .__delta2 = */ 6560
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetDamage>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IGetDamage> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetDamage,
		/* .__delta2 = */ 6768
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetPosition,
		/* .__delta2 = */ -96
	},
	/* [4] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetMatrix,
		/* .__delta2 = */ 5768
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
		/* .__pfn = */ &CLifeInstance_Vehicle::GetHeadingVector,
		/* .__delta2 = */ 48
	},
	/* [7] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetSpeed,
		/* .__delta2 = */ 5856
	},
	/* [8] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetVelocity,
		/* .__delta2 = */ 216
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
		/* .__pfn = */ &CLifeInstance_Vehicle::movingObjectWidth,
		/* .__delta2 = */ 5984
	},
	/* [12] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::movingObjectLength,
		/* .__delta2 = */ 6112
	},
	/* [13] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::movingObjectHeight,
		/* .__delta2 = */ 6240
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::VehicleInstanceActorInterfaces virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetPosition,
		/* .__delta2 = */ -96
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetCreationDataSizeAndAlignment,
		/* .__delta2 = */ 5408
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SaveCreationData,
		/* .__delta2 = */ 5496
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle::ILifeAtom_HasCreationData virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Vehicle virtual table[53] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::~CLifeInstance_Vehicle,
		/* .__delta2 = */ -1208
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Create,
		/* .__delta2 = */ 5552
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Delete,
		/* .__delta2 = */ 5632
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IsCoreCreatePossible,
		/* .__delta2 = */ 664
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::CoreCreate,
		/* .__delta2 = */ 784
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::CoreDelete,
		/* .__delta2 = */ 1392
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetUnowned,
		/* .__delta2 = */ 7072
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IsOwned,
		/* .__delta2 = */ 7160
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetOwnerLifeEventID,
		/* .__delta2 = */ 13960
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetOwnerLifeEventID,
		/* .__delta2 = */ 13952
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IsWorldObjectCreated,
		/* .__delta2 = */ 7664
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IsCreated,
		/* .__delta2 = */ 7056
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetSpoolHandler,
		/* .__delta2 = */ 7064
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Initialise,
		/* .__delta2 = */ 4472
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IVehiclePtr,
		/* .__delta2 = */ 4656
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Touch,
		/* .__delta2 = */ 4664
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Untouch,
		/* .__delta2 = */ 4680
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetCreationDataForCreate,
		/* .__delta2 = */ 7032
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetPhysicsPriority,
		/* .__delta2 = */ 5080
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetPhysicsPriority,
		/* .__delta2 = */ 5144
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetPhysicsState,
		/* .__delta2 = */ 5264
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetMustangHandling,
		/* .__delta2 = */ 5320
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetSmashStuff,
		/* .__delta2 = */ 6544
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetSmashStuff,
		/* .__delta2 = */ 6552
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetDoesExplode,
		/* .__delta2 = */ 6568
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SoftSave,
		/* .__delta2 = */ 7528
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::ApplySoftSave,
		/* .__delta2 = */ 2848
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::MoveVehicle,
		/* .__delta2 = */ 3112
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::CreateAtSafePositionNearPoint,
		/* .__delta2 = */ 7680
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::UpdateSpoolingPosition,
		/* .__delta2 = */ 7704
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetVehicleType,
		/* .__delta2 = */ 13944
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetResourceRequested,
		/* .__delta2 = */ 5384
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetResourceUnrequested,
		/* .__delta2 = */ 5400
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::OwnedByAMission,
		/* .__delta2 = */ 7296
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::AnimateVehiclePart,
		/* .__delta2 = */ 352
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::step,
		/* .__delta2 = */ 7720
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::initialGameStepIndex,
		/* .__delta2 = */ 13968
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::initialPosition,
		/* .__delta2 = */ 13976
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::positionChangePerGameStep,
		/* .__delta2 = */ 13984
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::position,
		/* .__delta2 = */ 7752
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::orientation,
		/* .__delta2 = */ 7800
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::matrix,
		/* .__delta2 = */ 3344
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::doorAnimStartVehicleSpacePosition,
		/* .__delta2 = */ 3624
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::doorAnimStartWorldSpacePosition,
		/* .__delta2 = */ 7872
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::doorAnimStartVehicleSpaceHeading,
		/* .__delta2 = */ 8040
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::doorAnimStartWorldSpaceHeading,
		/* .__delta2 = */ 8120
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::vehicleSpecificationPtr,
		/* .__delta2 = */ 8256
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::handlingInternalPtr,
		/* .__delta2 = */ 8344
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::width,
		/* .__delta2 = */ 8400
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::height,
		/* .__delta2 = */ 8472
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::length,
		/* .__delta2 = */ 8544
	},
	/* [52] = */ {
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
CFactory<LifeInstance_Vehicle::PossiblyStealable,EFactoryType_LifeInstance_Vehicle,ECageType_LifeSystem_VehicleInstances> LifeInstance_Vehicle::factory_missionInstance_vehicle;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IFelonyRegisteredObject> virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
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

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetUID>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetUID> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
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

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<ISetMatrix>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<ISetMatrix> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -60,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -60,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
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

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetPhysicsObject> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -52,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -52,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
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

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<ILightable>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<ILightable> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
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

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IVehicleStats>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IVehicleStats> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetDamage>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IGetDamage> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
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

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Vehicle::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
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

__vtbl_ptr_type ILifeInstance_Vehicle::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Vehicle::VehicleInstanceActorInterfaces virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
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

__vtbl_ptr_type ILifeInstance_Vehicle::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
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

__vtbl_ptr_type ILifeInstance_Vehicle::ILifeAtom_HasCreationData virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Vehicle virtual table[53] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Vehicle::~ILifeInstance_Vehicle,
		/* .__delta2 = */ 13144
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

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::IHookupCallbackHandler virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -84,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -84,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ -84,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::HookupCallback,
		/* .__delta2 = */ 6912
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -80,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IFelonyRegisteredObject> virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetFelony,
		/* .__delta2 = */ 7328
	},
	/* [3] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetFelony,
		/* .__delta2 = */ 7408
	},
	/* [4] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::HasATail,
		/* .__delta2 = */ 7496
	},
	/* [5] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::AdjustFelony,
		/* .__delta2 = */ 2560
	},
	/* [6] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::AddToFelonyManager,
		/* .__delta2 = */ 7504
	},
	/* [7] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::RemoveFromFelonyManager,
		/* .__delta2 = */ 7512
	},
	/* [8] = */ {
		/* .__delta = */ -76,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetImmune,
		/* .__delta2 = */ 7520
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetUID>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -72,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetUID> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetUID,
		/* .__delta2 = */ 7304
	},
	/* [3] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetUID,
		/* .__delta2 = */ 7312
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<ISetMatrix>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<ISetMatrix> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -60,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -60,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ -60,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetMatrix,
		/* .__delta2 = */ -256
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetPhysicsObject> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -52,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -52,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ -52,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetPhysicsObject,
		/* .__delta2 = */ 6832
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<ILightable>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<ILightable> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetLights,
		/* .__delta2 = */ 6576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IVehicleStats>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IVehicleStats> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IsImmobilised,
		/* .__delta2 = */ 6376
	},
	/* [3] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::GetStealable,
		/* .__delta2 = */ 15640
	},
	/* [4] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::SetStealable,
		/* .__delta2 = */ 15480
	},
	/* [5] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SendVehicleMessage,
		/* .__delta2 = */ 6432
	},
	/* [6] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Explode,
		/* .__delta2 = */ 6488
	},
	/* [7] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetISoftness,
		/* .__delta2 = */ 4688
	},
	/* [8] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetESoftness,
		/* .__delta2 = */ 4752
	},
	/* [9] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetBulletSoftness,
		/* .__delta2 = */ 4816
	},
	/* [10] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetIFragility,
		/* .__delta2 = */ 4880
	},
	/* [11] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetTintValue,
		/* .__delta2 = */ 4944
	},
	/* [12] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetInvincibleTyres,
		/* .__delta2 = */ 5016
	},
	/* [13] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::CreateDamaged,
		/* .__delta2 = */ 6560
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetDamage>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IGetDamage> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetDamage,
		/* .__delta2 = */ 6768
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetPosition,
		/* .__delta2 = */ -96
	},
	/* [4] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetMatrix,
		/* .__delta2 = */ 5768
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
		/* .__pfn = */ &CLifeInstance_Vehicle::GetHeadingVector,
		/* .__delta2 = */ 48
	},
	/* [7] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetSpeed,
		/* .__delta2 = */ 5856
	},
	/* [8] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetVelocity,
		/* .__delta2 = */ 216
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
		/* .__pfn = */ &CLifeInstance_Vehicle::movingObjectWidth,
		/* .__delta2 = */ 5984
	},
	/* [12] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::movingObjectLength,
		/* .__delta2 = */ 6112
	},
	/* [13] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::movingObjectHeight,
		/* .__delta2 = */ 6240
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::VehicleInstanceActorInterfaces virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetPosition,
		/* .__delta2 = */ -96
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::ISaveCreationData virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetCreationDataSizeAndAlignment,
		/* .__delta2 = */ 5408
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SaveCreationData,
		/* .__delta2 = */ 5496
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable::ILifeAtom_HasCreationData virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LifeInstance_Vehicle::PossiblyStealable virtual table[53] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable,
		/* .__delta2 = */ 14800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Create,
		/* .__delta2 = */ 5552
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Delete,
		/* .__delta2 = */ 5632
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IsCoreCreatePossible,
		/* .__delta2 = */ 664
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::CoreCreate,
		/* .__delta2 = */ 15272
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LifeInstance_Vehicle::PossiblyStealable::CoreDelete,
		/* .__delta2 = */ 15376
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetUnowned,
		/* .__delta2 = */ 7072
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IsOwned,
		/* .__delta2 = */ 7160
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetOwnerLifeEventID,
		/* .__delta2 = */ 13960
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetOwnerLifeEventID,
		/* .__delta2 = */ 13952
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IsWorldObjectCreated,
		/* .__delta2 = */ 7664
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IsCreated,
		/* .__delta2 = */ 7056
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetSpoolHandler,
		/* .__delta2 = */ 7064
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Initialise,
		/* .__delta2 = */ 4472
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::IVehiclePtr,
		/* .__delta2 = */ 4656
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Touch,
		/* .__delta2 = */ 4664
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::Untouch,
		/* .__delta2 = */ 4680
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetCreationDataForCreate,
		/* .__delta2 = */ 7032
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetPhysicsPriority,
		/* .__delta2 = */ 5080
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetPhysicsPriority,
		/* .__delta2 = */ 5144
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetPhysicsState,
		/* .__delta2 = */ 5264
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetMustangHandling,
		/* .__delta2 = */ 5320
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetSmashStuff,
		/* .__delta2 = */ 6544
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetSmashStuff,
		/* .__delta2 = */ 6552
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetDoesExplode,
		/* .__delta2 = */ 6568
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SoftSave,
		/* .__delta2 = */ 7528
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::ApplySoftSave,
		/* .__delta2 = */ 2848
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::MoveVehicle,
		/* .__delta2 = */ 3112
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::CreateAtSafePositionNearPoint,
		/* .__delta2 = */ 7680
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::UpdateSpoolingPosition,
		/* .__delta2 = */ 7704
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::GetVehicleType,
		/* .__delta2 = */ 13944
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetResourceRequested,
		/* .__delta2 = */ 5384
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::SetResourceUnrequested,
		/* .__delta2 = */ 5400
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::OwnedByAMission,
		/* .__delta2 = */ 7296
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::AnimateVehiclePart,
		/* .__delta2 = */ 352
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::step,
		/* .__delta2 = */ 7720
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::initialGameStepIndex,
		/* .__delta2 = */ 13968
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::initialPosition,
		/* .__delta2 = */ 13976
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::positionChangePerGameStep,
		/* .__delta2 = */ 13984
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::position,
		/* .__delta2 = */ 7752
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::orientation,
		/* .__delta2 = */ 7800
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::matrix,
		/* .__delta2 = */ 3344
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::doorAnimStartVehicleSpacePosition,
		/* .__delta2 = */ 3624
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::doorAnimStartWorldSpacePosition,
		/* .__delta2 = */ 7872
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::doorAnimStartVehicleSpaceHeading,
		/* .__delta2 = */ 8040
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::doorAnimStartWorldSpaceHeading,
		/* .__delta2 = */ 8120
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::vehicleSpecificationPtr,
		/* .__delta2 = */ 8256
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::handlingInternalPtr,
		/* .__delta2 = */ 8344
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::width,
		/* .__delta2 = */ 8400
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::height,
		/* .__delta2 = */ 8472
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Vehicle::length,
		/* .__delta2 = */ 8544
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IFelonyRegisteredObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -68,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IFelonyRegisteredObject> virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -64,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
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

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetUID>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -60,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -60,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetUID> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -56,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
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

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<ISetMatrix>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -52,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -52,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<ISetMatrix> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -48,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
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

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetPhysicsObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -44,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetPhysicsObject> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -40,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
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

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<ILightable>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -36,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<ILightable> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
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

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IVehicleStats>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -28,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IVehicleStats> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetDamage>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IGetDamage> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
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

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type VehicleInstanceActorInterfaces::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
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

__vtbl_ptr_type VehicleInstanceActorInterfaces::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type VehicleInstanceActorInterfaces virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces,
		/* .__delta2 = */ 14040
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

void CLifeInstance_Vehicle::State::SaveState(CAutoPtr<CLifeInstance_Vehicle,int> pMIVehicle) {}

void CLifeInstance_Vehicle::State::SetState(CAutoPtr<CLifeInstance_Vehicle,int> pMIVehicle) {}

void CLifeInstance_Vehicle::~CLifeInstance_Vehicle(int __in_chrg) {}

CLifeInstance_Vehicle* CLifeInstance_Vehicle::CLifeInstance_Vehicle() {
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	long int dummy;
}

void CLifeInstance_Vehicle::SetMatrix(MAm4 &m4Matrix) {
	PHobject *pObj;
	MAv3 v3NewPos;
	MAq qNewOri;
	MAm4 *this;
	MAv3 *this;
	MAq *this;
	MAm4 &m;
}

MAv4 CLifeInstance_Vehicle::GetPosition() {
	SDependentObjectReference r;
	CDependencyList *this;
}

MAv4 CLifeInstance_Vehicle::GetHeadingVector() {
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

MAv4 CLifeInstance_Vehicle::GetVelocity() {
	SDependentObjectReference r;
	CDependencyList *this;
	uint128_t t2;
	uint128_t t1;
}

void CLifeInstance_Vehicle::AnimateVehiclePart(ePartSubType part, MAreal time, MAreal start, MAreal end) {
	sOpenCarDoorInstruction animate;
	ePartSubType ipid;
	MAreal itime;
	MAreal istart;
	MAreal iend;
}

bool CLifeInstance_Vehicle::IsCoreCreatePossible() {}

void CLifeInstance_Vehicle::CoreCreate() {
	CAutoPtr<IVehicle,int> truck;
	CLifeInstance_Vehicle *pToCopy;
	CLifeInstance_Vehicle *from;
	CLifeInstance_Vehicle *p;
	CLifeInstance_Vehicle *pToCopy;
	CLifeInstance_Vehicle *from;
	CLifeInstance_Vehicle *p;
	CLifeInstance_Vehicle *from;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
	CLifeInstance_Vehicle *pToCopy;
	CLifeInstance_Vehicle *from;
	CLifeInstance_Vehicle *p;
	CLifeInstance_Vehicle *from;
}

void CLifeInstance_Vehicle::CoreDelete() {
	CAutoPtr<ICreateVehicle,int> piCreate;
	CLifeInstance_Vehicle *pToCopy;
	CLifeInstance_Vehicle *from;
	CLifeInstance_Vehicle *p;
	CLifeInstance_Vehicle *from;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
	SSizeAndAlignment size;
	CLifeInstance_Vehicle *pToCopy;
	CLifeInstance_Vehicle *from;
	CLifeInstance_Vehicle *p;
	CLifeInstance_Vehicle *from;
	ICreateVehicle *result;
	CAutoPtr<const IVehicle,int> piToDelete1;
	IVehicle *p;
	IVehicle *from;
}

CAutoPtr<IVehicle,int> CLifeInstance_Vehicle::CreateVehicle() {
	CAutoPtr<IVehicle,int> piVehicle;
	CAutoPtr<ICreateVehicle,int> piCreate;
	ICreateVehicle *result;
	SDependentObjectReference r;
	CDependencyList *this;
	SDependentObjectReference r;
	CDependencyList *this;
	MAv3 v3Velocity;
	SDependentObjectReference r;
	CDependencyList *this;
	uint128_t t2;
	uint128_t t1;
	MAv3 *this;
	sSimpleInstruction<eMsgSetVehicleDoesntBlowUpWhenShotUp> msg;
	cMaskedSnapshot snap;
	MAreal x;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
}

void CLifeInstance_Vehicle::AdjustFelony(float fAmount, AIFelonySystemPatrolCarTypeEnum eFelonyType) {}

void CLifeInstance_Vehicle::ApplySoftSave(SSoftSave &softSave) {
	cMaskedSnapshot snap;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 &m;
	CLifeInstance_Vehicle *pToCopy;
	CLifeInstance_Vehicle *from;
	CLifeInstance_Vehicle *p;
	CLifeInstance_Vehicle *from;
}

void CLifeInstance_Vehicle::MoveVehicle(MAv4ref position) {
	PHobject *pObj;
	MAm4 matrix;
	MAq rot;
	MAv3 pos;
	MAv3 rv;
	MAq *this;
	MAv3 *this;
	uint128_t t1;
	uint128_t t2;
}

MAm4 CLifeInstance_Vehicle::matrix(unsigned int gameStepIndex) {
	MAv4 thePosition;
	MAq theOrientation;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAm4 result;
}

MAv4 CLifeInstance_Vehicle::doorAnimStartVehicleSpacePosition(EVehicleDoor vehicleDoor) {
	MAm4 vehicleMatrix;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

bool CLifeInstance_Vehicle::IsTrailer() {}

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

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAq MAq::construct(MAm4 &m) {
	MAq result;
	MAreal trace;
	MAreal s;
	MAq dummy;
	MAreal m_00;
	MAreal m_11;
	MAreal m_22;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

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

void ILifeInstance_Vehicle::~ILifeInstance_Vehicle(int __in_chrg) {
	ISpoolableMissionObject *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

ILifeInstance_Vehicle* ILifeInstance_Vehicle::ILifeInstance_Vehicle() {
	ISpoolableMissionObject *this;
	IInterface *this;
}

int CLifeInstance_Vehicle::GetVehicleType() {}

void CLifeInstance_Vehicle::SetOwnerLifeEventID(int eID) {}

int CLifeInstance_Vehicle::GetOwnerLifeEventID() {}

unsigned int CLifeInstance_Vehicle::initialGameStepIndex() {}

MAv4& CLifeInstance_Vehicle::initialPosition() {}

MAv4& CLifeInstance_Vehicle::positionChangePerGameStep() {}

State* CLifeInstance_Vehicle::State::State() {
	MAm4 *this;
}

CAutoPtr<ILifeInstance,int> CLifeInstance_Vehicle::Initialise(CAutoPtr<ILifeEventCreationData,int> piData, CBinaryStream &bs) {}

CAutoPtr<ILifeInstance_Vehicle,int> CLifeInstance_Vehicle::Initialise(MAm4ref initialMatrix, uint32 vehicleType, unsigned int initialGameStepIndex, MAv4 &initialPosition, MAv4 &positionChangePerGameStep, MAq &orientation, MAreal initialSpeed, MAv2ref spoolPosition) {
	MAv4 v4;
	MAm4 *this;
	MAm4 *this;
	CLifeInstance_Vehicle *pToCopy;
	CLifeInstance_Vehicle *from;
	CLifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *from;
}

CAutoPtr<IVehicle,int> CLifeInstance_Vehicle::IVehiclePtr() {}

void CLifeInstance_Vehicle::Touch() {}

void CLifeInstance_Vehicle::Untouch() {}

void CLifeInstance_Vehicle::SetISoftness(float fISoftness) {
	IVehicleInstanceSettings *this;
	float isoft;
}

void CLifeInstance_Vehicle::SetESoftness(float fESoftness) {
	IVehicleInstanceSettings *this;
	float isoft;
}

void CLifeInstance_Vehicle::SetBulletSoftness(float fBulletSoftness) {}

void CLifeInstance_Vehicle::SetIFragility(float fIFragility) {
	IVehicleInstanceSettings *this;
	float ifrag;
}

void CLifeInstance_Vehicle::SetTintValue(int iTintValue) {}

void CLifeInstance_Vehicle::SetInvincibleTyres(bool bInvincibleTyres) {}

eVehicleControl CLifeInstance_Vehicle::GetPhysicsPriority() {}

void CLifeInstance_Vehicle::SetPhysicsPriority(eVehicleControl eControl) {}

void CLifeInstance_Vehicle::SetPhysicsState(eVehicleMainPhysicsState physicsState) {}

void CLifeInstance_Vehicle::SetMustangHandling(bool bOn) {}

void CLifeInstance_Vehicle::SetResourceRequested() {}

void CLifeInstance_Vehicle::SetResourceUnrequested() {}

SSizeAndAlignment CLifeInstance_Vehicle::GetCreationDataSizeAndAlignment(uint32 flags) {
	SSizeAndAlignment *this;
}

void CLifeInstance_Vehicle::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {}

bool CLifeInstance_Vehicle::Create() {
	CLifeInstance_Vehicle *pToCopy;
	CLifeInstance_Vehicle *from;
	CLifeInstance_Vehicle *p;
	ISpoolableMissionObject *from;
	CLifeInstance_Vehicle *pToCopy;
	CLifeInstance_Vehicle *from;
	CLifeInstance_Vehicle *p;
}

void CLifeInstance_Vehicle::Delete() {}

MAm4 CLifeInstance_Vehicle::GetMatrix() {}

MAreal CLifeInstance_Vehicle::GetSpeed() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CLifeInstance_Vehicle::movingObjectWidth() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CLifeInstance_Vehicle::movingObjectLength() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CLifeInstance_Vehicle::movingObjectHeight() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CLifeInstance_Vehicle::GetBoundingRadius() {
	SDependentObjectReference r;
	CDependencyList *this;
}

bool CLifeInstance_Vehicle::IsImmobilised() {}

void CLifeInstance_Vehicle::SendVehicleMessage(IVehicleMessage &msg) {}

void CLifeInstance_Vehicle::Explode() {}

bool CLifeInstance_Vehicle::GetSmashStuff() {}

void CLifeInstance_Vehicle::SetSmashStuff(bool bSmashStuff) {}

void CLifeInstance_Vehicle::CreateDamaged(bool damaged) {}

void CLifeInstance_Vehicle::SetDoesExplode(bool bExplodes) {}

void CLifeInstance_Vehicle::SetNeverLosen() {}

void CLifeInstance_Vehicle::SetNeverDetach() {}

void CLifeInstance_Vehicle::SetLights(bool bLights) {}

float CLifeInstance_Vehicle::GetDamage() {}

PHbaseObj* CLifeInstance_Vehicle::GetPhysicsObject() {}

void CLifeInstance_Vehicle::HookupCallback(CAutoPtr<IVehicle,int> pVehicle) {
	CAutoPtr<ILifeInstance_Vehicle,int> missionveh;
}

void CLifeInstance_Vehicle::SetCreationDataForCreate(void *pData, uint32 iSize) {}

bool CLifeInstance_Vehicle::IsCreated() {}

CSpoolableMissionObject* CLifeInstance_Vehicle::GetSpoolHandler() {}

void CLifeInstance_Vehicle::SetUnowned() {
	CLifeInstance_Vehicle *pToCopy;
	CLifeInstance_Vehicle *from;
	CLifeInstance_Vehicle *p;
	ISpoolableMissionObject *from;
}

bool CLifeInstance_Vehicle::IsOwned() {
	bool bReturn;
	CAutoPtr<IVehicle,int> pPlayerVehicle;
}

bool CLifeInstance_Vehicle::OwnedByAMission() {}

uint64 CLifeInstance_Vehicle::GetUID() {}

void CLifeInstance_Vehicle::SetUID(uint64 uid) {}

void CLifeInstance_Vehicle::CoreInitialise(CAutoPtr<ILifeEventCreationData,int> piData, tVehicleModelUID tVehicleModelUID) {}

float CLifeInstance_Vehicle::GetFelony(AIFelonySystemPatrolCarTypeEnum eFelonyType) {}

void CLifeInstance_Vehicle::SetFelony(float fFelony, AIFelonySystemPatrolCarTypeEnum eFelonyType) {}

bool CLifeInstance_Vehicle::HasATail(AIFelonySystemPatrolCarTypeEnum ePatrolCarType) {}

void CLifeInstance_Vehicle::AddToFelonyManager() {}

void CLifeInstance_Vehicle::RemoveFromFelonyManager() {}

void CLifeInstance_Vehicle::SetImmune(bool isImmune, AIFelonySystemPatrolCarTypeEnum eFelonyType) {}

void CLifeInstance_Vehicle::SoftSave(SSoftSave &softSave) {
	SSizeAndAlignment size;
	CLifeInstance_Vehicle *pToCopy;
	CLifeInstance_Vehicle *from;
	CLifeInstance_Vehicle *p;
	CLifeInstance_Vehicle *from;
}

bool CLifeInstance_Vehicle::IsWorldObjectCreated() {}

bool CLifeInstance_Vehicle::CreateAtSafePositionNearPoint(MAv4 point, float direction) {}

void CLifeInstance_Vehicle::UpdateSpoolingPosition(MAv2ref spoolingPosition) {}

void CLifeInstance_Vehicle::step(unsigned int initialGameStepIndex, MAv4 &initialPosition, MAv4 &positionChangePerGameStep, MAq &orientation) {}

MAv4 CLifeInstance_Vehicle::position(unsigned int gameStepIndex) {}

MAq CLifeInstance_Vehicle::orientation() {}

MAv4 CLifeInstance_Vehicle::doorAnimStartWorldSpacePosition(unsigned int gameStepIndex, EVehicleDoor vehicleDoor) {
	MAm4 theMatrix;
}

float CLifeInstance_Vehicle::doorAnimStartVehicleSpaceHeading(EVehicleDoor vehicleDoor) {
	CAutoPtr<const IVehicleSpecification,int> thisVehicleSpecificationPtr;
}

float CLifeInstance_Vehicle::doorAnimStartWorldSpaceHeading(unsigned int gameStepIndex, EVehicleDoor vehicleDoor) {
	MAq theOrientation;
}

CAutoPtr<const IVehicleSpecification,int> CLifeInstance_Vehicle::vehicleSpecificationPtr() {}

CAutoPtr<const IHandlingInternal,int> CLifeInstance_Vehicle::handlingInternalPtr() {}

float CLifeInstance_Vehicle::width() {}

float CLifeInstance_Vehicle::height() {}

float CLifeInstance_Vehicle::length() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<LifeInstance_Vehicle::PossiblyStealable, ILifeInstance, 34>::Create() {}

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

void VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces(int __in_chrg) {
	QueryGameInterface<IGetPosition> *this;
	IGetPosition *this;
	IInterface *this;
}

VehicleInstanceActorInterfaces* VehicleInstanceActorInterfaces::VehicleInstanceActorInterfaces() {
	QueryGameInterface<IGetPosition> *this;
	IGetPosition *this;
	IInterface *this;
}

PossiblyStealable* LifeInstance_Vehicle::PossiblyStealable::PossiblyStealable() {}

void LifeInstance_Vehicle::PossiblyStealable::~PossiblyStealable(int __in_chrg) {
	CLifeInstance_Vehicle *this;
}

void LifeInstance_Vehicle::PossiblyStealable::CoreCreate() {
	PossiblyStealable *pToCopy;
	PossiblyStealable *from;
	PossiblyStealable *p;
	ILifeInstance_Vehicle *from;
}

void LifeInstance_Vehicle::PossiblyStealable::CoreDelete() {
	CLifeInstance_Vehicle *this;
}

void LifeInstance_Vehicle::PossiblyStealable::SetStealable(bool bStealable) {
	CLifeInstance_Vehicle *this;
	PossiblyStealable *pToCopy;
	PossiblyStealable *from;
	PossiblyStealable *p;
	ILifeInstance_Vehicle *from;
}

bool LifeInstance_Vehicle::PossiblyStealable::GetStealable() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Vehicle.cppcRaaaa() {}
