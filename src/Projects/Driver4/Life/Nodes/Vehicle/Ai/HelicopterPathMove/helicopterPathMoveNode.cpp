// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Vehicle/Ai/HelicopterPathMove/helicopterPathMoveNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Vehicle/Ai/HelicopterPathMove/helicopterPathMoveNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1baa78 Life::Node::Helicopter::PathMove::Class::OnInitialise
void Life__Node__Helicopter__PathMove__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ helicopterLifeActorPtr;
	// struct CAutoPtr_ILifeActor_int_ pathLifeActorPtr;
	// MAreal rSpeed;
	// int flags;
	// struct ILifeActor *p;
	// PS2 asm: each property is read in order; the next one is only read if the previous one succeeded.
	CAutoPtr_ILifeActor_int_ helicopterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	helicopterLifeActorPtr.m_pPointer = nullptr;
	CAutoPtr_ILifeActor_int_ pathLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	pathLifeActorPtr.m_pPointer = nullptr;
	float rSpeed = 0.0f;
	int flags = 0;
	bool bVar1 = lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Helicopter", helicopterLifeActorPtr);
	if (bVar1) {
		this->m_actorHelicopterPtr.m_pPointer = (CLifeActor_Helicopter *)helicopterLifeActorPtr.m_pPointer;
		bVar1 = lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Path", pathLifeActorPtr);
		if (bVar1) {
			this->m_actorPathPtr.m_pPointer = (Life__Actor__Path__Class *)pathLifeActorPtr.m_pPointer;
			bVar1 = lifePropertyStreamPtr.m_pPointer->GetScalar((char *)"Speed", rSpeed);
			if (bVar1) {
				this->m_bStopAtEnd = true;
				this->m_rSpeed = rSpeed;
				bVar1 = lifePropertyStreamPtr.m_pPointer->GetFlags((char *)"Flags", flags);
				if (bVar1) {
					this->m_bStopAtEnd = (((unsigned int)flags >> 0x10) & 1) != 0;
				}
			}
		}
	}
}

