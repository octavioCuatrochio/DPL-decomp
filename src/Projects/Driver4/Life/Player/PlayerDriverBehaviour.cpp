// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Life/Player/PlayerDriverBehaviour.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Player/PlayerDriverBehaviour.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "vu0_math.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ccfc0 CPlayerDriverBehaviour::~CPlayerDriverBehaviour
CPlayerDriverBehaviour::~CPlayerDriverBehaviour() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CPlayerDriverBehaviour *pToCopy;
	// struct CPlayerDriverBehaviour *from;
	// struct CPlayerDriverBehaviour *p;
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
	struct CAutoPtr_IUserCommand_int_ me;
	me.m_pPointer = static_cast<IUserCommand *>(this);   // PS2: this+8 (null-checked)
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->UnregisterCommand(me);   // vtable[4]
	struct CAutoPtr_ICharacterObserver_int_ observer;
	observer.m_pPointer = static_cast<ICharacterObserver *>(this);   // PS2: this+4
	this->m_pCharacter.m_pPointer->UnregisterObserver(observer);   // vtable[81]
	((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->DeleteTarget(this->m_p_targetLeft);
	((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->DeleteTarget(this->m_p_targetRight);
	((CISFXServer *)_7hamster_g_aSingletons[0x6c])->GetReticuleFX()->Invalidate();
	struct void_hamster__SHamsterDelete d;
	d(this->m_piVehicleBehaviour.m_pPointer);
	this->DeleteNewPlayer();
	// ~CCharacterWeapons(&m_gunBelt) follows (member destructor)
}

// 0x1cd0e0 CPlayerDriverBehaviour::Initialise
struct CAutoPtr_IPlayerDriverBehaviour_int_ CPlayerDriverBehaviour::Initialise(struct CAutoPtr_ICharacter_int_ characterPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// EWeapons thenWeapons[6];
	// EWeapons nowWeapons[8];
	// EWeapons *pWeapons;
	// int nWeapons;
	// bool bCheat;
	// EDriverEmbarkationState eState;
	// int i;
	// uint ammo;
	// struct CPlayerDriverBehaviour *pToCopy;
	// struct CPlayerDriverBehaviour *from;
	// struct CPlayerDriverBehaviour *p;
	// struct IPlayerDriverBehaviour *from;
	this->m_pCharacter = characterPtr;
	// .rodata 0x43a168 / 0x43a180
	EWeapons thenWeapons[6] = {(EWeapons)0, (EWeapons)2, (EWeapons)3, (EWeapons)4, (EWeapons)5, (EWeapons)6};
	EWeapons nowWeapons[8] = {(EWeapons)7, (EWeapons)8, (EWeapons)9, (EWeapons)10, (EWeapons)11, (EWeapons)12, (EWeapons)13, (EWeapons)14};
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	bool bCheatActive = profile->IsCheatActive(eCheat_AllWeapons);
	bool bCheatUnlocked = ((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->IsCheatUnlocked(eCheat_AllWeapons);
	bool bCheat = bCheatActive || bCheatUnlocked;
	CProfileSettings *weaponProfile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	EWeapons *pWeapons;
	int nWeapons;
	if ((int)((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra() != 0) {   // vtable[7]
		pWeapons = nowWeapons;
		nWeapons = 8;
	} else {
		pWeapons = thenWeapons;
		nWeapons = 6;
	}
	for (int i = 0; i < nWeapons; ++i) {
		if (weaponProfile->IsWeaponUnlocked(pWeapons[i])) {
			unsigned int ammo = weaponProfile->GetWeaponAmmo(pWeapons[i]);
			this->m_gunBelt.AddWeapon(pWeapons[i], 0, i == 0);
			this->m_gunBelt.AddWeaponAmmo(pWeapons[i], ammo, 0);   // mangled (EWeapons, unsigned int, bool): false
		}
	}
	if (bCheat) {
		this->AddAllWeapons();   // vtable[13]
	}
	this->m_gunBelt.SetBestWeapon(false);
	this->m_gunBelt.SelectWeapon();
	this->m_piVehicleBehaviour.m_pPointer = nullptr;
	this->m_fLockTimer = 0.0f;
	this->m_fLookTimer = 0.0f;
	this->m_fDrawTimer = 0.0f;
	this->m_bDrawTimer = false;
	this->m_fStickXTimer = 0.0f;
	this->m_RightStickXVel = 0.0f;
	this->m_RightStickYVel = 0.0f;
	this->m_bAllowShootingOnFoot = this->m_pCharacter.m_pPointer->IsShootingAllowed();   // vtable[88]
	this->m_bNoMiniGun = false;
	EDriverEmbarkationState eState = this->m_pCharacter.m_pPointer->GetEmbarkationState();   // vtable[119]
	if (eState == EDriverEmbarkationState_Driving) {
		this->OnStartDriving();
	} else if (eState == EDriverEmbarkationState_OutOfVehicle) {
		this->OnStartWalking();
	}
	struct CAutoPtr_ICharacterObserver_int_ observer;
	observer.m_pPointer = static_cast<ICharacterObserver *>(this);   // PS2: this+4 (null-checked)
	this->m_pCharacter.m_pPointer->RegisterObserver(observer);   // vtable[80]
	this->InitialiseNewPlayer();
	this->m_p_targetLeft = ((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->CreateTarget();
	this->m_p_targetRight = ((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->CreateTarget();
	struct CAutoPtr_IUserCommand_int_ me;
	me.m_pPointer = static_cast<IUserCommand *>(this);   // PS2: this+8 (null-checked)
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->RegisterCommand(me);   // vtable[3]
	// VU0: identity built from vf0 with vmr32
	const float identity[4][4] = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}};
	for (int c = 0; c < 4; ++c) {
		memcpy(&this->m_matFreeAimOrientationLast.m_Matrix.col[c], identity[c], sizeof(identity[c]));
		memcpy(&this->m_matFreeAimOrientation.m_Matrix.col[c], identity[c], sizeof(identity[c]));
	}
	this->m_bInPause = false;
	this->m_bFreeAimOrientationSet = false;
	struct CAutoPtr_IPlayerDriverBehaviour_int_ result;
	result.m_pPointer = static_cast<IPlayerDriverBehaviour *>(this);
	return result;
}

// 0x1cd440 CPlayerDriverBehaviour::AddAllWeapons
void CPlayerDriverBehaviour::AddAllWeapons() {
  ECCMEra era;
  CCharacterWeapons *this_00;
  
  era = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->GetEra();
  this_00 = &this->m_gunBelt;
  if (era == ECCMEra_Now) {
    this_00->AddWeapon(eWeapon00_Beretta, 0x14, true);
    this_00->AddWeapon(eWeapon00_DesertEagle, 0x14, false);
    this_00->AddWeapon(eWeapon00_P90, 0x14, false);
    this_00->AddWeapon(eWeapon00_MP7, 0x14, false);
    this_00->AddWeapon(eWeapon00_Styer, 0x14, false);
    this_00->AddWeapon(eWeapon00_Bullpup, 0x14, false);
    this_00->AddWeapon(eWeapon00_HK69, 0x14, false);
    this_00->AddWeapon(eWeapon00_MiniGun, 0x14, false);
  }
  else {
    this_00->AddWeapon(eWeapon70_Revolver, 0x14, true);
    this_00->AddWeapon(eWeapon70_Magnum, 0x14, false);
    this_00->AddWeapon(eWeapon70_Uzi, 0x14, false);
    this_00->AddWeapon(eWeapon70_AR10, 0x14, false);
    this_00->AddWeapon(eWeapon70_Shotgun, 0x14, false);
    this_00->AddWeapon(eWeapon70_GrenadeLauncher, 0x14, false);
  }
  return;
}

// 0x1cd598 CPlayerDriverBehaviour::Step
void CPlayerDriverBehaviour::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float fSpeed;
	// bool bOnLand;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct CAutoPtr_IWeapon_int_ currentWeapon;
	float speed = this->m_pCharacter.m_pPointer->GetSpeed();   // vtable[7]
	if (speed < 69.0f) {
		this->m_fPlayerSpeed = this->m_fPlayerSpeed + (speed - this->m_fPlayerSpeed) * BITCAST(float, 0x3e4ccccdu);
	}
	_19CCharacterRendering_Static_bCameraMovingFast = 22.0f < this->m_fPlayerSpeed;
	bool onGround;
	if (this->m_pCharacter.m_pPointer->GetVehicle().m_pPointer != nullptr) {
		struct CAutoPtr_IVehicle_int_ v = this->m_pCharacter.m_pPointer->GetVehicle();
		struct CAutoPtr_IHandling_int_ h = v.m_pPointer->GetHandling();   // vtable[26]
		onGround = !h.m_pPointer->IsOverWater();   // vtable[36]
	} else {
		onGround = this->m_pCharacter.m_pPointer->IsOnFloor();   // vtable[84]
	}
	if (onGround) {
		this->m_vecPosLastOnGround = this->m_pCharacter.m_pPointer->GetPosition();   // vtable[3]
	}
	this->m_shotRecentlyTimer = this->m_shotRecentlyTimer + 1;
	if (this->m_pCharacter.m_pPointer->IsShooting()) {   // vtable[87]
		this->m_shotRecentlyTimer = 0;
	}
	if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer != nullptr) {   // vtable[40]
		EWeapons type = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetWeaponType();
		struct CAutoPtr_IWeapon_int_ belt = this->m_gunBelt.FindSpecificWeapon(type);
		if (belt.m_pPointer != nullptr) {
			belt.m_pPointer->SetAmmo(this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetAmmo());
			belt.m_pPointer->SetTotalAmmo(this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->totalAmmo());
		}
	}
	this->m_bInGarage = this->CheckForGarage(this->m_pCharacter, this->m_eGarage);
	if (this->m_brakingForExitVehicle) {
		this->StepBrakingForVehicleExitMode(this->m_bInGarage);
		this->AquaticCollisionCheck();
		return;
	}
	if (this->m_pCharacter.m_pPointer->GetEmbarkationState() == EDriverEmbarkationState_OutOfVehicle ||   // vtable[119]
	    this->m_pCharacter.m_pPointer->GetEmbarkationState() == EDriverEmbarkationState_AttemptingToGetIn) {
		this->StepOnFootPlayer();
	} else if (this->m_pCharacter.m_pPointer->GetEmbarkationState() == EDriverEmbarkationState_AttemptingToGetOut ||
	           this->m_pCharacter.m_pPointer->GetEmbarkationState() == EDriverEmbarkationState_GettingOut) {
		this->StepExitVehiclePlayer();
	} else {
		this->StepInVehiclePlayer();
	}
	this->AquaticCollisionCheck();
	if (this->m_piVehicleBehaviour.m_pPointer != nullptr) {
		this->m_piVehicleBehaviour.m_pPointer->Step();   // vtable[2]
	}
	if (this->m_pCharacter.m_pPointer->IsDriving()) {   // vtable[83]
		this->StepVehicleLights();
	}
}

// 0x1cd938 CPlayerDriverBehaviour::OnStartEnterVehicle
void CPlayerDriverBehaviour::OnStartEnterVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// unsigned int n;
  int iVar1;
  ICharacter *pIVar2;
  void *pvVar4;
  CAutoPtr_IVehicle_int_ CVar5;
  PlayerInVehicleInputs *pPVar6;
  int iVar7;
  
  pvVar4 = _7hamster_g_aSingletons[0x74];
  pPVar6 = &this->m_inVehicleInputs;
  iVar7 = 0;
  do {
    iVar1 = *(int *)pvVar4;
    iVar7 = iVar7 + 1;
    ((SimulationInputManager *)(pvVar4))->Reconnect(CAutoPtr_const_Input_impl_int_{(decltype(CAutoPtr_const_Input_impl_int_::m_pPointer))(pPVar6->inputs[0].input_.m_pPointer)});
    pPVar6->inputs[0].was_pressed_ = false;
    pPVar6 = (PlayerInVehicleInputs *)(pPVar6->inputs + 1);
  } while (iVar7 != 0x2c);
  pIVar2 = (this->m_pCharacter).m_pPointer;
  CVar5 = (pIVar2)->GetEnteringVehicle();
  if (CVar5.m_pPointer != (IVehicle *)0x0) {
    ((CVar5.m_pPointer))->SetPhysicsPriority(eVehicleControlHighestPlayer);
    ((CVar5.m_pPointer))->SetRenderingPriority(eVehicleControlHighestPlayer);
  }
  return;
}

// 0x1cda10 CPlayerDriverBehaviour::OnStartWalking
void CPlayerDriverBehaviour::OnStartWalking() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int n;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
  int iVar1;
  ICharacter *pIVar2;
  void *pvVar4;
  CAutoPtr_IVehicle_int_ CVar5;
  PlayerOnFootInputs *pPVar6;
  int iVar7;
  
  pvVar4 = _7hamster_g_aSingletons[0x74];
  pPVar6 = &this->m_onFootInputs;
  iVar7 = 0;
  do {
    iVar1 = *(int *)pvVar4;
    iVar7 = iVar7 + 1;
    ((SimulationInputManager *)(pvVar4))->Reconnect(CAutoPtr_const_Input_impl_int_{(decltype(CAutoPtr_const_Input_impl_int_::m_pPointer))(pPVar6->inputs[0].input_.m_pPointer)});
    pPVar6->inputs[0].was_pressed_ = false;
    pPVar6 = (PlayerOnFootInputs *)(pPVar6->inputs + 1);
  } while (iVar7 != 0x13);
  pIVar2 = (this->m_pCharacter).m_pPointer;
  this->m_fLookTimer = 0.0f;
  this->m_bDrawTimer = false;
  this->m_fDrawTimer = 0.0f;
  this->m_bNoMiniGun = false;
  if (pIVar2 != (ICharacter *)0x0) {
    (pIVar2)->SetMaximumPitch(_21CCharacterLineOfSight_MaxLOSAngle);
    pIVar2 = (this->m_pCharacter).m_pPointer;
    (pIVar2)->AllowShooting(this->m_bAllowShootingOnFoot);
    pIVar2 = (this->m_pCharacter).m_pPointer;
    CVar5 = (pIVar2)->GetVehicle();
    if (CVar5.m_pPointer != (IVehicle *)0x0) {
      ((CVar5.m_pPointer))->SetPhysicsPriority(eVehicleControlAIPhysicsActor);
      ((CVar5.m_pPointer))->SetRenderingPriority(eVehicleControlAIPhysicsActor);
    }
  }
  this->m_bStrafe = false;
  this->m_brakingForExitVehicle = false;
  this->m_bOriginalFreeAim = false;
  this->m_bDrawReticule = false;
  this->m_bUsingFreeAim = false;
  return;
}

// 0x1cdb48 CPlayerDriverBehaviour::OnStartDriving
void CPlayerDriverBehaviour::OnStartDriving() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int n;
	// creator_function_return_type p;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	if (this->m_pCharacter.m_pPointer->IsStandingOnMissionTruck()) {   // vtable[106]
		return;
	}
	IInputManager_detail *inputs = (IInputManager_detail *)_7hamster_g_aSingletons[0x74];
	for (int i = 0; i < 0x2c; ++i) {
		inputs->Reconnect(this->m_inVehicleInputs.inputs[i].input_);   // vtable[4]
		this->m_inVehicleInputs.inputs[i].was_pressed_ = false;
	}
	if (this->m_piVehicleBehaviour.m_pPointer == nullptr) {
		IPlayerVehicleBehaviour *behaviour = (IPlayerVehicleBehaviour *)hamster__CreateObject(EFactoryType_PlayerVehicleBehaviour);
		hamster__GetFactoryName(EFactoryType_PlayerVehicleBehaviour);
		CVehicleManipulator vehicle = this->m_pCharacter.m_pPointer->GetVehicle();   // vtable[70]
		struct CAutoPtr_const_CCharacter_int_ character;
		character.m_pPointer = (CCharacter *)this->m_pCharacter.m_pPointer;
		behaviour->Initialise(vehicle, character, (GAMEPAD_ID)0);   // vtable[3]
		this->m_piVehicleBehaviour.m_pPointer = behaviour;
	}
	this->m_bNoMiniGun = true;
	this->m_fLockTimer = 0.0f;
	this->m_fLookTimer = 0.0f;
	this->m_bDrawTimer = false;
	this->m_fDrawTimer = 0.0f;
	this->m_bUsingFreeAim = false;
	this->m_bDrawReticule = false;
	this->m_bStrafe = false;
	this->m_brakingForExitVehicle = false;
	if (this->m_pCharacter.m_pPointer == nullptr) {
		return;
	}
	this->m_pCharacter.m_pPointer->SetMaximumPitch(BITCAST(float, 0x3e44980au));   // vtable[58]
	this->m_bAllowShootingOnFoot = this->m_pCharacter.m_pPointer->IsShootingAllowed();   // vtable[88]
	struct CAutoPtr_IVehicle_int_ v = this->m_pCharacter.m_pPointer->GetVehicle();
	if (v.m_pPointer == nullptr) {
		return;
	}
	struct CAutoPtr_const_IVehicleSpecification_int_ spec = v.m_pPointer->GetSpecification();   // vtable[25]
	if (((CVehicleSpecification *)spec.m_pPointer)->GetVehicleClass() == (eVehicleType)0xb) {
		this->m_pCharacter.m_pPointer->AllowShooting(false);   // vtable[43]
	}
	IVehicleInteractions *vi = static_cast<IVehicleInteractions *>(v.m_pPointer);   // +8
	vi->SetPhysicsPriority((eVehiclePriority)1);
	vi->SetRenderingPriority((eVehiclePriority)1);
}

// 0x1cdd50 CPlayerDriverBehaviour::InitialiseNewPlayer
void CPlayerDriverBehaviour::InitialiseNewPlayer() {
  bool isCheatActive;
  bool isCheatUnlocked;
  
  AP_SET4((this->m_matFreeAimOrientationLast).m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_matFreeAimOrientationLast).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->m_matFreeAimOrientationLast).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->m_matFreeAimOrientationLast).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_matFreeAimOrientation).m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_matFreeAimOrientation).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->m_matFreeAimOrientation).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->m_matFreeAimOrientation).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  this->m_eGarage = eGarageNone;
  this->m_RightStickX = 0.0f;
  this->m_RightStickY = 0.0f;
  this->m_bUsingFreeAim = false;
  this->m_bStrafe = false;
  this->m_bDrawTimer = false;
  this->m_fDrawTimer = 0.0f;
  this->m_fLookTimer = 0.0f;
  this->m_fOptionalTargetTimer = 0.0f;
  this->m_bValidTarget = false;
  this->m_bOriginalFreeAim = false;
  this->m_fCharacterPitch = 0.0f;
  this->m_brakingForExitVehicle = false;
  this->m_bInGarage = false;
  this->m_crouch = false;
  this->m_playerIsStuck = false;
  this->m_bFreeAimOrientationSet = false;
  isCheatActive = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_AllWeapons);
  isCheatUnlocked = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatUnlocked(eCheat_AllWeapons);
  if (isCheatActive || isCheatUnlocked) {
    (this)->AddAllWeapons();
  }
  return;
}

