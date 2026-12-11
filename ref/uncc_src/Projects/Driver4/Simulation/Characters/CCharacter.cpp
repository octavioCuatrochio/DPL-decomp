// STATUS: NOT STARTED

#include "CCharacter.h"

struct BPPairListElementPool {
	BPPairListElement m_ElementPool[128];
	int m_Next[128];
	int m_Prev[128];
	MAint m_FirstFree;
	MAint m_FirstUsed;
	
	BPPairListElementPool& operator=();
	BPPairListElementPool();
	BPPairListElementPool();
	void Reset();
	MAint RemoveElementLinks();
	void AddElementLinks();
	BPPairListElement* GetElement();
	void FreeElement(BPPairListElement *element);
};

struct SPedLod {
	ELodType eHigh;
	ELodType eMedium;
	ELodType eLow;
};

struct ObserverSystem {
private:
	ObserverNode m_theObserverNodes[100];
	ObserverNode *m_freeList;
	
public:
	ObserverSystem& operator=();
	ObserverSystem();
	ObserverSystem();
	ObserverSystem(ObserverSystem*, int, void);
	ObserverNode* TakeNode();
	void ReturnNode(ObserverNode *node);
};

struct SHamsterObject_OnHeap<CCharacter,hamster::EFactoryType,EFactoryType_Character,ICharacter> {
	SHamsterObject_OnHeap<CCharacter,hamster::EFactoryType,EFactoryType_Character,ICharacter>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CCharacter,hamster::EFactoryType,EFactoryType_Character,ICharacter>,hamster::SHamsterObject_InCage<CCharacter,hamster::EFactoryType,EFactoryType_Character,ICharacter,ECageType_End> > : SHamsterObject_OnHeap<CCharacter,hamster::EFactoryType,EFactoryType_Character,ICharacter> {
};

struct CHamsterObject<CCharacter,hamster::EFactoryType,EFactoryType_Character,ICharacter,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CCharacter,hamster::EFactoryType,EFactoryType_Character,ICharacter>,hamster::SHamsterObject_InCage<CCharacter,hamster::EFactoryType,EFactoryType_Character,ICharacter,ECageType_End> > {
};

struct CFactory<CCharacter,EFactoryType_Character,ECageType_End> : CHamsterObject<CCharacter,hamster::EFactoryType,EFactoryType_Character,ICharacter,ECageType_End> {
};

bool g_bDisableStateMachineStepping = false;
bool CCharacter::Static_bStaticsInitialised = false;
MAreal CharacterData::s_fMaxExitVehicleToIdleSpeed = 0.5f;
MAreal CharacterData::s_fMinExitVehicleToBailSpeed = 5.f;
MAreal CharacterData::s_fMaxExitVehicleBrakeSpeed = 10.f;
int FrameNum = 0;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CCharacter::IInformOnDeletion virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::~CCharacter,
		/* .__delta2 = */ 24160
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::DeletionNotification,
		/* .__delta2 = */ 15952
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CCharacter::ILodHint virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::~CCharacter,
		/* .__delta2 = */ 24160
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetLodHint,
		/* .__delta2 = */ -800
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetLodHint,
		/* .__delta2 = */ -808
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CCharacter::ResidentAreaDependantInterface virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::~CCharacter,
		/* .__delta2 = */ 24160
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::residentAreaDependantPosition,
		/* .__delta2 = */ 16784
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::residentAreaDependantRadius,
		/* .__delta2 = */ 16896
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CCharacter virtual table[165] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::~CCharacter,
		/* .__delta2 = */ 24160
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
		/* .__pfn = */ &CCharacter::GetPosition,
		/* .__delta2 = */ 16424
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetMatrix,
		/* .__delta2 = */ 16744
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetHeading,
		/* .__delta2 = */ 16432
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetHeadingVector,
		/* .__delta2 = */ 16512
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetSpeed,
		/* .__delta2 = */ 16520
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetVelocity,
		/* .__delta2 = */ 16600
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
		/* .__pfn = */ &CCharacter::movingObjectWidth,
		/* .__delta2 = */ 16696
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::movingObjectLength,
		/* .__delta2 = */ 16712
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::movingObjectHeight,
		/* .__delta2 = */ 16728
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::Initialise,
		/* .__delta2 = */ 24720
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::Initialise,
		/* .__delta2 = */ 25376
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::Reset,
		/* .__delta2 = */ -4096
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::Reset,
		/* .__delta2 = */ 27480
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::Release,
		/* .__delta2 = */ 28280
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::Step,
		/* .__delta2 = */ -32688
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::StepAnim,
		/* .__delta2 = */ -3400
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::StepPositionAndOrientation,
		/* .__delta2 = */ -3280
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::Draw,
		/* .__delta2 = */ 29120
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetMatrix,
		/* .__delta2 = */ -3208
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetMatrixAndPrevious,
		/* .__delta2 = */ -3168
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::Walk,
		/* .__delta2 = */ -30144
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::FaceDirection,
		/* .__delta2 = */ -29968
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::Crouch,
		/* .__delta2 = */ -2672
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetOutOfTheWay,
		/* .__delta2 = */ -2640
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetArrested,
		/* .__delta2 = */ 16232
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::ForceIdleMode,
		/* .__delta2 = */ -3336
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::PlayMissionAnimation,
		/* .__delta2 = */ -29792
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsMissionAnimationPlaying,
		/* .__delta2 = */ -2600
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::KillMissionAnimations,
		/* .__delta2 = */ -2512
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::DrawWeapon,
		/* .__delta2 = */ -112
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::AimWeapon,
		/* .__delta2 = */ -80
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::HolsterWeapon,
		/* .__delta2 = */ -32
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetWeaponType,
		/* .__delta2 = */ 16
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetWeaponGadget,
		/* .__delta2 = */ 72
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetWeapon,
		/* .__delta2 = */ 15776
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetWeapon,
		/* .__delta2 = */ 15824
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::ShootWeapon,
		/* .__delta2 = */ 272
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::ReloadWeapon,
		/* .__delta2 = */ 384
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::AllowShooting,
		/* .__delta2 = */ 15920
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::EnterVehicle,
		/* .__delta2 = */ -27856
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::ExitVehicle,
		/* .__delta2 = */ -26624
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::EnterVehicleImmediate,
		/* .__delta2 = */ -26408
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::ExitVehicleImmediate,
		/* .__delta2 = */ -25632
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::AllowVehicleExit,
		/* .__delta2 = */ 15928
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::InsideVehicle,
		/* .__delta2 = */ -8472
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::InsidePhysicsObject,
		/* .__delta2 = */ 2160
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsValidEnterVehicleBySpeed,
		/* .__delta2 = */ -25264
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsValidEnterVehicleByPosition,
		/* .__delta2 = */ -1544
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetTarget,
		/* .__delta2 = */ -1344
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetTarget,
		/* .__delta2 = */ -1304
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetActualTarget,
		/* .__delta2 = */ -1272
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::InvalidateTarget,
		/* .__delta2 = */ -24424
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::CheckTargetStillValid,
		/* .__delta2 = */ -24264
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetMaximumPitch,
		/* .__delta2 = */ -960
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetPitch,
		/* .__delta2 = */ -928
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::LockOn,
		/* .__delta2 = */ -21984
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetOptionalTargets,
		/* .__delta2 = */ -21512
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::CanTarget,
		/* .__delta2 = */ -20616
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::CanTarget,
		/* .__delta2 = */ -512
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetLookAt,
		/* .__delta2 = */ -23504
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::InvalidateLookAt,
		/* .__delta2 = */ -1264
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::CheckLookAtStillValid,
		/* .__delta2 = */ -1232
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetLookAtTarget,
		/* .__delta2 = */ -1168
	},
	/* [68] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::CanLookAt,
		/* .__delta2 = */ -1160
	},
	/* [69] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::CanLookAt,
		/* .__delta2 = */ -1152
	},
	/* [70] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetVehicle,
		/* .__delta2 = */ 15888
	},
	/* [71] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetVehicle,
		/* .__delta2 = */ 15896
	},
	/* [72] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetEnteringVehicle,
		/* .__delta2 = */ 15904
	},
	/* [73] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetEnteringVehicle,
		/* .__delta2 = */ 15912
	},
	/* [74] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetAttached,
		/* .__delta2 = */ 15936
	},
	/* [75] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetMovingObject,
		/* .__delta2 = */ -2864
	},
	/* [76] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::DoCollisions,
		/* .__delta2 = */ 2288
	},
	/* [77] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::DoCollisions,
		/* .__delta2 = */ 2664
	},
	/* [78] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetBPStaticOverlaps,
		/* .__delta2 = */ 15944
	},
	/* [79] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::HasBeenNormalised,
		/* .__delta2 = */ 2232
	},
	/* [80] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::RegisterObserver,
		/* .__delta2 = */ -3096
	},
	/* [81] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::UnregisterObserver,
		/* .__delta2 = */ -2968
	},
	/* [82] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::NotifyObservers,
		/* .__delta2 = */ -2856
	},
	/* [83] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsDriving,
		/* .__delta2 = */ 15872
	},
	/* [84] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsOnFloor,
		/* .__delta2 = */ 712
	},
	/* [85] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsStrafing,
		/* .__delta2 = */ 776
	},
	/* [86] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsAiming,
		/* .__delta2 = */ 912
	},
	/* [87] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsShooting,
		/* .__delta2 = */ 1048
	},
	/* [88] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsShootingAllowed,
		/* .__delta2 = */ 696
	},
	/* [89] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsWeaponDrawn,
		/* .__delta2 = */ 1184
	},
	/* [90] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsWeaponRequested,
		/* .__delta2 = */ 1344
	},
	/* [91] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsReloading,
		/* .__delta2 = */ 1448
	},
	/* [92] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsReloadRequested,
		/* .__delta2 = */ 1856
	},
	/* [93] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsVehicleExitAllowed,
		/* .__delta2 = */ 704
	},
	/* [94] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsDecomposing,
		/* .__delta2 = */ 128
	},
	/* [95] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsFullyDecomposed,
		/* .__delta2 = */ 16248
	},
	/* [96] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsBallistic,
		/* .__delta2 = */ 176
	},
	/* [97] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsMeleed,
		/* .__delta2 = */ 240
	},
	/* [98] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsArrested,
		/* .__delta2 = */ 16224
	},
	/* [99] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsHolstering,
		/* .__delta2 = */ -2200
	},
	/* [100] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsMeleeing,
		/* .__delta2 = */ -2112
	},
	/* [101] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::NeedToStepCharacter,
		/* .__delta2 = */ -2056
	},
	/* [102] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::StandingOnVehicle,
		/* .__delta2 = */ -1912
	},
	/* [103] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsLyingDown,
		/* .__delta2 = */ -1856
	},
	/* [104] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::CanMelee,
		/* .__delta2 = */ -1800
	},
	/* [105] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::StepDidCollisions,
		/* .__delta2 = */ -1744
	},
	/* [106] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsStandingOnMissionTruck,
		/* .__delta2 = */ -648
	},
	/* [107] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsExitingMissionTruck,
		/* .__delta2 = */ -640
	},
	/* [108] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetFloorObject,
		/* .__delta2 = */ 16304
	},
	/* [109] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetCrouchState,
		/* .__delta2 = */ 1552
	},
	/* [110] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetWalkSpeed,
		/* .__delta2 = */ 1608
	},
	/* [111] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetRunSpeed,
		/* .__delta2 = */ 1640
	},
	/* [112] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetDashSpeed,
		/* .__delta2 = */ 1672
	},
	/* [113] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetStrafeSpeed,
		/* .__delta2 = */ 1704
	},
	/* [114] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetMaximumExitVehicleToIdleSpeed,
		/* .__delta2 = */ 1808
	},
	/* [115] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetMinimumExitVehicleToBailSpeed,
		/* .__delta2 = */ 1824
	},
	/* [116] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetMaximumExitVehicleBrakeSpeed,
		/* .__delta2 = */ 1840
	},
	/* [117] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetEnterExitReason,
		/* .__delta2 = */ -1400
	},
	/* [118] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetRequestedEnterExitReason,
		/* .__delta2 = */ -1392
	},
	/* [119] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetEmbarkationState,
		/* .__delta2 = */ -1408
	},
	/* [120] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetDesiredWalkVelocity,
		/* .__delta2 = */ 1736
	},
	/* [121] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetHealth,
		/* .__delta2 = */ 448
	},
	/* [122] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetHealth,
		/* .__delta2 = */ 456
	},
	/* [123] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetWillDrive,
		/* .__delta2 = */ -1384
	},
	/* [124] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetWillSit,
		/* .__delta2 = */ -1368
	},
	/* [125] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetVehicleDoor,
		/* .__delta2 = */ -1704
	},
	/* [126] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetRequestedVehicleDoor,
		/* .__delta2 = */ 3360
	},
	/* [127] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetAnimationCondition,
		/* .__delta2 = */ -1640
	},
	/* [128] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetAnimationState,
		/* .__delta2 = */ -1632
	},
	/* [129] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::UpdateLineOfSight,
		/* .__delta2 = */ -3368
	},
	/* [130] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetShootPositionOffset,
		/* .__delta2 = */ -536
	},
	/* [131] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetShootPosition,
		/* .__delta2 = */ -22704
	},
	/* [132] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetShootPositionInterp,
		/* .__delta2 = */ -6528
	},
	/* [133] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetShootPosition,
		/* .__delta2 = */ -22464
	},
	/* [134] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetTargettablePosition,
		/* .__delta2 = */ -22224
	},
	/* [135] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetTargettablePositionInterp,
		/* .__delta2 = */ -5864
	},
	/* [136] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetHeadingInterp,
		/* .__delta2 = */ -5536
	},
	/* [137] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetNetworkHandle,
		/* .__delta2 = */ 16152
	},
	/* [138] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetNetworkHandle,
		/* .__delta2 = */ 16160
	},
	/* [139] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetLineOfSight,
		/* .__delta2 = */ -896
	},
	/* [140] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetLineOfSightInterp,
		/* .__delta2 = */ -5208
	},
	/* [141] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetDesiredPitch,
		/* .__delta2 = */ -832
	},
	/* [142] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetPitch,
		/* .__delta2 = */ -824
	},
	/* [143] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetMaximumPitch,
		/* .__delta2 = */ -816
	},
	/* [144] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsDead,
		/* .__delta2 = */ -792
	},
	/* [145] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsCharacterDriving,
		/* .__delta2 = */ -752
	},
	/* [146] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsCharacterHoldingWeapon,
		/* .__delta2 = */ -584
	},
	/* [147] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::IsCrouching,
		/* .__delta2 = */ 16192
	},
	/* [148] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::TakeDamage,
		/* .__delta2 = */ -20352
	},
	/* [149] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::Explode,
		/* .__delta2 = */ -336
	},
	/* [150] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetRole,
		/* .__delta2 = */ 16168
	},
	/* [151] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetCharacterType,
		/* .__delta2 = */ 16176
	},
	/* [152] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetGroundMaterial,
		/* .__delta2 = */ 16312
	},
	/* [153] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetAnimationEvents,
		/* .__delta2 = */ 16320
	},
	/* [154] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetArmour,
		/* .__delta2 = */ 16184
	},
	/* [155] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetLookTarget,
		/* .__delta2 = */ -2656
	},
	/* [156] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::ClearLookTarget,
		/* .__delta2 = */ -2648
	},
	/* [157] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::TakeImpactDamageWhileInVehicle,
		/* .__delta2 = */ -1144
	},
	/* [158] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::DoNotUseIdleAnims,
		/* .__delta2 = */ 16352
	},
	/* [159] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::SetDrawShadowFlag,
		/* .__delta2 = */ 16360
	},
	/* [160] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetDrawShadowFlag,
		/* .__delta2 = */ 16376
	},
	/* [161] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::StartDecomposing,
		/* .__delta2 = */ 16384
	},
	/* [162] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::Annotate,
		/* .__delta2 = */ 2264
	},
	/* [163] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacter::GetRenderingInfo,
		/* .__delta2 = */ 16920
	},
	/* [164] = */ {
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
WeaponData g_InvalidWeaponData;
SPedLod g_PedLods;
MAm4 CCharacter::Static_matPlayerCurrent;
MAm4 CCharacter::Static_matPlayerPrevious;
MAv4 CCharacter::Static_vecPlayerLOSCurrent;
MAv4 CCharacter::Static_vecPlayerLOSPrevious;
static ObserverSystem TheObserverSystem;
Id CharacterData::s_idPropLeftHand;
Id CharacterData::s_idPropRightHand;
Id CharacterData::s_idPropNone;
CFactory<CCharacter,EFactoryType_Character,ECageType_End> factoryCharacterWrapper;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

__vtbl_ptr_type CharacterInterfaces::IInformOnDeletion virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInterfaces::~CharacterInterfaces,
		/* .__delta2 = */ 17688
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

__vtbl_ptr_type CharacterInterfaces::ILodHint virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInterfaces::~CharacterInterfaces,
		/* .__delta2 = */ 17688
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

__vtbl_ptr_type CharacterInterfaces::ResidentAreaDependantInterface virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInterfaces::~CharacterInterfaces,
		/* .__delta2 = */ 17688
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

__vtbl_ptr_type CharacterInterfaces virtual table[165] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CharacterInterfaces::~CharacterInterfaces,
		/* .__delta2 = */ 17688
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [74] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [75] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [76] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [77] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [78] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [79] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [80] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [81] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [82] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [83] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [84] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [85] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [86] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [87] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [88] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [89] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [90] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [91] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [92] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [93] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [94] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [95] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [96] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [97] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [98] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [99] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [100] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [101] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [102] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [103] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [104] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [105] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [106] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [107] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [108] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [109] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [110] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [111] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [112] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [113] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [114] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [115] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [116] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [117] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [118] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [119] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [120] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [121] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [122] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [123] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [124] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [125] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [126] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [127] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [128] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [129] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [130] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [131] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [132] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [133] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [134] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [135] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [136] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [137] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [138] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [139] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [140] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [141] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [142] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [143] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [144] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [145] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [146] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [147] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [148] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [149] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [150] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [151] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [152] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [153] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [154] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [155] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [156] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [157] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [158] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [159] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [160] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [161] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [162] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [163] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [164] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

MAv4& CharacterData::VehicleToShootOffset(Type vehicleType, eCharPositionType position) {
	static MAv4 vehicleShootOffset[14][7];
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
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

MAreal CharacterData::GetAnimationDuration(CharacterData *data, eAnimType anim, EVehicleDoor rootDoor) {
	eCharPositionType animPositionType;
	MAreal fDuration;
	Id animID;
	eCharPositionType type;
	HAnimClip animClip;
}

MAv4 CharacterData::GetAnimationRootTranslation(CharacterData *data, eAnimType anim, EVehicleDoor rootDoor) {
	MAv4 v4Root;
	eCharPositionType animPositionType;
	Id animID;
	uint128_t t1;
	uint128_t t2;
	eCharPositionType type;
	HAnimClip animClip;
}

MAreal CharacterData::GetAnimationEventTime(CharacterData *data, eAnimType anim, uint32 animEvent) {
	MAreal fEventTime;
	Id animID;
	HAnimClip animClip;
	uint32 numEvents;
	CAnimClipEvent *pEventFound;
	uint32 event;
	CAnimClipEvent *pEvent;
}

CCharacter* CCharacter::CCharacter() {
	BPStaticOverlaps *this;
	MAint i;
	uint128_t t1;
	uint128_t t2;
	MAint i;
	creator_function_return_type p;
}

void CCharacter::~CCharacter(int __in_chrg) {
	CAutoPtr<CTarget,int> *this;
	SHamsterDelete d;
	BPStaticOverlaps *this;
	MAint i;
	CharacterInterfaces *this;
	int __in_chrg;
	int __in_chrg;
	ICharacter *this;
	IMovingObject *this;
	int __in_chrg;
	int __in_chrg;
	IGetMatrix *this;
	IGetPosition *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CCharacter::Initialise(MAv4 &v4Position, MAreal fHeading, ECharacterType characterType, EnumAnimCondition eCondition, ECharacterRoles eRole, MAv4 *velocity, bool strafe, CAutoPtr<IWeapon,int> weapon, MAv4 *targetPosition, CAutoPtr<ICharacter,int> targetCharacter, bool crouched, float health, bool full, bool justOutOfWater) {
	bool crouched;
	bool full;
	bool justOutOfWater;
	BPStaticOverlaps *this;
	MAint i;
}

void CCharacter::Initialise(CAutoPtr<IVehicle,int> piVehicle, MAv4 &v4Offset, ECharacterType eCharacterType, ECharacterRoles eRole, EVehicleDoor eDoor, eAnimCondition eCondition, eAnimState eState, CAutoPtr<IWeapon,int> weapon, eWeaponAnimType eHanded, float health, bool full) {
	bool full;
	MAv4 vVehicleShootPositionOffset;
	BPStaticOverlaps *this;
	MAint i;
	BPStaticOverlaps *this;
	MAint i;
	eCharPositionType type;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
	IWeaponsStore *weaponStore;
	eCharPositionType position;
	uint32 loc;
	MAv4 offset;
	uint128_t t1;
	uint128_t t2;
	long int dummy;
	sSimpleInstruction<eMsgDriverEnterVehicle> msg;
	sSimpleInstruction<eMsgDriverEnterVehicle> *this;
	sVehicleMessage *this;
}

void CCharacter::Reset(CAutoPtr<IVehicle,int> piVehicle, MAv4 &v4Offset, ECharacterType eCharacterType, ECharacterRoles eRole, EVehicleDoor eDoor, eAnimCondition eCondition, eAnimState eState, CAutoPtr<IWeapon,int> weapon, eWeaponAnimType eHanded, float health) {
	eWeaponAnimType eHanded;
	BPStaticOverlaps *this;
	MAint i;
	CAutoPtr<const IVehicle,int> aciv;
	IGetMatrix *p;
	IGetMatrix *p;
	IVehicle *result;
}

void CCharacter::InitData() {
	uint128_t t1;
	uint128_t t2;
	long int dummy;
}

void CCharacter::Release(bool bFull) {
	BPStaticOverlaps *this;
	MAint i;
	CAutoPtr<CTarget,int> *this;
}

void CCharacter::ResetNoNotify(bool bOnFoot) {}

void CCharacter::Draw(CAutoPtr<IViewport_Draw,int> piViewport, MAreal stepFraction) {
	MAm4 m4Matrix;
	MAm4 m4Looking;
	MAm4 m4LookFrom;
	MAm4 m4LookAnimFrom;
	MAv4 v4CameraPos;
	MAv4 v4CharacterPos;
	MAreal fCameraCharacterDeltaX;
	MAreal fCameraCharacterDeltaZ;
	MAreal fCameraDist;
	bool is_driving;
	bool is_on_bike;
	MAreal fade;
	bool bLookAt;
	bool bBlobShadow;
	ECheapAnim eCheapAnim;
	MAreal fTimerStepFraction;
	CAutoPtr<const IVehicle,int> v;
	IGetMatrix *p;
	IGetMatrix *p;
	IVehicle *result;
	MAreal dummy;
	MAreal fTimerStepFraction;
	CAutoPtr<const IVehicle,int> v;
	IGetMatrix *p;
	IGetMatrix *p;
	IVehicle *result;
	MAreal fTimerStepFraction;
	MAreal fova;
	MAreal LodMeasure;
	float ped_lod_dists[3];
	int32 tr;
	MAreal x;
	float carloddist;
	uint32 uiWeaponLocator;
}

void CCharacter::DrawCrossHair(CAutoPtr<IViewport_Draw,int> piViewport, MAreal fStepFraction) {
	IPlayer *piPlayer;
	CGameOverlayManager *piOverlay;
	MAv4 colour;
	STargetInfo target;
	uint128_t t1;
	uint128_t t2;
	CGameOverlayManager *piOverlay;
	MAv4 colour;
	STargetInfo target;
	MAv4 targetPos;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAreal dummy;
	float range;
	MAv4 direction;
	MAv4 basePosition;
	float length;
	PHLineCollisionParameters checkParams;
	PHLineCollisionResult checkResult;
	CAutoPtr<IVehicle,int> piHitVehicle;
	MAint callbackdata;
	MAreal s;
	MAreal dummy;
	IPlayer *piPlayer;
}

void CCharacter::Step() {
	MAv4 vecPos;
	STerrainInformation *terrainInformationPtr;
	float fKneeHeight;
	float fIgnoreHeight;
	int slot;
	int buffer;
	int b;
}

void CCharacter::StepPositions() {
	MAv4 vecShoot;
	MAv4 vecShoot;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAv4 vNoVehicleShootPositionOffset;
	EVehicleDoor shootDoor;
	MAv4 vVehicleShootPositionOffset;
	EVehicleDoor door;
	eCharPositionType type;
	MAreal dummy;
}

void CCharacter::StepRenderingOptions() {}

void CCharacter::StepCharacterMatrix(MAreal dt) {}

void CCharacter::Walk(MAv4ref velocity, bool strafe, bool scared) {
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal dummy;
}

void CCharacter::FaceDirection(MAv4ref worldVec) {
	MAreal result;
	MAv4 flatZ;
	uint128_t t1;
	uint128_t t2;
}

void CCharacter::PlayMissionAnimation(uint32 hashCode, bool startImmediately) {
	HAnimClip clip;
	int slot;
	int buffer;
}

bool CCharacter::StillPlayingMissionAnimations() {
	bool anyPlaying[2];
	MAm4 m4TurnMatrix;
	int slot;
	int buffer;
	int slot;
	int buffer;
	HAnimClip clip;
	MAm3 r;
	float angle;
	float time;
	MAreal dummy;
	MAm3 result;
}

void CCharacter::SetVehicle(CAutoPtr<IVehicle,int> piVehicle) {
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
}

void CCharacter::EnterVehicle(CAutoPtr<IVehicle,int> vehicle, EVehicleDoor door, bool willDrive, bool willSit) {
	bool bIsOnBike;
	CAutoPtr<ICharacter,int> pEnterExitCharacter;
	CAutoPtr<ICharacter,int> pPassengers[6];
	CAutoPtr<ICharacter,int> *pPassengerPtr;
	CAutoPtr<ICharacter,int> *pEntryPassengerPtr;
	CAutoPtr<ICharacter,int> *this;
}

void CCharacter::ExitVehicle(EEnterExitVehicleReason reason) {}

void CCharacter::EnterVehicleImmediate(CAutoPtr<IVehicle,int> vehicle, EVehicleDoor door, bool willSit) {
	CAutoPtr<IVehicle,int> piVehicle;
	EVehicleDoor currentDoor;
}

void CCharacter::ExitVehicleImmediate() {
	EVehicleDoor currentDoor;
}

bool CCharacter::IsValidEnterVehicleBySpeed(CAutoPtr<IVehicle,int> vehicle, EVehicleDoor door) {
	MAreal abortLowerBoundSpeed;
	MAreal abortSpeedSq;
	PHobject *phVehicleObject;
	MAv3 relVehiclePos;
	MAv3 *this;
}

bool CCharacter::EnterExitVehicleAbort(bool bEnter, EEnterExitVehicleReason requestedEnterExitReason) {
	bool sts;
	MAreal dummy;
	MAreal dummy;
}

CAutoPtr<ICharacter,int> CCharacter::GetKickOutCharacter() {
	CAutoPtr<IVehicle,int> piVehicle;
	EVehicleDoor door;
	CAutoPtr<CCharacter,int> piCharacter;
	CCharacter *p;
}

void CCharacter::InvalidateTarget(bool bLookAt) {}

void CCharacter::CheckTargetStillValid(bool bCheckCamera) {
	MAv4 disp;
	float dist;
	float cosAngle;
	float minCosAngle;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAv4 disp2;
	MAreal result;
	MAreal dummy;
	MAv4 dir;
	MAreal result;
	MAreal dummy;
}

void CCharacter::SetLookAt(CAutoPtr<CTarget,int> p_target, MAreal duration) {
	MAreal fBoundAng;
}

void CCharacter::SetLookAt(MAv4ref lookat, MAreal duration) {}

MAv4 CCharacter::GetLookAt(MAm4ref m) {}

MAm4 CCharacter::GetLooking(MAm4ref m) {}

MAm4 CCharacter::GetLookFrom() {
	MAm4 *this;
	MAm4 result;
}

MAv4 CCharacter::GetShootPosition(MAreal sf) {
	MAv4 shootPosition;
	MAm4 m4Matrix;
}

MAv4 CCharacter::GetShootPosition() {
	MAv4 shootPosition;
}

MAv4 CCharacter::GetTargettablePosition() {
	MAv4 targetPosition;
}

bool CCharacter::LockOn() {
	bool bTargetAcquired;
	MAm4 *this;
	MAv4 v4ShootPosition;
	MAm4 m4ShootMatrix;
	STargetAngleBounds shootBounds;
}

void CCharacter::GetOptionalTargets(CAutoPtr<CTarget,int> &p_targetLeftRef, CAutoPtr<CTarget,int> &p_targetRightRef) {
	MAv4 vecCamDir;
	MAm4 *this;
	MAv4 v4ShootPosition;
	MAm4 m4ShootMatrix;
	STargetAngleBounds shootBounds;
}

void CCharacter::GetShootBounds(STargetAngleBounds &shootBounds) {
	MAreal fEpsilon;
}

bool CCharacter::CanTarget(CAutoPtr<ICharacter,int> target) {}

void CCharacter::TakeDamage(float amount, MAv4 *from, EWeapons *weapon, bool headShot, CAutoPtr<ICharacter,int> fromCharacter) {
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	CCharacter *from;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	CCharacter *from;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	CCharacter *from;
	bool shotInBack;
	bool big;
	MAv4 &rhs;
	MAreal result;
	MAreal result;
	CCharacter *this;
	float r;
	CCharacter *this;
}

void CCharacter::SubtractDamage(float amount, bool useArmour) {
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	IMovingObject *from;
	MAm4 mat;
	PHLineCollisionResult collision_result;
	PHLineCollisionParameters params;
	uint128_t t1;
	uint128_t t2;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	CCharacter *from;
}

void CCharacter::CoreInitialise(ECharacterType eCharacterType, ECharacterRoles eRole, bool full) {
	CCharacter *this;
	ObserverNode *node;
	ObserverNode *nextNode;
	ObserverNode *node;
	CAutoPtr<ICharacterObserver,int> *this;
	int slot;
	int buffer;
	MAint i;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	CCharacter *this;
	char lcBoneName[44];
	uint32 nB;
	uint32 nN;
	uint32 i;
	uint32 iBone;
}

MAm4 CCharacter::GetAttachedMatrix(MAreal sf) {
	MAm4 m4Matrix;
}

MAm4 CCharacter::GetMatrixByUpWithHeading(MAm4ref m, MAv4ref vUp) {
	MAm4 m4Matrix;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
}

MAm4 CCharacter::GetAnimatedAttachedMatrix(MAreal sf, MAreal tsf) {
	MAm4 m4Matrix;
	MAreal t;
	MAreal t;
	MAint dummy;
	MAq qAnimatedRootOffset;
	MAreal t;
	MAreal dummy;
	MAq *this;
	MAreal result;
	MAreal dummy;
	MAm4 result;
	MAm3 m3a;
	MAm3 m3b;
	MAm3 result;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
}

MAm4 CCharacter::CalculateAnimatedCharacterMatrix_Attached(MAreal tsf) {
	MAm4 m4Matrix;
	MAv4 v4Centre;
	MAv4 v4AttachOffset;
	CAutoPtr<const IVehicle,int> v;
	IGetMatrix *p;
	IGetMatrix *p;
	IVehicle *result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAq ori;
	MAm4 orientM;
	uint128_t t1;
	uint128_t t2;
	MAm4 result;
}

void CCharacter::CalculateCharacterMatrix_Attached(MAreal dt) {
	MAm4 matty;
	MAv4 localAnimVel;
	MAm4 worldToLocal;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal t;
	MAreal dummy;
	MAm4 result;
	MAm3 m3a;
	MAm3 m3b;
	MAm3 result;
	CAutoPtr<const IVehicle,int> v;
	IGetMatrix *p;
	IGetMatrix *p;
	IVehicle *result;
	MAreal dummy;
}

void CCharacter::CalculateCharacterMatrix(MAreal dt) {
	MAv4 v4Displacement;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
}

CAutoPtr<ICharacter,int> CCharacter::GetCharacterByCollision(MAv4ref position, MAreal eps) {
	CAutoPtr<ICharacter,int> piCollisionCharacter;
	ECharacterRoles characterRole;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> &vp_iCharacters;
	CAutoPtr<ICharacter,int> *c;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CCharacter *p;
	MAv4 relativePosition;
	MAreal x;
	MAreal floorLenSq;
	MAreal minDistSq;
	unsigned int y;
}

void CCharacter::PlayerToCharacterCollision(MAv4 *displacement) {
	MAv4 *this;
	MAv4 &rhs;
	MAreal result;
	ECharacterRoles characterRole;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> &vp_iCharacters;
	CAutoPtr<ICharacter,int> *c;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CCharacter *p;
	MAv4 distVec;
	MAm4 *this;
	MAreal x;
	MAreal result;
	MAv4 vel;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
}

void CCharacter::PlayerToPhysicsCollisions() {
	bool bIsOnFloor;
	SCharacterCollisionResult characterWorldCollisionResult;
	SCharacterCollisionParams params;
	int MaxCollisionIterations;
	int i;
	MAv4 character_position;
	PHobject *pExclude;
	MAv4 *this;
	bool characterGroundCollided;
	PHobject *pExclude;
	bool bResolved;
	int nCollisionIterations;
	MAv4 characterVelocity;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAv4 result;
	MAreal dummy;
	int i;
	MAv4 characterCollisionPosition;
	MAreal dummy;
	MAv4 *this;
	MAreal x;
	MAreal dummy;
	CCharacter *this;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAv3 resultVel;
	MAreal x;
	MAreal fCharSpeed;
	MAreal result;
	MAreal result;
	MAv3 dummy;
	MAreal dummy;
	CCharacter *this;
	MAreal nY;
	MAreal x;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
}

void CCharacter::PlebsToPhysicsCollisions() {
	SCharacterCollisionResult characterWorldCollisionResult;
	SCharacterCollisionParams params;
	int i;
	MAv4 character_position;
	PHobject *pExclude;
	MAv4 *this;
}

bool CCharacter::InsideVehicle(PHobject *obj, MAv4 *pPos, MAreal eps, bool bSideOnly) {
	MAint ud;
	CAutoPtr<IVehicle,int> piVehicle;
	MAm4 worldToVehicleLocal;
	MAv4 characterInVehicleSpace;
	float cx;
	float cz;
	MAv3 bounds;
	MAv4 characterPelvisInVehicleSpace;
	MAreal dummy;
	MAv3 *this;
	MAreal fEpsilon;
	MAv3 *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv3 *this;
	MAreal fEpsilon;
	MAv3 *this;
}

CAutoPtr<ICharacter,int> CCharacter::GetCharacterAtDoor(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door) {
	CAutoPtr<ICharacter,int> piCharacter;
}

void CCharacter::RemoveCharacterFromVehicle() {
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
	CCharacter *p;
	CAutoPtr<ICharacter,int> pPassengers[6];
	CAutoPtr<ICharacter,int> *pPassengerPtr;
	CAutoPtr<ICharacter,int> &r;
	CCharacter *p;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
}

void CCharacter::CopyWeapon(CAutoPtr<IWeapon,int> weapon) {}

void Pint(char *s) {
	char temp[2000];
}

void Ppint(CAutoPtr<ICharacter,int> c, char *s) {
	char temp[2000];
}

MAv4 CCharacter::GetShootPositionInterp() {
	float fStepFraction;
	MAv4 shootPosition;
	MAreal t;
	MAint dummy;
	MAq prev;
	MAq curr;
	MAm4 interp;
	MAq *this;
	MAq *this;
	MAreal t;
	MAint dummy;
	MAm4 result;
}

MAv4 CCharacter::GetTargettablePositionInterp() {
	float fStepFraction;
	MAv4 targetPosition;
	MAreal t;
	MAint dummy;
	MAm4 m4Matrix;
}

MAreal CCharacter::GetHeadingInterp() {
	float fStepFraction;
	MAm4 m4Matrix;
	MAv4 v4;
}

MAv4 CCharacter::GetLineOfSightInterp() {
	float fStepFraction;
	MAreal result;
	MAreal t;
	MAint dummy;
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

MAq MAq::slerp(MAq &end, MAreal t) {
	MAq to1;
	MAq result;
	MAreal omega;
	MAreal cosom;
	MAreal sinom;
	MAreal scale0;
	MAreal scale1;
	MAreal dummy;
	MAreal &out1;
	MAreal &out2;
	MAreal &out3;
	MAreal &out4;
	MAreal in1;
	long128 vec1;
	MAreal in1;
	MAreal dummy;
	long128 dummyVec;
	long128 result;
	MAreal &out4;
	MAreal &out3;
	MAreal &out2;
	MAreal &out1;
	long128 vec1;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAq *this;
	MAreal t;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
}

MAm4 MAm4::construct(MAm3 &rotation, MAv4ref translation) {
	MAm4 result;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
}

MAm3 MAm3::construct(MAm4 &m) {
	MAm3 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAm3& MAm3::operator=(MAq &q) {
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
}

void MAm4::setYRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAm4 MAm4::operator*(MAm4 &rhs) {
	MAm4 *result;
	MAm4 *this;
	uint128_t m0;
	uint128_t m1;
	uint128_t m2;
	uint128_t m3;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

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

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

MAm3& MAm3::operator*=(MAm3 &rhs) {
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
}

MAv4 IGetPosition::GetPosition() {}

MAreal IMovingObject::GetTopSpeed() {}

MAreal IMovingObject::GetBoundingRadius() {}

void BPStaticOverlaps::Reset() {
	MAint i;
}

void BPStaticOverlaps::ResetLevel(MAint level) {
	BPPairList *this;
	MAint i;
	MAint index;
	MAint elementindex;
}

CharacterInterfaces* CharacterInterfaces::CharacterInterfaces() {
	ICharacter *this;
	IMovingObject *this;
	IGetMatrix *this;
	IGetPosition *this;
	IInterface *this;
}

CharacterData* CharacterData::CharacterData() {
	MAm4 *this;
}

CAutoPtr<const IWeapon,int> CCharacter::GetWeapon() {}

CAutoPtr<IWeapon,int> CCharacter::GetWeapon() {}

ELodType CCharacter::GetLastRenderLOD() {}

bool CCharacter::WasRenderedLastFrame() {}

bool CCharacter::IsDriving() {}

CAutoPtr<IVehicle,int> CCharacter::GetVehicle() {}

CAutoPtr<const IVehicle,int> CCharacter::GetVehicle() {}

CAutoPtr<IVehicle,int> CCharacter::GetEnteringVehicle() {}

CAutoPtr<const IVehicle,int> CCharacter::GetEnteringVehicle() {}

void CCharacter::AllowShooting(bool enable) {}

void CCharacter::AllowVehicleExit(bool enable) {}

CAutoPtr<const IGetMatrix,int> CCharacter::GetAttached() {}

BPStaticOverlaps* CCharacter::GetBPStaticOverlaps() {}

void CCharacter::DeletionNotification(uint id) {
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
}

void CCharacter::SetNetworkHandle(unsigned int handle) {}

unsigned int CCharacter::GetNetworkHandle() {}

ECharacterRoles CCharacter::GetRole() {}

ECharacterType CCharacter::GetCharacterType() {}

int CCharacter::GetMaterialSubstance() {}

void CCharacter::SetMaterialSubstance(int materialSubstance) {}

void CCharacter::SetArmour(MAreal armour) {}

bool CCharacter::IsCrouching() {}

bool CCharacter::IsArrested() {}

void CCharacter::SetArrested() {}

bool CCharacter::IsFullyDecomposed() {}

PHobject* CCharacter::GetFloorObject() {}

int CCharacter::GetGroundMaterial() {}

uint32 CCharacter::GetAnimationEvents() {}

void CCharacter::DoNotUseIdleAnims(bool bYesNo) {}

void CCharacter::SetDrawShadowFlag(bool &bDrawShadow) {}

bool CCharacter::GetDrawShadowFlag() {}

void CCharacter::StartDecomposing() {}

MAv4 CCharacter::GetPosition() {}

MAreal CCharacter::GetHeading() {
	MAv4 v4;
}

MAv4 CCharacter::GetHeadingVector() {}

MAreal CCharacter::GetSpeed() {
	MAreal result;
}

MAv4 CCharacter::GetVelocity() {
	MAreal dummy;
}

float CCharacter::movingObjectWidth() {}

float CCharacter::movingObjectLength() {}

float CCharacter::movingObjectHeight() {}

MAm4 CCharacter::GetMatrix() {}

MAm4 CCharacter::GetPreviousMatrix() {}

MAv2 CCharacter::residentAreaDependantPosition() {
	MAv4 position;
	MAreal result;
	MAreal result;
	MAv2 *this;
	MAv2 result;
}

float CCharacter::residentAreaDependantRadius() {}

EVehicleDoor CCharacter::inCarStateMachineExitVehicleGetDoor(MAv4 &vExitUp, MAv4 &vExitHeading, MAv4 &vExitEnd, eCharacterOrientation &orientType, MAv4 &vVehicleUp) {}

CCharacterRendering& CCharacter::GetRenderingInfo() {}

float CCharacter::GetRandomFloat01() {}

ObserverSystem* ObserverSystem::ObserverSystem() {}

ObserverNode* ObserverSystem::TakeNode() {
	ObserverNode *node;
}

void ObserverSystem::ReturnNode(ObserverNode *node) {
	CAutoPtr<ICharacterObserver,int> *this;
}

eCharPositionType CharacterData::DoorToVehicleAnimationPosition(EVehicleDoor door) {
	eCharPositionType type;
}

EVehicleDoor CharacterData::VehicleAnimationPositionToDoor(eCharPositionType type) {
	EVehicleDoor door;
}

uint32 CharacterData::AnimationPositionToWeaponPropLocator(eCharPositionType position, eWeaponAnimType handed, CharacterAnimationState &state) {
	uint32 loc;
}

void CCharacter::Reset(MAv4 &v4Position, MAreal fHeading, ECharacterType characterType, EnumAnimCondition eCondition, ECharacterRoles eRole, MAv4 *velocity, bool strafe, CAutoPtr<IWeapon,int> weapon, MAv4 *targetPosition, CAutoPtr<ICharacter,int> targetCharacter, bool crouched, float health, bool justOutOfWater) {
	MAv4 *targetPosition;
	bool crouched;
	bool justOutOfWater;
	BPStaticOverlaps *this;
	MAint i;
	CAutoPtr<const IVehicle,int> aciv;
	IGetMatrix *p;
	IGetMatrix *p;
	IVehicle *result;
}

float CCharacter::CalculateFade() {
	MAreal fade;
}

void CCharacter::StepAnim() {}

void CCharacter::UpdateLineOfSight(float fHeading) {}

void CCharacter::ForceIdleMode() {}

void CCharacter::StepPositionAndOrientation(MAreal dt, bool bStore) {}

void CCharacter::SetMatrix(MAm4 &matrix) {}

void CCharacter::SetMatrixAndPrevious(MAm4 &matrix) {}

void CCharacter::RegisterObserver(CAutoPtr<ICharacterObserver,int> piObserver) {
	ObserverNode *newNode;
	ObserverNode *node;
}

void CCharacter::UnregisterAllObservers() {
	ObserverNode *node;
	ObserverNode *nextNode;
	ObserverNode *node;
	CAutoPtr<ICharacterObserver,int> *this;
}

void CCharacter::UnregisterObserver(CAutoPtr<ICharacterObserver,int> piObserver) {
	ObserverNode *node;
	ObserverNode *prevNode;
	CAutoPtr<ICharacterObserver,int> &lhs;
	ObserverNode *node;
	CAutoPtr<ICharacterObserver,int> *this;
}

CAutoPtr<const IMovingObject,int> CCharacter::GetMovingObject() {}

void CCharacter::NotifyObservers(ENotification eNotification, EVehicleDoor eDoor, EDetails eDetails) {
	ObserverNode *node;
	CAutoPtr<ICharacterObserver,int> *this;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
}

void CCharacter::MessageMelee(CCharacter *from) {
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
}

void CCharacter::Crouch(bool crouch, bool cower) {}

void CCharacter::SetLookTarget() {}

void CCharacter::ClearLookTarget() {}

void CCharacter::GetOutOfTheWay(bool left) {}

void CCharacter::Melee(CCharacter *target) {}

eMissionAnimationPlayingState CCharacter::IsMissionAnimationPlaying(uint32 hashCode, int slot) {
	int buffer;
}

void CCharacter::KillMissionAnimations() {
	int slot;
	int buffer;
}

bool CCharacter::ShouldPlayNewMissionAnimations() {
	int slot;
	int buffer;
}

bool CCharacter::IsHolstering() {}

bool CCharacter::IsMeleeing() {}

bool CCharacter::NeedToStepCharacter() {
	eStateMachine eRunningStateMachine;
}

CAutoPtr<IVehicle,int> CCharacter::StandingOnVehicle() {}

bool CCharacter::IsLyingDown() {}

bool CCharacter::CanMelee() {}

bool CCharacter::StepDidCollisions() {}

EVehicleDoor CCharacter::GetVehicleDoor() {}

eCharPositionType CCharacter::GetAnimationPosition() {}

eAnimCondition CCharacter::GetAnimationCondition() {}

eAnimState CCharacter::GetAnimationState() {}

bool CCharacter::SetEnteringVehicle(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor enteringDoor) {
	bool bSuccess;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
}

void CCharacter::ReleaseVehicle(bool bCancelInform) {
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
}

void CCharacter::ReleaseEnteringVehicle(bool bCancelInform) {
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	ICharacter *from;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
}

bool CCharacter::IsValidEnterVehicleByPosition(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door) {}

bool CCharacter::ExitVehicleOnCollisionResolution(bool bEnterExit, bool bKeepAnim) {}

EDriverEmbarkationState CCharacter::GetEmbarkationState() {}

EEnterExitVehicleReason CCharacter::GetEnterExitReason() {}

EEnterExitVehicleReason CCharacter::GetRequestedEnterExitReason() {}

bool CCharacter::GetWillDrive() {}

bool CCharacter::GetWillSit() {}

void CCharacter::SetTarget(CAutoPtr<CTarget,int> p_target) {}

void CCharacter::SetTarget(MAv4ref target) {}

CAutoPtr<CTarget,int> CCharacter::GetActualTarget() {}

void CCharacter::InvalidateLookAt(bool bFull) {}

bool CCharacter::CheckLookAtStillValid() {}

bool CCharacter::GetLookAtIsValid() {}

CAutoPtr<const CTarget,int> CCharacter::GetLookAtTarget() {}

bool CCharacter::CanLookAt(CAutoPtr<ICharacter,int> lookat) {}

bool CCharacter::CanLookAt(MAv4ref lookat) {}

void CCharacter::TakeImpactDamageWhileInVehicle(float damage, CAutoPtr<IVehicle,int> vehicle) {}

void CCharacter::SetMaximumPitch(MAreal fMaxPitch) {}

void CCharacter::SetPitch(MAreal fPitch) {}

MAv4 CCharacter::GetLineOfSight() {}

MAv4 CCharacter::GetLineOfSight(float fStepFraction) {}

MAreal CCharacter::GetDesiredPitch() {}

MAreal CCharacter::GetPitch() {}

MAreal CCharacter::GetMaximumPitch() {}

void CCharacter::SetLodHint(ELodHint eLodHint) {}

ELodHint CCharacter::GetLodHint() {}

bool CCharacter::IsDead() {}

bool CCharacter::IsCharacterDriving() {}

bool CCharacter::IsOnABike() {}

bool CCharacter::IsStandingOnMissionTruck() {}

bool CCharacter::IsExitingMissionTruck() {}

bool CCharacter::IsCharacterHoldingWeapon() {}

MAv4& CCharacter::SetShootPositionOffset(MAv4 &offset) {}

MAv4& CCharacter::GetShootPositionOffset() {}

MAv4& CCharacter::SetTargettablePositionOffset(MAv4 &offset) {}

MAv4 CCharacter::GetShootingCoordinatesPosition() {
	MAreal dummy;
}

bool CCharacter::CanTarget(MAv4ref target) {}

void CCharacter::Explode(MAv4 direction, float strength) {
	MAreal dummy;
}

void CCharacter::DrawWeapon(CAutoPtr<IWeapon,int> weapon) {}

void CCharacter::AimWeapon() {}

void CCharacter::HolsterWeapon() {}

EWeapons CCharacter::GetWeaponType() {}

type CCharacter::GetWeaponGadget() {}

bool CCharacter::IsDecomposing() {}

bool CCharacter::IsBallistic() {}

bool CCharacter::IsRecovering() {}

bool CCharacter::IsMeleed() {}

void CCharacter::ShootWeapon(bool hitTarget, bool checkTarget, float angularInaccuracy) {}

void CCharacter::ReloadWeapon() {}

MAreal CCharacter::GetHealth() {}

void CCharacter::SetHealth(MAreal amount) {}

bool CCharacter::IsShootingAllowed() {}

bool CCharacter::IsVehicleExitAllowed() {}

bool CCharacter::IsOnFloor() {}

bool CCharacter::IsStrafing() {}

bool CCharacter::IsAiming() {}

bool CCharacter::IsShooting() {}

bool CCharacter::IsWeaponDrawn() {}

bool CCharacter::IsWeaponRequested() {}

bool CCharacter::IsReloading() {}

eCrouchState CCharacter::GetCrouchState() {}

float CCharacter::GetWalkSpeed() {}

float CCharacter::GetRunSpeed() {}

float CCharacter::GetDashSpeed() {}

float CCharacter::GetStrafeSpeed() {}

MAv4 CCharacter::GetDesiredWalkVelocity() {
	uint128_t t1;
	uint128_t t2;
}

MAreal CCharacter::GetMaximumExitVehicleToIdleSpeed() {}

MAreal CCharacter::GetMinimumExitVehicleToBailSpeed() {}

MAreal CCharacter::GetMaximumExitVehicleBrakeSpeed() {}

bool CCharacter::IsReloadRequested() {}

void CCharacter::AttachCharacter(CAutoPtr<const IGetMatrix,int> piAttachMatrix, MAv4 &v4AttachOffset) {
	uint128_t t1;
	uint128_t t2;
	long int dummy;
}

void CCharacter::DetachCharacter() {}

MAm4 CCharacter::GetAnimationRootMatrix(HAnimClip clip, MAreal t) {
	HAnimClip clip;
}

MAm4 CCharacter::GetAnimationHeadMatrix(HAnimClip clip, MAreal t) {
	HAnimClip clip;
}

MAm4 CCharacter::GetAnimationFeetMatrix(HAnimClip clip, MAreal t) {
	HAnimClip clip;
}

MAm4 CCharacter::GetAnimationPelvisMatrix(HAnimClip clip, MAreal t) {
	HAnimClip clip;
}

bool CCharacter::InsidePhysicsObject(void *pPhysObj, MAv4ref pos, bool bFirst) {}

void CCharacter::SetGroundInfo(GroundInfo &ground_info) {}

bool CCharacter::HitBySomething(MAv4ref relative_velocity, MAv4 *relative_position, PHobject *car) {}

void CCharacter::HasBeenNormalised(MAv4 displacement) {}

void CCharacter::Annotate() {}

static void SetUpDebugOptions(CharacterData &m_data) {}

static void StepDebugOptions(CharacterData &m_data) {}

bool CCharacter::DoCollisions(SCharacterCollisionParams params, PHCharacterWorldCollisionResult &result, bool setGroundInfo) {
	bool bIsBailing;
	bool bIsTumbling;
	bool bIsFalling;
}

bool CCharacter::DoCollisions(SCharacterCollisionParams params, SCharacterCollisionResult &result, bool setGroundInfo) {
	bool bIsBailing;
	bool bIsTumbling;
	bool bIsFalling;
}

bool CCharacter::ExactlyOneObjectOnly(PHCharacterWorldCollisionResult *result) {
	PHobject *car;
	int i;
}

eStateMachine CCharacter::RunningStateMachine() {}

EVehicleDoor CCharacter::GetRequestedVehicleDoor() {}

void CCharacter::InvalidateWeapon() {}

bool CCharacter::ValidWeapon() {}

bool CCharacter::IsSkinLoaded() {}

eSkinState CCharacter::GetSkinState() {}

void CCharacter::SwapSkin(ECharacterType eCharType, int iSubstance) {
	CCharacter *this;
	int materialSubstance;
}

void void hamster::SHamsterDelete::operator()<HAnimControl>(HAnimControl *pPointer) {
	ECageType eCage;
	HAnimControl *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CCharacter, ICharacter>::Create() {}

MAm3& MAm3::operator+=(MAm3 &rhs) {
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
}

MAreal IMovingObject::GetHeading() {
	MAv4 fHeadingVector;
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

void BPPairListElementPool::FreeElement(BPPairListElement *element) {
	MAint index;
	BPPairListElementPool *this;
	MAint element;
	BPPairListElementPool *this;
	MAint element;
	MAint linkTo;
	MAint next;
}

void CharacterInterfaces::~CharacterInterfaces(int __in_chrg) {
	ICharacter *this;
	IMovingObject *this;
	IGetMatrix *this;
	IGetPosition *this;
	IInterface *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacter.cppxtaaaa() {}
