// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Character/Attack/CharacterAttackNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Attack/CharacterAttackNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// Temporaries of the PS2 constructor (stack locals passed by reference to the AI::Character::Attack::Class constructor).
// They are built as temporaries in the mem-initializer expression, so they live in the constructor's frame until the member is built.
static MAv4 &attack_ctor_position(MAv4 &&t) {
	AP_SET4(t.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	return t;
}
static HamsterRandomClass &attack_ctor_random(HamsterRandomClass &&t) {
	t.seed(0x1e22b);
	return t;
}

// 0x1b1568 Life::Node::Character::Attack::Class::Class
Life__Node__Character__Attack__Class::Life__Node__Character__Attack__Class()
	: m_AICharacterAttack(attack_ctor_position(MAv4()), attack_ctor_position(MAv4()), 0xf, 0x96, 4, 4, attack_ctor_random(HamsterRandomClass())) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// (the PS2 vtable stores have no PC equivalent; BaseLifeNode and CActorSetCollection constructors run implicitly)
	this->m_attackerActorCharacterPtr.m_pPointer = nullptr;
	this->m_attackeeCharacterActorPtr.m_pPointer = nullptr;
	this->m_currentAttackeeActorPtr.m_pPointer = nullptr;
	this->m_currentAttackeeStepsLeft = 0;
	this->m_hamsterRandom.seed(0);
	this->m_inaccuracy = 0.0f;
	AP_SET4(this->m_attackerActorCharacterTargetInitialPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_attackerActorCharacterTargetPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_attackerActorCharacterInitialGameStepIndex = 0;
	AP_SET4(this->m_attackerActorCharacterPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_attackerActorCharacterCrouch = false;
	this->m_attackerActorCharacterCrouchCower = false;
	this->m_attackerActorCharacterStrafeAndWeaponDrawn = false;
	this->m_attackerActorCharacterShootIfWeaponDrawn = false;
	this->m_attackerActorCharacterMelee = false;
}

// 0x1b1700 Life::Node::Character::Attack::Class::OnInitialise
void Life__Node__Character__Attack__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ attackerCharacterActorPtr;
	// struct CAutoPtr_ILifeActor_int_ attackeeCharacterActorPtr;
	// float accuracy;
	// uint32 t;
	// int seed;
	// int i;
	// struct ILifeActor *p;
	// float result;
	// int128_t vec1;
	CAutoPtr_ILifeActor_int_ attackerCharacterActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	CAutoPtr_ILifeActor_int_ attackeeCharacterActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	// inlined HamsterRandomClass reseed from the EE COP0 Count register (time-based, not reproducible)
	uint32 t = AP_COP0_COUNT();
	int32 constructionTime = ((ISimulation *)_7hamster_g_aSingletons[0x54])->constructionTime().time_;
	t = t - (uint32)constructionTime;
	float f = (float)(int)t * 3.390842e-09f;
	f = f * 12345.0f;
	int fi;
	// PS2 FPU: cvt.w.s saturates
	if (f >= 2147483648.0f) fi = 0x7fffffff;
	else if (f <= -2147483648.0f) fi = (int)0x80000000;
	else fi = (int)f;
	uint32 seed = (uint32)fi | 1u;
	this->m_hamsterRandom.m_index = 0;
	for (int i = 0; i <= 16; i++) {
		this->m_hamsterRandom.m_state[i] = (int)seed;
		seed = seed * 0x1e0f3u + 0x23ec4eu;
	}
	for (int i = 0x13; i >= 0; i--) {
		this->m_hamsterRandom.asInt32();
	}
	attackerCharacterActorPtr.m_pPointer = nullptr;
	if (propertyStreamPtr.m_pPointer->GetActor((char *)"Attacker Character", attackerCharacterActorPtr)) {
		this->m_attackerActorCharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(attackerCharacterActorPtr.m_pPointer);
	}
	this->m_attackeeCharacterActorPtr.m_pPointer = nullptr;
	attackeeCharacterActorPtr.m_pPointer = nullptr;
	propertyStreamPtr.m_pPointer->GetActor((char *)"Attackee Character", attackeeCharacterActorPtr);
	this->m_attackeeCharacterActorPtr.m_pPointer = static_cast<CLifeActor_Character *>(attackeeCharacterActorPtr.m_pPointer);
	propertyStreamPtr.m_pPointer->GetActorSet((char *)"Attackee Set Index", this->m_attackeeActorSet);
	float accuracy = 0.0f;
	if (propertyStreamPtr.m_pPointer->GetScalar((char *)"Accuracy", accuracy)) {
		this->m_inaccuracy = vu0_sin(accuracy * vu0_from_bits(0x3c8ef921u));
	}
}

// 0x1b18d0 Life::Node::Character::Attack::Class::OnEnable
void Life__Node__Character__Attack__Class::OnEnable(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 attackerActorCharacterPosition;
	// struct MAv4 attackeeActorCharacterPosition;
	// bool attackeeActorCharacterPositionSet;
	// struct CAutoPtr_const_ILifeActor_int_ closestAliveActorPtr;
	// uint128_t t1;
	// uint128_t t2;
	// struct Life__Node__Character__Attack__Class *pToCopy;
	// struct Life__Node__Character__Attack__Class *from;
	// struct Life__Node__Character__Attack__Class *p;
	returnWireToFire = eWire_None;
	if (this->IsEnabled() != 0) return;
	bool attackeeActorCharacterPositionSet = false;
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	MAv4 attackerActorCharacterPosition = this->m_attackerActorCharacterPtr.m_pPointer->position(gameStepIndex);
	MAv4 attackeeActorCharacterPosition = attackerActorCharacterPosition;
	CAutoPtr_const_ILifeActor_int_ attackeeActorPtr;
	attackeeActorPtr.m_pPointer = static_cast<ILifeActor *>(this->m_attackeeCharacterActorPtr.m_pPointer);
	if (attackeeActorPtr.m_pPointer != nullptr && Life__Node__Character__getActorAlive(attackeeActorPtr)) {
		attackeeActorCharacterPositionSet = true;
		attackeeActorCharacterPosition = Life__Node__Character__getActorPosition(attackeeActorPtr);
	}
	if (!attackeeActorCharacterPositionSet) {
		CAutoPtr_const_ILifeActor_int_ closestAliveActorPtr = Life__Node__Character__getClosestAliveActorPtr(this->m_attackeeActorSet, attackerActorCharacterPosition);
		if (closestAliveActorPtr.m_pPointer != nullptr) {
			attackeeActorCharacterPosition = Life__Node__Character__getActorPosition(closestAliveActorPtr);
		}
	}
	AI__Character__Attack__Class attackClass(attackerActorCharacterPosition, attackeeActorCharacterPosition, 0xf, 0x96, 4, 4, this->m_hamsterRandom);
	this->m_attackerActorCharacterInitialGameStepIndex = gameStepIndex;
	this->m_attackerActorCharacterCrouch = false;
	this->m_attackerActorCharacterCrouchCower = false;
	this->m_attackerActorCharacterStrafeAndWeaponDrawn = false;
	this->m_attackerActorCharacterShootIfWeaponDrawn = false;
	this->m_attackerActorCharacterMelee = false;
	this->m_AICharacterAttack = attackClass;
	AP_SET4(this->m_attackerActorCharacterTargetInitialPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_attackerActorCharacterTargetPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(this->m_attackerActorCharacterPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_ positionChangePerGameStepCallBackPtr;
	positionChangePerGameStepCallBackPtr.m_pPointer = static_cast<PositionChangePerGameStepCallBackClass *>(this);
	this->m_attackerActorCharacterPtr.m_pPointer->pushPositionChangePerGameStepCallBackPtr(positionChangePerGameStepCallBackPtr);
	CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_ constrainPositionChangeCallBackPtr;
	constrainPositionChangeCallBackPtr.m_pPointer = static_cast<ConstrainPositionChangeCallBackClass *>(this);
	this->m_attackerActorCharacterPtr.m_pPointer->pushConstrainPositionChangeCallBackPtr(constrainPositionChangeCallBackPtr);
	CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_ physicsObjectTypesCallBackPtr;
	physicsObjectTypesCallBackPtr.m_pPointer = static_cast<PhysicsObjectTypesCallBackClass *>(this);
	this->m_attackerActorCharacterPtr.m_pPointer->pushPhysicsObjectTypesCallBackPtr(physicsObjectTypesCallBackPtr);
	CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_ crouchCallBackPtr;
	crouchCallBackPtr.m_pPointer = static_cast<CrouchCallBackClass *>(this);
	this->m_attackerActorCharacterPtr.m_pPointer->pushCrouchCallBackPtr(crouchCallBackPtr);
	CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_ strafeAndWeaponDrawnCallBackPtr;
	strafeAndWeaponDrawnCallBackPtr.m_pPointer = static_cast<StrafeAndWeaponDrawnCallBackClass *>(this);
	this->m_attackerActorCharacterPtr.m_pPointer->pushStrafeAndWeaponDrawnCallBackPtr(strafeAndWeaponDrawnCallBackPtr);
	CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_ shootIfWeaponDrawnCallBackPtr;
	shootIfWeaponDrawnCallBackPtr.m_pPointer = static_cast<ShootIfWeaponDrawnCallBackClass *>(this);
	this->m_attackerActorCharacterPtr.m_pPointer->pushShootIfWeaponDrawnCallBackPtr(shootIfWeaponDrawnCallBackPtr);
	CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_ meleeCallBackPtr;
	meleeCallBackPtr.m_pPointer = static_cast<MeleeCallBackClass *>(this);
	this->m_attackerActorCharacterPtr.m_pPointer->pushMeleeCallBackPtr(meleeCallBackPtr);
	CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_ weaponDrawnCallBackPtr;
	weaponDrawnCallBackPtr.m_pPointer = static_cast<WeaponDrawnCallBackClass *>(this);
	this->m_attackerActorCharacterPtr.m_pPointer->pushWeaponDrawnCallBackPtr(weaponDrawnCallBackPtr);
	CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr;
	targetPositionCallBackPtr.m_pPointer = static_cast<TargetPositionCallBackClass *>(this);
	this->m_attackerActorCharacterPtr.m_pPointer->pushTargetPositionCallBackPtr(targetPositionCallBackPtr);
	CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_ targetInaccuracyCallBackPtr;
	targetInaccuracyCallBackPtr.m_pPointer = static_cast<TargetInaccuracyCallBackClass *>(this);
	this->m_attackerActorCharacterPtr.m_pPointer->pushTargetInaccuracyCallBackPtr(targetInaccuracyCallBackPtr);
}

// 0x1b1ae8 Life::Node::Character::Attack::Class::OnDisable
void Life__Node__Character__Attack__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__Attack__Class *pToCopy;
	// struct Life__Node__Character__Attack__Class *from;
	// struct Life__Node__Character__Attack__Class *p;
  long isEnabled;
  CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_
  targetInaccuracyCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_ weaponDrawnCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_ meleeCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_
  shootIfWeaponDrawnCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_
  strafeAndWeaponDrawnCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_ crouchCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_
  physicsObjectTypesCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_
  constrainPositionChangeCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_
  positionChangePerGameStepCallBackPtr;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled != 0) {
    targetInaccuracyCallBackPtr.m_pPointer = (TargetInaccuracyCallBackClass *)this;
    if (this == nullptr) {
      targetInaccuracyCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_attackerActorCharacterPtr).m_pPointer))->removeTargetInaccuracyCallBackPtr(targetInaccuracyCallBackPtr);
    targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)this;
    if (this == nullptr) {
      targetPositionCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_attackerActorCharacterPtr).m_pPointer))->removeTargetPositionCallBackPtr(targetPositionCallBackPtr);
    weaponDrawnCallBackPtr.m_pPointer = (WeaponDrawnCallBackClass *)this;
    if (this == nullptr) {
      weaponDrawnCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_attackerActorCharacterPtr).m_pPointer))->removeWeaponDrawnCallBackPtr(weaponDrawnCallBackPtr);
    meleeCallBackPtr.m_pPointer = (MeleeCallBackClass *)this;
    if (this == nullptr) {
      meleeCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_attackerActorCharacterPtr).m_pPointer))->removeMeleeCallBackPtr(meleeCallBackPtr);
    shootIfWeaponDrawnCallBackPtr.m_pPointer = (ShootIfWeaponDrawnCallBackClass *)this;
    if (this == nullptr) {
      shootIfWeaponDrawnCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_attackerActorCharacterPtr).m_pPointer))->removeShootIfWeaponDrawnCallBackPtr(shootIfWeaponDrawnCallBackPtr);
    strafeAndWeaponDrawnCallBackPtr.m_pPointer =
         (StrafeAndWeaponDrawnCallBackClass *)this;
    if (this == nullptr) {
      strafeAndWeaponDrawnCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_attackerActorCharacterPtr).m_pPointer))->removeStrafeAndWeaponDrawnCallBackPtr(strafeAndWeaponDrawnCallBackPtr);
    crouchCallBackPtr.m_pPointer = (CrouchCallBackClass *)this;
    if (this == nullptr) {
      crouchCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_attackerActorCharacterPtr).m_pPointer))->removeCrouchCallBackPtr(crouchCallBackPtr);
    physicsObjectTypesCallBackPtr.m_pPointer = (PhysicsObjectTypesCallBackClass *)this;
    if (this == nullptr) {
      physicsObjectTypesCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_attackerActorCharacterPtr).m_pPointer))->removePhysicsObjectTypesCallBackPtr(physicsObjectTypesCallBackPtr);
    constrainPositionChangeCallBackPtr.m_pPointer =
         (ConstrainPositionChangeCallBackClass *)this;
    if (this == nullptr) {
      constrainPositionChangeCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_attackerActorCharacterPtr).m_pPointer))->removeConstrainPositionChangeCallBackPtr(constrainPositionChangeCallBackPtr);
    positionChangePerGameStepCallBackPtr.m_pPointer =
         (PositionChangePerGameStepCallBackClass *)this;
    if (this == nullptr) {
      positionChangePerGameStepCallBackPtr.m_pPointer =
           (PositionChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_attackerActorCharacterPtr).m_pPointer))->removePositionChangePerGameStepCallBackPtr(positionChangePerGameStepCallBackPtr);
  }
  return;
}