// PS2 min.s / max.s (no NaN on the PS2 FPU)
static inline float PDBMin(float a, float b) {
	return (a < b) ? a : b;
}
static inline float PDBMax(float a, float b) {
	return (a > b) ? a : b;
}
// Input pressed this frame and not last frame (the PS2 inlines it)
static inline bool PDBJustPressed(struct Input &in) {
	bool pressed = false;
	if (in.input_.m_pPointer->IsPressed()) {
		pressed = in.was_pressed_ == false;
	}
	return pressed;
}

// dst = a - m.col[c], lane by lane (VU0 vsub.xyzw)
static inline void PDBSub4(struct MAv4 &dst, const struct MAv4 &a, const struct MAm4 &m, int c) {
	float va[4], vm[4], r[4];
	memcpy(va, &a.m_Vector, sizeof(va));
	memcpy(vm, &m.m_Matrix.col[c], sizeof(vm));
	for (int k = 0; k < 4; ++k) {
		r[k] = va[k] - vm[k];
	}
	memcpy(&dst.m_Vector, r, sizeof(r));
}
// vf0 - camera.col[2], then w -= 1 (vsub.xyzw vf0; vsub.w vf0): look along the camera's -z
static inline struct MAv4 PDBCameraLookDir(const struct MAm4 &camera) {
	float c[4], r[4];
	memcpy(c, &camera.m_Matrix.col[2], sizeof(c));
	r[0] = 0.0f - c[0];
	r[1] = 0.0f - c[1];
	r[2] = 0.0f - c[2];
	r[3] = (1.0f - c[3]) - 1.0f;
	struct MAv4 v;
	memcpy(&v.m_Vector, r, sizeof(r));
	return v;
}
// StepOnFootPlayer: make an optional target the character's target and face it
static void PDBSwitchToTarget(CPlayerDriverBehaviour *self, CSfxReticule *reticule, struct CAutoPtr_CTarget_int_ target) {
	reticule->Invalidate();
	self->m_pCharacter.m_pPointer->SetTarget(target);   // vtable[53]
	reticule->NewTarget(self->m_pCharacter.m_pPointer->GetActualTarget());
	struct MAv4 targetPos = self->m_pCharacter.m_pPointer->GetActualTarget().m_pPointer->GetPosition();
	struct MAm4 mat = self->m_pCharacter.m_pPointer->GetMatrix();   // vtable[4]
	struct MAv4 dir;
	PDBSub4(dir, targetPos, mat, 3);
	self->AlignPlayerToVector(dir);
}
// lock on to the character's actual target: reticule follows it, player faces it
static void PDBFaceActualTarget(CPlayerDriverBehaviour *self, CSfxReticule *reticule) {
	reticule->Invalidate();
	struct MAv4 targetPos = self->m_pCharacter.m_pPointer->GetActualTarget().m_pPointer->GetPosition();
	reticule->NewTarget(self->m_pCharacter.m_pPointer->GetActualTarget());
	struct MAm4 mat = self->m_pCharacter.m_pPointer->GetMatrix();
	struct MAv4 dir;
	PDBSub4(dir, targetPos, mat, 3);
	self->AlignPlayerToVector(dir);
}
// leave strafe / free aim and drop the target
static void PDBClearAim(CPlayerDriverBehaviour *self) {
	self->m_bStrafe = false;
	self->m_bUsingFreeAim = false;
	self->m_bCentreCamera = false;
	self->m_bOriginalFreeAim = false;
	self->m_pCharacter.m_pPointer->InvalidateTarget(true);   // vtable[56]
}
// inlined powf(x, n) for a whole n (squaring loop; the fractional-part loop is dead code)
static inline float PDBPowInt(float x, unsigned int n) {
	float result = 1.0f;
	float sq = x;
	do {
		if (n & 1) {
			result = result * sq;
		}
		n = n >> 1;
		sq = sq * sq;
	} while (n != 0);
	return result * 1.0f;
}
// stick-velocity smoothing shared by free-aim yaw and pitch
static inline void PDBSmooth(float &vel, float target, float step) {
	if ((0.0f < target) != (0.0f < vel)) {
		vel = 0.0f;
	}
	bool snap;
	if (vel < target) {
		vel = vel + step;
		snap = target < vel;
	} else {
		vel = vel - step;
		snap = vel < target;
	}
	if (snap) {
		vel = target;
	}
	if (target == 0.0f) {
		vel = 0.0f;
	}
}