// 0x1bab40 Life::Node::Helicopter::PathMove::Class::OnUpdate
int Life__Node__Helicopter__PathMove__Class::OnUpdate(bool &returnEnabled, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIHelicopterClass_int_ pAIHelicopter;
	// struct MAv4 v4HelicopterPosition;
	// struct AIVector3FloatClass v3HelicopterPosition;
	// MAreal rCurrentSpeed;
	// MAreal rHelicopterHeading;
	// struct MAv4 v4TargetPosition;
	// struct AIVector3FloatClass v3TargetPosition;
	// MAreal helicopterDistanceSquaredToPath;
	// struct MAv4 v4ThisPositionSnappedToPath;
	// unsigned char closestAISplineLineIndex;
	// float closestAISplineLineParameter;
	// struct MAv4 closestAISplineLineStartPosition;
	// MAreal helicopterNearestParameterAlongPath;
	// struct AIVector3FloatClass v3NewPosition;
	// struct AIVector3FloatClass v3NewVelocity;
	// MAreal rNewHeading;
	// MAreal helicopterDesiredSpeed;
	// MAreal desiredSpeed;
	// MAreal speedStep;
	// MAreal thresholdSquared;
	// MAreal desiredNewHeading;
	// MAreal desiredHeadingRelativePursuerHeading;
	// MAreal newDesiredHeadingRelativePursuerHeading;
	// MAreal dontCareAboutDistSquared;
	// struct MAv4 HelicopterNewPositionSnappedToPathMAv4;
	// struct AIVector3FloatClass helicoptersNewPositionSnappedToPath;
	// struct CAutoPtr_CCharacter_int_ pCCharacter;
	// float x;
	// float y;
	// float z;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	// struct AIVector3FloatClass positionDiff;
	// struct MAv4 v4PositionSnappedToFakeRoad;
	// struct MAv4 v4FakeRoadVectorUnit;
	// MAreal dummy;
	// MAreal paramStep;
	// MAreal newParam;
	// struct AIVector3FloatClass v3NewHeadingVector;
	auto *returnEnabled__p = &returnEnabled;
	auto *returnWireToFire__p = &returnWireToFire;
  CLifeActor_Helicopter *this_00;
  Life__Actor__Path__Class *this_01;
  bool bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  void *this_02;
  CAutoPtr_AIHelicopterClass_int_ CVar5;
  unsigned int uVar6;
  IPlayer *pIVar7;
  CAutoPtr_CCharacter_int_ CVar8;
  MAv4 MVar9;
  MAv4 MVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  MAreal MVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  unsigned char closestAISplineLineIndex;
  AIVector3FloatClass v3NewPosition;
  AIVector3FloatClass v3NewVelocity;
  CAutoPtr_CCharacter_int_ aCStack_120 [4];
  MAv4 v4HelicopterPosition;
  MAv4 v4ThisPositionSnappedToPath;
  MAreal helicopterDistanceSquaredToPath;
  float closestAISplineLineParameter;
  MAv4 closestAISplineLineStartPosition;
  MAv4 MStack_b0;
  MAreal dontCareAboutDistSquared;
  MAv4 HelicopterNewPositionSnappedToPathMAv4;
  
  *returnEnabled__p = true;
  *returnWireToFire__p = eWire_None;
  this_00 = (this->m_actorHelicopterPtr).m_pPointer;
  if ((this_00 == (CLifeActor_Helicopter *)0x0) || (CVar5 = ((CLifeActor_Helicopter *)(this_00))->CLifeActor_Helicopter::GetAIHelicopterObject(), CVar5.m_pPointer == (AIHelicopterClass *)0x0)) {
    *returnWireToFire__p = eWire_Fail;
    *returnEnabled__p = false;
    return 1;
  }
  CVar5 = ((CLifeActor_Helicopter *)((this->m_actorHelicopterPtr).m_pPointer))->CLifeActor_Helicopter::GetAIHelicopterObject();
  ((AIHelicopterClass *)(CVar5.m_pPointer))->AIHelicopterClass::SetLandingAltitude(20.0f);
  this_02 = _7hamster_g_aSingletons[0xa8];
  if (((CVar5.m_pPointer)->m_bCanShoot == false) || (uVar6 = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetNumberOfPlayers(), uVar6 == 0)) {
LAB_001bac50:
    fVar16 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[0];
    fVar17 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[1];
    fVar18 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[2];
    AP_F4(v4HelicopterPosition.m_Vector)[3] = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[3];
  }
  else {
    pIVar7 = ((CLifeSystem *)(this_02))->CLifeSystem::GetPlayer(EPlayer1);
    if (pIVar7 == (IPlayer *)0x0) {
      fVar16 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[0];
      fVar17 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[1];
      fVar18 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[2];
      AP_F4(v4HelicopterPosition.m_Vector)[3] = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[3];
    }
    else {
      CVar8 = (pIVar7)->GetCharacter();
      if (CVar8.m_pPointer != (CCharacter *)0x0) {
        ((AIHelicopterClass *)(CVar5.m_pPointer))->AIHelicopterClass::StepHelicopterWeapon();
        aCStack_120[0] = CVar8;
        ((AIHelicopterClass *)(CVar5.m_pPointer))->AIHelicopterClass::ShootAtFelon(*((CAutoPtr_const_CCharacter_int_ *)aCStack_120));
        goto LAB_001bac50;
      }
      fVar16 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[0];
      fVar17 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[1];
      fVar18 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[2];
      AP_F4(v4HelicopterPosition.m_Vector)[3] = AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[3];
    }
  }
  fVar22 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredVelocity).m_Vector)[0];
  fVar11 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredVelocity).m_Vector)[1];
  fVar14 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredVelocity).m_Vector)[2];
  fVar12 = AP_F4(((CVar5.m_pPointer)->m_v4DesiredVelocity).m_Vector)[3];
  fVar23 = (CVar5.m_pPointer)->m_rDesiredHeading;
  fVar22 = SQRT(fVar22 * fVar22 + fVar11 * fVar11 + fVar14 * fVar14 + fVar12 * fVar12);
  if (fVar22 < 0.0f) {
    fVar22 = 0.0f;
  }
  fVar14 = 1.0f;
  AP_F4(v4HelicopterPosition.m_Vector)[0] = fVar16;
  AP_F4(v4HelicopterPosition.m_Vector)[1] = fVar17;
  AP_F4(v4HelicopterPosition.m_Vector)[2] = fVar18;
  MVar9 = ((Life__Actor__Path__Class *)((this->m_actorPathPtr).m_pPointer))->Life__Actor__Path__Class::position(1.0f);
  AP_F4(v4ThisPositionSnappedToPath.m_Vector)[0] = 0.0f;
  AP_F4(v4ThisPositionSnappedToPath.m_Vector)[1] = 0.0f;
  AP_F4(v4ThisPositionSnappedToPath.m_Vector)[2] = 0.0f;
  AP_F4(v4ThisPositionSnappedToPath.m_Vector)[3] = fVar14;
  fVar12 = ((Life__Actor__Path__Class *)((this->m_actorPathPtr).m_pPointer))->Life__Actor__Path__Class::closestParameter(v4HelicopterPosition, helicopterDistanceSquaredToPath, v4ThisPositionSnappedToPath, closestAISplineLineIndex, closestAISplineLineParameter, closestAISplineLineStartPosition);
  fVar21 = this->m_rSpeed;
  v3NewVelocity.m_x = 0.0f;
  v3NewVelocity.m_y = 0.0f;
  v3NewVelocity.m_z = 0.0f;
  fVar11 = fVar21;
  if (this->m_bStopAtEnd != false) {
    fVar13 = AP_F4(MVar9.m_Vector)[0] - fVar16;
    fVar11 = AP_F4(MVar9.m_Vector)[1] - fVar17;
    fVar19 = AP_F4(MVar9.m_Vector)[2] - fVar18;
    fVar11 = fVar13 * fVar13 + fVar11 * fVar11 + fVar19 * fVar19;
  }
  if (fVar11 < 0.0f) {
    fVar11 = 0.0f;
  }
  if (fVar21 < fVar11) {
    fVar11 = fVar21;
  }
  fVar21 = (fVar22 + fVar14) * 0.004166667f;
  fVar14 = fVar22 - fVar21;
  if ((fVar14 <= fVar11) && (fVar14 = fVar11, fVar22 + fVar21 < fVar11)) {
    fVar14 = fVar22 + fVar21;
  }
  fVar22 = AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[0];
  fVar11 = AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[1];
  fVar13 = AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[2];
  fVar24 = AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[3];
  fVar19 = AP_F4(v4ThisPositionSnappedToPath.m_Vector)[0] - fVar22;
  fVar2 = AP_F4(v4ThisPositionSnappedToPath.m_Vector)[1] - fVar11;
  fVar3 = AP_F4(v4ThisPositionSnappedToPath.m_Vector)[2] - fVar13;
  fVar4 = AP_F4(v4ThisPositionSnappedToPath.m_Vector)[3] - fVar24;
  MVar20 = 0.0f;
  fVar15 = (fVar14 + fVar21 + 1.0f) * 0.008333334f;
  fVar21 = fVar19 * fVar19 + fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4;
  v3NewPosition.m_x = fVar16;
  v3NewPosition.m_y = fVar17;
  v3NewPosition.m_z = fVar18;
  if (fVar15 * fVar15 < fVar21) {
    fVar21 = SQRT(fVar21);
    if (1e-05f < fVar21) {
      fVar21 = 1.0f / fVar21;
      fVar19 = fVar19 * fVar21;
      fVar2 = fVar2 * fVar21;
      fVar3 = fVar3 * fVar21;
      fVar16 = (fVar16 * fVar19 + fVar17 * fVar2 + fVar18 * fVar3) -
               (fVar22 * fVar19 + fVar11 * fVar2 + fVar13 * fVar3 + fVar24 * fVar4 * fVar21);
      fVar22 = fVar22 + fVar19 * fVar16;
      fVar11 = fVar11 + fVar2 * fVar16;
      fVar13 = fVar13 + fVar3 * fVar16;
      AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[0] = fVar22;
      AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[1] = fVar11;
      AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[2] = fVar13;
      AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[3] = fVar24 + fVar4 * fVar21 * fVar16
      ;
      v3NewVelocity.m_z = fVar3 * fVar14;
      v3NewVelocity.m_y = fVar2 * fVar14;
      v3NewVelocity.m_x = fVar19 * fVar14;
      v3NewPosition.m_x = fVar22 + v3NewVelocity.m_x * 0.008333334f;
      v3NewPosition.m_z = fVar13 + v3NewVelocity.m_z * 0.008333334f;
      v3NewPosition.m_y = fVar11 + v3NewVelocity.m_y * 0.008333334f;
      MVar20 = maATan2(v3NewVelocity.m_x,v3NewVelocity.m_z);
    }
  }
  else {
    AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[0] =
         AP_F4(v4ThisPositionSnappedToPath.m_Vector)[0];
    AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[1] =
         AP_F4(v4ThisPositionSnappedToPath.m_Vector)[1];
    AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[2] =
         AP_F4(v4ThisPositionSnappedToPath.m_Vector)[2];
    AP_F4(((CVar5.m_pPointer)->m_v4PositionSnappedToRoad).m_Vector)[3] =
         AP_F4(v4ThisPositionSnappedToPath.m_Vector)[3];
    this_01 = (this->m_actorPathPtr).m_pPointer;
    fVar12 = fVar12 + fVar14 * this_01->m_reciprocalLength * 0.008333334f;
    MVar10 = ((Life__Actor__Path__Class *)(this_01))->Life__Actor__Path__Class::position(fVar12);
    v3NewPosition.m_z = AP_F4(MVar10.m_Vector)[2];
    v3NewPosition.m_x = AP_F4(MVar10.m_Vector)[0];
    v3NewPosition.m_y = AP_F4(MVar10.m_Vector)[1];
    MVar10 = ((Life__Actor__Path__Class *)((this->m_actorPathPtr).m_pPointer))->Life__Actor__Path__Class::tangentDirectionUnit(fVar12);
    MVar20 = maATan2(AP_F4(MVar10.m_Vector)[0],AP_F4(MVar10.m_Vector)[2]);
    v3NewVelocity.m_x = AP_F4(MVar10.m_Vector)[0] * fVar14;
    v3NewVelocity.m_y = AP_F4(MVar10.m_Vector)[1] * fVar14;
    v3NewVelocity.m_z = AP_F4(MVar10.m_Vector)[2] * fVar14;
  }
  fVar23 = fVar23 - MVar20;
  if (3.1415927f < fVar23) {
    fVar23 = fVar23 - 6.2831855f;
  }
  else if (fVar23 < -3.1415927f) {
    fVar23 = fVar23 + 6.2831855f;
  }
  fVar16 = 0.0f;
  if (fVar23 < 0.0f) {
    fVar16 = fVar23 + 0.003141593f;
    bVar1 = 0.0f < fVar16;
  }
  else {
    if (fVar23 <= 0.0f) goto LAB_001bb1d4;
    fVar16 = fVar23 - 0.003141593f;
    bVar1 = fVar16 < 0.0f;
  }
  if (bVar1) {
    fVar16 = 0.0f;
  }
