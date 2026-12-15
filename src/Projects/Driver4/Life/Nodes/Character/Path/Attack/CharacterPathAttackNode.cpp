// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Character/Path/Attack/CharacterPathAttackNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Path/Attack/CharacterPathAttackNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x1aea48 Life::Node::Character::PathAttack::getAttackPosition
void Life__Node__Character__PathAttack__getAttackPosition(Enum__239_18818 distanceMode, struct MAv4 &actorCharacterPosition, struct MAv4 &attackActorCharacterPosition, struct Life__Actor__Path__Class &actorPath, struct Life__Node__Character__Section__Class &actorPathSection, struct MAv4 &returnAttackPosition, float &returnAttackActorPathParameter) {
	// locals in the PS2 build (incl. inlined callees):
	// float farthestActorPathParameterWithinSection;
	// struct MAv4 farthestActorPathPositionWithinSection;
	// struct MAv4 toFarthestActorPathPositionWithinSectionDirection;
	// struct MAv4 toFarthestActorPathPositionWithinSectionDirectionUnit;
	// float toFarthestActorPathPositionWithinSectionDistanceSquared;
	// float toFarthestActorPathPositionWithinSectionDistance;
	// float reciprocalToFarthestActorPathPositionWithinSectionDistance;
	// uint128_t t1;
	// uint128_t t2;
	// float closestActorPathParameterWithinSection;
	// struct MAv4 closestActorPathPositionWithinSection;
	// struct MAv4 toClosestActorPathPositionWithinSectionDirection;
	// struct MAv4 toClosestActorPathPositionWithinSectionDirectionUnit;
	// float toClosestActorPathPositionWithinSectionDistanceSquared;
	// float toClosestActorPathPositionWithinSectionDistance;
	// float reciprocalToClosestActorPathPositionWithinSectionDistance;
	auto *actorCharacterPosition__p = &actorCharacterPosition;
	auto *attackActorCharacterPosition__p = &attackActorCharacterPosition;
	auto *actorPath__p = &actorPath;
	auto *actorPathSection__p = &actorPathSection;
	auto *returnAttackPosition__p = &returnAttackPosition;
	auto *returnAttackActorPathParameter__p = &returnAttackActorPathParameter;
  float fVar1;
  float fVar2;
  float fVar3;
  MAv4 farthestActorPathPositionWithinSection;
  MAv4 toFarthestActorPathPositionWithinSectionDirection;
  MAv4 toFarthestActorPathPositionWithinSectionDirectionUnit;
  float farthestActorPathParameterWithinSection;
  float toFarthestActorPathPositionWithinSectionDistanceSquared;
  float toFarthestActorPathPositionWithinSectionDistance;
  float reciprocalToFarthestActorPathPositionWithinSectionDistance;
  MAv4 closestActorPathPositionWithinSection;
  MAv4 toClosestActorPathPositionWithinSectionDirection;
  MAv4 toClosestActorPathPositionWithinSectionDirectionUnit;
  float closestActorPathParameterWithinSection;
  float toClosestActorPathPositionWithinSectionDistanceSquared;
  float toClosestActorPathPositionWithinSectionDistance;
  float reciprocalToClosestActorPathPositionWithinSectionDistance;
  
  fVar1 = AP_F4(actorCharacterPosition__p->m_Vector)[1];
  fVar2 = AP_F4(actorCharacterPosition__p->m_Vector)[2];
  fVar3 = AP_F4(actorCharacterPosition__p->m_Vector)[3];
  AP_F4(returnAttackPosition__p->m_Vector)[0] = AP_F4(actorCharacterPosition__p->m_Vector)[0];
  AP_F4(returnAttackPosition__p->m_Vector)[1] = fVar1;
  AP_F4(returnAttackPosition__p->m_Vector)[2] = fVar2;
  AP_F4(returnAttackPosition__p->m_Vector)[3] = fVar3;
  *returnAttackActorPathParameter__p = 0.0f;
  if ((distanceMode == closest) || (distanceMode != farthest)) {
    AP_F4(toClosestActorPathPositionWithinSectionDirection.m_Vector)[0] = 0.0f;
    AP_F4(toClosestActorPathPositionWithinSectionDirection.m_Vector)[1] = 0.0f;
    AP_F4(toClosestActorPathPositionWithinSectionDirection.m_Vector)[2] = 0.0f;
    AP_F4(toClosestActorPathPositionWithinSectionDirection.m_Vector)[3] = 0.0f;
    AP_F4(toClosestActorPathPositionWithinSectionDirectionUnit.m_Vector)[0] = 0.0f;
    AP_F4(toClosestActorPathPositionWithinSectionDirectionUnit.m_Vector)[1] = 0.0f;
    AP_F4(toClosestActorPathPositionWithinSectionDirectionUnit.m_Vector)[2] = 1.0f;
    AP_F4(toClosestActorPathPositionWithinSectionDirectionUnit.m_Vector)[3] = 0.0f;
    reciprocalToClosestActorPathPositionWithinSectionDistance = 0.0f;
    closestActorPathParameterWithinSection = 0.0f;
    toClosestActorPathPositionWithinSectionDistanceSquared = 0.0f;
    toClosestActorPathPositionWithinSectionDistance = 0.0f;
    AP_F4(closestActorPathPositionWithinSection.m_Vector)[0] = 0.0f;
    AP_F4(closestActorPathPositionWithinSection.m_Vector)[1] = 0.0f;
    AP_F4(closestActorPathPositionWithinSection.m_Vector)[2] = 0.0f;
    AP_F4(closestActorPathPositionWithinSection.m_Vector)[3] = 1.0f;
    Life__Node__Character__Section__closestActorPathDataWithinSection(*actorPath__p, *actorPathSection__p, *attackActorCharacterPosition__p, closestActorPathParameterWithinSection, closestActorPathPositionWithinSection, toClosestActorPathPositionWithinSectionDirection, toClosestActorPathPositionWithinSectionDirectionUnit, toClosestActorPathPositionWithinSectionDistanceSquared, toClosestActorPathPositionWithinSectionDistance, reciprocalToClosestActorPathPositionWithinSectionDistance);
  }
  else {
    AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0] = *returnAttackActorPathParameter__p;
    AP_F4(toFarthestActorPathPositionWithinSectionDirectionUnit.m_Vector)[2] = 1.0f;
    AP_F4(farthestActorPathPositionWithinSection.m_Vector)[3] = 1.0f;
    AP_F4(farthestActorPathPositionWithinSection.m_Vector)[1] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    AP_F4(farthestActorPathPositionWithinSection.m_Vector)[2] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    AP_F4(toFarthestActorPathPositionWithinSectionDirection.m_Vector)[0] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    AP_F4(toFarthestActorPathPositionWithinSectionDirection.m_Vector)[1] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    AP_F4(toFarthestActorPathPositionWithinSectionDirection.m_Vector)[2] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    AP_F4(toFarthestActorPathPositionWithinSectionDirection.m_Vector)[3] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    AP_F4(toFarthestActorPathPositionWithinSectionDirectionUnit.m_Vector)[0] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    AP_F4(toFarthestActorPathPositionWithinSectionDirectionUnit.m_Vector)[1] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    AP_F4(toFarthestActorPathPositionWithinSectionDirectionUnit.m_Vector)[3] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    farthestActorPathParameterWithinSection = AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    toFarthestActorPathPositionWithinSectionDistanceSquared =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    toFarthestActorPathPositionWithinSectionDistance =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    reciprocalToFarthestActorPathPositionWithinSectionDistance =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    Life__Node__Character__Section__farthestActorPathDataWithinSection(*actorPath__p, *actorPathSection__p, *attackActorCharacterPosition__p, farthestActorPathParameterWithinSection, farthestActorPathPositionWithinSection, toFarthestActorPathPositionWithinSectionDirection, toFarthestActorPathPositionWithinSectionDirectionUnit, toFarthestActorPathPositionWithinSectionDistanceSquared, toFarthestActorPathPositionWithinSectionDistance, reciprocalToFarthestActorPathPositionWithinSectionDistance);
    closestActorPathParameterWithinSection = farthestActorPathParameterWithinSection;
    AP_F4(closestActorPathPositionWithinSection.m_Vector)[0] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[0];
    AP_F4(closestActorPathPositionWithinSection.m_Vector)[1] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[1];
    AP_F4(closestActorPathPositionWithinSection.m_Vector)[2] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[2];
    AP_F4(closestActorPathPositionWithinSection.m_Vector)[3] =
         AP_F4(farthestActorPathPositionWithinSection.m_Vector)[3];
  }
  AP_F4(returnAttackPosition__p->m_Vector)[0] = AP_F4(closestActorPathPositionWithinSection.m_Vector)[0];
  AP_F4(returnAttackPosition__p->m_Vector)[1] = AP_F4(closestActorPathPositionWithinSection.m_Vector)[1];
  AP_F4(returnAttackPosition__p->m_Vector)[2] = AP_F4(closestActorPathPositionWithinSection.m_Vector)[2];
  AP_F4(returnAttackPosition__p->m_Vector)[3] = AP_F4(closestActorPathPositionWithinSection.m_Vector)[3];
  *returnAttackActorPathParameter__p = closestActorPathParameterWithinSection;
  return;
}