// 0x1cde58 CPlayerDriverBehaviour::StepOnFootPlayer
void CPlayerDriverBehaviour::StepOnFootPlayer() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CTarget_int_ p_target;
	// float fLeftStickXOff;
	// struct MAv4 force;
	// MAreal x;
	// float fCurDev;
	// float fMinDev;
	// float fMaxDev;
	// MAreal y;
	// struct MAm4 playerMat;
	// struct MAm4 rotationMat;
	// float ACCELERATION;
	// float MIN;
	// float TOP;
	// float sign;
	// float topSpeed;
	// MAreal rresult;
	// MAreal r;
	// unsigned int y;
	// MAreal result;
	// float y;
	// unsigned int i;
	// struct MAv4 vecTarget;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAq rq;
	// struct MAm4 camera;
	// struct MAv3 flatCamZ;
	// MAreal dummy;
	// MAreal halfTheta;
	// int128_t vec1;
	// float result;
	// EVehicleDoor door;
	// struct CAutoPtr_IVehicle_int_ vehicle;
	// bool bWillDrive;
	// bool bWillSit;
	// struct MAv4 vecTar;
	// struct MAv4 vecDelta;
	// unsigned int n;
	CSfxReticule *reticule = ((CISFXServer *)_7hamster_g_aSingletons[0x6c])->GetReticuleFX();
	struct CAutoPtr_CTarget_int_ p_target = this->m_pCharacter.m_pPointer->GetActualTarget();   // vtable[55]
	this->m_bValidTarget = p_target.m_pPointer->IsValid();
	this->m_LastRightStickX = this->m_RightStickX;
	this->m_RightStickX = this->m_onFootInputs.inputs[2].input_.m_pPointer->value_;
	this->m_RightStickY = this->m_onFootInputs.inputs[3].input_.m_pPointer->value_;
	if (!((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->m_current.sController.bInvertY) {
		this->m_RightStickY = -this->m_RightStickY;
	}
	const float k09 = BITCAST(float, 0x3f666666u);   // 0.9f
	const float kFrame = BITCAST(float, 0x3c088889u);   // 1/120
	if (!this->m_bValidTarget) {
		this->m_p_targetLeft.m_pPointer->Invalidate();
		this->m_p_targetRight.m_pPointer->Invalidate();
		this->m_fStickXTimer = 0.0f;
	} else {
		if (this->m_fOptionalTargetTimer == 0.0f) {
			this->m_pCharacter.m_pPointer->GetOptionalTargets(this->m_p_targetLeft, this->m_p_targetRight);   // vtable[61]
		}
		this->m_fOptionalTargetTimer = this->m_fOptionalTargetTimer + kFrame;
		if (BITCAST(float, 0x3dcccccdu) < this->m_fOptionalTargetTimer) {
			this->m_fOptionalTargetTimer = 0.0f;
		}
		bool freeAim;
		if (!(k09 < fabsf(this->m_RightStickX))) {
			freeAim = k09 < fabsf(this->m_RightStickY);
		} else if (!(fabsf(this->m_LastRightStickX) < k09)) {
			this->m_fStickXTimer = this->m_fStickXTimer + kFrame;
			freeAim = 0.5f < this->m_fStickXTimer;
		} else {
			// flick of the right stick: switch to the optional target on that side
			freeAim = false;
			if (this->m_RightStickX < k09 && this->m_p_targetRight.m_pPointer->IsValid()) {
				PDBSwitchToTarget(this, reticule, this->m_p_targetRight);
				this->m_fOptionalTargetTimer = 0.0f;
			}
			if (BITCAST(float, 0xbf666666u) < this->m_RightStickX && this->m_p_targetLeft.m_pPointer->IsValid()) {
				PDBSwitchToTarget(this, reticule, this->m_p_targetLeft);
				this->m_fOptionalTargetTimer = 0.0f;
			}
			this->m_fStickXTimer = 0.0f;
		}
		if (freeAim) {
			this->m_bUsingFreeAim = true;
			this->m_pCharacter.m_pPointer->InvalidateTarget(true);   // vtable[56]
			this->m_fStickXTimer = 0.0f;
		}
	}
	reticule->SetOptionalTargets(this->m_p_targetLeft, this->m_p_targetRight);
	if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer == nullptr) {
		reticule->SetAccuracy(1.0f);
	} else {
		float fCurDev = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetCurrentDeviation();   // vtable[24]
		float fMinDev = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetWeaponData()->m_fMinDeviation;   // vtable[18]
		float fMaxDev = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetWeaponData()->m_fMaxDeviation;
		reticule->SetAccuracy(1.0f - (fCurDev - fMinDev) / (fMaxDev - fMinDev));
		if (this->m_bValidTarget) {
			reticule->SetSaturation(1.0f - PDBMax(PDBMin(p_target.m_pPointer->m_fTimeSinceDeath, 1.0f), 0.0f));
		}
	}
	this->m_bCentreCamera = this->m_onFootInputs.inputs[0xe].input_.m_pPointer->IsPressed();
	if (this->m_bUsingFreeAim && !this->m_pCharacter.m_pPointer->IsDead() && !this->m_bValidTarget) {   // vtable[144]
		struct MAm4 playerMat = this->m_pCharacter.m_pPointer->GetMatrix();
		struct MAm4 rotationMat;
		if (!this->m_bOriginalFreeAim) {
			rotationMat.setYRotation(this->m_RightStickX * BITCAST(float, 0xbc75c28fu));   // -0.015f
		} else {
			float sign = 1.0f;
			if (this->m_RightStickX < 0.0f) {
				sign = -sign;
			}
			float y = PDBPowInt(fabsf(this->m_RightStickX), 8) * sign * BITCAST(float, 0xbcb851ecu);   // -0.0225f
			if (y != 0.0f) {
				y = y + BITCAST(float, 0xba03126fu) * sign;   // -0.0005f
			}
			PDBSmooth(this->m_RightStickXVel, y, BITCAST(float, 0x38d1b717u));   // 0.0001f
			rotationMat.setYRotation(this->m_RightStickXVel);
		}
		playerMat *= rotationMat;
		struct MAv4 dir;
		memcpy(&dir.m_Vector, &playerMat.m_Matrix.col[2], sizeof(dir.m_Vector));
		this->AlignPlayerToVector(dir);
	}
	if (PDBJustPressed(this->m_onFootInputs.inputs[8])) {
		this->m_crouch = !this->m_crouch;
	}
	this->m_pCharacter.m_pPointer->Crouch(this->m_crouch, false);   // vtable[27]
	this->m_pCharacter.m_pPointer->CheckTargetStillValid(true);   // vtable[57]
	bool armed = false;
	if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer != nullptr) {
		armed = !this->m_pCharacter.m_pPointer->IsDead();
	}
	if (armed) {
		if (this->m_onFootInputs.inputs[7].input_.m_pPointer->IsPressed() &&
		    !this->m_pCharacter.m_pPointer->IsHolstering() &&   // vtable[99]
		    !this->m_pCharacter.m_pPointer->IsStandingOnMissionTruck()) {   // vtable[106]
			this->m_bStrafe = true;
			this->m_bCentreCamera = true;
			if (PDBJustPressed(this->m_onFootInputs.inputs[7])) {
				if (this->m_pCharacter.m_pPointer->LockOn()) {   // vtable[60]
					this->m_bUsingFreeAim = false;
					this->m_bOriginalFreeAim = false;
					PDBFaceActualTarget(this, reticule);
					this->m_fOptionalTargetTimer = 0.0f;
				} else {
					this->m_bUsingFreeAim = true;
					struct MAm4 camera = GameCamera::GetInstance()->GetCameraMatrix();
					this->AlignPlayerToVector(PDBCameraLookDir(camera));
				}
			} else if (!this->m_bValidTarget) {
				this->m_bUsingFreeAim = true;
			}
			this->m_fLockTimer = 0.0f;
		} else if (!this->m_bOriginalFreeAim) {
			bool enterFreeAim = this->m_pCharacter.m_pPointer->IsStandingOnMissionTruck();
			if (!enterFreeAim && PDBJustPressed(this->m_onFootInputs.inputs[0xc]) && !this->m_bValidTarget) {
				enterFreeAim = true;
			}
			if (enterFreeAim) {
				this->m_fLockTimer = 0.0f;
				this->m_bOriginalFreeAim = true;
				this->m_bStrafe = true;
				this->m_bCentreCamera = true;
				this->m_bUsingFreeAim = true;
				struct MAm4 camera = GameCamera::GetInstance()->GetCameraMatrix();
				this->AlignPlayerToVector(PDBCameraLookDir(camera));
			} else {
				this->m_fLockTimer = this->m_fLockTimer + kFrame;
				if (BITCAST(float, 0x3ecccccdu) < this->m_fLockTimer) {   // 0.4f
					this->m_bStrafe = false;
					this->m_bUsingFreeAim = false;
					this->m_bCentreCamera = false;
					this->m_pCharacter.m_pPointer->InvalidateTarget(true);
				}
			}
		} else if (PDBJustPressed(this->m_onFootInputs.inputs[0xc]) && !this->m_pCharacter.m_pPointer->IsStandingOnMissionTruck()) {
			PDBClearAim(this);
		}
	} else if (!this->m_pCharacter.m_pPointer->IsWeaponRequested()) {   // vtable[90]
		PDBClearAim(this);
	}
	if (this->m_pCharacter.m_pPointer->IsBallistic() || this->m_pCharacter.m_pPointer->IsMeleed()) {   // vtable[96], [97]
		PDBClearAim(this);
	}
	{
		float x = this->m_onFootInputs.inputs[0].input_.m_pPointer->value_;
		float y = this->m_onFootInputs.inputs[1].input_.m_pPointer->value_;
		if (!this->m_bStrafe) {
			// dead zone: |y| <= 0.2890625 -> 0, the rest rescaled
			if (y < -0.2890625f) {
				y = (y + 0.2890625f) * BITCAST(float, 0x3fb40b41u);
			} else if (0.2890625f < y) {
				y = (y - 0.2890625f) * BITCAST(float, 0x3fb40b41u);
			} else {
				y = 0.0f;
			}
		}
		// stick vector (x lane = -y, z lane = x)
		float stick[4] = {-y, 0.0f, x, 0.0f};
		float len = sqrtf(((stick[0] * stick[0] + stick[1] * stick[1]) + stick[2] * stick[2]) + stick[3] * stick[3]);
		struct MAv4 velocity;
		if (BITCAST(float, 0x3a83126fu) < len) {   // 0.001f
			float inv = 1.0f / len;
			for (int k = 0; k < 4; ++k) {
				stick[k] = stick[k] * inv;
			}
			float halfTheta = maATan2(stick[0], stick[2]) * 0.5f;
			// rq = rotation about +y by 2*halfTheta (axis normalised by VU0 rsqrt)
			float axis[4] = {0.0f, 1.0f, 0.0f, 0.0f};
			float q = 1.0f / sqrtf((axis[0] * axis[0] + axis[1] * axis[1]) + axis[2] * axis[2]);
			for (int k = 0; k < 4; ++k) {
				axis[k] = axis[k] * q;
			}
			float s = vu0_sin(halfTheta);
			float c = vu0_cos(halfTheta);
			float rqv[4] = {axis[0] * s, axis[1] * s, axis[2] * s, 1.0f * c};
			struct MAq rq;
			memcpy(&rq.m_Quaternion, rqv, sizeof(rqv));
			struct MAm4 camera = GameCamera::GetInstance()->GetCameraMatrix();
			float cz[4], flat[4];
			memcpy(cz, &camera.m_Matrix.col[2], sizeof(cz));
			flat[0] = 0.0f + (0.0f - cz[0]);
			flat[1] = 0.0f;
			flat[2] = 0.0f + (0.0f - cz[2]);
			flat[3] = 0.0f;
			float fq = 1.0f / sqrtf((flat[0] * flat[0] + flat[1] * flat[1]) + flat[2] * flat[2]);
			for (int k = 0; k < 4; ++k) {
				flat[k] = flat[k] * fq;
			}
			struct MAv3 flatCamZ;
			memcpy(&flatCamZ.m_Vector, flat, sizeof(flat));
			struct MAv3 rotated = flatCamZ.rotate(rq);
			float r[4];
			memcpy(r, &rotated.m_Vector, sizeof(r));
			float force[4] = {(r[0] * len) * 1.0f, (r[1] * len) * 1.0f, (r[2] * len) * 1.0f, 0.0f};
			float dash = this->m_pCharacter.m_pPointer->GetDashSpeed();   // vtable[112]
			for (int k = 0; k < 4; ++k) {
				force[k] = force[k] * dash;
			}
			memcpy(&velocity.m_Vector, force, sizeof(force));
		} else {
			const float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			memcpy(&velocity.m_Vector, zero, sizeof(zero));
		}
		this->m_pCharacter.m_pPointer->Walk(velocity, this->m_bStrafe, false);   // vtable[25]
	}
	if (PDBJustPressed(this->m_onFootInputs.inputs[0xd]) && !this->m_pCharacter.m_pPointer->IsStandingOnMissionTruck()) {
		this->m_pCharacter.m_pPointer->HolsterWeapon();   // vtable[36]
		PDBClearAim(this);
	}
	CCharacterWeapons *gunBelt = &this->m_gunBelt;
	if (this->m_onFootInputs.inputs[0x11].input_.m_pPointer->IsPressed()) {
		if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer == nullptr) {
			if (PDBJustPressed(this->m_onFootInputs.inputs[0x11])) {
				if (gunBelt->GetWeapon().m_pPointer == nullptr || this->m_pCharacter.m_pPointer->CanMelee()) {   // vtable[104]
					((CCharacter *)this->m_pCharacter.m_pPointer)->Melee((CCharacter *)nullptr);
				} else {
					this->m_pCharacter.m_pPointer->DrawWeapon(gunBelt->GetWeapon());   // vtable[34]
				}
			}
		} else {
			bool fire = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->IsAutomatic();   // vtable[17]
			if (!fire) {
				fire = PDBJustPressed(this->m_onFootInputs.inputs[0x11]);
			}
			if (fire) {
				EWeapons beltType = gunBelt->GetWeapon().m_pPointer->GetWeaponType();   // vtable[14]
				if (beltType != this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetWeaponType()) {
					this->m_pCharacter.m_pPointer->DrawWeapon(gunBelt->GetWeapon());
				} else {
					bool empty = false;
					if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetAmmo() == 0) {   // vtable[12]
						empty = !this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->CanReload();   // vtable[7]
					}
					if (empty) {
						gunBelt->SetBestWeapon(false);
						gunBelt->SelectWeapon();
						this->m_pCharacter.m_pPointer->DrawWeapon(gunBelt->GetWeapon());
					}
					this->m_pCharacter.m_pPointer->ShootWeapon(true, true, 0.0f);   // vtable[41]
				}
			}
		}
	}
	if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer == nullptr &&
	    (PDBJustPressed(this->m_onFootInputs.inputs[7]) || this->m_pCharacter.m_pPointer->IsStandingOnMissionTruck())) {
		this->m_pCharacter.m_pPointer->DrawWeapon(gunBelt->GetWeapon());
		if (this->m_pCharacter.m_pPointer->LockOn()) {
			this->m_bUsingFreeAim = false;
			this->m_bOriginalFreeAim = false;
			PDBFaceActualTarget(this, reticule);
			this->m_fOptionalTargetTimer = 0.0f;
		} else {
			struct MAm4 camera = GameCamera::GetInstance()->GetCameraMatrix();
			this->AlignPlayerToVector(PDBCameraLookDir(camera));
			this->m_bUsingFreeAim = true;
		}
	}
	this->m_bDrawReticule = false;
	if (gunBelt->GetWeapon().m_pPointer != nullptr && (this->m_bUsingFreeAim || this->m_bStrafe)) {
		this->m_bDrawReticule = true;
	}
	if (PDBJustPressed(this->m_onFootInputs.inputs[9])) {
		gunBelt->ToggleWeapon(false);
		gunBelt->SelectWeapon();
	}
	if (PDBJustPressed(this->m_onFootInputs.inputs[10])) {
		gunBelt->ToggleWeapon(true);
		gunBelt->SelectWeapon();
	}
	if (PDBJustPressed(this->m_onFootInputs.inputs[11])) {
		this->m_pCharacter.m_pPointer->ReloadWeapon();   // vtable[42]
	}
	{
		bool reload = false;
		if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer != nullptr &&
		    this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetAmmo() == 0) {
			reload = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->CanReload();
		}
		if (reload) {
			this->m_pCharacter.m_pPointer->ReloadWeapon();
		}
	}
	if (PDBJustPressed(this->m_onFootInputs.inputs[0x10])) {
		if (this->m_pCharacter.m_pPointer->IsStandingOnMissionTruck()) {
			this->m_pCharacter.m_pPointer->ExitVehicle((EEnterExitVehicleReason)0);   // vtable[45]
			PDBClearAim(this);
		} else {
			EVehicleDoor door = (EVehicleDoor)0;
			struct CAutoPtr_const_ICharacter_int_ me;
			me.m_pPointer = this->m_pCharacter.m_pPointer;
			struct CAutoPtr_IVehicle_int_ vehicle = FindClosestVehicleForEntry(me, door, false, true, true, true);
			if (vehicle.m_pPointer != nullptr) {
				bool bWillDrive = (unsigned int)door < 2;
				bool bWillSit = false;
				if ((int)vehicle.m_pPointer->GetSpecification().m_pPointer->GetDriveType() == 4) {   // vtable[25], [2]
					bWillSit = (unsigned int)door - 6 < 2;
				}
				this->m_pCharacter.m_pPointer->EnterVehicle(vehicle, door, bWillDrive, !bWillSit);   // vtable[44]
			}
		}
	}
	if (!this->m_bValidTarget) {
		if (this->m_bOriginalFreeAim) {
			float sign = 1.0f;
			if (this->m_RightStickY < 0.0f) {
				sign = -sign;
			}
			float p = this->m_fCharacterPitch;
			float y = PDBPowInt(this->m_RightStickY, 4) * ((BITCAST(float, 0x3f8ccccdu) - p * p) * BITCAST(float, 0x3c03126fu)) * sign;   // 1.1f, 0.008f
			PDBSmooth(this->m_RightStickYVel, y, BITCAST(float, 0x38a7c5acu));   // 0.00002f
			this->m_fCharacterPitch = this->m_fCharacterPitch + this->m_RightStickYVel;
		} else {
			float p = this->m_fCharacterPitch;
			this->m_fCharacterPitch = p + this->m_RightStickY * ((BITCAST(float, 0x3f8ccccdu) - p * p) * BITCAST(float, 0x3c75c28fu));   // 0.015f
		}
		float upper = this->m_pCharacter.m_pPointer->IsCrouching() ? BITCAST(float, 0x3dcccccdu) : 0.75f;   // vtable[147]
		this->m_fCharacterPitch = PDBMax(PDBMin(this->m_fCharacterPitch, upper), -0.75f);
		this->m_pCharacter.m_pPointer->SetPitch(this->m_fCharacterPitch);   // vtable[59]
	} else if (p_target.m_pPointer != nullptr && p_target.m_pPointer->IsValid()) {
		struct MAv4 targetPos = this->m_pCharacter.m_pPointer->GetActualTarget().m_pPointer->GetPosition();
		struct MAv4 shootPos = this->m_pCharacter.m_pPointer->GetTargettablePosition();   // vtable[134]
		float a[4], b[4], d[4];
		memcpy(a, &targetPos.m_Vector, sizeof(a));
		memcpy(b, &shootPos.m_Vector, sizeof(b));
		for (int k = 0; k < 4; ++k) {
			d[k] = a[k] - b[k];
		}
		float pitch = -maATan2(d[1], sqrtf(d[0] * d[0] + d[2] * d[2]));
		this->m_fCharacterPitch = PDBMax(PDBMin(pitch, 0.75f), -0.75f);
	}
	for (int n = 0; n < 0x13; ++n) {
		this->m_onFootInputs.inputs[n].was_pressed_ = this->m_onFootInputs.inputs[n].input_.m_pPointer->IsPressed();
	}
	if (!this->m_bUsingFreeAim) {
		this->m_bFreeAimOrientationSet = false;
	}
}

