// STATUS: NOT STARTED

#include "PlayerDriverBehaviour.h"

struct ContiguousActionArray<EInputAction_Vehicle_Accelerate,EInputAction_Character_Shoot,ESingletonType_InputManager_Simulation> {
	static EInputAction begin;
	static EInputAction end;
private:
	static unsigned int size;
	Input inputs[44];
	
public:
	ContiguousActionArray<EInputAction_Vehicle_Accelerate,EInputAction_Character_Shoot,ESingletonType_InputManager_Simulation>& operator=();
	ContiguousActionArray();
	ContiguousActionArray();
	void Step();
	Input& operator[]();
	void Reconnect();
};

struct PlayerInVehicleInputs : ContiguousActionArray<EInputAction_Vehicle_Accelerate,EInputAction_Character_Shoot,ESingletonType_InputManager_Simulation> {
};

struct ContiguousActionArray<EInputAction_Character_Walk_BackForward,EInputAction_Simulation_End,ESingletonType_InputManager_Simulation> {
	static EInputAction begin;
	static EInputAction end;
private:
	static unsigned int size;
	Input inputs[19];
	
public:
	ContiguousActionArray<EInputAction_Character_Walk_BackForward,EInputAction_Simulation_End,ESingletonType_InputManager_Simulation>& operator=();
	ContiguousActionArray();
	ContiguousActionArray();
	void Step();
	Input& operator[]();
	void Reconnect();
};

struct PlayerOnFootInputs : ContiguousActionArray<EInputAction_Character_Walk_BackForward,EInputAction_Simulation_End,ESingletonType_InputManager_Simulation> {
};

struct SAttractorCharacterSnapToLocation {
	Base m_base;
	
	SAttractorCharacterSnapToLocation& operator=();
	SAttractorCharacterSnapToLocation();
	SAttractorCharacterSnapToLocation();
	MAv4 GetPosition();
	EAttractorType GetType();
	EAttractorSubType GetSubType();
};

struct CAutoPtr<IPlayerVehicleBehaviour,int> {
	IPlayerVehicleBehaviour *m_pPointer;
	
	CAutoPtr<IPlayerVehicleBehaviour,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IPlayerVehicleBehaviour,int>& operator=();
	IPlayerVehicleBehaviour* operator->();
	IPlayerVehicleBehaviour* operator IPlayerVehicleBehaviour *();
	bool operator<();
};