// 0x1aeba0 Life::Node::Character::PathAttack::Class::Class
Life__Node__Character__PathAttack__Class::Life__Node__Character__PathAttack__Class() : m_actorPathSection(0.0f, 1.0f) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm (0x1aeba0); PS2 vtable stores: no PC equivalent
	AP_SET4(this->m_initialActorCharacterTargetPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_delayedAttackPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_initialActorCharacterPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_actorCharacterTargetPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(this->m_actorCharacterPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_actorCharacterPtr.m_pPointer = nullptr;
	this->m_actorPathPtr.m_pPointer = nullptr;
	this->m_attackActorPtr.m_pPointer = nullptr;
	this->m_distanceMode = Enum__239_18818__numberOf;
	this->m_hamsterRandom.seed(0);
	this->m_initialActorCharacterHeading = 0.0f;
	this->m_collisionType = (ECollisionType)2;
	this->m_speedMetersPerGameStep = 0.0f;
	this->m_speedMetersPerActorCharacterUpdate = 0.0f;
	this->m_actorPathParameterIncrementPerActorCharacterUpdate = 0.0f;
	this->m_delayDistanceSquared = 0.0f;
	this->m_delayedDestinationActorPathParameter = 0.0f;
	this->m_inaccuracy = 0.0f;
	this->m_physicsObjectType = (EPhysicsObjectTypes)4;
	this->m_delay = true;
	this->m_initialGameStepIndex = 0;
	this->m_pathLock = true;
	this->m_loop = true;
}

// 0x1aed08 Life::Node::Character::PathAttack::Class::OnInitialise
void Life__Node__Character__PathAttack__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterActorPtr;
	// struct CAutoPtr_ILifeActor_int_ pathActorPtr;
	// float actorPathParameterArray[2];
	// struct CAutoPtr_ILifeActor_int_ attackActorPtr;
	// int distanceMode;
	// int pathLock;
	// int loop;
	// float accuracy;
	// int flags;
	// struct ILifeActor *p;
	// struct ILifeActor *from;
	// struct MAv4 actorPathStartPosition;
	// MAreal result;
	// uint32 t;
	// int seed;
	// int i;
	// float result;
	// int128_t vec1;
	// Hand-written from the asm (0x1aed08)
	CLifePropertyStream *stream = propertyStreamPtr.m_pPointer;
	CAutoPtr_ILifeActor_int_ characterActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	characterActorPtr.m_pPointer = nullptr;
	if (!stream->GetActor((char *)"Character", characterActorPtr)) return;
	this->m_actorCharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(characterActorPtr.m_pPointer);
	CAutoPtr_ILifeActor_int_ pathActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	pathActorPtr.m_pPointer = nullptr;
	if (!stream->GetActor((char *)"Path", pathActorPtr)) return;
	this->m_actorPathPtr.m_pPointer = static_cast<Life__Actor__Path__Class *>(pathActorPtr.m_pPointer);
	float actorPathParameterArray[2] = {0.0f, 0.0f};
	if (!stream->GetScalar((char *)"Start Path Parameter", actorPathParameterArray[0])) return;
	if (!stream->GetScalar((char *)"End Path Parameter", actorPathParameterArray[1])) return;
	Life__Node__Character__Section__Class section(actorPathParameterArray[0], actorPathParameterArray[1]);
	this->m_actorPathSection = section;
	this->m_attackActorPtr.m_pPointer = nullptr;
	CAutoPtr_ILifeActor_int_ attackActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	attackActorPtr.m_pPointer = nullptr;
	stream->GetActor((char *)"Attack", attackActorPtr);
	this->m_attackActorPtr.m_pPointer = attackActorPtr.m_pPointer;
	stream->GetActorSet((char *)"Attack Set Index", this->m_attackActorSet);
	int distanceMode = 0;
	stream->GetEnum((char *)"Distance Mode", distanceMode);
	this->m_distanceMode = Enum__239_18818__closest;
	if (distanceMode != 0 && distanceMode == 1) this->m_distanceMode = farthest;
	int pathLock = 0;
	stream->GetEnum((char *)"Path Lock", pathLock);
	int loop = 0;
	this->m_pathLock = pathLock == 0;
	stream->GetEnum((char *)"Loop", loop);
	this->m_loop = loop == 0;
	if (this->m_loop && this->m_pathLock) {
		MAv4 actorPathStartPosition = this->m_actorPathPtr.m_pPointer->position((AIExtremityEnum)0);
		MAv4 actorPathEndPosition = this->m_actorPathPtr.m_pPointer->position((AIExtremityEnum)1);
		const float *a = AP_F4(actorPathEndPosition.m_Vector);
		const float *b = AP_F4(actorPathStartPosition.m_Vector);
		float d[4];
		for (int l = 0; l < 4; l++) { d[l] = a[l] - b[l]; d[l] = d[l] * d[l]; }
		float distanceSquared = ((d[0] + d[1]) + d[2]) + d[3];
		if (0.0025000002f < distanceSquared) this->m_loop = false;
	}
	float strafeSpeed = this->m_actorCharacterPtr.m_pPointer->strafeSpeed();
	float perStep = strafeSpeed * 0.008333334f;
	float perUpdate = perStep * 4.0f;
	this->m_speedMetersPerGameStep = perStep;
	this->m_speedMetersPerActorCharacterUpdate = perUpdate;
	this->m_actorPathParameterIncrementPerActorCharacterUpdate = perUpdate * this->m_actorPathPtr.m_pPointer->m_reciprocalLength;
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
	float accuracy = 0.0f;
	stream->GetScalar((char *)"Accuracy", accuracy);
	float inaccuracy = vu0_sin(accuracy * 0.017452778f);
	this->m_initialActorCharacterHeading = 0.0f;
	this->m_inaccuracy = inaccuracy;
	int flags = 0;
	stream->GetFlags((char *)"Flags", flags);
	if ((flags & 0x10000) != 0) {
		this->m_physicsObjectType = (EPhysicsObjectTypes)0;
		this->m_collisionType = (ECollisionType)3;
	} else {
		this->m_collisionType = (ECollisionType)2;
		this->m_physicsObjectType = (EPhysicsObjectTypes)4;
	}
}