// 0x1cf778 CPlayerDriverBehaviour::AlignPlayerToVector
void CPlayerDriverBehaviour::AlignPlayerToVector(struct MAv4 vecDir) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matChar;
	// uint128_t t1;
	// uint128_t t2;
	struct MAm4 mat = this->m_pCharacter.m_pPointer->GetMatrix();   // vtable[4]
	float dir[4];
	memcpy(dir, &vecDir.m_Vector, sizeof(dir));
	dir[1] = 0.0f;   // sw $zero, 0x54($sp): the y lane (flatten); w is kept
	// VU0: len2 = ((x*x + y*y) + z*z) + w*w; Q = 1/sqrt(len2); dir *= Q (all lanes)
	float len2 = ((dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2]) + dir[3] * dir[3];
	float q = 1.0f / sqrtf(len2);
	for (int k = 0; k < 4; ++k) {
		dir[k] = dir[k] * q;
	}
	const float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	// vopmula/vopmsub: side = up x dir, w = 0
	float side[4];
	side[0] = up[1] * dir[2] - dir[1] * up[2];
	side[1] = up[2] * dir[0] - dir[2] * up[0];
	side[2] = up[0] * dir[1] - dir[0] * up[1];
	side[3] = 0.0f;
	memcpy(&mat.m_Matrix.col[0], side, sizeof(side));
	memcpy(&mat.m_Matrix.col[1], up, sizeof(up));
	memcpy(&mat.m_Matrix.col[2], dir, sizeof(dir));
	this->m_pCharacter.m_pPointer->SetMatrix(mat);   // vtable[23]
	if (this->m_bUsingFreeAim) {
		if (this->m_bFreeAimOrientationSet) {
			this->m_matFreeAimOrientationLast = this->m_matFreeAimOrientation;
		} else {
			this->m_matFreeAimOrientationLast = mat;
		}
		this->m_matFreeAimOrientation = mat;
		this->m_bFreeAimOrientationSet = true;
	} else {
		this->m_bFreeAimOrientationSet = false;
	}
	// re-read from the matrix after SetMatrix (taken by reference: the callee may have modified it)
	float fHeading = maATan2(AP_F4(mat.m_Matrix.col[2])[0], AP_F4(mat.m_Matrix.col[2])[2]);   // col2.x, col2.z
	this->m_pCharacter.m_pPointer->UpdateLineOfSight(fHeading);   // vtable[129]
}

