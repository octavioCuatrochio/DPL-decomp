// STATUS: PORTED fails: 0x249908(tester: phCylinderCollisionWithWorld mock leaves PHWorlCollisionResult.collisionObject unwritten, PS2 reads stack garbage 0x35d44c) untested: 0x249e60 0x24a638 0x24b310 0x24c958 0x24d020 0x24d158 0x24d200 0x24d270 0x24d368 0x24d6a0(PS2 crashes on all inputs) 0x24a880 0x24a9b0 0x24abf0 0x24c028 0x24d2e8 0x24d3d8 0x24d5d8 0x24d7b8 0x24d868(HAnimInstance/HAnimClip by-value mocks unsupported)
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/Characters/OnBikeStateMachine.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/OnBikeStateMachine.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// cvt.w.s: truncate toward zero, saturating like the PS2 FPU
static int ps2_cvt_w_s(float f) {
	if (f >= 2147483648.0f) {
		return 0x7fffffff;
	}
	if (f <= -2147483648.0f) {
		return (int)0x80000000;
	}
	if (f != f) {
		return 0x7fffffff;
	}
	return (int)f;
}

// inlined MAreal acos approximation (MAmaths)
static float acos_approx(float x) {
	const float a = BITCAST(float, 0xbc996e30u);
	const float b = BITCAST(float, 0x3d981627u);
	const float c = BITCAST(float, 0x3e593484u);
	const float d = BITCAST(float, 0x3fc90da4u);
	const float halfPi = BITCAST(float, 0x3fc90fdbu);
	if (x < 0.0f) {
		float nx = -x;
		float root = sqrtf(1.0f - nx);
		return (((nx * a + b) * nx - c) * nx + d) * root - halfPi;
	}
	float root = sqrtf(1.0f - x);
	return halfPi - (((x * a + b) * x - c) * x + d) * root;
}