// 0x1b1bc8 Life::Node::Character::Attack::Class::OnUpdate
int Life__Node__Character__Attack__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 attackerActorCharacterPosition;
	// struct MAv4 attackeeActorCharacterPosition;
	// struct MAv4 attackeeActorCharacterTargetablePosition;
	// struct MAv4 attackeeActorCharacterPositionChangePerGameStep;
	// struct MAv4 positionChangeDirectionUnit;
	// Enum__8_28228 positionChangeSpeed;
	// bool crouch;
	// bool cowerIfCrouched;
	// bool strafeAndWeaponDrawn;
	// bool shootIfWeaponDrawn;
	// bool melee;
	// struct CLifeActor_Character *p;
	// struct ILifeActor *from;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	returnWireToFire = eWire_None;
	if (this->m_attackerActorCharacterPtr.m_pPointer->numberOfGameStepsUntilUpdate() != 0) return 1;
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	MAv4 attackerActorCharacterPosition = this->m_attackerActorCharacterPtr.m_pPointer->position(gameStepIndex);
	unsigned int stepsLeft;
	if (this->m_currentAttackeeStepsLeft != 0) {
		stepsLeft = this->m_currentAttackeeStepsLeft - 1;
	} else {
		CAutoPtr_const_ILifeActor_int_ attackeeActorPtr;
		attackeeActorPtr.m_pPointer = static_cast<ILifeActor *>(this->m_attackeeCharacterActorPtr.m_pPointer);
		this->m_currentAttackeeActorPtr.m_pPointer = nullptr;
		if (attackeeActorPtr.m_pPointer != nullptr && Life__Node__Character__getActorAlive(attackeeActorPtr)) {
			this->m_currentAttackeeActorPtr.m_pPointer = static_cast<ILifeActor *>(this->m_attackeeCharacterActorPtr.m_pPointer);
		}
		if (this->m_currentAttackeeActorPtr.m_pPointer == nullptr) {
			this->m_currentAttackeeActorPtr = Life__Node__Character__getClosestAliveActorPtr(this->m_attackeeActorSet, attackerActorCharacterPosition);
		}
		stepsLeft = 0x1e;
	}
	this->m_currentAttackeeStepsLeft = stepsLeft;
	float attackerPos[4];
	memcpy(attackerPos, &attackerActorCharacterPosition, 16);
	float offset[4] = {0.0f, 0.0f, vu0_from_bits(0x40000000u), 0.0f};
	float targetable[4];
	for (int i = 0; i < 4; ++i) targetable[i] = vu0_add(attackerPos[i], offset[i]);
	MAv4 attackeeActorCharacterTargetablePosition;
	memcpy(&attackeeActorCharacterTargetablePosition, targetable, 16);
	MAv4 attackeeActorCharacterPosition = attackerActorCharacterPosition;
	MAv4 targetPositionChangePerGameStep;
	AP_SET4(targetPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	if (this->m_currentAttackeeActorPtr.m_pPointer != nullptr) {
		attackeeActorCharacterPosition = Life__Node__Character__getActorPosition(this->m_currentAttackeeActorPtr);
		attackeeActorCharacterTargetablePosition = attackeeActorCharacterPosition;
		targetPositionChangePerGameStep = Life__Node__Character__getActorPositionChangePerGameStep(this->m_currentAttackeeActorPtr);
	}
	MAv4 positionChangeDirectionUnit;
	AP_SET4(positionChangeDirectionUnit.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
	Enum__8_28228 positionChangeSpeed = none;
	bool crouch = false;
	bool cowerIfCrouched = false;
	bool strafeAndWeaponDrawn = false;
	bool shootIfWeaponDrawn = false;
	bool melee = false;
	this->m_AICharacterAttack.step(attackerActorCharacterPosition, 0xf, 0x96, 4, 6, 4, 4, this->m_hamsterRandom, attackeeActorCharacterPosition, positionChangeDirectionUnit, positionChangeSpeed, strafeAndWeaponDrawn, shootIfWeaponDrawn, crouch, cowerIfCrouched, melee);
	this->m_attackerActorCharacterInitialGameStepIndex = gameStepIndex;
	if (positionChangeSpeed == none) {
		AP_SET4(this->m_attackerActorCharacterPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	} else {
		Enum__8_28228 AICharacterSpeed = strafe;
		if (strafeAndWeaponDrawn == false) AICharacterSpeed = positionChangeSpeed;
		float speed = this->m_attackerActorCharacterPtr.m_pPointer->speed(AICharacterSpeed);
		speed = speed * vu0_from_bits(0x3c088889u);
		float dir[4];
		memcpy(dir, &positionChangeDirectionUnit, 16);
		for (int i = 0; i < 4; ++i) dir[i] = vu0_mul(dir[i], speed);
		memcpy(&this->m_attackerActorCharacterPositionChangePerGameStep, dir, 16);
	}
	this->m_attackerActorCharacterTargetPositionChangePerGameStep = targetPositionChangePerGameStep;
	this->m_attackerActorCharacterCrouchCower = cowerIfCrouched;
	this->m_attackerActorCharacterStrafeAndWeaponDrawn = strafeAndWeaponDrawn;
	this->m_attackerActorCharacterShootIfWeaponDrawn = shootIfWeaponDrawn;
	this->m_attackerActorCharacterMelee = melee;
	this->m_attackerActorCharacterCrouch = crouch;
	this->m_attackerActorCharacterTargetInitialPosition = attackeeActorCharacterTargetablePosition;
	return 1;
}

// 0x1b1e68 Life::Node::Character::Attack::Class::~Class
Life__Node__Character__Attack__Class::~Life__Node__Character__Attack__Class() {
                    /* end of inlined section */

  this->OnDisable();

  return;
}

// 0x1b1f38 Life::Node::Character::Attack::Class::lifeActorCharacterTargetPositionCallBack
struct MAv4 Life__Node__Character__Attack__Class::lifeActorCharacterTargetPositionCallBack(unsigned int gameStepIndex) {
  MAv4 MVar1;
  
  MVar1 = AI__Move__position(gameStepIndex, this->m_attackerActorCharacterInitialGameStepIndex, this->m_attackerActorCharacterTargetInitialPosition, this->m_attackerActorCharacterTargetPositionChangePerGameStep);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