// 0x1cf8e0 CPlayerDriverBehaviour::StepInVehiclePlayer
void CPlayerDriverBehaviour::StepInVehiclePlayer() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CTarget_int_ p_target;
	// float fInAccuracy;
	// float fCurWeaponDeviation;
	// float fMinWeaponDeviation;
	// float fMaxWeaponDeviation;
	// float fSpeedMPH;
	// float fInAccuracyWep;
	// struct CAutoPtr_IVehicle_int_ v;
	// MAreal x;
	// MAreal y;
	// MAreal maxExitVehicleBrakeSpeed;
	// MAreal ydeflection;
	// MAreal deviation;
	// unsigned int n;
	CSfxReticule *reticule = ((CISFXServer *)_7hamster_g_aSingletons[0x6c])->GetReticuleFX();
	struct CAutoPtr_CTarget_int_ p_target = this->m_pCharacter.m_pPointer->GetActualTarget();   // vtable[55]
	this->m_fCharacterPitch = 0.0f;
	float fCurWeaponDeviation = this->m_fCharacterPitch;
	if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer != nullptr) {
		fCurWeaponDeviation = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetCurrentDeviation();   // vtable[24]
	}
	float fMinWeaponDeviation;
	if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer != nullptr) {
		fMinWeaponDeviation = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetWeaponData()->m_fMinDeviation;   // vtable[18]
	} else {
		fMinWeaponDeviation = 0.0f;
	}
	float fMaxWeaponDeviation;
	if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer != nullptr) {
		fMaxWeaponDeviation = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetWeaponData()->m_fMaxDeviation;
	} else {
		fMaxWeaponDeviation = 0.0f;
	}
	if (this->m_pCharacter.m_pPointer->IsDead()) {   // vtable[144]
		if (p_target.m_pPointer->IsValid()) {
			this->m_pCharacter.m_pPointer->InvalidateTarget(true);   // vtable[56]
		}
		this->m_bValidTarget = false;
	} else {
		this->m_bValidTarget = p_target.m_pPointer->IsValid();
	}
	this->m_bDrawReticule = this->m_bValidTarget;
	if (!this->m_bValidTarget) {
		reticule->Invalidate();
	}
	float fSpeedMPH = this->m_pCharacter.m_pPointer->GetSpeed();   // vtable[7]
	float ratio = (fCurWeaponDeviation - fMinWeaponDeviation) / (fMaxWeaponDeviation - fMinWeaponDeviation);
	float fInAccuracy = PDBMax(PDBMin((fSpeedMPH * BITCAST(float, 0x40666667u)) * BITCAST(float, 0x3ca3d70au) + ratio, 1.0f), 0.0f);
	if (this->m_bValidTarget) {
		reticule->SetAccuracy(1.0f - fInAccuracy);
		reticule->SetSaturation(1.0f - PDBMax(PDBMin(p_target.m_pPointer->m_fTimeSinceDeath, 1.0f), 0.0f));
	}
	if (this->m_pCharacter.m_pPointer->IsDead()) {
		this->m_bDrawReticule = false;
	} else {
		if (PDBJustPressed(this->m_inVehicleInputs.inputs[0x15]) && this->m_pCharacter.m_pPointer->GetVehicle().m_pPointer != nullptr) {
			struct CAutoPtr_IVehicle_int_ v = this->m_pCharacter.m_pPointer->GetVehicle();
			float fSpeed = fabsf(static_cast<IMovingObject *>(v.m_pPointer)->GetSpeed());   // +4, vtable[7]
			if (!this->m_bInGarage) {
				MAreal maxExitVehicleBrakeSpeed = this->m_pCharacter.m_pPointer->GetMaximumExitVehicleBrakeSpeed();   // vtable[116]
				MAreal idleSpeed = this->m_pCharacter.m_pPointer->GetMaximumExitVehicleToIdleSpeed();   // vtable[114]
				if (fSpeed < idleSpeed || maxExitVehicleBrakeSpeed < fSpeed ||
				    this->m_pCharacter.m_pPointer->GetVehicle().m_pPointer->IsImmobilised()) {   // vtable[51]
					this->m_pCharacter.m_pPointer->ExitVehicle((EEnterExitVehicleReason)0);   // vtable[45]
				} else {
					this->m_brakingForExitVehicle = true;
				}
			} else {
				this->m_brakingForExitVehicle = true;
			}
		}
		if (!this->m_pCharacter.m_pPointer->IsShootingAllowed()) {   // vtable[88]
			goto clear_reticule;
		}
		{
			float stickY = this->m_inVehicleInputs.inputs[0x2a].input_.m_pPointer->value_;
			if (!((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->m_current.sController.bInvertY) {
				stickY = -stickY;
			}
			MAreal pitch = this->m_pCharacter.m_pPointer->GetPitch();   // vtable[142]
			MAreal maxPitch = this->m_pCharacter.m_pPointer->GetMaximumPitch();   // vtable[143]
			this->m_pCharacter.m_pPointer->SetPitch((pitch / maxPitch) * BITCAST(float, 0x3f733333u) + stickY * BITCAST(float, 0x3d4ccccdu));   // vtable[59]
		}
		{
			CCharacterWeapons *gunBelt = &this->m_gunBelt;
			if (this->m_inVehicleInputs.inputs[0x16].input_.m_pPointer->IsPressed()) {
				if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer == nullptr) {
					if (gunBelt->GetNextWeaponType() == (EWeapons)0xe) {
						gunBelt->ToggleWeapon(false);
						gunBelt->SelectWeapon();
					}
					if (PDBJustPressed(this->m_inVehicleInputs.inputs[0x16])) {
						this->m_pCharacter.m_pPointer->DrawWeapon(gunBelt->GetWeapon());   // vtable[34]
					}
				} else {
					bool fire = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->IsAutomatic();   // vtable[17]
					if (!fire) {
						fire = PDBJustPressed(this->m_inVehicleInputs.inputs[0x16]);
					}
					if (fire) {
						if (gunBelt->GetNextWeaponType() == (EWeapons)0xe) {
							gunBelt->ToggleWeapon(false);
							gunBelt->SelectWeapon();
						}
						EWeapons beltType = gunBelt->GetWeapon().m_pPointer->GetWeaponType();   // vtable[14]
						if (beltType != this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetWeaponType()) {
							this->m_pCharacter.m_pPointer->DrawWeapon(gunBelt->GetWeapon());
						} else {
							bool empty = false;
							if (this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetAmmo() == 0) {   // vtable[12]
								empty = !this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->CanReload();   // vtable[7]
							}
							if (empty) {
								gunBelt->SetBestWeapon(false);
								gunBelt->SelectWeapon();
								if (gunBelt->GetWeaponType() == (EWeapons)0xe) {
									gunBelt->ToggleWeapon(true);
									gunBelt->SelectWeapon();
								}
								this->m_pCharacter.m_pPointer->DrawWeapon(gunBelt->GetWeapon());
							} else {
								float fInAccuracyWep = fInAccuracy * fMaxWeaponDeviation + (1.0f - fInAccuracy) * fMinWeaponDeviation;
								float deviation = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetCurrentDeviation();
								this->m_pCharacter.m_pPointer->ShootWeapon(true, true, fInAccuracyWep - deviation);   // vtable[41]
							}
						}
					}
				}
				this->m_bDrawTimer = false;
				this->m_fDrawTimer = 0.0f;
			}
			if (this->m_inVehicleInputs.inputs[0x17].input_.m_pPointer->IsPressed()) {
				if (this->m_pCharacter.m_pPointer->GetWeaponType() == (EWeapons)-1) {   // vtable[37]
					if (gunBelt->GetWeaponType() == (EWeapons)0xe) {
						gunBelt->ToggleWeapon(false);
						gunBelt->SelectWeapon();
					}
					this->m_pCharacter.m_pPointer->DrawWeapon(gunBelt->GetWeapon());
					this->m_fLockTimer = BITCAST(float, 0x3ecccccdu);   // 0.4f
				} else if (PDBJustPressed(this->m_inVehicleInputs.inputs[0x17])) {
					this->m_fLockTimer = 0.0f;
					if (this->m_pCharacter.m_pPointer->LockOn()) {   // vtable[60]
						reticule->Invalidate();
						reticule->NewTarget(this->m_pCharacter.m_pPointer->GetActualTarget());
						this->m_fOptionalTargetTimer = 0.0f;
						this->m_bValidTarget = true;
					} else {
						this->m_bValidTarget = false;
					}
					this->m_fLookTimer = BITCAST(float, 0xfeffffffu);   // DAT_0043a1a0
					this->m_pCharacter.m_pPointer->AimWeapon();   // vtable[35]
				}
				this->m_bDrawTimer = false;
				this->m_fDrawTimer = 0.0f;
			}
			this->m_LastRightStickX = this->m_RightStickX;
			this->m_RightStickX = this->m_onFootInputs.inputs[2].input_.m_pPointer->value_;
			if (this->m_pCharacter.m_pPointer->GetActualTarget().m_pPointer->IsValid()) {
				if (this->m_fOptionalTargetTimer == 0.0f) {
					this->m_pCharacter.m_pPointer->GetOptionalTargets(this->m_p_targetLeft, this->m_p_targetRight);   // vtable[61]
				}
				this->m_fOptionalTargetTimer = this->m_fOptionalTargetTimer + BITCAST(float, 0x3c088889u);
				if (BITCAST(float, 0x3dcccccdu) < this->m_fOptionalTargetTimer) {
					this->m_fOptionalTargetTimer = 0.0f;
				}
				const float k09 = BITCAST(float, 0x3f666666u);
				if (fabsf(this->m_LastRightStickX) < k09 && k09 < fabsf(this->m_RightStickX)) {
					if (this->m_RightStickX < k09 && this->m_p_targetRight.m_pPointer->IsValid()) {
						reticule->Invalidate();
						this->m_pCharacter.m_pPointer->SetTarget(this->m_p_targetRight);   // vtable[53]
						reticule->NewTarget(this->m_pCharacter.m_pPointer->GetActualTarget());
						this->m_fOptionalTargetTimer = 0.0f;
						this->m_pCharacter.m_pPointer->AimWeapon();
						this->m_fLockTimer = 0.0f;
						this->m_fLookTimer = BITCAST(float, 0xfeffffffu);
						this->m_bValidTarget = true;
						this->m_bDrawTimer = false;
						this->m_fDrawTimer = 0.0f;
					}
					if (BITCAST(float, 0xbf666666u) < this->m_RightStickX && this->m_p_targetLeft.m_pPointer->IsValid()) {
						reticule->Invalidate();
						this->m_pCharacter.m_pPointer->SetTarget(this->m_p_targetLeft);
						reticule->NewTarget(this->m_pCharacter.m_pPointer->GetActualTarget());
						this->m_fOptionalTargetTimer = 0.0f;
						this->m_pCharacter.m_pPointer->AimWeapon();
						this->m_bValidTarget = true;
						this->m_fLookTimer = BITCAST(float, 0xfeffffffu);
						this->m_fLockTimer = 0.0f;
						this->m_fDrawTimer = 0.0f;
					}
				}
			} else {
				this->m_p_targetLeft.m_pPointer->Invalidate();
				this->m_p_targetRight.m_pPointer->Invalidate();
			}
			reticule->SetOptionalTargets(this->m_p_targetLeft, this->m_p_targetRight);
			if (PDBJustPressed(this->m_inVehicleInputs.inputs[0x19])) {
				gunBelt->ToggleWeapon(false);
				gunBelt->SelectWeapon();
				if (gunBelt->GetNextWeaponType() == (EWeapons)0xe) {
					gunBelt->ToggleWeapon(false);
					gunBelt->SelectWeapon();
				}
			}
			if (PDBJustPressed(this->m_inVehicleInputs.inputs[0x1a])) {
				gunBelt->ToggleWeapon(true);
				gunBelt->SelectWeapon();
				if (gunBelt->GetNextWeaponType() == (EWeapons)0xe) {
					gunBelt->ToggleWeapon(true);
					gunBelt->SelectWeapon();
				}
			}
		}
		{
			bool reload = PDBJustPressed(this->m_inVehicleInputs.inputs[0x18]);
			if (!reload && this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer != nullptr &&
			    this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->GetAmmo() == 0) {
				reload = this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer->CanReload();
			}
			if (reload) {
				this->m_pCharacter.m_pPointer->ReloadWeapon();   // vtable[42]
				this->m_bDrawTimer = false;
				this->m_fDrawTimer = 0.0f;
			}
		}
		if (this->m_fLockTimer == BITCAST(float, 0x3ecccccdu) && this->m_pCharacter.m_pPointer->IsWeaponDrawn()) {   // vtable[89]
			if (this->m_pCharacter.m_pPointer->LockOn()) {
				reticule->Invalidate();
				reticule->NewTarget(this->m_pCharacter.m_pPointer->GetActualTarget());
			}
			this->m_pCharacter.m_pPointer->AimWeapon();
			this->m_bDrawTimer = false;
			this->m_fLookTimer = BITCAST(float, 0xfeffffffu);
			this->m_fDrawTimer = 0.0f;
			this->m_fLockTimer = 0.0f;
		}
		if (this->m_fLookTimer == BITCAST(float, 0xfeffffffu)) {
			if (*(unsigned char *)&this->m_bValidTarget == 1) {
				if (this->m_pCharacter.m_pPointer->IsStrafing()) {   // vtable[85]
					this->m_pCharacter.m_pPointer->SetLookAt(p_target, BITCAST(float, 0x7f7fffffu));   // vtable[64], DAT_0043a1a4
				}
			} else {
				this->m_pCharacter.m_pPointer->InvalidateLookAt(false);   // vtable[65]
			}
			this->m_fLookTimer = 0.0f;
		}
		this->m_pCharacter.m_pPointer->CheckTargetStillValid(false);   // vtable[57]
		if (this->m_pCharacter.m_pPointer->IsAiming() || this->m_pCharacter.m_pPointer->IsStrafing()) {   // vtable[86], [85]
			this->m_bDrawTimer = false;
			this->m_fDrawTimer = 0.0f;
		}
		if (this->m_pCharacter.m_pPointer->IsReloading()) {   // vtable[91]
			this->m_bDrawTimer = false;
			this->m_fDrawTimer = 0.0f;
		} else if (!this->m_bDrawTimer) {
			if (this->m_fDrawTimer == BITCAST(float, 0x40033333u)) {   // 2.05f
				if (!this->m_pCharacter.m_pPointer->IsWeaponDrawn()) {
					this->m_fDrawTimer = 0.0f;
				}
			} else if (this->m_pCharacter.m_pPointer->IsWeaponDrawn()) {
				this->m_fDrawTimer = 0.0f;
				this->m_bDrawTimer = true;
			}
		} else {
			this->m_fDrawTimer = this->m_fDrawTimer + BITCAST(float, 0x3c088889u);
			if (BITCAST(float, 0x40033333u) <= this->m_fDrawTimer) {
				if (this->m_pCharacter.m_pPointer->IsWeaponDrawn()) {
					this->m_bDrawTimer = false;
					this->m_pCharacter.m_pPointer->HolsterWeapon();   // vtable[36]
				}
				this->m_fDrawTimer = BITCAST(float, 0x40033333u);
			}
		}
	}
clear_reticule:
	this->m_bDrawReticule = false;
	this->m_bUsingFreeAim = false;
	this->m_bStrafe = false;
	if (this->m_gunBelt.GetWeapon().m_pPointer != nullptr && this->m_pCharacter.m_pPointer->GetWeapon__c().m_pPointer != nullptr) {
		bool valid = this->m_bValidTarget;
		this->m_bStrafe = valid;
		this->m_bUsingFreeAim = !valid;
		if (!valid) {
			this->m_bDrawReticule = true;
		}
	}
	for (int n = 0; n < 0x2c; ++n) {
		this->m_inVehicleInputs.inputs[n].was_pressed_ = this->m_inVehicleInputs.inputs[n].input_.m_pPointer->IsPressed();
	}
	struct CAutoPtr_IVehicle_int_ v = this->m_pCharacter.m_pPointer->GetVehicle();
	if (v.m_pPointer == nullptr) {
		return;
	}
	struct CAutoPtr_IHandling_int_ h = v.m_pPointer->GetHandling();
	if (h.m_pPointer->IsSkidding(false) == 0.0f && h.m_pPointer->IsSkidding(true) == 0.0f) {   // vtable[12]
		return;
	}
	if (BITCAST(float, 0x3ca3d70au) < static_cast<IMovingObject *>(v.m_pPointer)->GetSpeed()) {   // 0.02f
		((CRumble *)_7hamster_g_aSingletons[0x70])->SetBumpyRoad((EPlayer)0, 0.0f);
	}
}