// Shared tail of ExitVehicleImmediate / ExitVehicle (inlined twice on the PS2):
// embarkation state progression up to OutOfVehicle notifications.
static void exitInVehicleSequence(OnBikeStateMachine *self, CAutoPtr_IVehicle_int_ v) {
	self->m_data->m_requestedEnterExitReason = eChangeVehicle_Teleport;
	CharacterData *data = self->m_data;
	if (data->m_embarkationState == EDriverEmbarkationState_Driving) {
		if (data->m_enterExitReason == eChangeVehicle_None) {
			self->m_character->NotifyObservers(ENotification_StartedAttemptingToGetOut, data->m_door, EDetails_None);
		}
		if (self->m_character->GetEnteringVehicle().m_pPointer == nullptr) {
			self->m_character->SetEnteringVehicle(v, EVehicleDoor_Undef);
		} else if (self->m_character->GetEnteringVehicle().m_pPointer != v.m_pPointer) {
			self->m_character->ReleaseEnteringVehicle(true);
			self->m_character->SetEnteringVehicle(v, EVehicleDoor_Undef);
		}
		self->m_data->m_embarkationState = EDriverEmbarkationState_AttemptingToGetOut;
		AP_SET4(self->m_data->m_requestedUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(self->m_data->m_requestedOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);   // vf0 - vf0
		data = self->m_data;
	}
	if (data->m_embarkationState == EDriverEmbarkationState_AttemptingToGetOut) {
		if (data->m_enterExitReason == eChangeVehicle_None) {
			data->m_enterExitReason = data->m_requestedEnterExitReason;
			self->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
			self->m_character->NotifyObservers(ENotification_StartedGettingOut, self->m_data->m_door, EDetails_None);
		}
		self->m_data->m_embarkationState = EDriverEmbarkationState_GettingOut;
	} else {
		data->m_enterExitReason = data->m_requestedEnterExitReason;
		self->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
	}
}

static void exitFinish(OnBikeStateMachine *self, struct MAm4 *pExitM) {
	self->m_character->InvalidateLookAt(true);
	self->m_data->m_requestedReloadWeapon = false;
	self->m_data->m_requestedHolsterWeapon = false;
	self->m_data->m_requestedShootWeapon = false;
	self->m_data->m_requestedAimWeapon = false;
	self->m_character->InvalidateWeapon();
	self->m_data->m_weaponAnimType = eWeaponAnimType_None;
	uint32 propLocator = (uint32)_13CharacterData_s_idPropNone;
	self->m_data->m_weaponPropLocator = propLocator;
	self->m_character->NotifyObservers(ENotification_OutOfVehicle, self->m_data->m_door, EDetails_None);
	self->m_data->m_enterExitReason = eChangeVehicle_Undef;
	self->m_data->m_animDriveType = None;
	self->m_data->m_animPositionType = eCharPositionType_GenericPosition;
	self->m_data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
	if (self->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		(self->m_data->m_piAnimControl).m_pPointer->StopAnimation(self->m_data->m_fullBodyAnim);
		self->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	if (self->m_data->m_overlayAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		(self->m_data->m_piAnimControl).m_pPointer->StopAnimation(self->m_data->m_overlayAnim);
		self->m_data->m_overlayAnimType = eAnimType_None;
	}
	for (int i = 1; i < 4; i++) {
		if (self->m_overlayAnims[i].__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			(self->m_data->m_piAnimControl).m_pPointer->RemoveAnimation(self->m_overlayAnims[i], 0.2f);
			self->m_overlayAnimTypes[i] = eAnimType_Undef;
		}
	}
	self->m_forceWeaponInvalidate = false;
	self->SetMode(OnBikeFullBodyMode_NULLMode);
	self->SetOverlayMode(OnBikeOverlayMode_NULLMode);
	self->m_data->m_onFootStateMachine.ExitedVehicle(pExitM);
	(self->m_data->m_piAttachMatrix).m_pPointer = nullptr;
	AP_SET4(self->m_data->m_v4AttachOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);   // vf0 - vf0
}

// 0x2491f0 OnBikeStateMachine::Initialise
void OnBikeStateMachine::Initialise(struct CCharacter *character, struct CharacterData *data) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  IVehicle *pIVar1;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  EFactoryType handlingType;
  eAnimType *peVar4;
  HAnimInstance *this_01;
  int i;
  MAreal speed;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  
  fVar7 = 0.0f;
  fVar8 = 0.0f;
  fVar9 = 0.0f;
  fVar10 = 0.0f;
  peVar4 = this->m_overlayAnimTypes;
  this_01 = this->m_overlayAnims;
  i = 3;
  this->m_data = data;
  this->m_character = character;
  this->m_notPlayedFirstAnimYet = true;
  this->m_playingSteerSegmentAnim = eSteerSegment_Invalid;
  (this->m_copyOfRequestedDrawWeapon).m_pPointer = nullptr;
  this->m_forceWeaponInvalidate = false;
  this->m_isShootingTimer = 0;
  do {
    (this_01)->__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    this_01 = this_01 + 1;
    *peVar4 = eAnimType_None;
    i = i + -1;
    peVar4 = peVar4 + 1;
  } while (-1 < i);
  this->m_overlayIsBusyTimer = 0;
  AP_SET4((this->m_prevVel).m_Vector, fVar7 - fVar7, fVar8 - fVar8, fVar9 - fVar9, fVar10 - fVar10);
  pIVar1 = (this->m_data->m_vehicle).m_pPointer;
  if (pIVar1 == nullptr) {
    this->m_overlayMode = OnBikeOverlayMode_NULLMode;
  }
  else if (this->m_data->m_embarkationState == EDriverEmbarkationState_Driving) {
    this_00 = (pIVar1)->GetSpecification();
    handlingType = (((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
    if (handlingType == EFactoryType_Bike_Handling) {
      this->m_data->m_lookIdleRequested = true;
      pIVar1 = (this->m_data->m_vehicle).m_pPointer;
      speed = (pIVar1)->GetSpeed();
      if (1.0f < speed) {
        this->PlayFullBodyAnim(eAnimType_SteerSlow, -1.0f);
        this->SetRideMode();
      }
      else {
        this->SetStoppedMode(false, false);
      }
      this->SetIdleOverlayMode();
      return;
    }
    this->m_overlayMode = OnBikeOverlayMode_NULLMode;
  }
  else {
    this->m_overlayMode = OnBikeOverlayMode_NULLMode;
  }
  this->m_fullBodyMode = OnBikeFullBodyMode_NULLMode;
  return;
}

// 0x249368 OnBikeStateMachine::Step
void OnBikeStateMachine::Step(struct CCharacter *character, struct CharacterData *data) {
	// locals in the PS2 build (incl. inlined callees):
	// EEnterExitVehicleReason r;
  EEnterExitVehicleReason EVar1;
  bool bVar3;
  CAutoPtr_IVehicle_int_ CVar4;
  MAv4 velocity;
  CharacterData *pCVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  
  fVar7 = 0.0f;
  fVar8 = 0.0f;
  fVar9 = 0.0f;
  fVar10 = 0.0f;
  if (this->m_data == nullptr) {
    return;
  }
  if (this->m_character == nullptr) {
    return;
  }
  if (this->m_data->m_embarkationState != EDriverEmbarkationState_Driving) {
    return;
  }
  if ((this->m_fullBodyMode != OnBikeFullBodyMode_NULLMode) || (bVar3 = false, this->m_overlayMode != OnBikeOverlayMode_NULLMode)) {
    bVar3 = true;
  }
  if (!bVar3) {
    return;
  }
  if (this->m_data->m_health == 0.0f) {
    if ((this->m_data->m_animState).m_state != eAState_Dead) {
      if (this->m_fullBodyMode == OnBikeFullBodyMode_DeathMode) {
        pCVar6 = this->m_data;
        goto LAB_00249408;
      }
      this->SetDeathMode();
    }
    pCVar6 = this->m_data;
  }
  else {
    pCVar6 = this->m_data;
  }
LAB_00249408:
  if ((pCVar6->m_requestedExitVehicle != false) && (((EVar1 = pCVar6->m_requestedEnterExitReason, EVar1 == eChangeVehicle_ForcedExit || (EVar1 == eChangeVehicle_Crashed)) || (EVar1 == eChangeVehicle_DieOffBike)))) {
    this->ExitVehicle();
  }
  this->StepFullBodyMode();
  this->StepOverlayMode();
  this->HandleEvents();
  CVar4 = (this->m_character)->GetVehicle();
  if (CVar4.m_pPointer == nullptr) {
    AP_SET4((this->m_prevVel).m_Vector, fVar7 - fVar7, fVar8 - fVar8, fVar9 - fVar9, fVar10 - fVar10);
  }
  else {
    CVar4 = (this->m_character)->GetVehicle();
    velocity = ((CVar4.m_pPointer))->GetVelocity();
    AP_COPY4((this->m_prevVel).m_Vector, velocity.m_Vector);
  }
  if (0 < this->m_isShootingTimer) {
    this->m_isShootingTimer = this->m_isShootingTimer + -1;
  }
  return;
}

// 0x2494d0 OnBikeStateMachine::ExitVehicleImmediate
void OnBikeStateMachine::ExitVehicleImmediate(EVehicleDoor exitDoor, eCharacterOrientation exitOrientation, struct MAm4 *pExitM) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ v;
	// struct SVehicleManipulationPacket packet;
	// struct sSimpleInstruction_eMsgDriverExitVehicle_ msg;
	// uint128_t t1;
	// uint128_t t2;
	// int i;
	if (this->m_data == nullptr || this->m_character == nullptr) {
		return;
	}
	CAutoPtr_IVehicle_int_ v = this->m_character->GetVehicle();
	if (v.m_pPointer != nullptr) {
		SVehicleManipulationPacket packet;
		packet.fHornVolume = 0.0f;
		packet.bHandbrake = true;
		packet.bNitro = false;
		packet.bAction1 = false;
		packet.bBrakeIsPressed = false;
		packet.fThrust = 0.0f;
		packet.fBurnout = 0.0f;
		packet.fSteerValue = 0.0f;
		packet.fLeanFB = 0.0f;
		v.m_pPointer->SendManipulationPacket(packet);   // vtable[2]
		sSimpleInstruction_eMsgDriverExitVehicle_ msg;
		msg.msgid = eMsgDriverExitVehicle;
		v.m_pPointer->SendVehicleMessage(msg);
	} else {
		v = this->m_character->GetEnteringVehicle();
	}
	if (v.m_pPointer == nullptr) {
		return;
	}
	exitInVehicleSequence(this, v);
	exitFinish(this, pExitM);
}

// 0x249908 ExitVehicleCheck
bool ExitVehicleCheck(struct CAutoPtr_ICharacter_int_ piCharacter, struct CAutoPtr_const_IVehicle_int_ piVehicle, EVehicleDoor door, MAv4ref vUp, MAv4ref vExitEnd, struct MAv4 *pvExitUp) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 exitEndPosition;
	// struct MAv4 exitStartPosition;
	// struct MAv3 exitTargetPosition;
	// struct MAm4 vehicleM;
	// struct PHLineCollisionParameters lineParams;
	// struct PHLineCollisionResult checkResult;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// MAreal dummy;
	// struct MAv3 dummy;
	// float result;
	// int128_t vec1;
	// struct PHWorlCollisionResult cylinderResult;
	// struct MAv3 cylinderCentre;
	// PHobject *vehiclePhysObj;
	if (piCharacter.m_pPointer == nullptr) {
		return false;
	}
	if (piVehicle.m_pPointer == nullptr) {
		return false;
	}
	if (door < 0) {
		return false;
	}
	MAv4 exitStartPosition;
	AP_SET4(exitStartPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	MAv4 exitEndPosition;
	AP_SET4(exitEndPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	MAm4 vehicleM = piVehicle.m_pPointer->GetMatrix();
	float end[4];
	memcpy(end, &vExitEnd.m_Vector, 16);
	float endLengthSq = ((end[0] * end[0] + end[1] * end[1]) + end[2] * end[2]) + end[3] * end[3];
	if (endLengthSq < BITCAST(float, 0x3727c5acu)) {
		exitEndPosition = getDoorAnimStartWorldSpacePosition(piVehicle, door, &vehicleM, true);
	} else {
		exitEndPosition = vExitEnd;
	}
	GetSeatedOffset(piVehicle, door, exitStartPosition);
	float m[4][4];
	memcpy(m, &vehicleM.m_Matrix, 64);
	float seat[4];
	memcpy(seat, &exitStartPosition.m_Vector, 16);
	float start[4];
	for (int i = 0; i < 4; i++) {
		start[i] = ((m[0][i] * seat[0] + m[1][i] * seat[1]) + m[2][i] * seat[2]) + m[3][i] * seat[3];
	}
	memcpy(&exitStartPosition.m_Vector, start, 16);
	float delta[4];
	for (int i = 0; i < 4; i++) {
		delta[i] = AP_F4(exitEndPosition.m_Vector)[i] - start[i];
	}
	memcpy(&exitEndPosition.m_Vector, delta, 16);

	PHLineCollisionParameters lineParams;
	lineParams.exclude = static_cast<IHandlingInternal *>(piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();   // vtable[60]
	AP_SET4(lineParams.point.m_Vector, 0.0f + start[0], 0.0f + start[1], 0.0f + start[2], 0.0f);
	lineParams.lineCheck = 0x1fb;
	float lengthSq = ((delta[0] * delta[0] + delta[1] * delta[1]) + delta[2] * delta[2]) + 0.0f * 0.0f;
	float length = sqrtf(lengthSq);
	// PS2 FPU: 1/0 gives FLT_MAX instead of Inf
	float inverseLength = 1.0f / length;
	lineParams.length = length * 1.375f;
	AP_SET4(lineParams.direction.m_Vector, 0.0f + delta[0] * inverseLength, 0.0f + delta[1] * inverseLength,
	        0.0f + delta[2] * inverseLength, 0.0f);
	PHLineCollisionResult checkResult;
	phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);
	if (pvExitUp != nullptr) {
		if (checkResult.result == 2) {
			float *normal = AP_F4(checkResult.normal.m_Vector);
			AP_SET4(pvExitUp->m_Vector, normal[0] * 1.0f, normal[1] * 1.0f, normal[2] * 1.0f, normal[3] * 1.0f);
			AP_F4(pvExitUp->m_Vector)[3] = 0.0f;
		} else {
			AP_SET4(pvExitUp->m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		}
	}
	float exitTargetPosition[4];
	if (checkResult.result == 2) {
		float *point = AP_F4(lineParams.point.m_Vector);
		float *direction = AP_F4(lineParams.direction.m_Vector);
		float intercept = checkResult.intercept;
		for (int i = 0; i < 3; i++) {
			exitTargetPosition[i] = point[i] + direction[i] * intercept;
		}
		// w: point.w (0) + a stale upper lane of $2 on the PS2
		exitTargetPosition[3] = point[3];
		if (checkResult.hitObj == nullptr) {
			float *normal = AP_F4(checkResult.normal.m_Vector);
			float *up = AP_F4(vUp.m_Vector);
			float dot = (normal[0] * (0.0f + up[0]) + normal[1] * (0.0f + up[1])) + normal[2] * (0.0f + up[2]);
			if (vu0_cos(BITCAST(float, 0x3f490fdbu)) <= dot) {
				checkResult.result = 0;
			}
		} else {
			if (vu0_cos(BITCAST(float, 0x3f490fdbu)) <= AP_F4(checkResult.normal.m_Vector)[1]) {
				checkResult.result = 0;
			}
		}
		if (checkResult.result == 2 && pvExitUp != nullptr) {
			AP_SET4(pvExitUp->m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		}
	} else {
		exitTargetPosition[0] = 0.0f + delta[0];
		exitTargetPosition[1] = 0.0f + delta[1];
		exitTargetPosition[2] = 0.0f + delta[2];
		exitTargetPosition[3] = 0.0f;
		checkResult.result = 0;
	}
	if (checkResult.result != 0) {
		return checkResult.result != 2;
	}
	MAv3 cylinderCentre;
	memcpy(&cylinderCentre.m_Vector, exitTargetPosition, 16);
	AP_F4(cylinderCentre.m_Vector)[1] = AP_F4(cylinderCentre.m_Vector)[1] + BITCAST(float, 0x3f866666u);
	BPStaticOverlaps *overlaps = piCharacter.m_pPointer->GetBPStaticOverlaps();
	PHWorlCollisionResult cylinderResult;
	if (phCylinderCollisionWithWorld(g_physics_engine, &cylinderCentre, BITCAST(float, 0x3f266666u), BITCAST(float, 0x3ecccccdu),
	                                 &cylinderResult, eCheapCollision, ePHOTAll, overlaps, nullptr) == 0) {
		return true;
	}
	int result;
	if (cylinderResult.collisionObject == nullptr) {
		result = 2;
		if (!(AP_F4(cylinderResult.normal.m_Vector)[1] < vu0_cos(BITCAST(float, 0x3f490fdbu)))) {
			result = 0;
		}
	} else {
		PHobject *vehiclePhysObj = static_cast<IHandlingInternal *>(piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();   // vtable[60]
		result = 0;
		if (cylinderResult.collisionObject != vehiclePhysObj) {
			result = 2;
			if (phObjectGetMultiBase(cylinderResult.collisionObject) == vehiclePhysObj) {
				result = 0;
			}
		}
		bool inside;
		if (result == 0) {
			inside = piCharacter.m_pPointer->InsideVehicle(vehiclePhysObj, &exitEndPosition, 0.0f, false);
		} else {
			MAv4 pos;
			AP_SET4(pos.m_Vector, exitTargetPosition[0] * 1.0f, exitTargetPosition[1] * 1.0f, exitTargetPosition[2] * 1.0f, 1.0f);
			inside = piCharacter.m_pPointer->InsidePhysicsObject(cylinderResult.collisionObject, pos, true);
		}
		result = inside ? 2 : 0;
	}
	return result != 2;
}

// 0x249e60 OnBikeStateMachine::ExitVehicleGetDoor
EVehicleDoor OnBikeStateMachine::ExitVehicleGetDoor(struct MAv4 &vExitUp) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vExitTarget;
	// struct MAv4 vExitSeat;
	// struct MAm4 vehicleM;
	// struct MAm4 vehicleUprightM;
	// eAnimType exitAnimType;
	// EVehicleDoor exitDoor;
	// uint128_t t1;
	// uint128_t t2;
	float vExitSeat[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	float vExitTarget[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	MAm4 vehicleM = (this->m_data->m_vehicle).m_pPointer->GetMatrix();
	// only col2 (the heading) of the input matrix is set on the PS2; the other columns are
	// uninitialised stack there (zeroed here)
	MAm4 headingM;
	memset(&headingM, 0, sizeof(headingM));
	memcpy(&headingM.m_Matrix.col[2], &vehicleM.m_Matrix.col[2], 16);
	MAv4 up;
	AP_SET4(up.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	MAm4 uprightM = this->m_character->GetMatrixByUpWithHeading(headingM, up);
	// vehicleUprightM: upright rotation, vehicle translation
	float vehicleUprightM[4][4];
	memcpy(vehicleUprightM[0], &uprightM.m_Matrix.col[0], 16);
	memcpy(vehicleUprightM[1], &uprightM.m_Matrix.col[1], 16);
	memcpy(vehicleUprightM[2], &uprightM.m_Matrix.col[2], 16);
	memcpy(vehicleUprightM[3], &vehicleM.m_Matrix.col[3], 16);
	MAreal speed = (this->m_data->m_vehicle).m_pPointer->GetSpeed();
	int exitAnimType = -2;
	if (_13CharacterData_s_fMinExitVehicleToBailSpeed <= fabsf(speed)) {
		exitAnimType = eAnimType_BikeBailLeft;
	}
	CAutoPtr_ICharacter_int_ piCharacter;
	CAutoPtr_const_IVehicle_int_ piVehicle;
	for (int side = 0; side < 2; side++) {
		if (exitAnimType == -2) {
			AP_SET4(vExitTarget, 0.0f, 0.0f, 0.0f, 0.0f);   // vf0 - vf0
		} else {
			eAnimType anim = (side == 0) ? eAnimType_BikeBailLeft : eAnimType_BikeBailRight;
			MAv4 rootTranslation = CharacterData::GetAnimationRootTranslation(this->m_data, anim, (EVehicleDoor)side);
			CAutoPtr_const_IVehicle_int_ seatVehicle;
			seatVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
			MAv4 seat;
			memcpy(&seat.m_Vector, vExitSeat, 16);
			GetSeatedOffset(seatVehicle, EVehicleDoor_FrontLeft, seat);
			memcpy(vExitSeat, &seat.m_Vector, 16);
			float p[4];
			for (int i = 0; i < 4; i++) {
				p[i] = AP_F4(rootTranslation.m_Vector)[i] + vExitSeat[i];
			}
			p[3] = 1.0f;   // vmul.w vf0 * vf0
			for (int i = 0; i < 4; i++) {
				vExitTarget[i] = ((vehicleUprightM[0][i] * p[0] + vehicleUprightM[1][i] * p[1]) + vehicleUprightM[2][i] * p[2]) +
				                 vehicleUprightM[3][i] * p[3];
			}
		}
		MAv4 vUp;
		AP_SET4(vUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		MAv4 vExitEnd;
		memcpy(&vExitEnd.m_Vector, vExitTarget, 16);
		piCharacter.m_pPointer = (ICharacter *)this->m_character;
		piVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
		if (ExitVehicleCheck(piCharacter, piVehicle, (EVehicleDoor)side, vUp, vExitEnd, &vExitUp)) {
			return (EVehicleDoor)side;
		}
	}
	return EVehicleDoor_None;
}

// 0x24a148 OnBikeStateMachine::ExitVehicle
void OnBikeStateMachine::ExitVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// EVehicleDoor exitDoor;
	// struct MAv4 vExitUp;
	// EDetails_GettingOut gettingOutDetails;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 vExitPosition;
	// struct MAv4 v4ExitTeleportPosition;
	// struct MAm4 exitM;
	// MAreal result;
	// struct SVehicleManipulationPacket packet;
	// struct sSimpleInstruction_eMsgDriverExitVehicle_ msg;
	// EDetails_GettingOut e;
	// int i;
	if (this->m_character->GetEnteringVehicle().m_pPointer != nullptr) {
		return;
	}
	MAv4 vExitUp;
	AP_SET4(vExitUp.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	EVehicleDoor exitDoor = EVehicleDoor_Undef;
	CAutoPtr_IVehicle_int_ v = this->m_data->m_vehicle;
	if (v.m_pPointer != nullptr) {
		EEnterExitVehicleReason reason = this->m_data->m_requestedEnterExitReason;
		if (reason != eChangeVehicle_Crashed && reason != eChangeVehicle_DieOffBike) {
			exitDoor = this->ExitVehicleGetDoor(vExitUp);
			if (exitDoor < 0) {
				// no door is free: bail and teleport to a safe spot
				CAutoPtr_IHandling_int_ handling = v.m_pPointer->GetHandling();
				handling.m_pPointer->MsgBikeRiderBailed();
				MAv4 v4ExitTeleportPosition;
				memcpy(&v4ExitTeleportPosition.m_Vector, &this->m_data->m_m4Matrix.m_Matrix.col[3], 16);
				float exitPosition[4];
				memcpy(exitPosition, &v4ExitTeleportPosition.m_Vector, 16);
				if (FindSafeTeleportPosition(v4ExitTeleportPosition)) {
					memcpy(exitPosition, &v4ExitTeleportPosition.m_Vector, 16);
				}
				float up[4];
				memcpy(up, &vExitUp.m_Vector, 16);
				float lengthSq = ((up[0] * up[0] + up[1] * up[1]) + up[2] * up[2]) + up[3] * up[3];
				if (lengthSq < BITCAST(float, 0x2edbe6feu)) {
					AP_SET4(vExitUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
				}
				// heading matrix: identity with col2 = heading
				MAm4 headingM;
				AP_SET4(headingM.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
				AP_SET4(headingM.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
				AP_SET4(headingM.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
				MAv4 heading = this->m_character->GetHeadingVector();
				memcpy(&headingM.m_Matrix.col[2], &heading.m_Vector, 16);
				MAm4 uprightM = this->m_character->GetMatrixByUpWithHeading(headingM, vExitUp);
				MAm4 exitM;
				memcpy(&exitM.m_Matrix.col[0], &uprightM.m_Matrix.col[0], 16);
				memcpy(&exitM.m_Matrix.col[1], &uprightM.m_Matrix.col[1], 16);
				memcpy(&exitM.m_Matrix.col[2], &uprightM.m_Matrix.col[2], 16);
				memcpy(&exitM.m_Matrix.col[3], exitPosition, 16);
				this->ExitVehicleImmediate(exitDoor, eCharacterOrientation_Upright, &exitM);
				return;
			}
		}
	}
	if (v.m_pPointer != nullptr) {
		SVehicleManipulationPacket packet;
		packet.fHornVolume = 0.0f;
		packet.bHandbrake = true;
		packet.bNitro = false;
		packet.bAction1 = false;
		packet.bBrakeIsPressed = false;
		packet.fThrust = 0.0f;
		packet.fBurnout = 0.0f;
		packet.fSteerValue = 0.0f;
		packet.fLeanFB = 0.0f;
		v.m_pPointer->SendManipulationPacket(packet);   // vtable[2]
		sSimpleInstruction_eMsgDriverExitVehicle_ msg;
		msg.msgid = eMsgDriverExitVehicle;
		v.m_pPointer->SendVehicleMessage(msg);
	}
	this->m_character->NotifyObservers(ENotification_StartedAttemptingToGetOut, this->m_data->m_door, EDetails_None);
	this->m_data->m_door = exitDoor;
	this->m_character->SetEnteringVehicle(v, exitDoor);
	this->m_data->m_embarkationState = EDriverEmbarkationState_AttemptingToGetOut;
	MAv4 *requestedUp = &this->m_data->m_requestedUp;
	if (v.m_pPointer != nullptr) {
		MAm4 vehicleM = v.m_pPointer->GetMatrix();
		memcpy(&requestedUp->m_Vector, &vehicleM.m_Matrix.col[1], 16);
	} else {
		AP_SET4(requestedUp->m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	MAv4 *requestedCentre = &this->m_data->m_requestedCentre;
	if (v.m_pPointer != nullptr) {
		MAm4 vehicleM = v.m_pPointer->GetMatrix();
		memcpy(&requestedCentre->m_Vector, &vehicleM.m_Matrix.col[3], 16);
	} else {
		AP_SET4(requestedCentre->m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	AP_SET4(this->m_data->m_requestedOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);   // vf0 - vf0
	this->m_character->InvalidateLookAt(true);
	this->m_character->InvalidateWeapon();
	this->m_data->m_weaponAnimType = eWeaponAnimType_None;
	uint32 propLocator = (uint32)_13CharacterData_s_idPropNone;
	this->m_data->m_weaponPropLocator = propLocator;
	this->m_data->m_enterExitReason = this->m_data->m_requestedEnterExitReason;
	this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
	MAreal speed = (this->m_data->m_vehicle).m_pPointer->GetSpeed();
	EDetails details = (EDetails)1;   // bailing
	if (fabsf(speed) < _13CharacterData_s_fMinExitVehicleToBailSpeed) {
		details = EDetails_None;
	}
	this->m_character->NotifyObservers(ENotification_StartedGettingOut, this->m_data->m_door, details);
	this->m_data->m_embarkationState = EDriverEmbarkationState_GettingOut;
	if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		(this->m_data->m_piAnimControl).m_pPointer->StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	if (this->m_data->m_overlayAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		(this->m_data->m_piAnimControl).m_pPointer->StopAnimation(this->m_data->m_overlayAnim);
		this->m_data->m_overlayAnimType = eAnimType_None;
	}
	for (int i = 1; i < 4; i++) {
		if (this->m_overlayAnims[i].__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			(this->m_data->m_piAnimControl).m_pPointer->RemoveAnimation(this->m_overlayAnims[i], 0.2f);
			this->m_overlayAnimTypes[i] = eAnimType_Undef;
		}
	}
	this->m_forceWeaponInvalidate = false;
	this->SetMode(OnBikeFullBodyMode_NULLMode);
	this->SetOverlayMode(OnBikeOverlayMode_NULLMode);
	this->m_data->m_onFootStateMachine.ReadyToExitVehicle();
}

// 0x24a638 OnBikeStateMachine::EnteredVehicle
void OnBikeStateMachine::EnteredVehicle(bool bNoWeapon) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 vmat;
  IVehicle *pIVar2;
  uint32 uVar4;
  MAm4 vmat;
  (this->m_character)->InvalidateLookAt(true);
  this->m_data->m_lookIdleRequested = true;
  this->m_forceWeaponInvalidate = !bNoWeapon;
  if (bNoWeapon) {
    ((CCharacter *)(this->m_character))->InvalidateWeapon();
    this->m_data->m_weaponAnimType = eWeaponAnimType_None;
    uVar4 = ((uint32)(_13CharacterData_s_idPropNone));
    this->m_data->m_weaponPropLocator = uVar4;
  }
  this->m_playingSteerSegmentAnim = eSteerSegment_Invalid;
  pIVar2 = (this->m_data->m_vehicle).m_pPointer;
  vmat = (pIVar2)->GetMatrix();
  this->SetStoppedMode(true, 0.0f < AP_F4(vmat.m_Matrix.col[0])[1]);
  this->SetIdleOverlayMode();
  return;
}

// 0x24a720 OnBikeStateMachine::HandleEvents
void OnBikeStateMachine::HandleEvents() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 events;
	uint32 events = (this->m_data->m_piAnimControl).m_pPointer->GetAnimationEvents();
	if (events == 0) {
		return;
	}
	if ((events & 2) != 0 && (this->m_copyOfRequestedDrawWeapon).m_pPointer != nullptr) {
		this->m_character->CopyWeapon(this->m_copyOfRequestedDrawWeapon);
		this->m_data->m_weaponAnimType = eWeaponAnimType_1Handed;
		uint32 propLocator = (uint32)_13CharacterData_s_idPropRightHand;
		this->m_data->m_weaponPropLocator = propLocator;
		(this->m_copyOfRequestedDrawWeapon).m_pPointer = nullptr;
		if (this->m_character->ValidWeapon() && this->m_data->m_realWeapon.CanReload()) {
			this->m_data->m_realWeapon.Reload();
			if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
				CGunSoundManager *gunSound = (CGunSoundManager *)_7hamster_g_aSingletons[99];
				MAv4 position = this->m_character->GetPosition();
				EWeapons weaponType = this->m_data->m_realWeapon.GetWeaponType();
				gunSound->Reload(position, weaponType);
			}
		}
	}
	if ((events & 8) != 0) {
		if (this->m_overlayMode != OnBikeOverlayMode_HolsterMode && !this->m_forceWeaponInvalidate) {
			return;
		}
		this->m_forceWeaponInvalidate = false;
		this->m_character->InvalidateWeapon();
		this->m_data->m_weaponAnimType = eWeaponAnimType_None;
		uint32 propLocator = (uint32)_13CharacterData_s_idPropNone;
		this->m_data->m_weaponPropLocator = propLocator;
	}
}

// 0x24a880 OnBikeStateMachine::PlayBindPoseAnimation
void OnBikeStateMachine::PlayBindPoseAnimation() {
	// locals in the PS2 build (incl. inlined callees):
	// eAnimType bindPose;
	// uint32 bindHash;
	if (OnBikeStateMachine__PlayBindPoseAnimation__bindHash == 0) {
		OnBikeStateMachine__PlayBindPoseAnimation__bindHash =
			GetBestHashCode(eCharAnimType_GenericCharacter, this->m_data->m_skinGenericAnimType, None,
			                eWeaponAnimType_None, eCharPositionType_GenericPosition,
			                OnBikeStateMachine__PlayBindPoseAnimation__bindPose, false);
	}
	if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		(this->m_data->m_piAnimControl).m_pPointer->StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	CharacterData *data = this->m_data;
	HAnimControl *animControl = (data->m_piAnimControl).m_pPointer;
	{
		AnimLib__Id id(OnBikeStateMachine__PlayBindPoseAnimation__bindHash);
		HAnimInstance played = animControl->PlayAnimation(id, 0, -1.0f);
		data->m_fullBodyAnim = played;
	}
	if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	} else {
		this->m_data->m_fullBodyAnimType = OnBikeStateMachine__PlayBindPoseAnimation__bindPose;
	}
}

// 0x24a9b0 OnBikeStateMachine::PlayOverlayAnim
float OnBikeStateMachine::PlayOverlayAnim(eAnimType anim, OnBikeAnimationSlots slot, bool terminal, float blendInTime) {
	// locals in the PS2 build (incl. inlined callees):
	// float duration;
	// uint32 hash;
	// struct HAnimClip clip;
	CharacterData *data = this->m_data;
	uint32 hash = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType, data->m_animDriveType,
	                              data->m_weaponAnimType, eCharPositionType_GenericPosition, anim, true);
	if (this->m_data->m_overlayAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i() &&
	    this->m_data->m_overlayAnim.IsFinished()) {
		(this->m_data->m_piAnimControl).m_pPointer->RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
		this->m_data->m_overlayAnimType = eAnimType_None;
	}
	HAnimInstance *inst = &this->m_overlayAnims[slot];
	if (inst->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		(this->m_data->m_piAnimControl).m_pPointer->StopAnimation(*inst);
	}
	float duration;
	if (terminal) {
		HAnimSystem *animSystem = (HAnimSystem *)_7hamster_g_aSingletons[0x1a];
		HAnimClip clip = [&]() {
			AnimLib__Id id(hash);
			return animSystem->GetClip(id);
		}();
		duration = clip.GetDuration();
		(this->m_data->m_piAnimControl).m_pPointer->PlayTerminalAnimation(clip, slot, 1.0f, 0.0f);
		inst->__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	} else {
		HAnimControl *animControl = (this->m_data->m_piAnimControl).m_pPointer;
		{
			AnimLib__Id id(hash);
			HAnimInstance played = animControl->PlayAnimation(id, slot, blendInTime);
			*inst = played;
		}
		HAnimClip clip = inst->GetClip(0);
		duration = clip.GetDuration();
	}
	this->m_overlayAnimTypes[slot] = anim;
	return duration;
}

// 0x24abf0 OnBikeStateMachine::PlayFullBodyAnim
void OnBikeStateMachine::PlayFullBodyAnim(eAnimType anim, float blendInTime) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 hash;
	CharacterData *data = this->m_data;
	uint32 hash = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType, data->m_animDriveType,
	                              data->m_weaponAnimType, data->m_animPositionType, anim, false);
	if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		(this->m_data->m_piAnimControl).m_pPointer->StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	data = this->m_data;
	HAnimControl *animControl = (data->m_piAnimControl).m_pPointer;
	{
		AnimLib__Id id(hash);
		HAnimInstance played = animControl->PlayAnimation(id, 0, blendInTime);
		data->m_fullBodyAnim = played;
	}
	if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
		this->PlayBindPoseAnimation();
	} else {
		this->m_data->m_fullBodyAnimType = anim;
	}
	if (this->m_notPlayedFirstAnimYet) {
		data = this->m_data;
		data->m_CharacterRendering.Initialise(data->m_characterType, data->m_piAnimControl);
		this->m_notPlayedFirstAnimYet = false;
	}
}

// 0x24ad50 OnBikeStateMachine::FootDownMode
void OnBikeStateMachine::FootDownMode() {
	// locals in the PS2 build (incl. inlined callees):
	// float blendInTime;
  bool bVar1;
  HAnimInstance *this_00;
  
  this_00 = this->m_overlayAnims + 2;
  if (this->m_data->m_requestedExitVehicle == false) {
    bVar1 = ((HAnimInstance *)(this_00))->HAnimInstance::IsFinished();
    if (bVar1) {
      bVar1 = (this_00)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
      if (bVar1) {
        ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(*(this_00), 0.2f);
        this->m_overlayAnimTypes[2] = eAnimType_None;
      }
      this->PlayFullBodyAnim(eAnimType_SteerSlow, -1.0f);
      this->PlayOverlayAnim(eAnimType_FootDownLeftPose, OnBikeAnimationSlots_Legs, false, -1.0f);
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(2, 1.0f);
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(2, 1.0f);
      this->SetHandleBarPosition(OnBikeAnimationSlots_FullBody);
      this->m_data->m_lookIdleRequested = true;
      this->m_fullBodyMode = OnBikeFullBodyMode_StoppedMode;
    }
    else {
      this->SetHandleBarPosition(OnBikeAnimationSlots_FullBody);
    }
  }
  else {
    this->ExitVehicle();
  }
  return;
}

// 0x24ae78 OnBikeStateMachine::ReverseMode
void OnBikeStateMachine::ReverseMode() {
	// locals in the PS2 build (incl. inlined callees):
	// eBikeMovementState bikeState;
	// float blendInTime;
  IVehicle *pIVar1;
  bool bVar3;
  CAutoPtr_IHandling_int_ CVar4;
  long lVar5;
  
  if (this->m_data->m_requestedExitVehicle == false) {
    pIVar1 = (this->m_data->m_vehicle).m_pPointer;
    CVar4 = (pIVar1)->GetHandling();
    lVar5 = ((CVar4.m_pPointer))->BikeGetMovementState();
    if (lVar5 == 0) {
      this->PlayFullBodyAnim(eAnimType_SteerSlow, -1.0f);
      this->PlayOverlayAnim(eAnimType_FootDownLeft, OnBikeAnimationSlots_Legs, false, -1.0f);
      ((HAnimInstance *)(this->m_overlayAnims + 2))->HAnimInstance::PlayBackwards();
      this->SetHandleBarPosition(OnBikeAnimationSlots_FullBody);
      this->m_fullBodyMode = OnBikeFullBodyMode_FootUpMode;
    }
    else if (lVar5 == 2) {
      bVar3 = (this->m_overlayAnims + 2)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
      if (bVar3) {
        ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(*(this->m_overlayAnims + 2), 0.2f);
        this->m_overlayAnimTypes[2] = eAnimType_None;
      }
      this->PlayFullBodyAnim(eAnimType_SteerSlow, -1.0f);
      this->PlayOverlayAnim(eAnimType_FootDownLeftPose, OnBikeAnimationSlots_Legs, false, -1.0f);
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(2, 1.0f);
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(2, 1.0f);
      this->SetHandleBarPosition(OnBikeAnimationSlots_FullBody);
      this->m_data->m_lookIdleRequested = true;
      this->m_fullBodyMode = OnBikeFullBodyMode_StoppedMode;
    }
  }
  else {
    this->ExitVehicle();
  }
  return;
}

// 0x24b010 OnBikeStateMachine::RideMode
void OnBikeStateMachine::RideMode() {
	// locals in the PS2 build (incl. inlined callees):
	// eBikeMovementState bikeState;
	if (this->m_data->m_requestedExitVehicle) {
		this->ExitVehicle();
		return;
	}
	IVehicle *vehicle = (this->m_data->m_vehicle).m_pPointer;
	CAutoPtr_IHandling_int_ handling = vehicle->GetHandling();
	long bikeState = (handling.m_pPointer)->BikeGetMovementState();
	if (bikeState == 2) {
		MAreal speed = (this->m_data->m_vehicle).m_pPointer->GetSpeed();
		if (speed < 1.0f) {
			this->PlayOverlayAnim(eAnimType_FootDownLeft, OnBikeAnimationSlots_Legs, false, -1.0f);
			(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(2, 1.0f);
			(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(2, 1.0f);
			this->SetHandleBarPosition(OnBikeAnimationSlots_FullBody);
			this->m_fullBodyMode = OnBikeFullBodyMode_FootDownMode;
			return;
		}
	}
	if (bikeState == 1) {
		HAnimInstance *legs = &this->m_overlayAnims[2];
		if (legs->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			(this->m_data->m_piAnimControl).m_pPointer->RemoveAnimation(*legs, 0.2f);
			this->m_overlayAnimTypes[2] = eAnimType_None;
		}
		this->PlayFullBodyAnim(eAnimType_SteerSlowReverse, -1.0f);
		this->m_fullBodyMode = OnBikeFullBodyMode_ReverseMode;
	} else if (!this->IsShunted()) {
		this->DoFastSteer(true, false);
	}
}

// 0x24b1a8 OnBikeStateMachine::IsShunted
bool OnBikeStateMachine::IsShunted() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 accel;
	// MAreal dummy;
	// struct MAv4 &rhs;
	// MAreal result;
	// struct MAm4 worldToLocal;
	// struct MAm4 &rhs;
  CharacterData *data;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  bool bVar7;
  CAutoPtr_IVehicle_int_ vehicle;
  MAv4 velocity;
  float fVar10;
  float fVar11;
  
  fVar10 = 0.0f;
  fVar11 = 0.0f;
  vehicle = (this->m_character)->GetVehicle();
  velocity = ((vehicle.m_pPointer))->GetVelocity();
  fVar3 = (AP_F4(velocity.m_Vector)[0] - AP_F4((this->m_prevVel).m_Vector)[0]) * 30.0f;
  fVar4 = (AP_F4(velocity.m_Vector)[1] - AP_F4((this->m_prevVel).m_Vector)[1]) * 30.0f;
  fVar5 = (AP_F4(velocity.m_Vector)[2] - AP_F4((this->m_prevVel).m_Vector)[2]) * 30.0f;
  fVar6 = (AP_F4(velocity.m_Vector)[3] - AP_F4((this->m_prevVel).m_Vector)[3]) * 30.0f;
  bVar7 = false;
  if (350.0f < SQRT(fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6)) {
    data = this->m_data;
    if ((fVar11 + AP_F4((data->m_m4Matrix).m_Matrix.col[2])[0]) * fVar3 + (fVar11 + fVar10 + AP_F4((data->m_m4Matrix).m_Matrix.col[2])[1]) * fVar4 + AP_F4((data->m_m4Matrix).m_Matrix.col[2])[2] * fVar5 + AP_F4((data->m_m4Matrix).m_Matrix.col[3])[2] * fVar6 < 0.0f) {
      this->SetShuntMode(0);
      bVar7 = true;
    }
    else {
      this->SetShuntMode(1);
      bVar7 = true;
    }
  }
  return bVar7;
}

// 0x24b310 OnBikeStateMachine::DoFastSteer
void OnBikeStateMachine::DoFastSteer(bool useBlendIn, bool useBlat) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sBikeRiderData riderData;
	// float forwardsInputFromBike;
	// float forwardFactor;
	// float backwardFactor;
	// float forwardBackwardFactor;
	// float speed;
	// float fastFactor;
	// float fullLeanSpeed;
	// float leftFactor;
	// float rightFactor;
	// eSteerSegment segment;
	// float hairBlend;
	// MAreal leftRightLeanAngle;
	// struct MAm4 m;
	// float leftRightInputFromBike;
	// float fDamp;
	// float fDeltaLimit;
	// float delta;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// MAreal x;
	// struct HAnimClip clip;
	// int i;
	// float rawInputFromBike;
	// float time;
	bool splat = useBlat;
	sBikeRiderData riderData;
	CAutoPtr_IHandling_int_ handling = (this->m_data->m_vehicle).m_pPointer->GetHandling();
	handling.m_pPointer->GetBikeRiderData(riderData);
	float forwardsInputFromBike = riderData.m_leanFrontBack;
	if (riderData.m_throttle < 0.0f) {
		forwardsInputFromBike = forwardsInputFromBike - riderData.m_throttle * 0.5f;
	}
	if (this->m_data->m_animDriveType == Chopper && this->m_character->ValidWeapon()) {
		forwardsInputFromBike = 0.0f;
	}
	if (1.0f < forwardsInputFromBike) {
		forwardsInputFromBike = 1.0f;
	} else if (forwardsInputFromBike < -1.0f) {
		forwardsInputFromBike = -1.0f;
	}
	float forwards = this->m_forwardsInputFromBike * 0.75f + forwardsInputFromBike * 0.25f;
	this->m_forwardsInputFromBike = forwards;
	float forwardFactor = (forwards > 0.0f) ? forwards : 0.0f;   // max.s
	float backwardFactor = 0.0f;
	if (forwards < 0.0f) {
		backwardFactor = -forwards;
	}
	float forwardBackwardFactor = (forwards + 1.0f) * 0.5f;
	if ((uint32_t)(this->m_data->m_animDriveType - Motocross) < 2) {
		MAm4 m = (this->m_data->m_vehicle).m_pPointer->GetMatrix();
		float leftRightLeanAngle = -acos_approx(AP_F4(m.m_Matrix.col[0])[1]);
		float target = leftRightLeanAngle * BITCAST(float, 0x3fb758b3u);
		float fDamp = 0.2f;
		float fDeltaLimit = 0.15f;
		if (this->m_data->m_animDriveType == Chopper) {
			fDamp = BITCAST(float, 0x3e8ccccdu);   // 0.275
			fDeltaLimit = 0.25f;
		}
		float leftRightInput = this->m_leftRightInputFromBike;
		float delta = (target - leftRightInput) * fDamp;
		if (fabsf(target) < BITCAST(float, 0x3ee66666u)) {   // 0.45
			delta = -leftRightInput * fDamp;
		}
		if (fDeltaLimit < delta) {
			delta = fDeltaLimit;
		} else if (delta < -fDeltaLimit) {
			delta = -fDeltaLimit;
		}
		this->m_leftRightInputFromBike = this->m_leftRightInputFromBike + delta;
	} else {
		float rawInputFromBike = -riderData.m_leanAngle;
		if (1.0f < rawInputFromBike) {
			rawInputFromBike = 1.0f;
		} else if (rawInputFromBike < -1.0f) {
			rawInputFromBike = -1.0f;
		}
		float leftRightInput = this->m_leftRightInputFromBike;
		float velocity = this->m_leftRightInputFromBikeVel + (rawInputFromBike - leftRightInput) * BITCAST(float, 0x3e19999au);
		velocity = velocity - velocity * 0.5f;
		float newInput = leftRightInput + velocity;
		this->m_leftRightInputFromBikeVel = velocity;
		this->m_leftRightInputFromBike = newInput;
		if (1.0f < newInput) {
			this->m_leftRightInputFromBike = 1.0f;
		} else if (newInput < -1.0f) {
			this->m_leftRightInputFromBike = -1.0f;
		}
	}
	float fastFactor = 1.0f;
	float speed = fabsf((this->m_data->m_vehicle).m_pPointer->GetSpeed());
	if (speed < 5.0f) {
		fastFactor = speed / 5.0f;
		this->m_leftRightInputFromBike = this->m_leftRightInputFromBike * fastFactor;
	}
	float leftRight = this->m_leftRightInputFromBike;
	float leftFactor = (leftRight > 0.0f) ? leftRight : 0.0f;   // max.s
	float rightFactor = 0.0f;
	if (leftRight < 0.0f) {
		rightFactor = -leftRight;
	}
	eSteerSegment segment = eSteerSegment_Invalid;
	if (0.0f <= leftFactor) {
		segment = eSteerSegment_ForwardLeft;
		if (!(leftFactor < forwardFactor)) {
			segment = eSteerSegment_Left;
			if (leftFactor < backwardFactor) {
				segment = eSteerSegment_BackwardLeft;
			}
		}
	}
	if (0.0f < rightFactor) {
		segment = eSteerSegment_ForwardRight;
		if (!(rightFactor < forwardFactor)) {
			segment = eSteerSegment_Right;
			if (rightFactor < backwardFactor) {
				segment = eSteerSegment_BackwardRight;
			}
		}
	}
	if (this->m_playingSteerSegmentAnim != segment) {
		splat = true;
		this->m_playingSteerSegmentAnim = segment;
		if (useBlendIn) {
			this->PlayFullBodyAnim(eAnimType_SteerSlow, -1.0f);
		} else {
			this->PlayFullBodyAnim(eAnimType_SteerSlow, 0.0f);
		}
		CharacterData *data = this->m_data;
		uint32 hash = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType, data->m_animDriveType,
		                              data->m_weaponAnimType, eCharPositionType_GenericPosition, eAnimType_SteerFast, false);
		HAnimSystem *animSystem = (HAnimSystem *)_7hamster_g_aSingletons[0x1a];
		HAnimClip fastClip = [&]() {
			AnimLib__Id id(hash);
			return animSystem->GetClip(id);
		}();
		this->m_data->m_fullBodyAnim.AddClip(fastClip);
		if (this->m_playingSteerSegmentAnim != eSteerSegment_Invalid) {
			eAnimType *anims = SteerSegmentAnimArray[segment];
			for (int i = 0; i < 2; i++) {
				data = this->m_data;
				uint32 segmentHash = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
				                                     data->m_animDriveType, data->m_weaponAnimType,
				                                     eCharPositionType_GenericPosition, anims[i], false);
				HAnimSystem *segmentSystem = (HAnimSystem *)_7hamster_g_aSingletons[0x1a];
				HAnimClip clip = [&]() {
					AnimLib__Id id(segmentHash);
					return segmentSystem->GetClip(id);
				}();
				this->m_data->m_fullBodyAnim.AddClip(clip);
			}
		}
	}
	this->m_data->m_blends[0] = 1.0f - fastFactor;
	this->m_data->m_blends[1] = fastFactor;
	this->m_data->m_blends[2] = 0.0f;
	this->m_data->m_blends[3] = 0.0f;
	float primary = 0.0f;
	float blend2 = 0.0f;
	float blend3 = 0.0f;
	bool hasSegment = true;
	switch (this->m_playingSteerSegmentAnim) {
	case eSteerSegment_ForwardRight:
		primary = forwardFactor;
		blend2 = forwardFactor * (1.0f - rightFactor);
		blend3 = forwardFactor * rightFactor;
		break;
	case eSteerSegment_Right:
		primary = rightFactor;
		blend2 = rightFactor * forwardBackwardFactor;
		blend3 = rightFactor * (1.0f - forwardBackwardFactor);
		break;
	case eSteerSegment_BackwardRight:
		primary = backwardFactor;
		blend2 = backwardFactor * rightFactor;
		blend3 = backwardFactor * (1.0f - rightFactor);
		break;
	case eSteerSegment_BackwardLeft:
		primary = backwardFactor;
		blend2 = backwardFactor * (1.0f - leftFactor);
		blend3 = backwardFactor * leftFactor;
		break;
	case eSteerSegment_Left:
		primary = leftFactor;
		blend2 = leftFactor * (1.0f - forwardBackwardFactor);
		blend3 = leftFactor * forwardBackwardFactor;
		break;
	case eSteerSegment_ForwardLeft:
		primary = forwardFactor;
		blend2 = forwardFactor * leftFactor;
		blend3 = forwardFactor * (1.0f - leftFactor);
		break;
	default:
		hasSegment = false;
		break;
	}
	if (hasSegment) {
		float remain = 1.0f - primary;
		this->m_data->m_blends[0] = this->m_data->m_blends[0] * remain;
		this->m_data->m_blends[1] = this->m_data->m_blends[1] * remain;
		this->m_data->m_blends[2] = blend2;
		this->m_data->m_blends[3] = blend3;
	}
	this->m_data->m_fullBodyAnim.SetNormalisedClipBlends(this->m_data->m_blends, 4, true, splat);
	if (this->m_data->m_fullBodyAnim.IsTimeDriven()) {
		this->m_data->m_fullBodyAnim.DisableTimerUpdates();
	}
	float time = riderData.m_steerAngle + riderData.m_steerAngle;
	if (1.0f < time) {
		time = 1.0f;
	} else if (time < -1.0f) {
		time = -1.0f;
	}
	this->m_data->m_fullBodyAnim.SetInputDrivenClipTime((time + 1.0f) * 0.5f, 0, splat);
	float hairBlend = speed * BITCAST(float, 0x3d088889u);
	if (1.0f < hairBlend) {
		hairBlend = 1.0f;
	} else if (hairBlend < 0.0f) {
		hairBlend = 0.0f;
	}
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(2, hairBlend);
}

// 0x24bc50 OnBikeStateMachine::CheckShootWeapon
void OnBikeStateMachine::CheckShootWeapon() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 basePosition;
	// struct MAv4 direction;
	// MAreal result;
	// MAreal dummy;
	if (!this->m_data->m_requestedShootWeapon) {
		return;
	}
	if (!this->m_character->ValidWeapon()) {
		return;
	}
	if (!this->m_data->m_realWeapon.CanShoot()) {
		return;
	}
	if (this->m_overlayIsBusyTimer != 0) {
		return;
	}
	if (this->m_fullBodyMode == OnBikeFullBodyMode_ShuntMode) {
		return;
	}
	this->m_aimTimer = 0x5a;
	MAv4 basePosition;
	MAv4 direction;
	if ((this->m_data->m_p_target).m_pPointer->IsValid()) {
		basePosition = this->m_character->GetShootPosition();
		MAv4 targetPosition = (this->m_data->m_p_target).m_pPointer->GetPosition();
		float delta[4];
		for (int i = 0; i < 4; i++) {
			delta[i] = AP_F4(targetPosition.m_Vector)[i] - AP_F4(basePosition.m_Vector)[i];
		}
		float lengthSq = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] + delta[3] * delta[3];
		// PS2 FPU: rsqrt.s of 0 gives FLT_MAX instead of Inf
		float inverseLength = 1.0f / sqrtf(lengthSq);
		for (int i = 0; i < 4; i++) {
			AP_F4(direction.m_Vector)[i] = delta[i] * inverseLength;
		}
	} else {
		direction = this->m_character->GetLineOfSight();
		basePosition = this->m_character->GetShootPosition();
	}
	if (this->m_data->m_requestedCheckTarget) {
		Ckillkillkill *killer = (Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]);
		CAutoPtr_IWeapon_int_ weapon;
		weapon.m_pPointer = (IWeapon *)&this->m_data->m_realWeapon;
		CAutoPtr_ICharacter_int_ shooter;
		shooter.m_pPointer = (ICharacter *)this->m_character;
		CAutoPtr_const_BallisticsInfo_int_ ballistics;
		ballistics.m_pPointer = nullptr;
		killer->Shoot(basePosition, direction, weapon, shooter, 0.0f, ballistics);
		this->m_data->m_realWeapon.Shoot();
	} else {
		Ckillkillkill *killer = (Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]);
		EWeapons weaponType = this->m_character->GetWeaponType();
		CAutoPtr_const_ICharacter_int_ ignore;
		ignore.m_pPointer = (ICharacter *)this->m_character;
		killer->FakeShoot(basePosition, direction, weaponType, ignore);
	}
	CCharacterRendering *rendering = &this->m_data->m_CharacterRendering;
	MAv4 lineOfSight = this->m_character->GetLineOfSight();
	EWeapons weaponType = this->m_character->GetWeaponType();
	type__6_11361 gunType = this->m_character->GetWeaponGadget();
	ELodHint lod = this->m_data->m_lastDrawLod;
	bool firstPerson = false;
	if (lod == ELodHint_DontDraw || lod == ELodHint_DrawShadowOnly) {
		firstPerson = true;
	}
	rendering->FireWeapon(this->m_data->m_m4Matrix, lineOfSight, EPropLocatorType_RightHand_1, weaponType, gunType,
	                      firstPerson);
	EWeapons shootWeapon = this->m_character->GetWeaponType();
	float duration = this->PlayOverlayAnim(ShootAnimArray[shootWeapon], OnBikeAnimationSlots_Additive, true, -1.0f);
	this->m_isShootingTimer = ps2_cvt_w_s(duration * 30.0f);
}

// 0x24bf30 OnBikeStateMachine::HoldOverlayMode
void OnBikeStateMachine::HoldOverlayMode() {
  IWeapon *pIVar1;
  bool bVar2;
  CharacterData *pCVar3;
  
  if (this->m_data->m_requestedHolsterWeapon == false) {
    if (this->m_data->m_allowShooting == false) {
      bVar2 = ((CCharacter *)(this->m_character))->ValidWeapon();
      if (bVar2) goto LAB_0024bf6c;
      pCVar3 = this->m_data;
    }
    else {
      pCVar3 = this->m_data;
    }
    if (pCVar3->m_requestedReloadWeapon == false) {
      if (this->m_fullBodyMode == OnBikeFullBodyMode_ReverseMode) {
        this->SetReverseOverlayMode();
      }
      else if ((pCVar3->m_requestedShootWeapon != false) || (bVar2 = ((CTarget *)((pCVar3->m_p_target).m_pPointer))->IsValid(), bVar2)) {
        this->SetAimOverlayMode();
      }
      else {
        pIVar1 = (this->m_data->m_requestedDrawWeapon).m_pPointer;
        if (pIVar1 != nullptr) {
          (this->m_copyOfRequestedDrawWeapon).m_pPointer = pIVar1;
          this->m_data->m_weaponAnimType = eWeaponAnimType_1Handed;
          this->PlayOverlayAnim(eAnimType_DrawGun, OnBikeAnimationSlots_Arms, false, -1.0f);
          this->m_overlayMode = OnBikeOverlayMode_DrawMode;
        }
      }
    }
    else {
      this->SetReloadOverlayMode();
    }
  }
  else {
LAB_0024bf6c:
    this->SetHolsterOverlayMode();
  }
  return;
}

// 0x24c028 OnBikeStateMachine::SetAimOverlayMode
void OnBikeStateMachine::SetAimOverlayMode() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 aimMedHash;
	// uint32 aimLowHash;
	// struct HAnimClip aimMedClip;
	// struct HAnimClip aimLowClip;
	HAnimInstance *arms = &this->m_overlayAnims[1];
	this->PlayOverlayAnim(eAnimType_AimHigh, OnBikeAnimationSlots_Arms, false, -1.0f);
	CharacterData *data = this->m_data;
	uint32 aimMedHash = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType, data->m_animDriveType,
	                                    data->m_weaponAnimType, data->m_animPositionType, eAnimType_AimMed, true);
	data = this->m_data;
	uint32 aimLowHash = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType, data->m_animDriveType,
	                                    data->m_weaponAnimType, data->m_animPositionType, eAnimType_AimLow, true);
	HAnimSystem *medSystem = (HAnimSystem *)_7hamster_g_aSingletons[0x1a];
	HAnimClip aimMedClip = [&]() {
		AnimLib__Id id(aimMedHash);
		return medSystem->GetClip(id);
	}();
	HAnimSystem *lowSystem = (HAnimSystem *)_7hamster_g_aSingletons[0x1a];
	HAnimClip aimLowClip = [&]() {
		AnimLib__Id id(aimLowHash);
		return lowSystem->GetClip(id);
	}();
	arms->AddClip(aimMedClip);
	arms->AddClip(aimLowClip);
	arms->DisableTimerUpdates();
	this->DoAim(true);
	this->m_aimTimer = 0x5a;
	this->m_hadValidTarget = (this->m_data->m_p_target).m_pPointer->IsValid();
	this->m_overlayMode = OnBikeOverlayMode_AimMode;
}

// 0x24c1d8 OnBikeStateMachine::AimOverlayMode
void OnBikeStateMachine::AimOverlayMode() {
  IWeapon *pIVar1;
  bool bVar2;
  int iVar3;
  CharacterData *pCVar4;
  HAnimInstance *anim;
  
  if (this->m_data->m_requestedHolsterWeapon != false) {
LAB_0024c218:
    this->SetHolsterOverlayMode();
    return;
  }
  if (this->m_data->m_allowShooting == false) {
    bVar2 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
    if (bVar2) goto LAB_0024c218;
    pCVar4 = this->m_data;
  }
  else {
    pCVar4 = this->m_data;
  }
  if (pCVar4->m_requestedReloadWeapon != false) {
    this->SetReloadOverlayMode();
    return;
  }
  if (this->m_fullBodyMode == OnBikeFullBodyMode_ReverseMode) {
    this->SetReverseOverlayMode();
    return;
  }
  bVar2 = ((CTarget *)((pCVar4->m_p_target).m_pPointer))->CTarget::IsValid();
  if (bVar2) {
    this->m_hadValidTarget = true;
  }
  iVar3 = this->m_aimTimer + -1;
  this->m_aimTimer = iVar3;
  if (iVar3 < 1) {
LAB_0024c2a4:
    anim = this->m_overlayAnims + 1;
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(*(anim), 0.2f);
    this->m_overlayAnimTypes[1] = eAnimType_None;
    this->PlayOverlayAnim(eAnimType_DrawGun, OnBikeAnimationSlots_Arms, false, -1.0f);
    ((HAnimInstance *)(anim))->HAnimInstance::DisableTimerUpdates();
    ((HAnimInstance *)(anim))->HAnimInstance::SetInputDrivenClipTime(1.0f, 0, true);
    this->m_overlayMode = OnBikeOverlayMode_HoldMode;
  }
  else {
    if (this->m_hadValidTarget == false) {
      pCVar4 = this->m_data;
    }
    else {
      bVar2 = ((CTarget *)((this->m_data->m_p_target).m_pPointer))->CTarget::IsValid();
      if (!bVar2) goto LAB_0024c2a4;
      pCVar4 = this->m_data;
    }
    pIVar1 = (pCVar4->m_requestedDrawWeapon).m_pPointer;
    if (pIVar1 == (IWeapon *)0x0) {
      this->CheckShootWeapon();
      this->DoAim(false);
    }
    else {
      (this->m_copyOfRequestedDrawWeapon).m_pPointer = pIVar1;
      pCVar4->m_weaponAnimType = eWeaponAnimType_1Handed;
      this->PlayOverlayAnim(eAnimType_DrawGun, OnBikeAnimationSlots_Arms, false, -1.0f);
      this->m_overlayMode = OnBikeOverlayMode_DrawMode;
    }
  }
  return;
}

// 0x24c378 OnBikeStateMachine::DoAim
void OnBikeStateMachine::DoAim(bool useBlat) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 toTarget;
	// struct MAm4 worldToLocal;
	// struct MAv4 toTargetWorld;
	// float angleLeft;
	// float leftRightBlend;
	// float angleUp;
	// float upDownBlend;
	// float (*compArray)[4];
	// float blends[3];
	// struct MAm4 &rhs;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// int i;
	// worldToLocal: transpose of the upper 3x3 of the character matrix, w lanes and col3 kept
	// (VU0 vadd with vf0 adds +0.0f to the moved lanes)
	CharacterData *data = this->m_data;
	float c0[4], c1[4], c2[4], c3[4];
	memcpy(c0, &data->m_m4Matrix.m_Matrix.col[0], 16);
	memcpy(c1, &data->m_m4Matrix.m_Matrix.col[1], 16);
	memcpy(c2, &data->m_m4Matrix.m_Matrix.col[2], 16);
	memcpy(c3, &data->m_m4Matrix.m_Matrix.col[3], 16);
	float m0[4] = { c0[0], 0.0f + c1[0], 0.0f + c2[0], c0[3] };
	float m1[4] = { 0.0f + c0[1], c1[1], 0.0f + c2[1], c1[3] };
	float m2[4] = { 0.0f + c0[2], 0.0f + c1[2], c2[2], c2[3] };
	float toTarget[4];
	if ((data->m_p_target).m_pPointer->IsValid()) {
		MAv4 targetPosition = (this->m_data->m_p_target).m_pPointer->GetPosition();
		MAv4 shootPosition = this->m_character->GetShootPosition();
		this->m_aimTimer = 0x5a;
		for (int i = 0; i < 4; i++) {
			toTarget[i] = AP_F4(targetPosition.m_Vector)[i] - AP_F4(shootPosition.m_Vector)[i];
		}
	} else {
		MAv4 lineOfSight = this->m_character->GetLineOfSight();
		memcpy(toTarget, &lineOfSight.m_Vector, 16);
	}
	float local[4];
	for (int i = 0; i < 4; i++) {
		local[i] = ((m0[i] * toTarget[0] + m1[i] * toTarget[1]) + m2[i] * toTarget[2]) + c3[i] * toTarget[3];
	}
	float lengthSq = ((local[0] * local[0] + local[1] * local[1]) + local[2] * local[2]) + local[3] * local[3];
	// PS2 VU0: vrsqrt of 0 gives FLT_MAX instead of Inf
	float q = 1.0f / sqrtf(lengthSq);
	for (int i = 0; i < 4; i++) {
		local[i] = local[i] * q;
	}
	if (local[2] < 0.0f) {
		(this->m_data->m_p_target).m_pPointer->Invalidate();
	}
	float leftRight = acos_approx(local[0]) * BITCAST(float, 0x3ec391d1u) + BITCAST(float, 0x3f19999au);
	if (leftRight < 0.0f || 1.0f < leftRight) {
		(this->m_data->m_p_target).m_pPointer->Invalidate();
	}
	if (1.0f < leftRight) {
		leftRight = 1.0f;
	} else if (leftRight < -1.0f) {
		leftRight = -1.0f;
	}
	HAnimInstance *arms = &this->m_overlayAnims[1];
	arms->SetInputDrivenClipTime(leftRight, 0, false);
	float upDown = acos_approx(local[1]) * BITCAST(float, 0x3ef47645u) + 0.5f;
	data = this->m_data;
	float (*compArray)[4] = MotocrossVertAimCompensateArray;
	if (data->m_animDriveType == Chopper) {
		compArray = ChopperVertAimCompensateArray;
	} else if (data->m_animDriveType == SportsBike) {
		compArray = SportsVertAimCompensateArray;
	}
	eSteerSegment segment = this->m_playingSteerSegmentAnim;
	if (segment == eSteerSegment_Invalid) {
		upDown = upDown + compArray[0][1] * data->m_blends[1] * BITCAST(float, 0x3ef47645u);
	} else {
		float *comp = compArray[segment];
		for (int i = 0; i < 4; i++) {
			upDown = upDown + comp[i] * data->m_blends[i] * BITCAST(float, 0x3ef47645u);
		}
	}
	if (upDown < 0.0f || 1.0f < upDown) {
		(data->m_p_target).m_pPointer->Invalidate();
	}
	if (1.0f < upDown) {
		upDown = 1.0f;
	} else if (upDown < 0.0f) {
		upDown = 0.0f;
	}
	float blends[3];
	if (0.5f <= upDown) {
		blends[2] = 0.0f;
		blends[0] = (upDown - 0.5f) + (upDown - 0.5f);
		blends[1] = 1.0f - blends[0];
	} else {
		blends[0] = 0.0f;
		blends[1] = upDown + upDown;
		blends[2] = 1.0f - blends[1];
	}
	arms->SetNormalisedClipBlends(blends, 3, useBlat, false);
}

