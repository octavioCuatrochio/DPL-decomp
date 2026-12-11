// STATUS: NOT STARTED

#include "AIFelonySystemPatrolData.h"

struct SHamsterObject_InCage<CVirtualVehicle,hamster::EFactoryType,EFactoryType_FelonyVirtualVehicle,CVirtualVehicle,ECageType_FelonyVirtualVehicle> {
	SHamsterObject_InCage<CVirtualVehicle,hamster::EFactoryType,EFactoryType_FelonyVirtualVehicle,CVirtualVehicle,ECageType_FelonyVirtualVehicle>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CVirtualVehicle,hamster::EFactoryType,EFactoryType_FelonyVirtualVehicle,CVirtualVehicle>,hamster::SHamsterObject_InCage<CVirtualVehicle,hamster::EFactoryType,EFactoryType_FelonyVirtualVehicle,CVirtualVehicle,ECageType_FelonyVirtualVehicle> > : SHamsterObject_InCage<CVirtualVehicle,hamster::EFactoryType,EFactoryType_FelonyVirtualVehicle,CVirtualVehicle,ECageType_FelonyVirtualVehicle> {
};

struct CHamsterObject<CVirtualVehicle,hamster::EFactoryType,EFactoryType_FelonyVirtualVehicle,CVirtualVehicle,ECageType_FelonyVirtualVehicle> : iif_c<false,hamster::SHamsterObject_OnHeap<CVirtualVehicle,hamster::EFactoryType,EFactoryType_FelonyVirtualVehicle,CVirtualVehicle>,hamster::SHamsterObject_InCage<CVirtualVehicle,hamster::EFactoryType,EFactoryType_FelonyVirtualVehicle,CVirtualVehicle,ECageType_FelonyVirtualVehicle> > {
};

struct CFactory<CVirtualVehicle,EFactoryType_FelonyVirtualVehicle,ECageType_FelonyVirtualVehicle> : CHamsterObject<CVirtualVehicle,hamster::EFactoryType,EFactoryType_FelonyVirtualVehicle,CVirtualVehicle,ECageType_FelonyVirtualVehicle> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type AIFelonySystemPatrolDataClass virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemPatrolDataClass::~AIFelonySystemPatrolDataClass,
		/* .__delta2 = */ 21416
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemPatrolDataClass::Notify,
		/* .__delta2 = */ -17272
	},
	/* [3] = */ {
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
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CFactory<CVirtualVehicle,EFactoryType_FelonyVirtualVehicle,ECageType_FelonyVirtualVehicle> factoryFelonyVirtualVehicle;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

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

__vtbl_ptr_type CVirtualVehicle virtual table[27] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::~CVirtualVehicle,
		/* .__delta2 = */ 23728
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
		/* .__pfn = */ &CVirtualVehicle::GetPosition,
		/* .__delta2 = */ 24128
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetMatrix,
		/* .__delta2 = */ 24040
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetHeading,
		/* .__delta2 = */ 23776
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetHeadingVector,
		/* .__delta2 = */ 23784
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetSpeed,
		/* .__delta2 = */ 23904
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetVelocity,
		/* .__delta2 = */ 23952
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetTopSpeed,
		/* .__delta2 = */ 23960
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetBoundingRadius,
		/* .__delta2 = */ 23976
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::movingObjectWidth,
		/* .__delta2 = */ 23992
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::movingObjectLength,
		/* .__delta2 = */ 24008
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::movingObjectHeight,
		/* .__delta2 = */ 24024
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetPosition,
		/* .__delta2 = */ 24136
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetVelocity,
		/* .__delta2 = */ 24152
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetHeading,
		/* .__delta2 = */ 24168
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetIsSafeToDevirtualise,
		/* .__delta2 = */ 24176
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetIsSafeToDevirtualise,
		/* .__delta2 = */ 24184
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetIsSafeToDevirtualise2,
		/* .__delta2 = */ 24192
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetIsSafeToDevirtualise2,
		/* .__delta2 = */ 24200
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetIsSafeToDevirtualise3,
		/* .__delta2 = */ 24208
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetIsSafeToDevirtualise3,
		/* .__delta2 = */ 24216
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetIsSafeToDevirtualise4,
		/* .__delta2 = */ 24224
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetIsSafeToDevirtualise4,
		/* .__delta2 = */ 24232
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetDamageBufferPtr,
		/* .__delta2 = */ 24240
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

AIFelonySystemPatrolDataClass* AIFelonySystemPatrolDataClass::AIFelonySystemPatrolDataClass() {
	ICharacterObserver *this;
	IInterface *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
}

AIFelonySystemPatrolDataClass* AIFelonySystemPatrolDataClass::AIFelonySystemPatrolDataClass(ECharacterRoles inChaseCarCharacterRole, MAreal inChaseCarPatrolDensity, uint8 inChaseCarMaxChasers, MAreal inChaseCarArmourLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	ICharacterObserver *this;
	IInterface *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	AIFelonySystemPatrolDataClass *this;
	MAreal inChaseCarPatrolDensity;
	AIFelonySystemPatrolDataClass *this;
	AIFelonySystemPatrolDataClass *this;
	uint8 inChaseCarMaxChasers;
}

ECharacterType AIFelonySystemPatrolDataClass::GetRandomChaseCarCharacterType(bool inIsSecondaryVehicleType) {
	uint32 random;
	fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

int32 AIFelonySystemPatrolDataClass::GetRandomChaseCarVehicleTint() {
	uint32 random;
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

tVehicleModelUID AIFelonySystemPatrolDataClass::GetRandomChaseCarVehicleType(bool inUseSecondaryVehicleType) {
	uint32 random;
	fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	uint32 random;
	fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

EWeapons AIFelonySystemPatrolDataClass::GetRandomChaseCarWeaponType() {
	uint32 random;
	fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<AIFelonySystemPatrolVehicleClass,int> AIFelonySystemPatrolDataClass::GetNearestAvailablePatrolVehicle(MAv4ref inPosition, bool &outIsPassengerSeat) {
	MAreal nearestAvailablePatrolVehicleDistanceSquared;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> nearestAvailablePatrolVehicle;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	MAreal result;
	MAreal result;
}

bool AIFelonySystemPatrolDataClass::DeleteChaseHelicopter(uint32 inChaseHelicopterIndex) {
	AIFelonySystemPatrolDataClass *this;
	uint32 inChaseHelicopterIndex;
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<AIFelonySystemPatrolVehicleClass,int> AIFelonySystemPatrolDataClass::GetPatrolVehicle(CAutoPtr<IVehicle,int> inVehicle) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<AIFelonySystemPatrolVehicleClass,int> AIFelonySystemPatrolDataClass::GetFullFatPatrolVehicle(uint32 inPatrolVehicleIndex) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<AIFelonySystemPatrolCharacterClass,int> AIFelonySystemPatrolDataClass::GetPatrolCharacter(uint32 inPatrolCharacterIndex) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<AIFelonySystemPatrolCharacterClass,int> AIFelonySystemPatrolDataClass::GetPatrolCharacter(CAutoPtr<CCharacter,int> inCharacter) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

uint32 AIFelonySystemPatrolDataClass::GetNumPatrolCharactersInVolume(MAv4ref inPosition, MAreal inRadius, CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *outPatrolCharacterList, uint8 patrolCharacterListSize) {
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *currentPatrolCharacterAutoPtrPointer;
	uint8 numCharactersInVolume;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	MAreal result;
}

uint32 AIFelonySystemPatrolDataClass::GetNumPatrolVehiclesInVolume(MAv4ref inPosition, MAreal inRadius, CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *outPatrolVehicleList, uint8 patrolVehicleListSize) {
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *currentPatrolVehicleAutoPtrPointer;
	uint8 numVehiclesInVolume;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	MAv4 patrolVehiclePosition;
	MAreal result;
}

CAutoPtr<IVehicle,int> AIFelonySystemPatrolDataClass::CreateChaseVehicle(MAv4ref inPosition, MAreal inHeading, MAv4ref inVelocity, bool inSnapToTerrain, bool inUseSecondaryVehicleType) {
	tVehicleModelUID vehicleType;
	CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr;
	CAutoPtr<ICreateVehicle,int> piVehicleManager;
	CAutoPtr<IVehicle,int> piChaseVehicle;
	ICreateVehicle *result;
	uint128_t t1;
	uint128_t t2;
	MAv3 mav3Velocity;
	IVehicleInstanceSettings *this;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
}

void AIFelonySystemPatrolDataClass::DeleteChaseVehicle(CAutoPtr<IVehicle,int> &piChaseVehicle) {
	CAutoPtr<ICreateVehicle,int> piCreateVehicle;
	CAutoPtr<IVehicle,int> &rcpToCopy;
	CAutoPtr<IVehicle,int> &from;
	CAutoPtr<IVehicle,int> &rPointer;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
	CAutoPtr<IVehicle,int> &rcpToCopy;
	CAutoPtr<IVehicle,int> &from;
	ICreateVehicle *result;
	CAutoPtr<IVehicle,int> &piToDelete2;
	CAutoPtr<const IVehicle,int> piToDelete1;
	CAutoPtr<IVehicle,int> &rcpToCopy;
	CAutoPtr<IVehicle,int> &from;
	IVehicle *p;
	IVehicle *from;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
}

CAutoPtr<IVirtualVehicle,int> AIFelonySystemPatrolDataClass::CreateChaseVirtualVehicle(MAv4 &inVirtualVehiclePosition, MAv4 &inVirtualVehicleVelocity, MAreal inVirtualVehicleHeading) {
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	creator_function_return_type p;
	fixed_node<hamster::CAutoPtr<IVirtualVehicle,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<IVirtualVehicle,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<IVirtualVehicle,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

CAutoPtr<AIHelicopterClass,int> AIFelonySystemPatrolDataClass::CreateChaseHelicopter(MAv4 &inHelicopterPosition, MAv4 &inHelicopterVelocity, MAreal inHelicopterHeading) {
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	creator_function_return_type p;
	fixed_node<hamster::CAutoPtr<AIHelicopterClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AIHelicopterClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<AIHelicopterClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

CAutoPtr<ICharacter,int> AIFelonySystemPatrolDataClass::CreateChaseCharacter(MAv4 &inPosition, MAreal inHeading) {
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
	MAv4 *this;
}

CAutoPtr<ICharacter,int> AIFelonySystemPatrolDataClass::CreateChaseCharacter(CAutoPtr<IVehicle,int> piChaseVehicle, bool inIsPassenger, bool inIsSecondaryVehicleType) {
	MAv4 v4;
	EVehicleDoor eSeatingDoor;
	eAnimState eState;
	AIFelonySystemPatrolDataClass *pToCopy;
	AIFelonySystemPatrolDataClass *from;
	AIFelonySystemPatrolDataClass *p;
	ICharacterObserver *from;
}

void AIFelonySystemPatrolDataClass::DeleteChaseCharacter(CAutoPtr<CCharacter,int> &piChaseCharacter) {
	CAutoPtr<CCharacter,int> &rPointer;
	CAutoPtr<CCharacter,int> &rPointer;
	CAutoPtr<CCharacter,int> &piToDelete2;
	CAutoPtr<const ICharacter,int> piToDelete1;
	CAutoPtr<CCharacter,int> &rcpToCopy;
	CAutoPtr<CCharacter,int> &from;
	CCharacter *p;
	ICharacter *from;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
}

CAutoPtr<AIChasePursuerClass,int> AIFelonySystemPatrolDataClass::CreateChaseCharacterPursuer(CAutoPtr<CCharacter,int> pCharacter) {
	creator_function_return_type p;
	AIFelonySystemChaseCarTypeEnum inChaseCarType;
}

CAutoPtr<AIChasePursuerClass,int> AIFelonySystemPatrolDataClass::CreateChaseVirtualVehiclePursuer(CAutoPtr<IVirtualVehicle,int> piChaseVirtualVehicle) {
	creator_function_return_type p;
	AIFelonySystemChaseCarTypeEnum inChaseCarType;
}

CAutoPtr<AIChasePursuerClass,int> AIFelonySystemPatrolDataClass::CreateChaseHelicopterPursuer(CAutoPtr<AIHelicopterClass,int> pChaseHelicopter) {
	creator_function_return_type p;
	AIFelonySystemChaseCarTypeEnum inChaseCarType;
}

CAutoPtr<AIFelonySystemPatrolCharacterClass,int> AIFelonySystemPatrolDataClass::CreatePatrolCharacter(CAutoPtr<AIChasePursuerClass,int> piChasePursuer) {
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	creator_function_return_type p;
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void AIFelonySystemPatrolDataClass::DeletePatrolCharacter(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &inPatrolCharacter) {
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &lhs;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &lhs;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &r;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
}

CAutoPtr<AIFelonySystemPatrolVehicleClass,int> AIFelonySystemPatrolDataClass::CreatePatrolVehicle(CAutoPtr<IVehicle,int> piChaseVehicle) {
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	creator_function_return_type p;
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void AIFelonySystemPatrolDataClass::DeletePatrolVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> &piPatrolVehicle) {
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> &r;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
}

CAutoPtr<AIFelonySystemPatrolCharacterClass,int> AIFelonySystemPatrolDataClass::CreatePatrolCharacterOnFoot(MAv4 &inPosition, MAreal inHeading) {
	CAutoPtr<CCharacter,int> piChaseCharacter;
	CAutoPtr<AIChasePursuerClass,int> piChasePursuer;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> piPatrolCharacter;
	AIFelonySystemPatrolDataClass *this;
	SHamsterDelete d;
}

CAutoPtr<AIFelonySystemPatrolCharacterClass,int> AIFelonySystemPatrolDataClass::CreatePatrolCharacterInCar(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> inPatrolVehicle, bool inIsPassenger, bool inIsSecondaryVehicleType) {
	CAutoPtr<CCharacter,int> piChaseCharacter;
	CAutoPtr<AIChasePursuerClass,int> piChasePursuer;
	bool regSuccess;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> piPatrolCharacter;
	AIFelonySystemPatrolDataClass *this;
	SHamsterDelete d;
}

CAutoPtr<AIFelonySystemPatrolVehicleClass,int> AIFelonySystemPatrolDataClass::CreatePatrolVehicleUnit(MAv4 &inPosition, MAreal inHeading, bool inSnapToTerrain, bool inUseSecondaryVehicleType) {
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> piPatrolVehicle;
	AIFelonySystemPatrolDataClass *this;
	bool inSnapToTerrain;
	bool inUseSecondaryVehicleType;
	CAutoPtr<IVehicle,int> piChaseVehicle;
	uint128_t t2;
	uint128_t t1;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> piPatrolVehicle;
	bool inIsSecondaryVehicleType;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<IVehicle,int> piVehicle;
}

CAutoPtr<AIFelonySystemPatrolVehicleClass,int> AIFelonySystemPatrolDataClass::CreatePatrolHelicopterUnit(MAv4 &inPosition, MAreal inHeading) {
	MAv4 vel;
	CAutoPtr<AIHelicopterClass,int> pHelicopter;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIChasePursuerClass,int> pPursuer;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> pPilotPatrolCharacter;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> pHelicopterPatrolVehicle;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	AIFelonySystemPatrolDataClass *this;
	SHamsterDelete d;
	AIFelonySystemPatrolDataClass *this;
	SHamsterDelete d;
}

void AIFelonySystemPatrolDataClass::DeletePatrolCharacterOnFoot(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &inPatrolCharacter) {
	CAutoPtr<AIChasePursuerClass,int> piChasePursuer;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<CCharacter,int> piChaseCharacter;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	AIFelonySystemPatrolDataClass *this;
	SHamsterDelete d;
	CAutoPtr<AIHelicopterClass,int> pHelicopter;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	AIFelonySystemPatrolDataClass *this;
	SHamsterDelete d;
	AIFelonySystemPatrolDataClass *this;
	SHamsterDelete d;
	CAutoPtr<IVirtualVehicle,int> piVirtualVehicle;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	AIFelonySystemPatrolDataClass *this;
	SHamsterDelete d;
	AIFelonySystemPatrolDataClass *this;
	SHamsterDelete d;
}

void AIFelonySystemPatrolDataClass::CompleteDeletePatrolVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> &piPatrolVehicle) {
	CAutoPtr<IVehicle,int> piVehicle;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> piPatrolCharacterDriving;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> piPatrolCharacterPassenger;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<IVehicle,int> *this;
}

void AIFelonySystemPatrolDataClass::DeleteAllPatrolHelicopters() {
	CAutoPtr<AIHelicopterClass,int> piCurrentChaseHelicopter;
	AIFelonySystemPatrolDataClass *this;
	uint32 inChaseHelicopterIndex;
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	AIFelonySystemPatrolDataClass *this;
	SHamsterDelete d;
	AIFelonySystemPatrolDataClass *this;
	uint32 inChaseHelicopterIndex;
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

void AIFelonySystemPatrolDataClass::DeleteAllPatrolVehicles() {
	uint32 currentPatrolVehicleIndexToDelete;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> piCurrentPatrolVehicle;
	AIFelonySystemPatrolDataClass *this;
	uint32 inPatrolVehicleIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	AIFelonySystemPatrolDataClass *this;
	uint32 inPatrolVehicleIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

void AIFelonySystemPatrolDataClass::DeleteDistantPatrolCharacters() {
	uint32 currentPatrolCharacterIndex;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> piCurrentPatrolCharacter;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	MAv4 mav4PatrolCharacterPosition;
	MAv2 mav2PatrolCharacterPosition;
	MAreal result;
	MAreal result;
}

void AIFelonySystemPatrolDataClass::DeleteTimedOutDeadCharacters() {
	uint32 currentPatrolCharacterIndex;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> piCurrentPatrolCharacter;
}

bool AIFelonySystemPatrolDataClass::SwitchPatrolCharacterToFullCharacter(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> inPatrolCharacter) {
	CAutoPtr<IVirtualVehicle,int> piVirtualVehicle;
	CAutoPtr<ICharacter,int> piChaseCharacter;
	uint8 failureCount;
	AIFelonySystemPatrolDataClass *this;
	SHamsterDelete d;
}

bool AIFelonySystemPatrolDataClass::SwitchPatrolCharacterToVirtualCharacter(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> inPatrolCharacter) {
	CAutoPtr<IVirtualVehicle,int> piVirtualVehicle;
	SSizeAndAlignment size;
	CAutoPtr<CCharacter,int> piCharacter;
}

void AIFelonySystemPatrolDataClass::DeleteDistantPatrolVehicles() {
	uint32 currentPatrolVehicleIndex;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> piCurrentPatrolVehicle;
	AIFelonySystemPatrolDataClass *this;
	uint32 inPatrolVehicleIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	MAv4 mav4PatrolVehiclePosition;
	MAv2 mav2PatrolVehiclePosition;
	MAreal result;
	MAreal result;
	bool isHelicopter;
	bool isDestroyedHelicopter;
	IVehicleInstanceSettings *this;
	IVehicleInstanceSettings *this;
	AIFelonySystemPatrolDataClass *this;
	uint32 inPatrolVehicleIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<IVehicle,int> AIFelonySystemPatrolDataClass::SwitchPatrolVehicleToFullVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> inPatrolVehicle) {
	CAutoPtr<IVehicle,int> piVehicle;
	uint8 failureCount;
}

bool AIFelonySystemPatrolDataClass::SwitchPatrolVehicleToVirtualVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> inPatrolVehicle) {
	CAutoPtr<IVehicle,int> piVehicle;
}

bool AIFelonySystemPatrolDataClass::IsPositionWithinSpoolCentres(MAv2ref position, MAreal radius) {
	uint32 spoolManagerNumberOfSpoolCentres;
	uint32 spoolManagerSpoolCentreIndex;
	CAutoPtr<SpoolCentre,int> spoolCentreAutoPtr;
	MAreal maximumDistance;
	MAv2 spoolCentrePosition;
	MAv2 spoolCentrePositionToPosition;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
}

bool AIFelonySystemPatrolDataClass::IsPositionWithinDistance(MAv2ref position, MAreal objectRadius, MAreal maxDistance) {
	uint32 spoolManagerNumberOfSpoolCentres;
	uint32 spoolManagerSpoolCentreIndex;
	CAutoPtr<SpoolCentre,int> spoolCentreAutoPtr;
	MAreal maximumDistance;
	MAv2 spoolCentrePosition;
	MAv2 spoolCentrePositionToPosition;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
}

void AIFelonySystemPatrolDataClass::AddPatrolCharactersToMinimap() {
	int32 copStatus;
	int32 copStatus2;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	SMapItem item;
}

void AIFelonySystemPatrolDataClass::Notify(ENotification eNotification, EDetails eDetails, CAutoPtr<ICharacter,int> pCharacter, EVehicleDoor eDoor) {}

void AIFelonySystemPatrolDataClass::Notify_InVehicle(CAutoPtr<CCharacter,int> pCharacter, EVehicleDoor eDoor, EDetails eDetails) {
	EDetails e;
	EDetails e;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> thePatrolCharacter;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> thePatrolVehicle;
	EDetails e;
	AIFelonySystemPatrolDataClass *this;
}

void AIFelonySystemPatrolDataClass::Notify_StartedGettingOut(CAutoPtr<CCharacter,int> pCharacter) {
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> thePatrolCharacter;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> thePatrolVehicle;
	AIFelonySystemPatrolDataClass *this;
	AIFelonySystemChaseCarTypeEnum chaseCarType;
}

void AIFelonySystemPatrolDataClass::Notify_OutOfVehicle(CAutoPtr<CCharacter,int> pCharacter, EDetails eDetails) {
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> thePatrolCharacter;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> thePatrolVehicle;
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

void AIFelonySystemPatrolDataClass::~AIFelonySystemPatrolDataClass(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	ICharacterObserver *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void HamsterRandomClass::seed(int seed) {
	int i;
}

MAv4 AIChasePursuerClass::GetPursuerPosition() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

MAreal AIChasePursuerClass::GetPursuerHeading() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
}

bool AIFelonySystemPatrolDataClass::AddChaseCarCharacterType(ECharacterType inCharacterType) {
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<d4::assets::character::type,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<d4::assets::character::type,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<d4::assets::character::type,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void AIFelonySystemPatrolDataClass::RemoveChaseCarCharacterType(ECharacterType inCharacterType) {}

void AIFelonySystemPatrolDataClass::RemoveAllChaseCarCharacterTypes() {
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

bool AIFelonySystemPatrolDataClass::AddChaseCarVehicleTint(int32 inTint) {
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<int,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<int,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<int,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void AIFelonySystemPatrolDataClass::RemoveChaseCarVehicleTint(int32 inTint) {}

void AIFelonySystemPatrolDataClass::RemoveAllChaseCarVehicleTints() {
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

bool AIFelonySystemPatrolDataClass::AddChaseCarWeaponType(EWeapons inWeapon) {
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<EWeapons,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<EWeapons,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<EWeapons,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void AIFelonySystemPatrolDataClass::RemoveChaseCarWeaponType(EWeapons inWeapon) {}

void AIFelonySystemPatrolDataClass::RemoveAllChaseCarWeaponTypes() {
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

ECharacterRoles AIFelonySystemPatrolDataClass::GetChaseCarCharacterRole() {}

void AIFelonySystemPatrolDataClass::SetChaseCarCharacterRole(ECharacterRoles inCharacterRole) {}

bool AIFelonySystemPatrolDataClass::AddChaseCarVehicleType(tVehicleModelUID inVehicleType, bool inIsSecondaryVehicleType) {
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<tVehicleModelUID,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<tVehicleModelUID,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<tVehicleModelUID,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<tVehicleModelUID,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<tVehicleModelUID,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<tVehicleModelUID,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void AIFelonySystemPatrolDataClass::RemoveChaseCarVehicleType(tVehicleModelUID inVehicleType, bool inIsSecondaryVehicleType) {}

void AIFelonySystemPatrolDataClass::RemoveAllChaseCarVehicleTypes(bool inIsSecondaryVehicleType) {
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

MAreal AIFelonySystemPatrolDataClass::GetChaseCarPatrolDensity() {}

void AIFelonySystemPatrolDataClass::SetChaseCarPatrolDensity(MAreal inChaseCarPatrolDensity) {}

uint8 AIFelonySystemPatrolDataClass::GetChaseCarMaxChasers() {}

void AIFelonySystemPatrolDataClass::SetChaseCarMaxChasers(uint8 inChaseCarMaxChasers) {}

MAreal AIFelonySystemPatrolDataClass::GetChaseCarArmourLevel() {}

void AIFelonySystemPatrolDataClass::SetChaseCarArmourLevel(MAreal inChaseCarArmourLevel) {}

int32 AIFelonySystemPatrolDataClass::GetTimeTillNextChaseCarPingIn() {}

void AIFelonySystemPatrolDataClass::DecrementTimeTillNextChaseCarPingIn() {}

void AIFelonySystemPatrolDataClass::SetTimeTillNextChaseCarPingInToDesiredTimeBetweenChaseCarPingIn() {}

void AIFelonySystemPatrolDataClass::SetTimeTillNextChaseCarPingInToSoon() {
	int32 shortTime;
}

uint32 AIFelonySystemPatrolDataClass::GetNumChaseHelicopters() {}

uint32 AIFelonySystemPatrolDataClass::GetNumPatrolVehicles() {}

uint8 AIFelonySystemPatrolDataClass::GetNumFullFatVehicles() {
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

uint8 AIFelonySystemPatrolDataClass::GetNumSecondaryVehicles() {}

uint32 AIFelonySystemPatrolDataClass::GetNumPatrolCharacters() {}

void AIFelonySystemPatrolDataClass::SetChasePopulationSpoolInRadius(MAreal inChasePopulationSpoolInRadius) {}

void AIFelonySystemPatrolDataClass::SetChasePopulationSpoolOutRadius(MAreal inChasePopulationSpoolOutRadius) {}

MAreal AIFelonySystemPatrolDataClass::GetChasePopulationPingInRadiusSquared() {}

MAreal AIFelonySystemPatrolDataClass::GetChasePopulationPingInRadiusReciprocal() {}

MAreal AIFelonySystemPatrolDataClass::GetChasePopulationSpoolInRadiusSquared() {}

MAreal AIFelonySystemPatrolDataClass::GetChasePopulationSpoolInRadiusReciprocal() {}

void AIFelonySystemPatrolDataClass::Initialise(ECharacterRoles inChaseCarCharacterRole, MAreal inChaseCarPatrolDensity, uint8 inChaseCarMaxChasers, MAreal inChaseCarArmourLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
	MAreal inChaseCarPatrolDensity;
	AIFelonySystemPatrolDataClass *this;
	AIFelonySystemPatrolDataClass *this;
	uint8 inChaseCarMaxChasers;
}

CAutoPtr<AIFelonySystemPatrolVehicleClass,int> AIFelonySystemPatrolDataClass::GetPatrolVehicle(uint32 inPatrolVehicleIndex) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<AIHelicopterClass,int> AIFelonySystemPatrolDataClass::GetChaseHelicopter(uint32 inChaseHelicopterIndex) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

void fuz::fixed_list<hamster::CAutoPtr<IVirtualVehicle, int>, 10, ri::fuz_container_failure_policy>::remove(CAutoPtr<IVirtualVehicle,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<IVirtualVehicle,int> &rhs;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void AIFelonySystemPatrolDataClass::DeleteChaseVirtualVehicle(CAutoPtr<IVirtualVehicle,int> &piChaseVirtualVehicle) {
	CAutoPtr<IVirtualVehicle,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<IVirtualVehicle,int> &r;
	CAutoPtr<IVirtualVehicle,int> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<AIHelicopterClass, int>, 1, ri::fuz_container_failure_policy>::remove(CAutoPtr<AIHelicopterClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<AIHelicopterClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void AIFelonySystemPatrolDataClass::DeleteChaseHelicopter(CAutoPtr<AIHelicopterClass,int> &pChaseHelicopter) {
	CAutoPtr<AIHelicopterClass,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<AIHelicopterClass,int> &r;
	CAutoPtr<AIHelicopterClass,int> *this;
}

void AIFelonySystemPatrolDataClass::DeleteChasePursuer(CAutoPtr<AIChasePursuerClass,int> &inChasePursuer) {
	CAutoPtr<AIChasePursuerClass,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<AIChasePursuerClass,int> &r;
	CAutoPtr<AIChasePursuerClass,int> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass, int>, 10, ri::fuz_container_failure_policy>::remove(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<AIFelonySystemPatrolVehicleClass,int> AIFelonySystemPatrolDataClass::CreateEmptyPatrolVehicle(MAv4 &inPosition, MAreal inHeading, bool inSnapToTerrain, bool inUseSecondaryVehicleType) {
	CAutoPtr<IVehicle,int> piChaseVehicle;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> piPatrolVehicle;
	bool inIsSecondaryVehicleType;
}

void AIFelonySystemPatrolDataClass::DeleteAllPatrolCharacters() {
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> piCurrentPatrolCharacter;
}

bool AIFelonySystemPatrolDataClass::IsOutsideResidentArea(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> inPatrolCharacter) {
	MAv4 patrolCharacterPosition;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

bool AIFelonySystemPatrolDataClass::IsOutsideResidentArea(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> inPatrolVehicle) {
	MAv4 patrolVehiclePosition;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

bool AIFelonySystemPatrolDataClass::RegisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> inChasePursuer) {
	AIFelonySystemChaseCarTypeEnum chaseCarType;
}

void AIFelonySystemPatrolDataClass::UnregisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> inChasePursuer) {
	AIFelonySystemChaseCarTypeEnum chaseCarType;
}

void AIFelonySystemPatrolDataClass::Notify_StartedAttemptingToGetIn(EDetails eDetails) {}

void AIFelonySystemPatrolDataClass::Notify_StartedGettingIn(CAutoPtr<CCharacter,int> pCharacter, EVehicleDoor eDoor, EDetails eDetails) {}

void void hamster::SHamsterDelete::operator()<IVirtualVehicle>(IVirtualVehicle *pPointer) {
	ECageType eCage;
	IVirtualVehicle *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<AIHelicopterClass>(AIHelicopterClass *pPointer) {
	ECageType eCage;
	AIHelicopterClass *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<AIChasePursuerClass>(AIChasePursuerClass *pPointer) {
	ECageType eCage;
	AIChasePursuerClass *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<AIFelonySystemPatrolCharacterClass>(AIFelonySystemPatrolCharacterClass *pPointer) {
	ECageType eCage;
	AIFelonySystemPatrolCharacterClass *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<AIFelonySystemPatrolVehicleClass>(AIFelonySystemPatrolVehicleClass *pPointer) {
	ECageType eCage;
	AIFelonySystemPatrolVehicleClass *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CCagedObjectCreator<CVirtualVehicle, CVirtualVehicle, 18>::Create() {}

int32 HamsterRandomClass::asInt32() {}

CVirtualVehicle* CVirtualVehicle::CVirtualVehicle() {
	IVirtualVehicle *this;
	IMovingObject *this;
	IGetMatrix *this;
	IGetPosition *this;
	IInterface *this;
	uint128_t t1;
	uint128_t t2;
}

void fuz::fixed_list<d4::assets::character::type, 5, ri::fuz_container_failure_policy>::remove(ECharacterType &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<int, 5, ri::fuz_container_failure_policy>::remove(int32 &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<EWeapons, 5, ri::fuz_container_failure_policy>::remove(EWeapons &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<tVehicleModelUID, 5, ri::fuz_container_failure_policy>::remove(tVehicleModelUID &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

MAv4 IGetPosition::GetPosition() {}

void CVirtualVehicle::~CVirtualVehicle(int __in_chrg) {
	IVirtualVehicle *this;
	IMovingObject *this;
	IGetMatrix *this;
	IGetPosition *this;
	IInterface *this;
}

MAreal CVirtualVehicle::GetHeading() {}

MAv4 CVirtualVehicle::GetHeadingVector() {
	MAreal result;
}

MAreal CVirtualVehicle::GetSpeed() {
	MAreal result;
}

MAv4 CVirtualVehicle::GetVelocity() {}

MAreal CVirtualVehicle::GetTopSpeed() {}

MAreal CVirtualVehicle::GetBoundingRadius() {}

float CVirtualVehicle::movingObjectWidth() {}

float CVirtualVehicle::movingObjectLength() {}

float CVirtualVehicle::movingObjectHeight() {}

MAm4 CVirtualVehicle::GetMatrix() {
	MAm4 temp;
}

MAv4 CVirtualVehicle::GetPosition() {}

void CVirtualVehicle::SetPosition(MAv4 &v4position) {}

void CVirtualVehicle::SetVelocity(MAv4 &v4velocity) {}

void CVirtualVehicle::SetHeading(MAreal fHeading) {}

void CVirtualVehicle::SetIsSafeToDevirtualise(bool inIsSafe) {}

bool CVirtualVehicle::GetIsSafeToDevirtualise() {}

void CVirtualVehicle::SetIsSafeToDevirtualise2(bool inIsSafe) {}

bool CVirtualVehicle::GetIsSafeToDevirtualise2() {}

void CVirtualVehicle::SetIsSafeToDevirtualise3(bool inIsSafe) {}

bool CVirtualVehicle::GetIsSafeToDevirtualise3() {}

void CVirtualVehicle::SetIsSafeToDevirtualise4(bool inIsSafe) {}

bool CVirtualVehicle::GetIsSafeToDevirtualise4() {}

void* CVirtualVehicle::GetDamageBufferPtr() {}

void _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemPatrolData_AIFelonySystemPatrolData.cppEOaaaa() {}