// 0x1d09f0 CPlayerDriverBehaviour::StepExitVehiclePlayer
void CPlayerDriverBehaviour::StepExitVehiclePlayer() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 force;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// struct MAq rotY;
	// struct MAm4 cameraM;
	// struct MAv3 flatCamZ;
	// MAreal dummy;
	// MAreal halfTheta;
	// MAreal x;
	// int128_t vec1;
	// float result;
	// unsigned int n;
  ICharacter *pIVar1;
  MAv4ref velocity;
  bool bVar3;
  GameCamera *this_00;
  PlayerOnFootInputs *pPVar4;
  int n;
  float fVar6;
  float fVar7;
  MAreal MVar8;
  float fVar9;
  float fVar10;
  unsigned __int128 auVar11;
  unsigned __int128 auVar12;
  float fVar13;
  float fVar14;
  MAm4 cameraM;
  MAv4 force;
  MAq rotY;
  MAv3 flatCamZ;
  
  fVar14 = 1.0f;
  fVar13 = 0.0f;
  fVar9 = 0.0f;
  fVar6 = ((this->m_onFootInputs).inputs[0].input_.m_pPointer)->value_;
  fVar7 = -((this->m_onFootInputs).inputs[1].input_.m_pPointer)->value_;
  fVar10 = fVar7 * fVar7 + 0.0f + fVar6 * fVar6 + 0.0f;
  if (1.1920929e-07f < fVar10) {
    fVar10 = vu0_rsqrt(1.0f, fVar10);
    MVar8 = maATan2(fVar7 * fVar10,fVar6 * fVar10);
    AP_LNSET<0,8>(auVar12, (ulong)BITCAST(int,MVar8 * 0.5f));
    AP_LNSET<8,8>(auVar12, 0);
    fVar7 = fVar14 / 1.0f;
    auVar11 = AP_VU0_SIN(auVar12);
    auVar12 = AP_VU0_COS(auVar12);
    fVar6 = AP_LN<0,4>(auVar11);
    AP_F4(rotY.m_Quaternion)[0] = fVar7 * 0.0f * fVar6;
    AP_F4(rotY.m_Quaternion)[1] = fVar7 * 1.0f * fVar6;
    AP_F4(rotY.m_Quaternion)[2] = fVar7 * 0.0f * fVar6;
    AP_F4(rotY.m_Quaternion)[3] = fVar14 * AP_LN<0,4>(auVar12);
    this_00 = GameCamera::GetInstance();
    cameraM = this_00->GetCameraMatrix();
    fVar9 = fVar9 + (fVar9 - AP_F4(cameraM.m_Matrix.col[2])[0]);
    fVar13 = fVar13 + (fVar13 - AP_F4(cameraM.m_Matrix.col[2])[2]);
    fVar6 = fVar14 / SQRT(fVar9 * fVar9 + 0.0f + fVar13 * fVar13);
    AP_F4(flatCamZ.m_Vector)[1] = fVar6 * 0.0f;
    AP_F4(flatCamZ.m_Vector)[0] = fVar9 * fVar6;
    AP_F4(flatCamZ.m_Vector)[2] = fVar13 * fVar6;
    AP_F4(flatCamZ.m_Vector)[3] = (fVar14 - fVar14) * fVar6;
    flatCamZ = ((MAv3 *)(&flatCamZ))->MAv3::rotate(rotY);
    fVar10 = 1.0f / fVar10;
    fVar13 = AP_F4(flatCamZ.m_Vector)[0];
    fVar6 = AP_F4(flatCamZ.m_Vector)[1];
    fVar7 = AP_F4(flatCamZ.m_Vector)[2];
    pIVar1 = (this->m_pCharacter).m_pPointer;
    fVar9 = (pIVar1)->GetDashSpeed()
    ;
    AP_F4(force.m_Vector)[0] = fVar13 * fVar10 * fVar14 * fVar9;
    AP_F4(force.m_Vector)[1] = fVar6 * fVar10 * fVar14 * fVar9;
    AP_F4(force.m_Vector)[2] = fVar7 * fVar10 * fVar14 * fVar9;
    AP_F4(force.m_Vector)[3] = (fVar14 - fVar14) * fVar9;
  }
  else {
    AP_F4(force.m_Vector)[0] = 0.0f;
    AP_F4(force.m_Vector)[1] = 0.0f;
    AP_F4(force.m_Vector)[2] = 0.0f;
    AP_F4(force.m_Vector)[3] = 0.0f;
  }
  pIVar1 = (this->m_pCharacter).m_pPointer;
  pPVar4 = &this->m_onFootInputs;
  AP_F4(velocity.m_Vector)[1] = AP_F4(force.m_Vector)[1];
  AP_F4(velocity.m_Vector)[0] = AP_F4(force.m_Vector)[0];
  AP_F4(velocity.m_Vector)[2] = AP_F4(force.m_Vector)[2];
  AP_F4(velocity.m_Vector)[3] = AP_F4(force.m_Vector)[3];
  n = 0;
  (pIVar1)->Walk(velocity, false, false);
  do {
    n = n + 1;
    bVar3 = ((Input_impl *)(pPVar4->inputs[0].input_.m_pPointer))->Input_impl::IsPressed();
    pPVar4->inputs[0].was_pressed_ = bVar3;
    pPVar4 = (PlayerOnFootInputs *)(pPVar4->inputs + 1);
  } while (n != 0x13);
  return;
}