// 0x24c958 OnBikeStateMachine::SetHandleBarPosition
void OnBikeStateMachine::SetHandleBarPosition(OnBikeAnimationSlots slot) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sBikeRiderData riderData;
	// float rawInputFromBike;
	// float time;
  IVehicle *pIVar1;
  bool bVar3;
  CAutoPtr_IHandling_int_ CVar4;
  float rawInputFromBike;
  sBikeRiderData riderData;
  
  pIVar1 = (this->m_data->m_vehicle).m_pPointer;
  CVar4 = (pIVar1)->GetHandling();
  ((CVar4.m_pPointer))->GetBikeRiderData(riderData);
  if (slot == OnBikeAnimationSlots_FullBody) {
    bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsTimeDriven();
    if (bVar3) {
      ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::DisableTimerUpdates();
    }
    rawInputFromBike = riderData.m_steerAngle + riderData.m_steerAngle;
    if (1.0f < rawInputFromBike) {
      rawInputFromBike = 1.0f;
    }
    else if (rawInputFromBike < -1.0f) {
      rawInputFromBike = -1.0f;
    }
    ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::SetInputDrivenClipTime((rawInputFromBike + 1.0f) * 0.5f, 0, false)
    ;
  }
  else {
    ((HAnimInstance *)(this->m_overlayAnims + 1))->HAnimInstance::DisableTimerUpdates();
    rawInputFromBike = riderData.m_steerAngle + riderData.m_steerAngle;
    if (1.0f < rawInputFromBike) {
      rawInputFromBike = 1.0f;
    }
    else if (rawInputFromBike < -1.0f) {
      rawInputFromBike = -1.0f;
    }
    ((HAnimInstance *)(this->m_overlayAnims + 1))->HAnimInstance::SetInputDrivenClipTime((rawInputFromBike + 1.0f) * 0.5f, 0, false);
  }
  return;
}