LAB_001bb1d4:
  AP_F4(MStack_b0.m_Vector)[0] = v3NewPosition.m_x;
  AP_F4(MStack_b0.m_Vector)[1] = v3NewPosition.m_y;
  AP_F4(MStack_b0.m_Vector)[2] = v3NewPosition.m_z;
  AP_F4(MStack_b0.m_Vector)[3] = 1.0f;
  ((Life__Actor__Path__Class *)((this->m_actorPathPtr).m_pPointer))->Life__Actor__Path__Class::closestParameter(MStack_b0, dontCareAboutDistSquared, HelicopterNewPositionSnappedToPathMAv4, closestAISplineLineIndex, closestAISplineLineParameter, closestAISplineLineStartPosition);
  fVar23 = AP_F4(HelicopterNewPositionSnappedToPathMAv4.m_Vector)[0] - AP_F4(MVar9.m_Vector)[0];
  fVar18 = AP_F4(HelicopterNewPositionSnappedToPathMAv4.m_Vector)[1] - AP_F4(MVar9.m_Vector)[1];
  fVar17 = AP_F4(HelicopterNewPositionSnappedToPathMAv4.m_Vector)[2] - AP_F4(MVar9.m_Vector)[2];
  if (fVar23 * fVar23 + fVar18 * fVar18 + fVar17 * fVar17 < 2.0f) {
    if (this->m_bStopAtEnd == false) {
      *returnWireToFire__p = eWire_Success;
    }
    else {
      v3NewVelocity.m_z = 0.0f;
      v3NewVelocity.m_x = 0.0f;
      v3NewVelocity.m_y = 0.0f;
      *returnWireToFire__p = eWire_Success;
    }
  }
  fVar17 = (CVar5.m_pPointer)->m_rFallenSoFar;
  (CVar5.m_pPointer)->m_rDesiredHeading = MVar20 + fVar16;
  AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[0] = v3NewPosition.m_x;
  AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[1] = v3NewPosition.m_y - fVar17;
  AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[2] = v3NewPosition.m_z;
  AP_F4(((CVar5.m_pPointer)->m_v4DesiredPosition).m_Vector)[3] = 1.0f;
  AP_F4(((CVar5.m_pPointer)->m_v4DesiredVelocity).m_Vector)[0] = v3NewVelocity.m_x;
  AP_F4(((CVar5.m_pPointer)->m_v4DesiredVelocity).m_Vector)[1] = v3NewVelocity.m_y;
  AP_F4(((CVar5.m_pPointer)->m_v4DesiredVelocity).m_Vector)[2] = v3NewVelocity.m_z;
  AP_F4(((CVar5.m_pPointer)->m_v4DesiredVelocity).m_Vector)[3] = 0.0f;
  ((AIHelicopterClass *)(CVar5.m_pPointer))->AIHelicopterClass::UpdateHelicopterMotion();
  return 1;
}

// 0x1bb520 Life::Node::Helicopter::PathMove::Class::~Class
Life__Node__Helicopter__PathMove__Class::~Life__Node__Helicopter__PathMove__Class() {

  return;
}

// 0x1bb548 Life::Node::Helicopter::PathMove::Class::OnEnable
void Life__Node__Helicopter__PathMove__Class::OnEnable(bool &returnEnabled, eNodeFireWire &returnWireToFire) {
  returnEnabled = true;
  returnWireToFire = eWire_None;
  (this)->IsEnabled();
  return;
}

// 0x1bb580 Life::Node::Helicopter::PathMove::Class::OnDisable
void Life__Node__Helicopter__PathMove__Class::OnDisable() {
  (this)->IsEnabled();
  return;
}