// 0x1d0c60 CPlayerDriverBehaviour::StepBrakingForVehicleExitMode
void CPlayerDriverBehaviour::StepBrakingForVehicleExitMode(bool bInSide) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SVehicleManipulationPacket packet;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct MAv4 vel;
	// float absSpeed;
	// float absFwdSpeed;
	// MAreal maxExitVehicleSpeed;
	// MAreal minExitBrakeSpeed;
	// MAreal stopExitVehicleSpeed;
	// MAreal result;
	struct SVehicleManipulationPacket packet;
	packet.fThrust = 0.0f;
	packet.fSteerValue = 0.0f;
	packet.fBurnout = 0.0f;
	packet.fHornVolume = 0.0f;
	packet.fLeanFB = 0.0f;
	packet.bHandbrake = false;
	packet.bNitro = false;
	packet.bAction1 = false;
	packet.bBrakeIsPressed = false;
	struct CAutoPtr_IVehicle_int_ v = this->m_pCharacter.m_pPointer->GetVehicle();   // vtable[70]
	if (v.m_pPointer == nullptr) {
		this->m_brakingForExitVehicle = false;
		return;
	}
	struct CAutoPtr_IHandling_int_ h = v.m_pPointer->GetHandling();   // vtable[26]
	struct MAv4 velv = h.m_pPointer->GetVelocity();   // vtable[8]
	float vel[4];
	memcpy(vel, &velv.m_Vector, sizeof(vel));
	vel[3] = 0.0f;
	float speed = sqrtf(((vel[0] * vel[0] + vel[1] * vel[1]) + vel[2] * vel[2]) + vel[3] * vel[3]);
	struct MAm4 mat = static_cast<IMovingObject *>(v.m_pPointer)->GetMatrix();   // +4, vtable[4]
	float fwdAxis[4];
	memcpy(fwdAxis, &mat.m_Matrix.col[2], sizeof(fwdAxis));
	float fwd = ((vel[0] * fwdAxis[0] + vel[1] * fwdAxis[1]) + vel[2] * fwdAxis[2]) + vel[3] * fwdAxis[3];
	MAreal maxSpeed = bInSide ? this->m_pCharacter.m_pPointer->GetMaximumExitVehicleBrakeSpeed()   // vtable[116]
	                          : this->m_pCharacter.m_pPointer->GetMaximumExitVehicleToIdleSpeed();   // vtable[114]
	MAreal bailSpeed = this->m_pCharacter.m_pPointer->GetMinimumExitVehicleToBailSpeed();   // vtable[115]
	MAreal idleSpeed = bInSide ? this->m_pCharacter.m_pPointer->GetMaximumExitVehicleToIdleSpeed() : maxSpeed;
	ISendVehicleManipulationPacket *send = v.m_pPointer;
	if (!bInSide) {
		if (maxSpeed < fwd) {
			packet.bBrakeIsPressed = true;
			packet.fThrust = -0.5f;
			send->SendManipulationPacket(packet);
			packet.fThrust = -1.0f;
		} else if (fwd < -maxSpeed) {
			packet.fThrust = 1.0f;
		} else {
			packet.bHandbrake = true;
		}
		send->SendManipulationPacket(packet);
	} else if (maxSpeed < fwd) {
		packet.bBrakeIsPressed = true;
		packet.fThrust = -0.75f;
		send->SendManipulationPacket(packet);
		packet.fThrust = -1.0f;
		send->SendManipulationPacket(packet);
	} else if (fwd < -maxSpeed) {
		packet.fThrust = 1.0f;
		send->SendManipulationPacket(packet);
	} else if (bailSpeed < fwd) {
		packet.bBrakeIsPressed = true;
		packet.fThrust = BITCAST(float, 0xbe19999au);   // -0.15f
		send->SendManipulationPacket(packet);
		packet.fThrust = -0.25f;
		send->SendManipulationPacket(packet);
	} else if (fwd < -bailSpeed) {
		packet.fThrust = -0.25f;
		send->SendManipulationPacket(packet);
	} else {
		packet.bHandbrake = true;
		send->SendManipulationPacket(packet);
	}
	if (speed < idleSpeed) {
		this->m_brakingForExitVehicle = false;
		this->m_pCharacter.m_pPointer->ExitVehicle((EEnterExitVehicleReason)0);   // vtable[45]
		return;
	}
	if (this->m_inVehicleInputs.inputs[0].input_.m_pPointer->IsPressed()) {
		this->m_brakingForExitVehicle = false;
	}
	if (!(this->m_inVehicleInputs.inputs[1].input_.m_pPointer->value_ == 0.0f)) {
		this->m_brakingForExitVehicle = false;
	}
}

// attractor::AccessorObject<attractor::pred::AlwaysTrue> as the PS2 builds it inline on the stack:
// forwards every result to its collector (dpl.h's type has a reference member and no constructor)
struct PDBAlwaysTrueAccessor : public AccessorObjectBase {
	ICollector &m_collector;
	explicit PDBAlwaysTrueAccessor(ICollector &collector) : m_collector(collector) {
		__vtable = nullptr;
	}
	void AddResult(struct attractor__Base &attractor, float distSq) override {
		m_collector.AddResult(attractor, distSq);
	}
};

// 0x1d1000 CPlayerDriverBehaviour::AquaticCollisionCheck
void CPlayerDriverBehaviour::AquaticCollisionCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vecPos;
	// struct STerrainInformation *terrainInformationPtr;
	// float fKneeHeight;
	// float fIgnoreHeight;
	// struct Search SnapLocationSearch;
	// struct attractor__Nearest_SAttractorCharacterSnapToLocation_ SnapToAttractorInserter;
	// struct attractor__AccessorObject_attractor__pred__AlwaysTrue_ accessor;
	// struct MAv4 vecNewPos;
	// uint128_t t1;
	// uint128_t t2;
	struct MAv4 vecPos = this->m_pCharacter.m_pPointer->GetPosition();   // vtable[3]
	struct STerrainInformation *terrainInformationPtr = nullptr;
	((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainInformation(vecPos, terrainInformationPtr);
	float pos[4];
	memcpy(pos, &vecPos.m_Vector, sizeof(pos));
	if (!this->m_playerIsStuck) {
		if (terrainInformationPtr->fWaterHeight == -500.0f) {
			return;
		}
		if (!(pos[1] + BITCAST(float, 0x3f19999au) < terrainInformationPtr->fWaterHeight)) {   // 0.6f
			return;
		}
		if (!(terrainInformationPtr->fWaterHeight < pos[1] + 2.5f)) {
			return;
		}
	}
	this->m_playerIsStuck = false;
	struct Search snapLocationSearch;
	snapLocationSearch.m_where = this->m_vecPosLastOnGround;
	snapLocationSearch.m_type = (EAttractorType)0xa;   // EAttractorType_CharacterSnapToLocation
	snapLocationSearch.m_radius = 400.0f;
	snapLocationSearch.m_search_static_structures = true;
	snapLocationSearch.m_search_runtime_structures = false;
	// the PS2 inlines the collector's (empty) destructor: raw storage, so the PC does not call it
	alignas(attractor__Nearest_SAttractorCharacterSnapToLocation_) unsigned char inserterStorage[sizeof(attractor__Nearest_SAttractorCharacterSnapToLocation_)];
	attractor__Nearest_SAttractorCharacterSnapToLocation_ &snapToAttractorInserter =
		*new (inserterStorage) attractor__Nearest_SAttractorCharacterSnapToLocation_();
	snapToAttractorInserter.m_nearest = nullptr;
	snapToAttractorInserter.m_nearest_distSq_2d = BITCAST(float, 0x7f7fffffu);   // DAT_0043a1a8 = FLT_MAX
	PDBAlwaysTrueAccessor accessor(snapToAttractorInserter);
	((AttractorManager *)_7hamster_g_aSingletons[0x30])->FindAttractors(snapLocationSearch, accessor);
	if (snapToAttractorInserter.m_nearest == nullptr) {
		return;
	}
	alignas(wipe__fade_from_colour) unsigned char wipeStorage[sizeof(wipe__fade_from_colour)];
	wipe__fade_from_colour &fade = *new (wipeStorage) wipe__fade_from_colour();
	{
		const float colour[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		memcpy(&fade.m_colour.m_Vector, colour, sizeof(colour));
	}
	fade.m_duration = 3.0f;
	fade.m_bAdditive = false;
	((CWipeManager *)_7hamster_g_aSingletons[0xa0])->AddSpeedDependentWipe(fade, EAddWipe_Replace);
	if (this->m_pCharacter.m_pPointer->GetVehicle().m_pPointer != nullptr) {
		this->m_pCharacter.m_pPointer->GetVehicle().m_pPointer->ForceBreakdown();   // vtable[37]
	}
	struct MAv4 vecNewPos = snapToAttractorInserter.m_nearest->m_base.GetPosition();
	ICharacter *character = this->m_pCharacter.m_pPointer;
	ECharacterType characterType = character->GetCharacterType();   // vtable[151]
	ECharacterRoles eRole = this->m_pCharacter.m_pPointer->GetRole();   // vtable[150]
	float health = this->m_pCharacter.m_pPointer->GetHealth();   // vtable[121]
	struct CAutoPtr_IWeapon_int_ noWeapon;
	noWeapon.m_pPointer = nullptr;
	struct CAutoPtr_ICharacter_int_ noTarget;
	noTarget.m_pPointer = nullptr;
	character->Reset(vecNewPos, 0.0f, characterType, eACond_Default, eRole, nullptr, false, noWeapon, nullptr, noTarget, false,
	                 health, true);   // vtable[16]
	GameCamera::GetInstance()->Reset(false);
	((CCharacterSoundManager *)_7hamster_g_aSingletons[0x60])->Splash(this->m_pCharacter.m_pPointer->GetPosition());
}

// 0x1d1440 CPlayerDriverBehaviour::Reset
void CPlayerDriverBehaviour::Reset() {
  CSfxReticule *this_00;
  
  this->InitialiseNewPlayer();
  this_00 = ((CISFXServer *)(_7hamster_g_aSingletons[ESingletonType_SFXServer]))->GetReticuleFX();
  this_00->Invalidate();
  return;
}

// 0x1d1470 CPlayerDriverBehaviour::Notify
void CPlayerDriverBehaviour::Notify(ENotification eNotification, EDetails eDetails, struct CAutoPtr_ICharacter_int_ unused2, EVehicleDoor unused3) {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	(void)unused2;
	(void)unused3;
	switch ((int)eNotification) {   // jump table 0x43a240 (sltiu 8: unsigned range)
	case 0:
		this->OnStartEnterVehicle();
		break;
	case 2:
		if (this->m_piVehicleBehaviour.m_pPointer != nullptr) {
			struct void_hamster__SHamsterDelete d;
			d(this->m_piVehicleBehaviour.m_pPointer);
			this->m_piVehicleBehaviour.m_pPointer = nullptr;
		}
		this->OnStartExitVehicle();
		break;
	case 3:
		this->OnExitVehicle(eDetails);
		break;
	case 4:
		this->OnStartDriving();
		break;
	case 5:
		if (this->m_piVehicleBehaviour.m_pPointer != nullptr) {
			struct void_hamster__SHamsterDelete d;
			d(this->m_piVehicleBehaviour.m_pPointer);
			this->m_piVehicleBehaviour.m_pPointer = nullptr;
		}
		this->OnStartWalking();
		break;
	default:
		break;
	}
}

// 0x1d1538 CPlayerDriverBehaviour::OnStartExitVehicle
void CPlayerDriverBehaviour::OnStartExitVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int n;
  int iVar1;
  void *pvVar2;
  PlayerOnFootInputs *pPVar3;
  int iVar4;
  
  pvVar2 = _7hamster_g_aSingletons[0x74];
  pPVar3 = &this->m_onFootInputs;
  iVar4 = 0;
  do {
    iVar1 = *(int *)pvVar2;
    iVar4 = iVar4 + 1;
    ((SimulationInputManager *)(pvVar2))->Reconnect(CAutoPtr_const_Input_impl_int_{(decltype(CAutoPtr_const_Input_impl_int_::m_pPointer))(pPVar3->inputs[0].input_.m_pPointer)});
    pPVar3->inputs[0].was_pressed_ = false;
    pPVar3 = (PlayerOnFootInputs *)(pPVar3->inputs + 1);
  } while (iVar4 != 0x13);
  return;
}

// 0x1d15b0 CPlayerDriverBehaviour::OnExitVehicle
void CPlayerDriverBehaviour::OnExitVehicle(EDetails eDetails) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// EDetails e;
  ICharacter *pIVar1;
  CAutoPtr_IVehicle_int_ piVehicle;
  
  pIVar1 = (this->m_pCharacter).m_pPointer;
  piVehicle = (pIVar1)->GetVehicle()
  ;
  if ((piVehicle.m_pPointer != nullptr) && (eDetails != 1)) {
    this->SetVehicleLights(piVehicle, false, true);
  }
  return;
}