// 0x24cbd8 OnBikeStateMachine::OnBikeStateMachine
OnBikeStateMachine::OnBikeStateMachine() {
  HAnimInstance *this_00;
  int iVar1;
  
                    /* end of inlined section */
  this_00 = this->m_overlayAnims;
  iVar1 = 3;
  do {
    iVar1 = iVar1 + -1;
    new ((void *)(this_00)) HAnimInstance();
    this_00 = this_00 + 1;
  } while (iVar1 != -1);
  this->m_data = nullptr;
  this->m_character = nullptr;
}

// 0x24cc40 OnBikeStateMachine::~OnBikeStateMachine
OnBikeStateMachine::~OnBikeStateMachine() {
  bool bVar1;
  HAnimInstance *this_00;
  
  this->m_data = nullptr;
  this->m_character = nullptr;
  if ((this != (OnBikeStateMachine *)0xfffffff0) && (this->m_overlayAnims != (HAnimInstance *)this->m_overlayAnimTypes)) {
    this_00 = this->m_overlayAnims + 3;
    do {
      this_00->~HAnimInstance();
      bVar1 = this->m_overlayAnims != this_00;
      this_00 = this_00 + -1;
    } while (bVar1);
  }
  return;
}

// 0x24ccc8 OnBikeStateMachine::Release
void OnBikeStateMachine::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  bool bVar1;
  HAnimInstance *this_00;
  eAnimType *peVar2;
  int i;
  
  bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar1) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
    this->m_data->m_fullBodyAnimType = eAnimType_Undef;
  }
  this_00 = this->m_overlayAnims;
  i = 2;
  peVar2 = this->m_overlayAnimTypes;
  do {
    peVar2 = peVar2 + 1;
    this_00 = this_00 + 1;
    bVar1 = (this_00)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(*(this_00), 0.2f);
      *peVar2 = eAnimType_Undef;
    }
    i = i + -1;
  } while (-1 < i);
  this->m_data = (CharacterData *)0x0;
  this->m_character = (CCharacter *)0x0;
  return;
}