struct CPlayerDriverBehaviour : IPlayerDriverBehaviour, ICharacterObserver, IUserCommand {
private:
	PlayerOnFootInputs m_onFootInputs;
	PlayerInVehicleInputs m_inVehicleInputs;
	CCharacterWeapons m_gunBelt;
	CAutoPtr<IPlayerVehicleBehaviour,int> m_piVehicleBehaviour;
	CAutoPtr<ICharacter,int> m_pCharacter;
	float m_RightStickX;
	float m_LastRightStickX;
	float m_RightStickXVel;
	float m_RightStickY;
	float m_RightStickYVel;
	int m_shotRecentlyTimer;
	eGarages m_eGarage;
	bool m_bCentreCamera;
	bool m_bStrafe;
	bool m_bUsingFreeAim;
	bool m_bOriginalFreeAim;
	bool m_bDrawReticule;
	bool m_bValidTarget;
	float m_fLockTimer;
	float m_fLookTimer;
	float m_fCharacterPitch;
	bool m_brakingForExitVehicle;
	bool m_bDrawTimer;
	float m_fDrawTimer;
	float m_fStickXTimer;
	float m_fOptionalTargetTimer;
	bool m_bAllowShootingOnFoot;
	bool m_bNoMiniGun;
	bool m_bInGarage;
	bool m_crouch;
	bool m_bInPause;
	bool m_playerIsStuck;
	float m_fPlayerSpeed;
	MAv4 m_vecPosLastOnGround;
	CAutoPtr<CTarget,int> m_p_targetLeft;
	CAutoPtr<CTarget,int> m_p_targetRight;
	MAm4 m_matFreeAimOrientation;
	MAm4 m_matFreeAimOrientationLast;
	bool m_bFreeAimOrientationSet;
	
public:
	CPlayerDriverBehaviour& operator=();
	CPlayerDriverBehaviour();
	CPlayerDriverBehaviour();
	/* vtable[1] */ virtual CPlayerDriverBehaviour(CPlayerDriverBehaviour*, int, void);
	/* vtable[4] */ virtual CAutoPtr<IPlayerDriverBehaviour,int> Initialise(CAutoPtr<ICharacter,int> characterPtr);
	/* vtable[2] */ virtual void Step();
	/* vtable[3] */ virtual void Reset();
	/* vtable[5] */ virtual void GetCameraData(float &rawRightX, float &rawRightY, bool &strafing, bool &centreCamera, bool &freeAim, bool &validTarget, bool &originalFreeAim);
	/* vtable[13] */ virtual void AddAllWeapons();
	/* vtable[12] */ virtual bool HasShotRecently();
	/* vtable[6] */ virtual bool DrawReticule();
	/* vtable[7] */ virtual bool CheckReticuleLOS();
	/* vtable[9] */ virtual CAutoPtr<ICharacter,int> GetCharacter();
	/* vtable[10] */ virtual CAutoPtr<IWeapon,int> GetSelectedWeapon();
	/* vtable[11] */ virtual CAutoPtr<CCharacterWeapons,int> GetGunBelt();
	/* vtable[14] */ virtual void InvalidateTarget();
	/* vtable[17] */ virtual void PlayerIsStuck();
	/* vtable[2] */ virtual void Notify(ENotification eNotification, EDetails eDetails);
	/* vtable[8] */ virtual float GetLockTransparency();
	/* vtable[15] */ virtual bool IsFreeAiming();
	/* vtable[16] */ virtual MAm4 GetFreeAimMatrix(float fStepFraction);
private:
	void OnStartEnterVehicle();
	void OnStartExitVehicle();
	void OnStartWalking();
	void OnStartDriving();
	void OnExitVehicle(EDetails eDetails);
	void InitialiseNewPlayer();
	void DeleteNewPlayer();
	void StepOnFootPlayer();
	void StepInVehiclePlayer();
	void StepExitVehiclePlayer();
	void StepVehicleLights();
	void SetVehicleLights(CAutoPtr<IVehicle,int> piVehicle, bool bOn, bool bOverride);
	void StepBrakingForVehicleExitMode(bool bInSide);
	void AquaticCollisionCheck();
	void AlignPlayerToVector(MAv4 vecDir);
	bool CheckForGarage(CAutoPtr<ICharacter,int> piCharacter, eGarages &garage);
	/* vtable[2] */ virtual void ProcessCommand(char *command);
};

struct SHamsterObject_OnHeap<CPlayerDriverBehaviour,hamster::EFactoryType,EFactoryType_PlayerDriverBehaviour,IPlayerDriverBehaviour> {
	SHamsterObject_OnHeap<CPlayerDriverBehaviour,hamster::EFactoryType,EFactoryType_PlayerDriverBehaviour,IPlayerDriverBehaviour>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CPlayerDriverBehaviour,hamster::EFactoryType,EFactoryType_PlayerDriverBehaviour,IPlayerDriverBehaviour>,hamster::SHamsterObject_InCage<CPlayerDriverBehaviour,hamster::EFactoryType,EFactoryType_PlayerDriverBehaviour,IPlayerDriverBehaviour,ECageType_End> > : SHamsterObject_OnHeap<CPlayerDriverBehaviour,hamster::EFactoryType,EFactoryType_PlayerDriverBehaviour,IPlayerDriverBehaviour> {
};

struct CHamsterObject<CPlayerDriverBehaviour,hamster::EFactoryType,EFactoryType_PlayerDriverBehaviour,IPlayerDriverBehaviour,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CPlayerDriverBehaviour,hamster::EFactoryType,EFactoryType_PlayerDriverBehaviour,IPlayerDriverBehaviour>,hamster::SHamsterObject_InCage<CPlayerDriverBehaviour,hamster::EFactoryType,EFactoryType_PlayerDriverBehaviour,IPlayerDriverBehaviour,ECageType_End> > {
};

struct CFactory<CPlayerDriverBehaviour,EFactoryType_PlayerDriverBehaviour,ECageType_End> : CHamsterObject<CPlayerDriverBehaviour,hamster::EFactoryType,EFactoryType_PlayerDriverBehaviour,IPlayerDriverBehaviour,ECageType_End> {
};

struct Nearest<SAttractorCharacterSnapToLocation> : ICollector {
	SAttractorCharacterSnapToLocation *m_nearest;
	float m_nearest_distSq_2d;
	