// 0x1af0c0 Life::Node::Character::PathAttack::Class::OnEnable
void Life__Node__Character__PathAttack__Class::OnEnable(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 actorCharacterPosition;
	// struct MAv4 attackActorCharacterPosition;
	// bool attackActorCharacterPositionSet;
	// uint128_t t1;
	// uint128_t t2;
	// struct CAutoPtr_const_ILifeActor_int_ closestAliveActorPtr;
	// struct Life__Node__Character__PathAttack__Class *pToCopy;
	// struct Life__Node__Character__PathAttack__Class *from;
	// struct Life__Node__Character__PathAttack__Class *p;
	auto *param_2 = &unused0;
	auto *returnWireToFire__p = &returnWireToFire;
  unsigned int gameStepIndex;
  Life__Actor__Path__Class *actorPath;
  int iVar1;
  bool bVar2;
  bool bVar3;
  CAutoPtr_const_ILifeActor_int_ CVar4;
  long lVar5;
  MAv4 MVar6;
  int *piVar7;
  int iVar8;
  CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ positionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_
  positionChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_
  constrainPositionChangeCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_
  strafeAndWeaponDrawnCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_
  targetInaccuracyCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_
  physicsObjectTypesCallBackPtr;
  float fVar9;
  MAv4 actorCharacterPosition;
  MAv4 attackActorCharacterPosition;
  
  *returnWireToFire__p = eWire_None;
  lVar5 = (this)->IsEnabled();
  if (lVar5 == 0) {
    bVar2 = false;
    gameStepIndex = (*(unsigned int *)&((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame);
    MVar6 = ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::position(gameStepIndex);
    AP_F4(actorCharacterPosition.m_Vector)[0] = AP_F4(MVar6.m_Vector)[0];
    AP_F4(actorCharacterPosition.m_Vector)[1] = AP_F4(MVar6.m_Vector)[1];
    AP_F4(actorCharacterPosition.m_Vector)[2] = AP_F4(MVar6.m_Vector)[2];
    AP_F4(actorCharacterPosition.m_Vector)[3] = AP_F4(MVar6.m_Vector)[3];
    fVar9 = ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::heading(gameStepIndex);
    CVar4.m_pPointer = (this->m_attackActorPtr).m_pPointer;
    this->m_initialGameStepIndex = gameStepIndex;
    AP_F4((this->m_initialActorCharacterPosition).m_Vector)[0] = AP_F4(actorCharacterPosition.m_Vector)[0];
    AP_F4((this->m_initialActorCharacterPosition).m_Vector)[1] = AP_F4(actorCharacterPosition.m_Vector)[1];
    AP_F4((this->m_initialActorCharacterPosition).m_Vector)[2] = AP_F4(actorCharacterPosition.m_Vector)[2];
    AP_F4((this->m_initialActorCharacterPosition).m_Vector)[3] = AP_F4(actorCharacterPosition.m_Vector)[3];
    AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[0] = 0.0f;
    AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[1] = 0.0f;
    AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[2] = 0.0f;
    AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[3] = 0.0f;
    this->m_initialActorCharacterHeading = fVar9;
    AP_F4(attackActorCharacterPosition.m_Vector)[0] = 0.0f;
    AP_F4(attackActorCharacterPosition.m_Vector)[1] = 0.0f;
    AP_F4(attackActorCharacterPosition.m_Vector)[2] = 0.0f;
    AP_F4(attackActorCharacterPosition.m_Vector)[3] = 1.0f;
    if ((CVar4.m_pPointer != (ILifeActor *)0x0) && (bVar3 = Life__Node__Character__getActorAlive(CVar4), bVar3)) {
      bVar2 = true;
      MVar6 = Life__Node__Character__getActorPosition(CAutoPtr_const_ILifeActor_int_{(decltype(CAutoPtr_const_ILifeActor_int_::m_pPointer))((this->m_attackActorPtr).m_pPointer)});
      AP_F4(attackActorCharacterPosition.m_Vector)[0] = AP_F4(MVar6.m_Vector)[0];
      AP_F4(attackActorCharacterPosition.m_Vector)[1] = AP_F4(MVar6.m_Vector)[1];
      AP_F4(attackActorCharacterPosition.m_Vector)[2] = AP_F4(MVar6.m_Vector)[2];
      AP_F4(attackActorCharacterPosition.m_Vector)[3] = AP_F4(MVar6.m_Vector)[3];
    }
    if (bVar2) {
      iVar8 = (this->m_hamsterRandom).m_index;
    }
    else {
      CVar4 = Life__Node__Character__getClosestAliveActorPtr(this->m_attackActorSet, actorCharacterPosition);
      if (CVar4.m_pPointer == (ILifeActor *)0x0) {
        iVar8 = (this->m_hamsterRandom).m_index;
      }
      else {
        MVar6 = Life__Node__Character__getActorPosition(CVar4);
        AP_F4(attackActorCharacterPosition.m_Vector)[0] = AP_F4(MVar6.m_Vector)[0];
        AP_F4(attackActorCharacterPosition.m_Vector)[1] = AP_F4(MVar6.m_Vector)[1];
        AP_F4(attackActorCharacterPosition.m_Vector)[2] = AP_F4(MVar6.m_Vector)[2];
        AP_F4(attackActorCharacterPosition.m_Vector)[3] = AP_F4(MVar6.m_Vector)[3];
        iVar8 = (this->m_hamsterRandom).m_index;
      }
    }
    this->m_delay = true;
    iVar1 = 0x10;
    if (iVar8 != 0) {
      iVar1 = iVar8 + -1;
    }
    (this->m_hamsterRandom).m_index = iVar1;
    piVar7 = (this->m_hamsterRandom).m_state + iVar1;
    *piVar7 = *piVar7 + (this->m_hamsterRandom).m_state[(iVar1 + 5) % 0x11];
    actorPath = (this->m_actorPathPtr).m_pPointer;
    fVar9 = (float)(uint)(this->m_hamsterRandom).m_state[(this->m_hamsterRandom).m_index] *
            2.3283064e-10f * 3.0f + 1.0f;
    this->m_delayDistanceSquared = fVar9 * fVar9;
    Life__Node__Character__PathAttack__getAttackPosition(this->m_distanceMode, actorCharacterPosition, attackActorCharacterPosition, *(actorPath), this->m_actorPathSection, this->m_delayedAttackPosition, this->m_delayedDestinationActorPathParameter);
    positionCallBackPtr.m_pPointer = (PositionCallBackClass *)this;
    if (this == (Life__Node__Character__PathAttack__Class *)0x0) {
      positionCallBackPtr.m_pPointer = (PositionCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushPositionCallBackPtr(positionCallBackPtr);
    positionChangePerGameStepCallBackPtr.m_pPointer =
         (PositionChangePerGameStepCallBackClass *)this;
    if (this == (Life__Node__Character__PathAttack__Class *)0x0) {
      positionChangePerGameStepCallBackPtr.m_pPointer =
           (PositionChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushPositionChangePerGameStepCallBackPtr(positionChangePerGameStepCallBackPtr);
    constrainPositionChangeCallBackPtr.m_pPointer =
         (ConstrainPositionChangeCallBackClass *)this;
    if (this == (Life__Node__Character__PathAttack__Class *)0x0) {
      constrainPositionChangeCallBackPtr.m_pPointer = (ConstrainPositionChangeCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushConstrainPositionChangeCallBackPtr(constrainPositionChangeCallBackPtr);
    strafeAndWeaponDrawnCallBackPtr.m_pPointer =
         (StrafeAndWeaponDrawnCallBackClass *)this;
    if (this == (Life__Node__Character__PathAttack__Class *)0x0) {
      strafeAndWeaponDrawnCallBackPtr.m_pPointer = (StrafeAndWeaponDrawnCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushStrafeAndWeaponDrawnCallBackPtr(strafeAndWeaponDrawnCallBackPtr);
    targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)this;
    if (this == (Life__Node__Character__PathAttack__Class *)0x0) {
      targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushTargetPositionCallBackPtr(targetPositionCallBackPtr);
    targetInaccuracyCallBackPtr.m_pPointer = (TargetInaccuracyCallBackClass *)this;
    if (this == (Life__Node__Character__PathAttack__Class *)0x0) {
      targetInaccuracyCallBackPtr.m_pPointer = (TargetInaccuracyCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushTargetInaccuracyCallBackPtr(targetInaccuracyCallBackPtr);
    headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)this;
    if (this == (Life__Node__Character__PathAttack__Class *)0x0) {
      headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushHeadingCallBackPtr(headingCallBackPtr);
    headingChangePerGameStepCallBackPtr.m_pPointer =
         (HeadingChangePerGameStepCallBackClass *)this;
    if (this == (Life__Node__Character__PathAttack__Class *)0x0) {
      headingChangePerGameStepCallBackPtr.m_pPointer = (HeadingChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushHeadingChangePerGameStepCallBackPtr(headingChangePerGameStepCallBackPtr);
    physicsObjectTypesCallBackPtr.m_pPointer = (PhysicsObjectTypesCallBackClass *)this;
    if (this == (Life__Node__Character__PathAttack__Class *)0x0) {
      physicsObjectTypesCallBackPtr.m_pPointer = (PhysicsObjectTypesCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushPhysicsObjectTypesCallBackPtr(physicsObjectTypesCallBackPtr);
  }
  return;
}

// 0x1af340 Life::Node::Character::PathAttack::Class::OnDisable
void Life__Node__Character__PathAttack__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__PathAttack__Class *pToCopy;
	// struct Life__Node__Character__PathAttack__Class *from;
	// struct Life__Node__Character__PathAttack__Class *p;
  long isEnabled;
  CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ positionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_
  positionChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_
  constrainPositionChangeCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_
  strafeAndWeaponDrawnCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_
  targetInaccuracyCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_
  physicsObjectTypesCallBackPtr;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled != 0) {
    positionCallBackPtr.m_pPointer = (PositionCallBackClass *)this;
    if (this == nullptr) {
      positionCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removePositionCallBackPtr(positionCallBackPtr);
    positionChangePerGameStepCallBackPtr.m_pPointer =
         (PositionChangePerGameStepCallBackClass *)this;
    if (this == nullptr) {
      positionChangePerGameStepCallBackPtr.m_pPointer =
           (PositionChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removePositionChangePerGameStepCallBackPtr(positionChangePerGameStepCallBackPtr);
    constrainPositionChangeCallBackPtr.m_pPointer =
         (ConstrainPositionChangeCallBackClass *)this;
    if (this == nullptr) {
      constrainPositionChangeCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeConstrainPositionChangeCallBackPtr(constrainPositionChangeCallBackPtr);
    strafeAndWeaponDrawnCallBackPtr.m_pPointer =
         (StrafeAndWeaponDrawnCallBackClass *)this;
    if (this == nullptr) {
      strafeAndWeaponDrawnCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeStrafeAndWeaponDrawnCallBackPtr(strafeAndWeaponDrawnCallBackPtr);
    targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)this;
    if (this == nullptr) {
      targetPositionCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeTargetPositionCallBackPtr(targetPositionCallBackPtr);
    targetInaccuracyCallBackPtr.m_pPointer = (TargetInaccuracyCallBackClass *)this;
    if (this == nullptr) {
      targetInaccuracyCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeTargetInaccuracyCallBackPtr(targetInaccuracyCallBackPtr);
    headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)this;
    if (this == nullptr) {
      headingCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeHeadingCallBackPtr(headingCallBackPtr);
    headingChangePerGameStepCallBackPtr.m_pPointer =
         (HeadingChangePerGameStepCallBackClass *)this;
    if (this == nullptr) {
      headingChangePerGameStepCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeHeadingChangePerGameStepCallBackPtr(headingChangePerGameStepCallBackPtr);
    physicsObjectTypesCallBackPtr.m_pPointer = (PhysicsObjectTypesCallBackClass *)this;
    if (this == nullptr) {
      physicsObjectTypesCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removePhysicsObjectTypesCallBackPtr(physicsObjectTypesCallBackPtr);
  }
  return;
}

// 0x1af410 Life::Node::Character::PathAttack::Class::OnUpdate
int Life__Node__Character__PathAttack__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 actorCharacterPosition;
	// struct MAv4 attackActorCharacterPosition;
	// bool attackActorCharacterPositionSet;
	// uint128_t t1;
	// uint128_t t2;
	// struct CAutoPtr_const_ILifeActor_int_ closestAliveActorPtr;
	// struct MAv4 attackPosition;
	// float attackActorPathParameter;
	// MAreal result;
	// struct MAv4 destinationPosition;
	// struct MAv4 toDestinationDirection;
	// float toDestinationDistanceSquared;
	// float toDestinationDistance;
	// float reciprocalToDestinationDistance;
	// struct MAv4 toDestinationDirectionUnit;
	// float closestActorPathParameterWithinSection;
	// struct MAv4 closestActorPathPositionWithinSection;
	// struct MAv4 toClosestActorPathPositionWithinSectionDirection;
	// struct MAv4 toClosestActorPathPositionWithinSectionDirectionUnit;
	// float toClosestActorPathPositionWithinSectionDistanceSquared;
	// float toClosestActorPathPositionWithinSectionDistance;
	// float reciprocalToClosestActorPathPositionWithinSectionDistance;
	// float destinationActorPathParameter;
	// bool needToLoop;
	// MAreal dummy;
	// Hand-written from the asm (0x1af410)
	returnWireToFire = eWire_None;
	if (this->m_actorCharacterPtr.m_pPointer->numberOfGameStepsUntilUpdate() != 0) return 1;
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	MAv4 actorCharacterPosition = this->m_actorCharacterPtr.m_pPointer->position(gameStepIndex);
	float heading = this->m_actorCharacterPtr.m_pPointer->heading(gameStepIndex);
	const float *acp = AP_F4(actorCharacterPosition.m_Vector);
	this->m_initialGameStepIndex = gameStepIndex;
	this->m_initialActorCharacterHeading = heading;
	AP_SET4(this->m_initialActorCharacterTargetPosition.m_Vector, acp[0] + 0.0f, acp[1] + 0.0f, acp[2] + 2.0f, acp[3] + 0.0f);
	AP_SET4(this->m_actorCharacterTargetPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_initialActorCharacterPosition = actorCharacterPosition;
	AP_SET4(this->m_actorCharacterPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	MAv4 attackActorCharacterPosition = actorCharacterPosition;
	bool attackActorCharacterPositionSet = false;
	if (this->m_attackActorPtr.m_pPointer != nullptr && Life__Node__Character__getActorAlive(this->m_attackActorPtr)) {
		attackActorCharacterPositionSet = true;
		attackActorCharacterPosition = Life__Node__Character__getActorPosition(this->m_attackActorPtr);
		this->m_initialActorCharacterTargetPosition = attackActorCharacterPosition;
		this->m_actorCharacterTargetPositionChangePerGameStep = Life__Node__Character__getActorPositionChangePerGameStep(this->m_attackActorPtr);
	}
	if (!attackActorCharacterPositionSet) {
		CAutoPtr_const_ILifeActor_int_ closestAliveActorPtr = Life__Node__Character__getClosestAliveActorPtr(this->m_attackActorSet, actorCharacterPosition);
		if (closestAliveActorPtr.m_pPointer != nullptr) {
			attackActorCharacterPosition = Life__Node__Character__getActorPosition(closestAliveActorPtr);
			this->m_initialActorCharacterTargetPosition = attackActorCharacterPosition;
			this->m_actorCharacterTargetPositionChangePerGameStep = Life__Node__Character__getActorPositionChangePerGameStep(closestAliveActorPtr);
		}
	}
	if (this->m_actorCharacterPtr.m_pPointer->health() < 1e-05f) {
		returnWireToFire = eWire_Fail;
		this->Disable();
		return 1;
	}
	MAv4 attackPosition = actorCharacterPosition;
	float attackActorPathParameter = 0.0f;
	Life__Node__Character__PathAttack__getAttackPosition(this->m_distanceMode, actorCharacterPosition, attackActorCharacterPosition, *this->m_actorPathPtr.m_pPointer, this->m_actorPathSection, attackPosition, attackActorPathParameter);
	const float *ap = AP_F4(attackPosition.m_Vector);
	float d[4];
	for (int l = 0; l < 4; l++) { d[l] = ap[l] - acp[l]; d[l] = d[l] * d[l]; }
	float distanceSquared = ((d[0] + d[1]) + d[2]) + d[3];
	if (this->m_delay) {
		if (this->m_delayDistanceSquared < distanceSquared) {
			this->m_delayedAttackPosition = attackPosition;
			this->m_delayedDestinationActorPathParameter = attackActorPathParameter;
			this->m_delay = false;
		}
	} else {
		this->m_delayedAttackPosition = attackPosition;
		this->m_delayedDestinationActorPathParameter = attackActorPathParameter;
		if (distanceSquared < 0.0025000002f) {
			// inlined HamsterRandomClass::asInt32 / asFloat
			int index = this->m_hamsterRandom.m_index;
			this->m_delay = true;
			int newIndex = (index != 0) ? index - 1 : 0x10;
			this->m_hamsterRandom.m_index = newIndex;
			this->m_hamsterRandom.m_state[newIndex] = (int)((uint32)this->m_hamsterRandom.m_state[newIndex] + (uint32)this->m_hamsterRandom.m_state[(newIndex + 5) % 0x11]);
			uint32 value = (uint32)this->m_hamsterRandom.m_state[this->m_hamsterRandom.m_index];
			float fv;
			if ((int32)value < 0) {
				fv = (float)(int32)((value >> 1) | (value & 1));
				fv = fv + fv;
			} else {
				fv = (float)(int32)value;
			}
			float scale = (fv * 2.3283064e-10f) * 3.0f + 1.0f;
			this->m_delayDistanceSquared = scale * scale;
		}
	}
	if (this->m_delay) {
		AP_SET4(this->m_actorCharacterPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		return 1;
	}
	MAv4 destinationPosition = this->m_delayedAttackPosition;
	if (this->m_pathLock) {
		MAv4 closestActorPathPositionWithinSection;
		AP_SET4(closestActorPathPositionWithinSection.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		MAv4 toClosestActorPathPositionWithinSectionDirection;
		AP_SET4(toClosestActorPathPositionWithinSectionDirection.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		MAv4 toClosestActorPathPositionWithinSectionDirectionUnit;
		AP_SET4(toClosestActorPathPositionWithinSectionDirectionUnit.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
		float closestActorPathParameterWithinSection = 0.0f;
		float toClosestActorPathPositionWithinSectionDistanceSquared = 0.0f;
		float toClosestActorPathPositionWithinSectionDistance = 0.0f;
		float reciprocalToClosestActorPathPositionWithinSectionDistance = 0.0f;
		Life__Node__Character__Section__closestActorPathDataWithinSection(*this->m_actorPathPtr.m_pPointer, this->m_actorPathSection, actorCharacterPosition,
			closestActorPathParameterWithinSection, closestActorPathPositionWithinSection, toClosestActorPathPositionWithinSectionDirection,
			toClosestActorPathPositionWithinSectionDirectionUnit, toClosestActorPathPositionWithinSectionDistanceSquared,
			toClosestActorPathPositionWithinSectionDistance, reciprocalToClosestActorPathPositionWithinSectionDistance);
		if (!(toClosestActorPathPositionWithinSectionDistance < 0.05f)) {
			destinationPosition = closestActorPathPositionWithinSection;
		} else {
			float closest = closestActorPathParameterWithinSection;
			float destinationActorPathParameter = this->m_delayedDestinationActorPathParameter;
			float increment = this->m_actorPathParameterIncrementPerActorCharacterUpdate;
			const float *ext = this->m_actorPathSection.m_extremityValueArray;
			float parameter;
			if (closest < destinationActorPathParameter) {
				bool needToLoop = false;
				if (this->m_loop) {
					float diff = destinationActorPathParameter - closest;
					needToLoop = (1.0f - diff) - (1.0f - this->m_actorPathSection.m_range) < diff;
				}
				if (needToLoop) {
					parameter = closest - increment;
					if (parameter < ext[0]) {
						parameter = ext[1] - (ext[0] - parameter);
						if (parameter < destinationActorPathParameter) parameter = destinationActorPathParameter;
					}
				} else {
					parameter = closest + increment;
					if (destinationActorPathParameter < parameter) parameter = destinationActorPathParameter;
					if (ext[1] < parameter) parameter = ext[1];
				}
			} else {
				bool needToLoop = false;
				if (this->m_loop) {
					float diff = closest - destinationActorPathParameter;
					needToLoop = (1.0f - diff) - (1.0f - this->m_actorPathSection.m_range) < diff;
				}
				if (needToLoop) {
					parameter = closest + increment;
					if (ext[1] < parameter) {
						parameter = ext[0] + (parameter - ext[1]);
						if (destinationActorPathParameter < parameter) parameter = destinationActorPathParameter;
					}
				} else {
					parameter = closest - increment;
					if (parameter < destinationActorPathParameter) parameter = destinationActorPathParameter;
					if (parameter < ext[0]) parameter = ext[0];
				}
			}
			destinationPosition = this->m_actorPathPtr.m_pPointer->position(parameter);
		}
	}
	MAv4 toDestinationDirection;
	AP_SET4(toDestinationDirection.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	float toDestinationDistanceSquared = 0.0f;
	float toDestinationDistance = 0.0f;
	float reciprocalToDestinationDistance = 0.0f;
	MAv4 toDestinationDirectionUnit = AI__directionUnit(actorCharacterPosition, destinationPosition, toDestinationDirection, toDestinationDistanceSquared, toDestinationDistance, reciprocalToDestinationDistance);
	float speed;
	MAv4 v;
	if (this->m_speedMetersPerActorCharacterUpdate < toDestinationDistance) {
		speed = this->m_speedMetersPerGameStep;
		v = toDestinationDirectionUnit;
	} else {
		speed = 0.25f;
		v = toDestinationDirection;
	}
	const float *vv = AP_F4(v.m_Vector);
	AP_SET4(this->m_actorCharacterPositionChangePerGameStep.m_Vector, vv[0] * speed, vv[1] * speed, vv[2] * speed, vv[3] * speed);
	return 1;
}

// 0x1afa08 Life::Node::Character::PathAttack::Class::~Class
Life__Node__Character__PathAttack__Class::~Life__Node__Character__PathAttack__Class() {


  this->OnDisable();

  return;
}

// 0x1afac8 Life::Node::Character::PathAttack::Class::lifeActorCharacterPositionCallBack
struct MAv4 Life__Node__Character__PathAttack__Class::lifeActorCharacterPositionCallBack(unsigned int gameStepIndex) {
  MAv4 MVar1;
  
  MVar1 = AI__Move__position(gameStepIndex, this->m_initialGameStepIndex, this->m_initialActorCharacterPosition, this->m_actorCharacterPositionChangePerGameStep);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x1afaf8 Life::Node::Character::PathAttack::Class::lifeActorCharacterTargetPositionCallBack
struct MAv4 Life__Node__Character__PathAttack__Class::lifeActorCharacterTargetPositionCallBack(unsigned int gameStepIndex) {
  MAv4 MVar1;
  
  MVar1 = AI__Move__position(gameStepIndex, this->m_initialGameStepIndex, this->m_initialActorCharacterTargetPosition, this->m_actorCharacterTargetPositionChangePerGameStep);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