// 0x24cd98 OnBikeStateMachine::StepFullBodyMode
void OnBikeStateMachine::StepFullBodyMode() {
	switch (this->m_fullBodyMode) {
	case OnBikeFullBodyMode_NULLMode:
		break;
	case OnBikeFullBodyMode_StoppedMode:
		this->StoppedMode();
		break;
	case OnBikeFullBodyMode_FootUpMode:
		this->FootUpMode();
		break;
	case OnBikeFullBodyMode_FootDownMode:
		this->FootDownMode();
		break;
	case OnBikeFullBodyMode_ReverseMode:
		this->ReverseMode();
		break;
	case OnBikeFullBodyMode_RideMode:
		this->RideMode();
		break;
	case OnBikeFullBodyMode_ShuntMode:
		this->ShuntMode();
		break;
	case OnBikeFullBodyMode_DeathMode:
		this->DeathMode();
		break;
	default:
		// PS2 also passes the mode in $5 for the %d
		Pint((char *)"Unknown full body mode %d");
		break;
	}
}

// 0x24ce58 OnBikeStateMachine::StepOverlayMode
void OnBikeStateMachine::StepOverlayMode() {
	switch (this->m_overlayMode) {
	case OnBikeOverlayMode_NULLMode:
		break;
	case OnBikeOverlayMode_IdleMode:
		this->IdleOverlayMode();
		break;
	case OnBikeOverlayMode_DrawMode:
		this->DrawOverlayMode();
		break;
	case OnBikeOverlayMode_HoldMode:
		this->HoldOverlayMode();
		break;
	case OnBikeOverlayMode_AimMode:
		this->AimOverlayMode();
		break;
	case OnBikeOverlayMode_ReverseMode:
		this->ReverseOverlayMode();
		break;
	case OnBikeOverlayMode_HolsterMode:
		this->HolsterOverlayMode();
		break;
	case OnBikeOverlayMode_ReloadMode:
		this->ReloadOverlayMode();
		break;
	default:
		// PS2 also passes the mode in $5 for the %d
		Pint((char *)"Unknown overlay mode %d");
		break;
	}
}