	Nearest<SAttractorCharacterSnapToLocation>& operator=();
	Nearest();
	/* vtable[1] */ virtual Nearest(Nearest<SAttractorCharacterSnapToLocation>*, int, void);
	Nearest();
	/* vtable[2] */ virtual void AddResult(Base &attractor, float distSq_2d);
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

__vtbl_ptr_type attractor::Nearest<SAttractorCharacterSnapToLocation> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Nearest<SAttractorCharacterSnapToLocation>::~Nearest,
		/* .__delta2 = */ -31264
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Nearest<SAttractorCharacterSnapToLocation>::AddResult,
		/* .__delta2 = */ -31048
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CPlayerDriverBehaviour::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::~CPlayerDriverBehaviour,
		/* .__delta2 = */ -12352
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::ProcessCommand,
		/* .__delta2 = */ 6176
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CPlayerDriverBehaviour::ICharacterObserver virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::~CPlayerDriverBehaviour,
		/* .__delta2 = */ -12352
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::Notify,
		/* .__delta2 = */ 5232
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CPlayerDriverBehaviour virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::~CPlayerDriverBehaviour,
		/* .__delta2 = */ -12352
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::Step,
		/* .__delta2 = */ -10856
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::Reset,
		/* .__delta2 = */ 5184
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::Initialise,
		/* .__delta2 = */ -12064
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::GetCameraData,
		/* .__delta2 = */ 5664
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::DrawReticule,
		/* .__delta2 = */ -31552
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::CheckReticuleLOS,
		/* .__delta2 = */ -31544
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::GetLockTransparency,
		/* .__delta2 = */ -31384
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::GetCharacter,
		/* .__delta2 = */ -31504
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::GetSelectedWeapon,
		/* .__delta2 = */ -31496
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::GetGunBelt,
		/* .__delta2 = */ -31464
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::HasShotRecently,
		/* .__delta2 = */ -31568
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::AddAllWeapons,
		/* .__delta2 = */ -11200
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::InvalidateTarget,
		/* .__delta2 = */ -31456
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::IsFreeAiming,
		/* .__delta2 = */ -31328
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::GetFreeAimMatrix,
		/* .__delta2 = */ -31320
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerDriverBehaviour::PlayerIsStuck,
		/* .__delta2 = */ -31400
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type wipe::fade_from_colour virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::~fade_from_colour,
		/* .__delta2 = */ -10360
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Step,
		/* .__delta2 = */ -10312
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Draw,
		/* .__delta2 = */ -10248
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult,
		/* .__delta2 = */ -3864
	},
	/* [2] = */ {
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
CFactory<CPlayerDriverBehaviour,EFactoryType_PlayerDriverBehaviour,ECageType_End> factory_playerDriverBehaviour;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void CPlayerDriverBehaviour::~CPlayerDriverBehaviour(int __in_chrg) {
	CPlayerDriverBehaviour *pToCopy;
	CPlayerDriverBehaviour *from;
	CPlayerDriverBehaviour *p;
	CPlayerDriverBehaviour *pToCopy;
	CPlayerDriverBehaviour *from;
	CPlayerDriverBehaviour *p;
	SHamsterDelete d;
	IPlayerDriverBehaviour *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

CAutoPtr<IPlayerDriverBehaviour,int> CPlayerDriverBehaviour::Initialise(CAutoPtr<ICharacter,int> characterPtr) {
	EWeapons thenWeapons[6];
	EWeapons nowWeapons[8];
	EWeapons *pWeapons;
	int nWeapons;
	bool bCheat;
	EDriverEmbarkationState eState;
	int i;
	uint ammo;
	CPlayerDriverBehaviour *pToCopy;
	CPlayerDriverBehaviour *from;
	CPlayerDriverBehaviour *p;
	CPlayerDriverBehaviour *pToCopy;
	CPlayerDriverBehaviour *from;
	CPlayerDriverBehaviour *p;
	CPlayerDriverBehaviour *pToCopy;
	CPlayerDriverBehaviour *from;
	CPlayerDriverBehaviour *p;
	IPlayerDriverBehaviour *from;
}

void CPlayerDriverBehaviour::AddAllWeapons() {}

void CPlayerDriverBehaviour::Step() {
	float fSpeed;
	bool bOnLand;
	CAutoPtr<IVehicle,int> piVehicle;
	CAutoPtr<IWeapon,int> currentWeapon;
}

void CPlayerDriverBehaviour::OnStartEnterVehicle() {
	CAutoPtr<IVehicle,int> piVehicle;
	unsigned int n;
}

void CPlayerDriverBehaviour::OnStartWalking() {
	unsigned int n;
	CAutoPtr<IVehicle,int> piVehicle;
}

void CPlayerDriverBehaviour::OnStartDriving() {
	unsigned int n;
	creator_function_return_type p;
	CAutoPtr<IVehicle,int> piVehicle;
}

void CPlayerDriverBehaviour::InitialiseNewPlayer() {}

void CPlayerDriverBehaviour::StepOnFootPlayer() {
	CAutoPtr<CTarget,int> p_target;
	float fLeftStickXOff;
	MAv4 force;
	MAreal x;
	MAreal x;
	MAreal x;
	float fCurDev;
	float fMinDev;
	float fMaxDev;
	MAreal x;
	MAreal y;
	MAm4 playerMat;
	MAm4 rotationMat;
	float ACCELERATION;
	float MIN;
	float TOP;
	float sign;
	float topSpeed;
	MAreal rresult;
	MAreal r;
	unsigned int y;
	MAreal x;
	MAreal result;
	float y;
	MAreal x;
	MAreal result;
	unsigned int i;
	MAreal x;
	MAv4 vecTarget;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAq rq;
	MAm4 camera;
	MAv3 flatCamZ;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAq *this;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAv3 *this;
	MAreal dummy;
	MAreal dummy;
	MAv4 vecTarget;
	EVehicleDoor door;
	CAutoPtr<IVehicle,int> vehicle;
	bool bWillDrive;
	bool bWillSit;
	float sign;
	float topSpeed;
	MAreal rresult;
	MAreal r;
	unsigned int y;
	MAreal x;
	MAreal result;
	float y;
	MAreal x;
	MAreal result;
	unsigned int i;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal x;
	MAreal y;
	MAv4 vecTar;
	MAv4 vecDelta;
	MAv4 *this;
	unsigned int n;
}

void CPlayerDriverBehaviour::AlignPlayerToVector(MAv4 vecDir) {
	MAm4 matChar;
	uint128_t t1;
	uint128_t t2;
}

void CPlayerDriverBehaviour::StepInVehiclePlayer() {
	CAutoPtr<CTarget,int> p_target;
	float fInAccuracy;
	float fCurWeaponDeviation;
	float fMinWeaponDeviation;
	float fMaxWeaponDeviation;
	float fSpeedMPH;
	float fInAccuracyWep;
	CAutoPtr<IVehicle,int> v;
	MAreal x;
	MAreal y;
	MAreal maxExitVehicleBrakeSpeed;
	MAreal ydeflection;
	MAreal deviation;
	MAreal x;
	MAreal x;
	unsigned int n;
}

void CPlayerDriverBehaviour::StepExitVehiclePlayer() {
	MAv4 force;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAq rotY;
	MAm4 cameraM;
	MAv3 flatCamZ;
	MAreal result;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAq *this;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAv3 *this;
	MAreal dummy;
	MAreal dummy;
	unsigned int n;
}

void CPlayerDriverBehaviour::StepBrakingForVehicleExitMode(bool bInSide) {
	SVehicleManipulationPacket packet;
	CAutoPtr<IVehicle,int> piVehicle;
	MAv4 vel;
	float absSpeed;
	float absFwdSpeed;
	MAreal maxExitVehicleSpeed;
	MAreal minExitBrakeSpeed;
	MAreal stopExitVehicleSpeed;
	MAreal result;
}

void CPlayerDriverBehaviour::AquaticCollisionCheck() {
	MAv4 vecPos;
	STerrainInformation *terrainInformationPtr;
	float fKneeHeight;
	float fIgnoreHeight;
	Search SnapLocationSearch;
	Nearest<SAttractorCharacterSnapToLocation> SnapToAttractorInserter;
	AccessorObject<attractor::pred::AlwaysTrue> accessor;
	MAv4 vecNewPos;
	uint128_t t1;
	uint128_t t2;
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

fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent) {
	void *new_node;
	Allocator<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	wipe_pair pair;
	void *place;
	fade_from_colour &_ctor_arg;
	IWipe &_ctor_arg;
	IInterface &_ctor_arg;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
}

ContiguousActionArray<EInputAction_Character_Walk_BackForward,EInputAction_Simulation_End,ESingletonType_InputManager_Simulation>* __t21ContiguousActionArray312EInputAction6612EInputAction85Q27hamster14ESingletonType116() {
	unsigned int n;
}

ContiguousActionArray<EInputAction_Vehicle_Accelerate,EInputAction_Character_Shoot,ESingletonType_InputManager_Simulation>* __t21ContiguousActionArray312EInputAction3912EInputAction83Q27hamster14ESingletonType116() {
	unsigned int n;
}

CPlayerDriverBehaviour* CPlayerDriverBehaviour::CPlayerDriverBehaviour() {
	IPlayerDriverBehaviour *this;
	IInterface *this;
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

MAv3 MAv3::rotate(MAq &q) {}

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

MAm4& MAm4::operator*=(MAm4 &rhs) {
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

void SLifeEventDebugging::Reset() {}

void wipe::fade_from_colour::~fade_from_colour(int __in_chrg) {
	IWipe *this;
	IInterface *this;
}

bool wipe::fade_from_colour::Step() {}

void wipe::fade_from_colour::Draw(WipeDrawHelper &helper) {}

bool CPlayerDriverBehaviour::HasShotRecently() {}

bool CPlayerDriverBehaviour::DrawReticule() {}

bool CPlayerDriverBehaviour::CheckReticuleLOS() {}

CAutoPtr<ICharacter,int> CPlayerDriverBehaviour::GetCharacter() {}

CAutoPtr<IWeapon,int> CPlayerDriverBehaviour::GetSelectedWeapon() {}

CAutoPtr<CCharacterWeapons,int> CPlayerDriverBehaviour::GetGunBelt() {}

void CPlayerDriverBehaviour::InvalidateTarget() {}

void CPlayerDriverBehaviour::PlayerIsStuck() {}

float CPlayerDriverBehaviour::GetLockTransparency() {}

bool CPlayerDriverBehaviour::IsFreeAiming() {}

MAm4 CPlayerDriverBehaviour::GetFreeAimMatrix(float fStepFraction) {}

void CPlayerDriverBehaviour::Reset() {}

void CPlayerDriverBehaviour::Notify(ENotification eNotification, EDetails eDetails) {
	SHamsterDelete d;
	SHamsterDelete d;
}

void CPlayerDriverBehaviour::OnStartExitVehicle() {
	unsigned int n;
}

void CPlayerDriverBehaviour::OnExitVehicle(EDetails eDetails) {
	CAutoPtr<IVehicle,int> piVehicle;
	EDetails e;
}

void CPlayerDriverBehaviour::DeleteNewPlayer() {}

void CPlayerDriverBehaviour::GetCameraData(float &rawRightX, float &rawRightY, bool &strafing, bool &centreCamera, bool &freeAim, bool &validTarget, bool &originalFreeAim) {}

void CPlayerDriverBehaviour::StepVehicleLights() {
	CAutoPtr<IVehicle,int> piVehicle;
	MAreal nightTimeSwitchLighting;
}

void CPlayerDriverBehaviour::SetVehicleLights(CAutoPtr<IVehicle,int> piVehicle, bool bOn, bool bOverride) {}

void attractor::Nearest<SAttractorCharacterSnapToLocation>::~Nearest(int __in_chrg) {
	ICollector *this;
	IInterface *this;
}

bool CPlayerDriverBehaviour::CheckForGarage(CAutoPtr<ICharacter,int> piCharacter, eGarages &garage) {
	bool bOutOfRange;
}

void CPlayerDriverBehaviour::ProcessCommand(char *command) {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

void void hamster::SHamsterDelete::operator()<IPlayerVehicleBehaviour>(IPlayerVehicleBehaviour *pPointer) {
	ECageType eCage;
	IPlayerVehicleBehaviour *ptr;
	ECageType eCage;
}

fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddSpeedDependentWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType) {}

void attractor::Nearest<SAttractorCharacterSnapToLocation>::AddResult(Base &attractor, float distSq_2d) {
	Base &rhs;
}

void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq) {}

creator_function_return_type hamster::CHamsterObjectCreator<CPlayerDriverBehaviour, IPlayerDriverBehaviour>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Player_PlayerDriverBehaviour.cppuAaaaa() {}