// 0x1d1618 CPlayerDriverBehaviour::DeleteNewPlayer
void CPlayerDriverBehaviour::DeleteNewPlayer() {
  return;
}

// 0x1d1620 CPlayerDriverBehaviour::GetCameraData
void CPlayerDriverBehaviour::GetCameraData(float &rawRightX, float &rawRightY, bool &strafing, bool &centreCamera, bool &freeAim, bool &validTarget, bool &originalFreeAim) {
  float fVar1;
  
  fVar1 = 0.0f;
  if (this->m_bInPause == false) {
    fVar1 = this->m_RightStickX;
  }
  rawRightX = fVar1;
  fVar1 = 0.0f;
  if (this->m_bInPause == false) {
    fVar1 = this->m_RightStickY;
  }
  rawRightY = fVar1;
  strafing = this->m_bStrafe;
  centreCamera = false;
  freeAim = this->m_bUsingFreeAim;
  validTarget = this->m_bValidTarget;
  originalFreeAim = this->m_bOriginalFreeAim;
  return;
}

// 0x1d1670 CPlayerDriverBehaviour::StepVehicleLights
void CPlayerDriverBehaviour::StepVehicleLights() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// MAreal nightTimeSwitchLighting;
  ICharacter *pIVar1;
  bool bVar3;
  CAutoPtr_IVehicle_int_ piVehicle;
  MAreal nightTimeLighting;
  
  pIVar1 = (this->m_pCharacter).m_pPointer;
  piVehicle = (pIVar1)->GetVehicle()
  ;
  if ((piVehicle.m_pPointer != nullptr) && (bVar3 = ((CLifeEnvironment *)(_7hamster_g_aSingletons[ESingletonType_LifeEnvironment]))->IsNightTime(), bVar3)) {
    nightTimeLighting = ((CLifeEnvironment *)(_7hamster_g_aSingletons[ESingletonType_LifeEnvironment]))->GetNightTimeLighting();
    this->SetVehicleLights(piVehicle, nightTimeLighting < 2.111111f, true);
  }
  return;
}

// 0x1d1718 CPlayerDriverBehaviour::SetVehicleLights
void CPlayerDriverBehaviour::SetVehicleLights(struct CAutoPtr_IVehicle_int_ piVehicle, bool bOn, bool bOverride) {
  if (piVehicle.m_pPointer != nullptr) {
    ((piVehicle.m_pPointer))->ActivateLamp(PST_LHEADLIGHT, bOn, bOverride);
    ((piVehicle.m_pPointer))->ActivateLamp(PST_RHEADLIGHT, bOn, bOverride);
    ((piVehicle.m_pPointer))->ActivateLamp(PST_LSIDELIGHT, bOn, bOverride);
    ((piVehicle.m_pPointer))->ActivateLamp(PST_RSIDELIGHT, bOn, bOverride);
  }
  return;
}

// 0x1d17d0 CPlayerDriverBehaviour::CheckForGarage
bool CPlayerDriverBehaviour::CheckForGarage(struct CAutoPtr_ICharacter_int_ piCharacter, eGarages &garage) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bOutOfRange;
	if (piCharacter.m_pPointer != nullptr) {
		struct MAv4 pos = piCharacter.m_pPointer->GetPosition();   // vtable[3]
		bool bOutOfRange = false;
		veditGarage__GetNearestGarage(pos, bOutOfRange);   // result unused
	}
	garage = eGarageNone;
	return false;
}

// 0x1d1820 CPlayerDriverBehaviour::ProcessCommand
void CPlayerDriverBehaviour::ProcessCommand(char *unused0, char *command) {
	// PS2 compares the first string argument ($a1)
	(void)command;
	if (strcmp(unused0, "disablepausecontrol") == 0) {
		this->m_bInPause = true;
	} else if (strcmp(unused0, "enablepausecontrol") == 0) {
		this->m_bInPause = false;
	}
}

// 0x3a8450 CPlayerDriverBehaviour::CPlayerDriverBehaviour
CPlayerDriverBehaviour::CPlayerDriverBehaviour()
	: m_gunBelt(((void)m_onFootInputs.__t21ContiguousActionArray312EInputAction6612EInputAction85Q27hamster14ESingletonType116(),
	             (void)m_inVehicleInputs.__t21ContiguousActionArray312EInputAction3912EInputAction83Q27hamster14ESingletonType116(),
	             CCharacterWeapons())) {
	// the members are built in the initialiser above, in PS2 order (vtables, onFoot, inVehicle, gunBelt)
	return;
}

// 0x3a84b0 CPlayerDriverBehaviour::HasShotRecently
bool CPlayerDriverBehaviour::HasShotRecently() {
  return this->m_shotRecentlyTimer + -600 < 0;
}

// 0x3a84c0 CPlayerDriverBehaviour::DrawReticule
bool CPlayerDriverBehaviour::DrawReticule() {
  return this->m_bDrawReticule;
}

// 0x3a84c8 CPlayerDriverBehaviour::CheckReticuleLOS
bool CPlayerDriverBehaviour::CheckReticuleLOS() {
  if ((this->m_bStrafe == false) && (this->m_bOriginalFreeAim == false)) {
    return true;
  }
  return false;
}

// 0x3a84f0 CPlayerDriverBehaviour::GetCharacter
struct CAutoPtr_ICharacter_int_ CPlayerDriverBehaviour::GetCharacter() {
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))((this->m_pCharacter).m_pPointer)};
}

// 0x3a84f8 CPlayerDriverBehaviour::GetSelectedWeapon
struct CAutoPtr_IWeapon_int_ CPlayerDriverBehaviour::GetSelectedWeapon() {
  CAutoPtr_IWeapon_int_ CVar1;
  
  CVar1 = ((CCharacterWeapons *)(&this->m_gunBelt))->CCharacterWeapons::GetWeapon();
  return CAutoPtr_IWeapon_int_{(decltype(CAutoPtr_IWeapon_int_::m_pPointer))(CVar1.m_pPointer)};
}

// 0x3a8518 CPlayerDriverBehaviour::GetGunBelt
struct CAutoPtr_CCharacterWeapons_int_ CPlayerDriverBehaviour::GetGunBelt() {
  return CAutoPtr_CCharacterWeapons_int_{(decltype(CAutoPtr_CCharacterWeapons_int_::m_pPointer))(&this->m_gunBelt)};
}

// 0x3a8520 CPlayerDriverBehaviour::InvalidateTarget
void CPlayerDriverBehaviour::InvalidateTarget() {
  ICharacter *pIVar1;
  
  pIVar1 = (this->m_pCharacter).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->InvalidateTarget(true);
  }
  return;
}

// 0x3a8558 CPlayerDriverBehaviour::PlayerIsStuck
void CPlayerDriverBehaviour::PlayerIsStuck() {
  this->m_playerIsStuck = true;
  return;
}

// 0x3a8568 CPlayerDriverBehaviour::GetLockTransparency
float CPlayerDriverBehaviour::GetLockTransparency() {
  if (this->m_bValidTarget == false) {
    return 1.0f - this->m_fLockTimer * 2.5f;
  }
  return 0.0f;
}

// 0x3a85a0 CPlayerDriverBehaviour::IsFreeAiming
bool CPlayerDriverBehaviour::IsFreeAiming() {
  return this->m_bUsingFreeAim;
}

// 0x3a85a8 CPlayerDriverBehaviour::GetFreeAimMatrix
struct MAm4 CPlayerDriverBehaviour::GetFreeAimMatrix(float fStepFraction) {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  __ret = LinearInterpolate(this->m_matFreeAimOrientationLast, this->m_matFreeAimOrientation, fStepFraction, 1, 2);
  return __ret;
}