// 0x24cf18 OnBikeStateMachine::SetMode
void OnBikeStateMachine::SetMode(OnBikeFullBodyMode m) {
  this->m_fullBodyMode = m;
  return;
}

// 0x24cf20 OnBikeStateMachine::SetOverlayMode
void OnBikeStateMachine::SetOverlayMode(OnBikeOverlayMode m) {
  this->m_overlayMode = m;
  return;
}

// 0x24cf28 OnBikeStateMachine::IsStrafing
bool OnBikeStateMachine::IsStrafing() {
  bool isAiming;
  bool bVar2;
  
  isAiming = this->IsAiming();
  bVar2 = false;
  if (isAiming) {
    bVar2 = ((CTarget *)((this->m_data->m_p_target).m_pPointer))->IsValid();
  }
  return bVar2;
}

// 0x24cf78 OnBikeStateMachine::IsShooting
bool OnBikeStateMachine::IsShooting() {
  return this->m_isShootingTimer != 0;
}

// 0x24cf88 OnBikeStateMachine::NeedToStepCharacter
bool OnBikeStateMachine::NeedToStepCharacter() {
	bool busy = false;
	if (this->m_character->IsDead()) {
		busy = true;
	} else if (this->m_character->GetWeapon__c().m_pPointer != nullptr) {
		busy = true;
	} else if (this->m_data->m_requestedExitVehicle) {
		busy = true;
	}
	if (busy) {
		return true;
	}
	return this->m_fullBodyMode != OnBikeFullBodyMode_RideMode;
}

// 0x24d020 OnBikeStateMachine::SetStoppedMode
void OnBikeStateMachine::SetStoppedMode(bool longBlendIn, bool superLongBlendIn) {
	// locals in the PS2 build (incl. inlined callees):
	// float blendInTime;
  float blendInTime;
  bool bVar1;
  
  bVar1 = (this->m_overlayAnims + 2)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()
  ;
  if (bVar1) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(*(this->m_overlayAnims + 2), 0.2f);
    this->m_overlayAnimTypes[2] = eAnimType_None;
  }
  blendInTime = -1.0f;
  if ((longBlendIn) && (blendInTime = 0.1f, superLongBlendIn)) {
    blendInTime = 0.2f;
  }
  this->PlayFullBodyAnim(eAnimType_SteerSlow, -1.0f);
  this->PlayOverlayAnim(eAnimType_FootDownLeftPose, OnBikeAnimationSlots_Legs, false, blendInTime);
  ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(2, 1.0f);
  ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(2, 1.0f);
  this->SetHandleBarPosition(OnBikeAnimationSlots_FullBody);
  this->m_data->m_lookIdleRequested = true;
  this->m_fullBodyMode = OnBikeFullBodyMode_StoppedMode;
  return;
}

// 0x24d158 OnBikeStateMachine::StoppedMode
void OnBikeStateMachine::StoppedMode() {
	// locals in the PS2 build (incl. inlined callees):
	// eBikeMovementState bikeState;
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ handling;
  long bikeGetMovementState;
  
  pIVar1 = (this->m_data->m_vehicle).m_pPointer;
  handling = (pIVar1)->GetHandling();
  bikeGetMovementState = ((handling.m_pPointer))->BikeGetMovementState();
  if (bikeGetMovementState == 0) {
    this->SetFootUpMode();
  }
  else if (bikeGetMovementState == 1) {
    this->SetReverseMode();
  }
  else if (this->m_data->m_requestedExitVehicle == false) {
    this->SetHandleBarPosition(OnBikeAnimationSlots_FullBody);
  }
  else {
    this->ExitVehicle();
  }
  return;
}

// 0x24d200 OnBikeStateMachine::SetFootUpMode
void OnBikeStateMachine::SetFootUpMode() {
  this->PlayFullBodyAnim(eAnimType_SteerSlow, -1.0f);
  this->PlayOverlayAnim(eAnimType_FootDownLeft, OnBikeAnimationSlots_Legs, false, -1.0f);
  ((HAnimInstance *)(this->m_overlayAnims + 2))->PlayBackwards();
  this->SetHandleBarPosition(OnBikeAnimationSlots_FullBody);
  this->m_fullBodyMode = OnBikeFullBodyMode_FootUpMode;
  return;
}

// 0x24d270 OnBikeStateMachine::FootUpMode
void OnBikeStateMachine::FootUpMode() {
  bool bVar1;
  
  bVar1 = ((HAnimInstance *)(this->m_overlayAnims + 2))->HAnimInstance::IsFinished();
  if (bVar1) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(*(this->m_overlayAnims + 2), 0.2f);
    this->SetRideMode();
  }
  else {
    this->SetHandleBarPosition(OnBikeAnimationSlots_FullBody);
  }
  return;
}

// 0x24d2e8 OnBikeStateMachine::SetReverseMode
void OnBikeStateMachine::SetReverseMode() {
  bool bVar1;
  
  bVar1 = (this->m_overlayAnims + 2)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()
  ;
  if (bVar1) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(*(this->m_overlayAnims + 2), 0.2f);
    this->m_overlayAnimTypes[2] = eAnimType_None;
  }
  this->PlayFullBodyAnim(eAnimType_SteerSlowReverse, -1.0f);
  this->m_fullBodyMode = OnBikeFullBodyMode_ReverseMode;
  return;
}

// 0x24d368 OnBikeStateMachine::SetRideMode
void OnBikeStateMachine::SetRideMode() {
  this->m_leftRightInputFromBikeVel = 0.0f;
  this->m_leftRightInputFromBike = 0.0f;
  this->m_forwardsInputFromBike = 0.0f;
  this->m_leftFactor = 0.0f;
  this->m_rightFactor = 0.0f;
  this->m_playingSteerSegmentAnim = eSteerSegment_Invalid;
  this->PlayOverlayAnim(eAnimType_FlappingHair, OnBikeAnimationSlots_Legs, false, -1.0f);
  this->DoFastSteer(true, true);
  this->m_fullBodyMode = OnBikeFullBodyMode_RideMode;
  return;
}

// 0x24d3d8 OnBikeStateMachine::SetShuntMode
void OnBikeStateMachine::SetShuntMode(int anim) {
  if (1 < (uint)anim) {
    anim = 0;
  }
  this->PlayFullBodyAnim(ShuntAnimArray[anim], -1.0f);
  this->m_fullBodyMode = OnBikeFullBodyMode_ShuntMode;
  return;
}

// 0x24d428 OnBikeStateMachine::ShuntMode
void OnBikeStateMachine::ShuntMode() {
  bool isFinished;
  
  if (this->m_data->m_requestedExitVehicle == false) {
    isFinished = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished();
    if (isFinished) {
      this->m_leftRightInputFromBikeVel = 0.0f;
      this->m_leftRightInputFromBike = 0.0f;
      this->m_forwardsInputFromBike = 0.0f;
      this->m_leftFactor = 0.0f;
      this->m_rightFactor = 0.0f;
      this->m_playingSteerSegmentAnim = eSteerSegment_Invalid;
      this->PlayOverlayAnim(eAnimType_FlappingHair, OnBikeAnimationSlots_Legs, false, -1.0f);
      this->DoFastSteer(true, true);
      this->m_fullBodyMode = OnBikeFullBodyMode_RideMode;
    }
  }
  else {
    this->ExitVehicle();
  }
  return;
}

// 0x24d4c8 OnBikeStateMachine::SetDeathMode
void OnBikeStateMachine::SetDeathMode() {
  (this->m_data->m_animState).m_state = eAState_Dead;
  this->m_fullBodyMode = OnBikeFullBodyMode_DeathMode;
  return;
}

// 0x24d4e0 OnBikeStateMachine::DeathMode
void OnBikeStateMachine::DeathMode() {
	// locals in the PS2 build (incl. inlined callees):
	// struct sSimpleInstruction_eMsgDriverKilled_ msg;
  IVehicle *pIVar1;
  sSimpleInstruction_eMsgDriverKilled_ msg;
  
  pIVar1 = (this->m_data->m_vehicle).m_pPointer;
  if (pIVar1 != (IVehicle *)0x0) {
    msg.msgid = eMsgDriverKilled;
    (pIVar1)->SendVehicleMessage(*((IVehicleMessage *)&msg));
  }
  this->m_data->m_requestedEnterExitReason = eChangeVehicle_DieOffBike;
  this->ExitVehicle();
  return;
}

// 0x24d540 OnBikeStateMachine::SetIdleOverlayMode
void OnBikeStateMachine::SetIdleOverlayMode() {
  this->m_overlayMode = OnBikeOverlayMode_IdleMode;
  return;
}

// 0x24d550 OnBikeStateMachine::IdleOverlayMode
void OnBikeStateMachine::IdleOverlayMode() {
  CharacterData *data;
  bool bVar2;
  
  if (this->m_fullBodyMode == OnBikeFullBodyMode_ReverseMode) {
    this->SetReverseOverlayMode();
  }
  else {
    data = this->m_data;
    if ((data->m_requestedDrawWeapon).m_pPointer == nullptr) {
      if ((data->m_requestedHolsterWeapon != false) || ((data->m_allowShooting == false && (bVar2 = ((CCharacter *)(this->m_character))->ValidWeapon(), bVar2)))) {
        this->SetHolsterOverlayMode();
      }
    }
    else {
      this->SetDrawOverlayMode();
    }
  }
  return;
}

// 0x24d5d8 OnBikeStateMachine::SetDrawOverlayMode
void OnBikeStateMachine::SetDrawOverlayMode() {
  (this->m_copyOfRequestedDrawWeapon).m_pPointer = (this->m_data->m_requestedDrawWeapon).m_pPointer;
  this->m_data->m_weaponAnimType = eWeaponAnimType_1Handed;
  this->PlayOverlayAnim(eAnimType_DrawGun, OnBikeAnimationSlots_Arms, false, -1.0f);
  this->m_overlayMode = OnBikeOverlayMode_DrawMode;
  return;
}

// 0x24d630 OnBikeStateMachine::DrawOverlayMode
void OnBikeStateMachine::DrawOverlayMode() {
  bool isFinished;
  
  isFinished = ((HAnimInstance *)(this->m_overlayAnims + 1))->IsFinished();
  if (isFinished) {
    if (this->m_fullBodyMode == OnBikeFullBodyMode_ReverseMode) {
      this->SetReverseOverlayMode();
    }
    else {
      this->SetAimOverlayMode();
    }
  }
  return;
}

// 0x24d690 OnBikeStateMachine::IsAiming
bool OnBikeStateMachine::IsAiming() {
  return this->m_overlayMode == OnBikeOverlayMode_AimMode;
}

// 0x24d6a0 OnBikeStateMachine::SetReverseOverlayMode
void OnBikeStateMachine::SetReverseOverlayMode() {
  this->PlayOverlayAnim(eAnimType_SteerSlowReverseSteer, OnBikeAnimationSlots_Arms, false, -1.0f);
  this->SetHandleBarPosition(OnBikeAnimationSlots_Arms);
  this->m_overlayMode = OnBikeOverlayMode_ReverseMode;
  return;
}

// 0x24d6f0 OnBikeStateMachine::ReverseOverlayMode
void OnBikeStateMachine::ReverseOverlayMode() {
  bool bVar1;
  
  if (this->m_fullBodyMode == OnBikeFullBodyMode_ReverseMode) {
    this->SetHandleBarPosition(OnBikeAnimationSlots_Arms);
  }
  else {
    bVar1 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
    if (bVar1) {
      this->PlayOverlayAnim(eAnimType_DrawGun, OnBikeAnimationSlots_Arms, false, -1.0f);
      ((HAnimInstance *)(this->m_overlayAnims + 1))->HAnimInstance::DisableTimerUpdates();
      ((HAnimInstance *)(this->m_overlayAnims + 1))->HAnimInstance::SetInputDrivenClipTime(1.0f, 0, true);
      this->m_overlayMode = OnBikeOverlayMode_HoldMode;
    }
    else {
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(*(this->m_overlayAnims + 1), 0.2f);
      this->m_overlayMode = OnBikeOverlayMode_IdleMode;
      this->m_overlayAnimTypes[1] = eAnimType_None;
    }
  }
  return;
}

// 0x24d7b8 OnBikeStateMachine::SetHolsterOverlayMode
void OnBikeStateMachine::SetHolsterOverlayMode() {
  this->PlayOverlayAnim(eAnimType_DrawGun, OnBikeAnimationSlots_Arms, false, -1.0f);
  ((HAnimInstance *)(this->m_overlayAnims + 1))->PlayBackwards();
  this->m_overlayMode = OnBikeOverlayMode_HolsterMode;
  return;
}

// 0x24d800 OnBikeStateMachine::HolsterOverlayMode
void OnBikeStateMachine::HolsterOverlayMode() {
  bool bVar1;
  
  bVar1 = ((HAnimInstance *)(this->m_overlayAnims + 1))->HAnimInstance::IsFinished();
  if (bVar1) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(*(this->m_overlayAnims + 1), 0.2f);
    this->m_overlayMode = OnBikeOverlayMode_IdleMode;
    this->m_overlayAnimTypes[1] = eAnimType_None;
  }
  return;
}

// 0x24d868 OnBikeStateMachine::SetReloadOverlayMode
void OnBikeStateMachine::SetReloadOverlayMode() {
  this->PlayOverlayAnim(eAnimType_Reload, OnBikeAnimationSlots_Arms, false, -1.0f);
  this->m_overlayMode = OnBikeOverlayMode_ReloadMode;
  ((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::Reload();
  return;
}

// 0x24d8b8 OnBikeStateMachine::ReloadOverlayMode
void OnBikeStateMachine::ReloadOverlayMode() {
  bool isFinished;
  
  isFinished = ((HAnimInstance *)(this->m_overlayAnims + 1))->IsFinished();
  if (isFinished) {
    this->SetAimOverlayMode();
  }
  return;
}

