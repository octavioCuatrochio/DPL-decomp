// STATUS: PORTED (see untested list in test output: PS2 crashes on random inputs)
// bucket: broken   PS2 file: Projects/Driver4/Simulation/Characters/InCarStateMachine.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/InCarStateMachine.cpp
#include "dpl.h"
#include "vu0_math.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x23a720 InCarStateMachine::Initialise
void InCarStateMachine::Initialise(struct CCharacter *character, struct CharacterData *data) {
	this->m_character = character;
	this->m_data = data;
	AP_SET4(this->m_v4Vel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(this->m_v4PrevVel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(this->m_v4Accel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_bOnBike = false;
	this->m_doorAngle = 0.0f;
	this->m_doorPart = PST_NONE;
	this->m_bdoorTimerOn = false;
	this->m_fdoorTimer = 0.0f;
	this->m_bCloseDoorOn = false;
	this->m_bCloseDoorRequested = false;
	this->m_bSmashWindow = false;
	this->m_bTimerOn = false;
	this->m_fTimer = 0.0f;
	this->m_bOverlayTimerOn = false;
	this->m_fOverlayTimer = 0.0f;
	this->m_bAdditiveTimerOn = false;
	this->m_fAdditiveTimer = 0.0f;
	this->m_fAdditiveTimerTarget = -1.0f;
	this->m_fdoorTimerTarget = -1.0f;
	this->m_fTimerTarget = -1.0f;
	this->m_fOverlayTimerTarget = -1.0f;
	MAreal seed = maRand();
	(this->m_nextWeapon).m_pPointer = nullptr;
	AP_F4(this->m_vAimMinBound)[0] = 1.0f;
	AP_F4(this->m_vAimMinBound)[1] = 1.0f;
	AP_F4(this->m_vAimMaxBound)[0] = 1.0f;
	AP_F4(this->m_vAimMaxBound)[1] = 1.0f;
	this->m_bReload = false;
	this->m_bWeaponTimerOn = false;
	this->m_mode = eMode_None;
	this->m_overlayMode = eOverlayMode_None;
	this->m_fSeed = seed;
	ResetAdditiveModes();

	bool inVehicle = false;
	CAutoPtr_IVehicle_int_ vehicle = this->m_character->GetVehicle();
	if (vehicle.m_pPointer != nullptr) {
		vehicle = this->m_character->GetVehicle();
		CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle.m_pPointer->GetSpecification();
		EFactoryType handling = ((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType();
		inVehicle = handling != EFactoryType_Bike_Handling;
	}
	if (!inVehicle || this->m_data->m_embarkationState != EDriverEmbarkationState_Driving) {
		this->m_additiveMode[0] = eAdditiveMode_None;
		this->m_mode = eMode_None;
		this->m_overlayMode = eOverlayMode_None;
		return;
	}

	vehicle = this->m_character->GetVehicle();
	CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle.m_pPointer->GetSpecification();
	this->m_bOnBike = ((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() == EFactoryType_Bike_Handling;
	this->m_doorPart = DoorPanelFromPosition(this->m_data->m_animPositionType);
	this->m_doorAngle = 0.0f;
	vehicle = this->m_character->GetVehicle();
	MAv4 v4vel = vehicle.m_pPointer->GetVelocity();
	CharacterData *characterData = this->m_data;
	float *m4 = (float *)&characterData->m_m4Matrix;
	bool validMatrix = false;
	if (m4[3] == 0.0f && m4[7] == 0.0f && m4[11] == 0.0f && m4[15] == 1.0f) {
		validMatrix = characterData->m_m4Matrix.rotationIsOrthonormal(1e-05f);
	}
	if (!validMatrix) {
		AP_SET4(this->m_v4Vel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(this->m_v4PrevVel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(this->m_v4Accel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	} else {
		MAm4 m4InvM;
		m4InvM.invertRotateTranslate(this->m_data->m_m4Matrix);
		float *inv = (float *)&m4InvM;
		float *vel = AP_F4(v4vel.m_Vector);
		float local[4];
		for (int i = 0; i < 4; i++) {
			local[i] = inv[0 + i] * vel[0] + inv[4 + i] * vel[1] + inv[8 + i] * vel[2] + inv[12 + i] * vel[3];
		}
		AP_SET4(this->m_v4PrevVel.m_Vector, local[0], local[1], local[2], local[3]);
		AP_SET4(this->m_v4Accel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(this->m_v4Vel.m_Vector, local[0], local[1], local[2], local[3]);
	}

	HAnimControl *animControl = (this->m_data->m_piAnimControl).m_pPointer;
	if (animControl == nullptr) {
		this->m_mode = eMode_None;
		this->m_overlayMode = eOverlayMode_None;
		this->m_additiveMode[0] = eAdditiveMode_None;
	} else {
		animControl->SetSlotBlend(_17InCarStateMachine_s_fullSlot, 1.0f);
		(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_overlaySlot, 1.0f);
		(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_additiveSlot, 1.0f);
		PlayFullBodyAnim(eAnimType_StandardPose, false);
		if (this->m_data->m_fullBodyAnim.__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			this->m_data->m_lookIdleRequested = true;
			AnimLib__Id baseId = GetIDForAnim(eAnimType_StandardPose, false);
			HAnimClip baseClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(baseId);
			eAnimType playedType;
			CharacterData *cd = this->m_data;
			if (baseClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
				HAnimClip clipCopy = baseClip;
				HAnimInstance played = (cd->m_piAnimControl).m_pPointer->PlayAnimation(clipCopy, 0, 0.0f);
				cd->m_fullBodyAnim = played;
				playedType = eAnimType_StandardPose;
			} else {
				playedType = eAnimType_Undef;
			}
			cd->m_fullBodyAnimType = playedType;
		}
		if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			s_eInitialFullBodyAnim = this->m_data->m_fullBodyAnimType;
		}
		characterData = this->m_data;
		characterData->m_CharacterRendering.Initialise(characterData->m_characterType, characterData->m_piAnimControl);
		s_eInitialOverlayAnim = eAnimType_None;
		CAutoPtr_const_IVehicle_int_ constVehicle;
		constVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
		MAv2 *bounds = getDoorAnimAimSpaceBounds(constVehicle, this->m_data->m_door);
		if (bounds != nullptr) {
			this->m_vAimMinBound = bounds[0];
			this->m_vAimMaxBound = bounds[1];
		}
		this->m_overlayMode = eOverlayMode_None;
		switch ((this->m_data->m_animState).m_condition) {
		case eACond_None:
		case eACond_Default:
		case eACond_Crouch:
			SetIdleMode(false);
			break;
		case eACond_Sitting:
			if ((this->m_data->m_animState).m_state == eAState_Drive) {
				SetDriveMode(true);
			} else {
				SetIdleMode(true);
			}
			break;
		case eACond_Frozen:
			if ((this->m_data->m_animState).m_state == eAState_Dead) {
				Die();
				if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
					this->m_data->m_fullBodyAnim.SetClipTime(1.0f);
				}
				this->m_mode = eMode_Dead;
			} else {
				SetIdleMode(false);
			}
			if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
				this->m_data->m_fullBodyAnim.DisableTimerUpdates();
			}
			break;
		default:
			break;
		}
		if (this->m_data->m_animPositionType == eCharPositionType_Driver && this->m_character->ValidWeapon()) {
			LockDoor();
		}
		bool weaponTimer = false;
		if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
			weaponTimer = this->m_data->m_eRoleInLife == eCharacterRole_Player;
		}
		this->m_bWeaponTimerOn = weaponTimer;
		if ((uint)(this->m_mode - eMode_Idle) < 2 && this->m_character->ValidWeapon()) {
			this->m_bSmashWindow = true;
			SmashWindow(true);
			if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
				PlayFullBodyAnim(eAnimType_SteerForwardsReverse, true);
			} else {
				PlayFullBodyAnim(eAnimType_DrawnGunPose, true);
			}
			if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
				this->m_data->m_fullBodyAnim.DisableTimerUpdates();
				this->m_data->m_fullBodyAnim.SetInputDrivenClipTime(0.5f, 0, false);
			}
			this->m_overlayMode = eOverlayMode_None;
			ResetOverlayTimer();
			if (this->m_data->m_requestedAimWeapon == true) {
				if (this->m_data->m_p_target.m_pPointer->IsValid()) {
					TargetWeapon();
				} else {
					AimWeapon();
				}
			}
		}
	}
	eMode mode = this->m_mode;
	if (mode == eMode_None) {
		return;
	}
	StepMode(mode);
	if (this->m_overlayMode != eOverlayMode_None) {
		StepOverlayMode(this->m_overlayMode);
	}
	eAdditiveMode additive = this->m_additiveMode[0];
	if (additive != eAdditiveMode_None) {
		StepAdditiveMode(additive, 0);
	}
}

// 0x23ae98 InCarStateMachine::Step
void InCarStateMachine::Step(struct CCharacter *character, struct CharacterData *data, MAreal dt) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4Vel;
	// struct MAm4 m4InvM;
	// MAreal s;
	// MAreal dummy;
	// eMode &__x;
  char cVar1;
  IVehicle *pIVar2;
  float fVar4;
  float fVar5;
  float fVar6;
  bool bVar7;
  CAutoPtr_const_IVehicleSpecification_int_ CVar8;
  EFactoryType EVar9;
  MAv4 MVar10;
  CharacterData *pCVar11;
  eMode eVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  MAm4 m4InvM;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  
  pCVar11 = this->m_data;
  if (pCVar11 == (CharacterData *)0x0) {
    return;
  }
  if (this->m_character == (CCharacter *)0x0) {
    return;
  }
  if ((pCVar11->m_vehicle).m_pPointer == (IVehicle *)0x0) {
    return;
  }
  if (pCVar11->m_requestedArrested != false) {
    pCVar11->m_isArrested = true;
  }
  pIVar2 = (this->m_data->m_vehicle).m_pPointer;
  MVar10 = (pIVar2)->GetVelocity();
  ((MAm4 *)(&m4InvM))->MAm4::invertRotateTranslate(this->m_data->m_m4Matrix);
  fVar13 = 1.0f / dt;
  fStack_30 = AP_F4(MVar10.m_Vector)[0];
  fStack_2c = AP_F4(MVar10.m_Vector)[1];
  fStack_28 = AP_F4(MVar10.m_Vector)[2];
  fStack_24 = AP_F4(MVar10.m_Vector)[3];
  fVar15 = AP_F4((this->m_v4Vel).m_Vector)[0];
  fVar16 = AP_F4((this->m_v4Vel).m_Vector)[1];
  fVar17 = AP_F4((this->m_v4Vel).m_Vector)[2];
  fVar18 = AP_F4((this->m_v4Vel).m_Vector)[3];
  fVar14 = AP_F4(m4InvM.m_Matrix.col[0])[0] * fStack_30 + AP_F4(m4InvM.m_Matrix.col[1])[0] * fStack_2c +
           AP_F4(m4InvM.m_Matrix.col[2])[0] * fStack_28 + AP_F4(m4InvM.m_Matrix.col[3])[0] * fStack_24;
  fVar4 = AP_F4(m4InvM.m_Matrix.col[0])[1] * fStack_30 + AP_F4(m4InvM.m_Matrix.col[1])[1] * fStack_2c +
          AP_F4(m4InvM.m_Matrix.col[2])[1] * fStack_28 + AP_F4(m4InvM.m_Matrix.col[3])[1] * fStack_24;
  fVar5 = AP_F4(m4InvM.m_Matrix.col[0])[2] * fStack_30 + AP_F4(m4InvM.m_Matrix.col[1])[2] * fStack_2c +
          AP_F4(m4InvM.m_Matrix.col[2])[2] * fStack_28 + AP_F4(m4InvM.m_Matrix.col[3])[2] * fStack_24;
  fVar6 = AP_F4(m4InvM.m_Matrix.col[0])[3] * fStack_30 + AP_F4(m4InvM.m_Matrix.col[1])[3] * fStack_2c +
          AP_F4(m4InvM.m_Matrix.col[2])[3] * fStack_28 + AP_F4(m4InvM.m_Matrix.col[3])[3] * fStack_24;
  bVar7 = this->m_bTimerOn;
  AP_F4((this->m_v4Vel).m_Vector)[0] = fVar14;
  AP_F4((this->m_v4Vel).m_Vector)[1] = fVar4;
  AP_F4((this->m_v4Vel).m_Vector)[2] = fVar5;
  AP_F4((this->m_v4Vel).m_Vector)[3] = fVar6;
  AP_F4((this->m_v4PrevVel).m_Vector)[0] = fVar15;
  AP_F4((this->m_v4PrevVel).m_Vector)[1] = fVar16;
  AP_F4((this->m_v4PrevVel).m_Vector)[2] = fVar17;
  AP_F4((this->m_v4PrevVel).m_Vector)[3] = fVar18;
  AP_F4((this->m_v4Accel).m_Vector)[0] = (fVar14 - fVar15) * fVar13;
  AP_F4((this->m_v4Accel).m_Vector)[1] = (fVar4 - fVar16) * fVar13;
  AP_F4((this->m_v4Accel).m_Vector)[2] = (fVar5 - fVar17) * fVar13;
  AP_F4((this->m_v4Accel).m_Vector)[3] = (fVar6 - fVar18) * fVar13;
  if (bVar7 == true) {
    if ((this->m_data->m_vehicle).m_pPointer == (IVehicle *)0x0) {
      this->m_fTimer = this->m_fTimerTarget;
      this->m_fTimerTarget = -1.0f;
    }
    else {
      fVar14 = this->m_fTimer + dt;
      this->m_fTimer = fVar14;
      if (fVar14 < this->m_fTimerTarget) goto LAB_0023afb8;
      this->m_fTimer = this->m_fTimerTarget;
    }
    this->m_bTimerOn = false;
  }
LAB_0023afb8:
  if (this->m_bOverlayTimerOn == true) {
    if ((this->m_data->m_vehicle).m_pPointer == (IVehicle *)0x0) {
      this->m_fOverlayTimer = this->m_fOverlayTimerTarget;
      this->m_fOverlayTimerTarget = -1.0f;
LAB_0023b00c:
      this->m_bOverlayTimerOn = false;
    }
    else {
      fVar14 = this->m_fOverlayTimer + dt;
      this->m_fOverlayTimer = fVar14;
      if (this->m_fOverlayTimerTarget <= fVar14) {
        this->m_fOverlayTimer = this->m_fOverlayTimerTarget;
        goto LAB_0023b00c;
      }
    }
    cVar1 = this->m_bAdditiveTimerOn;
  }
  else {
    cVar1 = this->m_bAdditiveTimerOn;
  }
  if (cVar1 == '\x01') {
    if ((this->m_data->m_vehicle).m_pPointer == (IVehicle *)0x0) {
      this->m_fAdditiveTimer = this->m_fAdditiveTimerTarget;
      this->m_fAdditiveTimerTarget = -1.0f;
LAB_0023b064:
      this->m_bAdditiveTimerOn = false;
    }
    else {
      fVar14 = this->m_fAdditiveTimer + dt;
      this->m_fAdditiveTimer = fVar14;
      if (this->m_fAdditiveTimerTarget <= fVar14) {
        this->m_fAdditiveTimer = this->m_fAdditiveTimerTarget;
        goto LAB_0023b064;
      }
    }
    cVar1 = this->m_bdoorTimerOn;
  }
  else {
    cVar1 = this->m_bdoorTimerOn;
  }
  pCVar11 = this->m_data;
  if (cVar1 == '\x01') {
    if ((pCVar11->m_vehicle).m_pPointer == (IVehicle *)0x0) {
      this->m_fdoorTimer = this->m_fdoorTimerTarget;
      this->m_fdoorTimerTarget = -1.0f;
LAB_0023b0b8:
      this->m_bdoorTimerOn = false;
    }
    else {
      fVar14 = this->m_fdoorTimer + dt;
      this->m_fdoorTimer = fVar14;
      if (this->m_fdoorTimerTarget <= fVar14) {
        this->m_fdoorTimer = this->m_fdoorTimerTarget;
        goto LAB_0023b0b8;
      }
    }
    pCVar11 = this->m_data;
  }
  if (pCVar11 == (CharacterData *)0x0) {
    eVar12 = this->m_mode;
  }
  else {
    pIVar2 = (pCVar11->m_vehicle).m_pPointer;
    if (pIVar2 == (IVehicle *)0x0) {
      eVar12 = this->m_mode;
    }
    else if (pCVar11->m_embarkationState == EDriverEmbarkationState_Driving) {
      CVar8 = (pIVar2)->GetSpecification();
      EVar9 = ((CVehicleSpecification *)((CVehicleSpecification *)CVar8.m_pPointer))->CVehicleSpecification::GetHandlingType();
      if (EVar9 == EFactoryType_Bike_Handling) {
        eVar12 = this->m_mode;
      }
      else {
        if (this->m_data->m_health == 0.0f) {
          if ((this->m_data->m_animState).m_state != eAState_Dead) {
            if (this->m_mode == eMode_Death) {
              eVar12 = this->m_mode;
            }
            else {
              this->Die();
              eVar12 = this->m_mode;
            }
            goto LAB_0023b1e8;
          }
          pCVar11 = this->m_data;
        }
        else {
          pCVar11 = this->m_data;
        }
        if (pCVar11->m_requestedExitVehicle == false) {
          bVar7 = ((CCharacter *)(this->m_character))->CCharacter::ShouldPlayNewMissionAnimations();
          if (bVar7) {
            if (this->m_mode == eMode_Mission) {
              eVar12 = this->m_mode;
            }
            else {
              this->SetMissionMode();
              eVar12 = this->m_mode;
            }
          }
          else if (this->m_bCloseDoorRequested == true) {
            if (this->m_data->m_embarkationState == EDriverEmbarkationState_Driving) {
              bVar7 = this->CloseDoor(this->m_data->m_door);
              this->m_bCloseDoorRequested = !bVar7;
              eVar12 = this->m_mode;
            }
            else {
              eVar12 = this->m_mode;
            }
          }
          else {
            eVar12 = this->m_mode;
          }
        }
        else if (pCVar11->m_embarkationState == EDriverEmbarkationState_Driving) {
          this->ExitVehicle();
          eVar12 = this->m_mode;
        }
        else {
          eVar12 = this->m_mode;
        }
      }
    }
    else {
      eVar12 = this->m_mode;
    }
  }
LAB_0023b1e8:
  if (eVar12 == eMode_None) {
    eVar12 = this->m_mode;
  }
  else if ((this->m_data->m_animState).m_state == eAState_Dead || eVar12 == eMode_Mission) {
    eVar12 = this->m_mode;
  }
  else {
    this->StepWeapon();
    eVar12 = this->m_mode;
  }
  if (eVar12 == eMode_None) {
    pCVar11 = this->m_data;
  }
  else {
    this->StepMode(eVar12);
    if (this->m_overlayMode != eOverlayMode_None) {
      this->StepOverlayMode(this->m_overlayMode);
    }
    this->StepAdditiveModes();
    pCVar11 = this->m_data;
  }
  if ((pCVar11 != (CharacterData *)0x0) && (pIVar2 = (pCVar11->m_vehicle).m_pPointer, pIVar2 != (IVehicle *)0x0)) {
    CVar8 = (pIVar2)->GetSpecification()
    ;
    EVar9 = ((CVehicleSpecification *)((CVehicleSpecification *)CVar8.m_pPointer))->CVehicleSpecification::GetHandlingType();
    if (EVar9 != EFactoryType_Bike_Handling) {
      this->HandleEvents();
    }
  }
  return;
}

// 0x23b2b0 InCarStateMachine::StepWeapon
void InCarStateMachine::StepWeapon() {
  bool bVar1;
  CharacterData *pCVar2;
  
  pCVar2 = this->m_data;
  if ((pCVar2->m_requestedDrawWeapon).m_pPointer != nullptr) {
    bVar1 = ((CCharacter *)(this->m_character))->ValidWeapon();
    if ((bVar1) || ((this->m_nextWeapon).m_pPointer != nullptr)) {
      bVar1 = this->IsWeaponDrawn(true);
      if (bVar1) {
        bVar1 = this->IsHolstering();
        if (bVar1) {
          pCVar2 = this->m_data;
        }
        else {
          this->SwapWeapon();
          pCVar2 = this->m_data;
        }
      }
      else {
        pCVar2 = this->m_data;
      }
    }
    else {
      bVar1 = this->IsHolstering();
      if (bVar1) {
        pCVar2 = this->m_data;
      }
      else {
        this->DrawWeapon();
        pCVar2 = this->m_data;
      }
    }
  }
  if ((pCVar2->m_requestedReloadWeapon == true) && ((this->m_nextWeapon).m_pPointer == nullptr)) {
    this->ReloadWeapon();
  }
  bVar1 = ((CCharacter *)(this->m_character))->ValidWeapon();
  if (!bVar1) {
    if (this->m_overlayMode == eOverlayMode_Idle || this->m_overlayMode == eOverlayMode_Shunt) {
      pCVar2 = this->m_data;
    }
    else {
      this->ResetTargetWeapon();
      pCVar2 = this->m_data;
    }
    goto LAB_0023b4b4;
  }
  bVar1 = this->CanTargetWeapon();
  if (bVar1) {
    bVar1 = this->IsWeaponChanging();
    pCVar2 = this->m_data;
    if ((bVar1) || ((pCVar2->m_requestedShootWeapon != true && (pCVar2->m_requestedAimWeapon != true))))
    goto LAB_0023b4b4;
    bVar1 = ((CTarget *)((pCVar2->m_p_target).m_pPointer))->IsValid();
    if (bVar1) {
LAB_0023b460:
      this->TargetWeapon();
      pCVar2 = this->m_data;
      goto LAB_0023b4b4;
    }
  }
  else {
    bVar1 = this->IsWeaponDrawn(true);
    if (!bVar1) {
      pCVar2 = this->m_data;
      goto LAB_0023b4b4;
    }
    bVar1 = this->CanUseWeapon();
    if (!bVar1) {
      bVar1 = this->IsStrafing();
      if (bVar1) {
        this->CancelTargetWeapon();
        pCVar2 = this->m_data;
      }
      else {
        bVar1 = this->IsAiming();
        if (bVar1) {
          this->CancelAimWeapon();
          pCVar2 = this->m_data;
        }
        else {
          pCVar2 = this->m_data;
        }
      }
      goto LAB_0023b4b4;
    }
    bVar1 = this->IsWeaponChanging();
    pCVar2 = this->m_data;
    if ((bVar1) || ((pCVar2->m_requestedShootWeapon != true && (pCVar2->m_requestedAimWeapon != true))))
    goto LAB_0023b4b4;
    bVar1 = ((CTarget *)((pCVar2->m_p_target).m_pPointer))->IsValid();
    if (bVar1) goto LAB_0023b460;
  }
  this->AimWeapon();
  pCVar2 = this->m_data;
LAB_0023b4b4:
  if ((pCVar2->m_requestedHolsterWeapon == true) || (pCVar2->m_allowShooting == false)) {
    this->HolsterWeapon();
  }
  else {
    bVar1 = this->IsWeaponDrawn(true);
    if ((((bVar1) && (this->m_data->m_requestedShootWeapon == true)) && (bVar1 = this->IsWeaponChanging(), !bVar1)) && (bVar1 = ((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::CanShoot(), bVar1)) {
      this->ShootWeapon();
    }
  }
  return;
}

// 0x23b540 InCarStateMachine::StepAdditiveModes
void InCarStateMachine::StepAdditiveModes() {
  bool bVar1;
  eAdditiveMode eVar2;
  
  eVar2 = this->m_additiveMode[0];
  if (eVar2 != eAdditiveMode_None) {
    if (eVar2 == eAdditiveMode_Breathe) {
      this->BreatheMode();
      eVar2 = this->m_additiveMode[1];
      goto LAB_0023b5d4;
    }
    if ((int)eVar2 < 2) {
      eVar2 = this->m_additiveMode[1];
      goto LAB_0023b5d4;
    }
    if (eVar2 != eAdditiveMode_Recoil) {
      eVar2 = this->m_additiveMode[1];
      goto LAB_0023b5d4;
    }
    bVar1 = (&this->m_data->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      bVar1 = ((HAnimInstance *)(&this->m_data->m_additiveAnim))->IsFinished();
      if (bVar1) {
        this->m_additiveMode[0] = eAdditiveMode_None;
        this->StopAdditiveAnim(_17InCarStateMachine_s_additiveSlot);
        eVar2 = this->m_additiveMode[1];
        goto LAB_0023b5d4;
      }
    }
    else {
      this->m_additiveMode[0] = eAdditiveMode_None;
    }
  }
  eVar2 = this->m_additiveMode[1];
LAB_0023b5d4:
  if (eVar2 != eAdditiveMode_None) {
    if (eVar2 == eAdditiveMode_Breathe) {
      this->BreatheMode();
    }
    else if ((1 < (int)eVar2) && (eVar2 == eAdditiveMode_Recoil)) {
      bVar1 = (&this->m_data->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
      if (bVar1) {
        bVar1 = ((HAnimInstance *)(&this->m_data->m_additiveAnim))->IsFinished();
        if (bVar1) {
          this->m_additiveMode[1] = eAdditiveMode_None;
          this->StopAdditiveAnim(_17InCarStateMachine_s_additiveSlot);
        }
      }
      else {
        this->m_additiveMode[1] = eAdditiveMode_None;
      }
    }
  }
  return;
}

// 0x23b660 InCarStateMachine::Release
void InCarStateMachine::Release() {
  HAnimControl *this_00;
  bool bVar1;
  CharacterData *pCVar2;
  
  this_00 = (this->m_data->m_piAnimControl).m_pPointer;
  if (this_00 != (HAnimControl *)0x0) {
    bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)(this_00))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
      this->m_data->m_fullBodyAnimType = eAnimType_Undef;
      pCVar2 = this->m_data;
    }
    else {
      pCVar2 = this->m_data;
    }
    bVar1 = (&pCVar2->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()
    ;
    if (bVar1) {
      ((HAnimControl *)(this_00))->HAnimControl::StopAnimation(this->m_data->m_overlayAnim);
      this->m_data->m_overlayAnimType = eAnimType_Undef;
      pCVar2 = this->m_data;
    }
    else {
      pCVar2 = this->m_data;
    }
    bVar1 = (&pCVar2->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)(this_00))->HAnimControl::StopAnimation(this->m_data->m_additiveAnim);
      this->m_data->m_additiveAnimType = eAnimType_Undef;
      pCVar2 = this->m_data;
    }
    else {
      pCVar2 = this->m_data;
    }
    bVar1 = (&pCVar2->m_breatheAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)(this_00))->HAnimControl::StopAnimation(this->m_data->m_breatheAdditiveAnim);
      this->m_data->m_breatheAdditiveAnimType = eAnimType_Undef;
    }
  }
  this->m_bWeaponTimerOn = false;
  this->ResetTimer();
  this->ResetOverlayTimer();
  this->ResetAdditiveTimer();
  this->ResetDoorTimer();
  this->m_data = (CharacterData *)0x0;
  this->m_bCloseDoorOn = false;
  this->m_mode = eMode_None;
  this->m_overlayMode = eOverlayMode_None;
  this->m_additiveMode[0] = eAdditiveMode_None;
  this->m_additiveMode[1] = eAdditiveMode_None;
  (this->m_nextWeapon).m_pPointer = (IWeapon *)0x0;
  this->m_character = (CCharacter *)0x0;
  return;
}

// 0x23b7a0 InCarStateMachine::SetIdleMode
void InCarStateMachine::SetIdleMode(bool bReset) {
  bool bVar1;
  MAreal MVar2;
  
  (this->m_data->m_animState).m_condition = eACond_Sitting;
  (this->m_data->m_animState).m_state = eAState_Default;
  if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
    bVar1 = ((CCharacter *)(this->m_character))->ValidWeapon();
    if (!bVar1) {
      MVar2 = 0.0f;
      if (!bReset) {
        MVar2 = -1.0f;
      }
      this->PlayFullBodyAnimAtAlpha(eAnimType_StandardPose, 0.5f, MVar2);
      goto LAB_0023b8dc;
    }
    MVar2 = 0.0f;
    if (!bReset) {
      MVar2 = -1.0f;
    }
    this->PlayFullBodyAnimAtAlpha(eAnimType_SteerForwardsReverse, 0.5f, MVar2);
    if ((this->m_bAdditiveTimerOn != false) || (this->m_additiveMode[1] != eAdditiveMode_None))
    goto LAB_0023b8dc;
  }
  else {
    bVar1 = ((CCharacter *)(this->m_character))->ValidWeapon();
    if (bVar1) {
      this->PlayFullBodyAnim(eAnimType_DrawnGunPose, false);
      if ((this->m_bAdditiveTimerOn == false) && (this->m_additiveMode[1] == eAdditiveMode_None)) {
        this->SetBreatheMode();
      }
      goto LAB_0023b8dc;
    }
    MVar2 = 0.0f;
    if (!bReset) {
      MVar2 = -1.0f;
    }
    this->PlayFullBodyAnimAtAlpha(eAnimType_StandardPose, 0.5f, MVar2);
  }
  this->SetBreatheMode();
LAB_0023b8dc:
  this->m_mode = eMode_Idle;
  return;
}

// 0x23b8f8 InCarStateMachine::IdleMode
void InCarStateMachine::IdleMode() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IHandling *p;
	// struct IQueryHandling *from;
	// MAreal fAnimSpeed;
	// MAreal fShuntAnimSpeed;
  IVehicle *pIVar1;
  eOverlayMode eVar3;
  bool bVar5;
  char cVar6;
  CAutoPtr_IHandling_int_ piQH;
  CharacterData *pCVar7;
  MAreal MVar8;
  MAreal MVar9;
  MAreal fAnimSpeed;
  MAreal fAnimSpeed__s4;
  MAreal fShuntAnimSpeed;
  
  if (this->m_data->m_animDriveType == None) {
    cVar6 = this->m_bAdditiveTimerOn;
  }
  else {
    pIVar1 = (this->m_data->m_vehicle).m_pPointer;
    piQH = (pIVar1)->GetHandling();
    if (((this->m_data->m_animPositionType == eCharPositionType_Driver) && (piQH.m_pPointer != (IHandling *)0x0)) && (MVar8 = ((piQH.m_pPointer))->GetSpeed(), 0.001f <= ABS(MVar8))) {
      this->SetDriveMode(false);
      return;
    }
    bVar5 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
    if (bVar5) {
      if ((this->m_overlayMode == eOverlayMode_AimWeapon) || (this->m_overlayMode == eOverlayMode_TargetWeapon)) {
        fShuntAnimSpeed = ApRo<4, 0xff, 0xff, 0x7f, 0xff>();
        bVar5 = this->IsCrashAcceleration(fAnimSpeed__s4, CAutoPtr_const_IQueryHandling_int_{(decltype(CAutoPtr_const_IQueryHandling_int_::m_pPointer))(piQH.m_pPointer)}, true);
        if (bVar5) {
          this->SetOverlayShuntMode(fShuntAnimSpeed, true);
        }
        pCVar7 = this->m_data;
      }
      else {
        pCVar7 = this->m_data;
      }
    }
    else {
      fAnimSpeed = ApRo<4, 0xff, 0xff, 0x7f, 0xff>();
      bVar5 = this->IsCrashAcceleration(fAnimSpeed, CAutoPtr_const_IQueryHandling_int_{(decltype(CAutoPtr_const_IQueryHandling_int_::m_pPointer))(piQH.m_pPointer)}, false);
      if (bVar5) {
        this->SetOverlayShuntMode(fAnimSpeed, false);
      }
      eVar3 = this->m_overlayMode;
      bVar5 = false;
      if ((eVar3 != eOverlayMode_Idle) && (eVar3 != eOverlayMode_CloseDoor)) {
        bVar5 = eVar3 != eOverlayMode_Shunt;
      }
      if (bVar5) {
        this->SetOverlayIdleMode();
        pCVar7 = this->m_data;
      }
      else {
        pCVar7 = this->m_data;
      }
    }
    if (pCVar7->m_animPositionType == eCharPositionType_Driver) {
      cVar6 = this->m_bAdditiveTimerOn;
    }
    else if (piQH.m_pPointer == (IHandling *)0x0) {
      cVar6 = this->m_bAdditiveTimerOn;
    }
    else {
      MVar8 = ((piQH.m_pPointer))->GetSpeed();
      MVar9 = (this->m_character)->GetMaximumExitVehicleToIdleSpeed();
      if (ABS(MVar8) <= MVar9) {
        if (this->m_bdoorTimerOn != false) {
          cVar6 = this->m_bAdditiveTimerOn;
          goto LAB_0023bb58;
        }
        if (this->m_fdoorTimer != this->m_fdoorTimerTarget) {
          this->SetDoorTimer(g_fMaxDoorTime);
          cVar6 = this->m_bAdditiveTimerOn;
          goto LAB_0023bb58;
        }
        if (this->m_overlayMode == eOverlayMode_CloseDoor) {
          bVar5 = true;
        }
        else {
          bVar5 = this->m_bCloseDoorOn == true;
        }
        this->CloseAllDoors(bVar5, false);
        this->m_bCloseDoorOn = false;
        this->m_fdoorTimerTarget = -1.0f;
      }
      else {
        if (this->m_bCloseDoorOn != false) {
          cVar6 = this->m_bAdditiveTimerOn;
          goto LAB_0023bb58;
        }
        this->ResetDoorTimer();
      }
      cVar6 = this->m_bAdditiveTimerOn;
    }
  }
LAB_0023bb58:
  if ((cVar6 == '\0') && (this->m_additiveMode[1] == eAdditiveMode_None)) {
    this->SetBreatheMode();
  }
  return;
}

// 0x23bb90 InCarStateMachine::DriveMode
void InCarStateMachine::DriveMode() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal Pct;
	// MAreal oldPct;
	// MAreal fAnimSpeed;
  IVehicle *pIVar1;
  eOverlayMode eVar3;
  float fVar5;
  bool bVar6;
  char cVar7;
  CAutoPtr_IHandling_int_ piQH;
  MAreal MVar9;
  float fVar10;
  MAreal MVar11;
  MAreal fAnimSpeed;
  
  if (this->m_data->m_animDriveType == None) {
    return;
  }
  pIVar1 = (this->m_data->m_vehicle).m_pPointer;
  piQH = (pIVar1)->GetHandling();
  if (piQH.m_pPointer == (IHandling *)0x0) {
    return;
  }
  fVar5 = 1.0f;
  MVar9 = ((piQH.m_pPointer))->GetWheelAngle();
  fVar10 = MVar9 / s_fDriveMaxWheelAngle;
  fVar10 = BITCAST(float,BITCAST(int,fVar10) * (uint)(fVar10 < fVar5) | BITCAST(int,fVar5) * (uint)(fVar10 >= fVar5));
  MVar9 = (BITCAST(float,BITCAST(int,fVar10) * (uint)(-1.0f < fVar10) | (uint)(-1.0f >= fVar10) * -0x40800000) + fVar5) * 0.5f;
  bVar6 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if ((bVar6) && (bVar6 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsInputDriven(), bVar6)) {
    MVar11 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipBlend(0);
    if ((MVar11 < fVar5) && (MVar11 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipBlend(0), 0.0f <= MVar11)) {
      return;
    }
    MVar11 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
    MVar9 = MVar11 + (MVar9 - MVar11) * 0.4f;
  }
  bVar6 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
  if (bVar6) {
    this->PlayFullBodyAnimAtAlpha(eAnimType_SteerForwardsReverse, MVar9, -1.0f);
  }
  else {
    MVar11 = ((piQH.m_pPointer))->GetSpeed();
    if ((ABS(MVar11) < 0.001f) || (bVar6 = ((piQH.m_pPointer))->IsReversing(), !bVar6)) {
      this->PlayFullBodyAnimAtAlpha(eAnimType_SteerForwards, MVar9, -1.0f);
    }
    else {
      this->PlayFullBodyAnimAtAlpha(eAnimType_SteerReverse, MVar9, -1.0f);
    }
  }
  MVar9 = ((piQH.m_pPointer))->GetSpeed();
  if (ABS(MVar9) < 0.001f) {
    bVar6 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
    if (bVar6) {
      cVar7 = this->m_bAdditiveTimerOn;
    }
    else {
      eVar3 = this->m_overlayMode;
      bVar6 = false;
      if ((eVar3 != eOverlayMode_Idle) && (eVar3 != eOverlayMode_CloseDoor)) {
        bVar6 = eVar3 != eOverlayMode_Shunt;
      }
      if (bVar6) {
        this->SetOverlayIdleMode();
        cVar7 = this->m_bAdditiveTimerOn;
      }
      else {
        cVar7 = this->m_bAdditiveTimerOn;
      }
    }
    if (cVar7 == '\0') {
      if (this->m_additiveMode[1] == eAdditiveMode_None) {
        this->SetBreatheMode();
      }
      else {
      }
    }
    else {
    }
    goto LAB_0023bf88;
  }
  fAnimSpeed = ApRo<4, 0xff, 0xff, 0x7f, 0xff>();
  bVar6 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
  if (bVar6) {
    if ((this->m_overlayMode == eOverlayMode_AimWeapon) || (this->m_overlayMode == eOverlayMode_TargetWeapon)) {
      bVar6 = this->IsCrashAcceleration(fAnimSpeed, CAutoPtr_const_IQueryHandling_int_{(decltype(CAutoPtr_const_IQueryHandling_int_::m_pPointer))(piQH.m_pPointer)}, true);
      if (bVar6) {
        this->SetOverlayShuntMode(fAnimSpeed, true);
      }
LAB_0023beac:
    }
    else {
    }
  }
  else {
    bVar6 = this->IsCrashAcceleration(fAnimSpeed, CAutoPtr_const_IQueryHandling_int_{(decltype(CAutoPtr_const_IQueryHandling_int_::m_pPointer))(piQH.m_pPointer)}, false);
    if (!bVar6) goto LAB_0023beac;
    this->SetOverlayShuntMode(fAnimSpeed, false);
  }
  MVar9 = ((piQH.m_pPointer))->GetSpeed();
  if (ABS(MVar9) < 1.388889f) {
    bVar6 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
    if (bVar6) {
      cVar7 = this->m_bAdditiveTimerOn;
    }
    else {
      eVar3 = this->m_overlayMode;
      bVar6 = false;
      if ((eVar3 != eOverlayMode_Idle) && (eVar3 != eOverlayMode_CloseDoor)) {
        bVar6 = eVar3 != eOverlayMode_Shunt;
      }
      if (bVar6) {
        this->SetOverlayIdleMode();
        cVar7 = this->m_bAdditiveTimerOn;
      }
      else {
        cVar7 = this->m_bAdditiveTimerOn;
      }
    }
  }
  else if (this->m_overlayMode == eOverlayMode_Idle) {
    if (this->m_bOverlayTimerOn == false) {
      this->ResetOverlayAnim();
      this->m_overlayMode = eOverlayMode_None;
    }
    else {
      this->m_overlayMode = eOverlayMode_None;
    }
    this->ResetOverlayTimer();
    cVar7 = this->m_bAdditiveTimerOn;
  }
  else {
    cVar7 = this->m_bAdditiveTimerOn;
  }
  if (cVar7 == '\0') {
    if (this->m_additiveMode[1] == eAdditiveMode_None) {
      this->SetBreatheMode();
    }
    else {
    }
  }
  else {
  }
LAB_0023bf88:
  MVar9 = ((piQH.m_pPointer))->GetSpeed();
  MVar11 = (this->m_character)->GetMaximumExitVehicleToIdleSpeed();
  if (ABS(MVar9) <= MVar11) {
    if (this->m_bdoorTimerOn == false) {
      if (this->m_fdoorTimer == this->m_fdoorTimerTarget) {
        if (this->m_overlayMode == eOverlayMode_CloseDoor) {
          bVar6 = true;
        }
        else {
          bVar6 = this->m_bCloseDoorOn == true;
        }
        this->CloseAllDoors(bVar6, false);
        this->m_bCloseDoorOn = false;
        this->m_fdoorTimerTarget = -1.0f;
      }
      else {
        this->SetDoorTimer(g_fMaxDoorTime);
      }
    }
  }
  else if (this->m_bCloseDoorOn == false) {
    this->ResetDoorTimer();
  }
  return;
}

// 0x23c068 InCarStateMachine::SetMissionMode
void InCarStateMachine::SetMissionMode() {
  this->ResetDoorTimer();
  this->m_bCloseDoorOn = false;
  this->ResetBreatheAdditiveAnim();
  this->ResetAdditiveAnim();
  this->ResetAdditiveTimer();
  this->m_additiveMode[0] = eAdditiveMode_None;
  this->m_additiveMode[1] = eAdditiveMode_None;
  this->ResetOverlayTimer();
  this->ResetTimer();
  ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->SetSlotBlend(_17InCarStateMachine_s_fullSlot, 1.0f);
  ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->SetSlotBlend(_17InCarStateMachine_s_overlaySlot, 1.0f);
  ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->SetSlotBlend(_17InCarStateMachine_s_additiveSlot, 1.0f);
  this->m_mode = eMode_Mission;
  this->MissionMode();
  this->m_overlayMode = eOverlayMode_Mission;
  this->OverlayMissionMode();
  return;
}

// 0x23c138 InCarStateMachine::CancelDrawWeapon
void InCarStateMachine::CancelDrawWeapon() {
  uint32 uVar1;
  
  this->m_bSmashWindow = false;
  (this->m_data->m_requestedDrawWeapon).m_pPointer = nullptr;
  ((CCharacter *)(this->m_character))->InvalidateWeapon();
  this->m_data->m_weaponAnimType = eWeaponAnimType_None;
  uVar1 = ((uint32)(_13CharacterData_s_idPropNone));
  this->m_data->m_weaponPropLocator = uVar1;
  this->StopOverlayAnim();
  this->m_overlayMode = eOverlayMode_None;
  if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
    (this->m_data->m_animState).m_condition = eACond_Sitting;
    (this->m_data->m_animState).m_state = eAState_Drive;
    if (this->m_doorAngle == 0.0f) {
      this->StopOverlayAnim();
      this->ResetOverlayTimer();
      this->m_overlayMode = eOverlayMode_None;
      this->m_mode = eMode_Drive;
    }
    else {
      this->m_mode = eMode_Drive;
    }
  }
  else {
    this->SetIdleMode(false);
  }
  return;
}

// 0x23c200 InCarStateMachine::DrawWeapon
void InCarStateMachine::DrawWeapon() {
	if (this->m_overlayMode == eOverlayMode_CloseDoor) {
		return;
	}
	if (this->m_bCloseDoorOn == false) {
		ResetDoorTimer();
	}
	CAutoPtr_IVehicle_int_ vehicle = this->m_character->GetVehicle();
	if (vehicle.m_pPointer != nullptr) {
		vehicle = this->m_character->GetVehicle();
		CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle.m_pPointer->GetSpecification();
		tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
		tVSCTEntry *entry = ((CVSCTManager *)(_7hamster_g_aSingletons[0xc3]))->GetVSCTEntry(vehicleType);
		if (entry != nullptr && strncasecmp((const char *)entry->textName, "negotiator", 0x11) == 0) {
			CancelDrawWeapon();
			return;
		}
	}
	IWeapon *requested = (this->m_data->m_requestedDrawWeapon).m_pPointer;
	if (requested != nullptr) {
		(this->m_nextWeapon).m_pPointer = requested;
	}
	if (this->m_data->m_animDriveType == None) {
		(this->m_nextWeapon).m_pPointer = nullptr;
	}
	if ((this->m_nextWeapon).m_pPointer == nullptr) {
		CancelDrawWeapon();
		return;
	}
	LockDoor();
	this->m_data->m_weaponAnimType = eWeaponAnimType_1Handed;
	AnimLib__Id *propId = &_13CharacterData_s_idPropNone;
	if ((this->m_data->m_vehicle).m_pPointer != nullptr) {
		eCharPositionType position = this->m_data->m_animPositionType;
		if (position == eCharPositionType_Driver) {
			propId = &_13CharacterData_s_idPropLeftHand;
		} else if (eCharPositionType_GenericPosition < position && position < eCharPositionType_BackLeft) {
			propId = &_13CharacterData_s_idPropRightHand;
		}
	}
	this->m_data->m_weaponPropLocator = (uint32)(*propId);
	PlayFullBodyAnim(eAnimType_DrawGun, false);
	this->m_overlayMode = eOverlayMode_None;
	this->m_mode = eMode_DrawWeapon;
	ResetOverlayTimer();
	this->m_bSmashWindow = true;
}

// 0x23c3e0 InCarStateMachine::DrawWeaponMode
void InCarStateMachine::DrawWeaponMode() {
  bool bVar1;
  CharacterData *pCVar2;
  
  bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished();
  if (bVar1) {
    this->m_bReload = false;
    if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
      (this->m_data->m_animState).m_condition = eACond_Sitting;
      (this->m_data->m_animState).m_state = eAState_Drive;
      if (this->m_doorAngle == 0.0f) {
        this->StopOverlayAnim();
        this->ResetOverlayTimer();
        this->m_overlayMode = eOverlayMode_None;
        this->m_mode = eMode_Drive;
      }
      else {
        this->m_mode = eMode_Drive;
      }
    }
    else {
      this->SetIdleMode(false);
    }
    bVar1 = ((CTarget *)((this->m_data->m_p_target).m_pPointer))->IsValid();
    if (bVar1) {
      this->TargetWeapon();
      pCVar2 = this->m_data;
    }
    else {
      this->AimWeapon();
      pCVar2 = this->m_data;
    }
    pCVar2->m_lookIdleRequested = true;
  }
  return;
}

// 0x23c4b8 InCarStateMachine::IsWeaponDrawn
bool InCarStateMachine::IsWeaponDrawn(bool bWait) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bWeaponDrawn;
	// eMode &__x;
  CharacterData *pCVar1;
  bool bVar2;
  bool bVar3;
  MAreal clipBlend;
  
  bVar2 = ((CCharacter *)(this->m_character))->ValidWeapon();
  bVar3 = false;
  if (bVar2) {
    if (bWait) {
      bVar3 = false;
      if (this->m_mode != eMode_DrawWeapon) {
        if (this->m_overlayMode == eOverlayMode_SwapWeapon) {
          bVar3 = true;
        }
        else {
          bVar3 = true;
        }
      }
      if (bVar3 != true) {
        return bVar3;
      }
      pCVar1 = this->m_data;
      if ((uint)(this->m_overlayMode - eOverlayMode_AimWeapon) < 3) {
        bVar2 = (&pCVar1->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
        bVar3 = true;
        if (bVar2) {
          clipBlend = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->GetClipBlend(0);
          if (1.0f <= clipBlend) {
            return true;
          }
          bVar3 = false;
        }
      }
      else if (pCVar1->m_animPositionType == eCharPositionType_Driver) {
        bVar3 = pCVar1->m_fullBodyAnimType == eAnimType_SteerForwardsReverse;
      }
      else if ((pCVar1->m_fullBodyAnimType == eAnimType_DrawGun) || (bVar3 = false, pCVar1->m_fullBodyAnimType == eAnimType_DrawnGunPose)) {
        bVar3 = true;
      }
    }
    else {
      bVar3 = this->m_mode != eMode_HolsterWeapon;
    }
  }
  return bVar3;
}

// 0x23c5f0 InCarStateMachine::HolsterWeapon
void InCarStateMachine::HolsterWeapon() {
  CharacterData *data;
  eAnimState eVar2;
  bool bVar3;
  uint32 uVar4;
  
  if (this->m_bCloseDoorOn == false) {
    this->ResetDoorTimer();
  }
  this->ResetTargetWeapon();
  bVar3 = ((CCharacter *)(this->m_character))->ValidWeapon();
  if (bVar3) {
    if (this->m_data->m_fullBodyAnimType == eAnimType_DrawGun) {
      ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->PlayBackwards();
    }
    else {
      this->PlayFullBodyAnim(eAnimType_DrawGun, false);
      bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsPlaying();
      if (bVar3) {
        ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->PlayBackwards();
      }
      else {
        this->PlayFullBodyAnim(eAnimType_StandardPose, false);
        bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsPlaying();
        if (bVar3) {
          ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->SetClipTime(1.0f);
          ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->SetPlaybackSpeed(1.0f);
        }
      }
    }
    this->ResetOverlayAnim();
    this->m_overlayMode = eOverlayMode_None;
    this->m_mode = eMode_HolsterWeapon;
  }
  else {
    this->m_data->m_weaponAnimType = eWeaponAnimType_None;
    uVar4 = ((uint32)(_13CharacterData_s_idPropNone));
    this->m_data->m_weaponPropLocator = uVar4;
    data = this->m_data;
    eVar2 = (data->m_animState).m_state;
    if (data->m_animPositionType == eCharPositionType_Driver) {
      if (eVar2 != eAState_Drive) {
        (data->m_animState).m_condition = eACond_Sitting;
        (this->m_data->m_animState).m_state = eAState_Drive;
        if (this->m_doorAngle == 0.0f) {
          this->StopOverlayAnim();
          this->ResetOverlayTimer();
          this->m_overlayMode = eOverlayMode_None;
          this->m_mode = eMode_Drive;
        }
        else {
          this->m_mode = eMode_Drive;
        }
      }
    }
    else if (eVar2 != eAState_Default) {
      this->SetIdleMode(false);
    }
    if (this->m_overlayMode != eOverlayMode_None) {
      this->ResetOverlayAnim();
      this->m_overlayMode = eOverlayMode_None;
    }
  }
  return;
}

// 0x23c7b0 InCarStateMachine::HolsterWeaponMode
void InCarStateMachine::HolsterWeaponMode() {
  CAutoPtr_IWeapon_int_ weapon;
  bool bVar1;
  uint32 uVar2;
  CharacterData *pCVar3;
  
  bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished();
  if (bVar1) {
    weapon.m_pPointer = (this->m_nextWeapon).m_pPointer;
    if (weapon.m_pPointer == nullptr) {
      this->UnlockDoor();
      bVar1 = ((CCharacter *)(this->m_character))->ValidWeapon();
      if (bVar1) {
        ((CCharacter *)(this->m_character))->InvalidateWeapon();
        ((CTarget *)((this->m_data->m_p_target).m_pPointer))->Invalidate();
        this->m_data->m_weaponAnimType = eWeaponAnimType_None;
        uVar2 = ((uint32)(_13CharacterData_s_idPropNone));
        this->m_data->m_weaponPropLocator = uVar2;
        pCVar3 = this->m_data;
      }
      else {
        pCVar3 = this->m_data;
      }
      if (pCVar3->m_animPositionType == eCharPositionType_Driver) {
        (pCVar3->m_animState).m_condition = eACond_Sitting;
        (this->m_data->m_animState).m_state = eAState_Drive;
        if (this->m_doorAngle == 0.0f) {
          this->StopOverlayAnim();
          this->ResetOverlayTimer();
          this->m_overlayMode = eOverlayMode_None;
          this->m_mode = eMode_Drive;
        }
        else {
          this->m_mode = eMode_Drive;
        }
      }
      else {
        this->SetIdleMode(false);
      }
      this->StopOverlayAnim();
      this->m_overlayMode = eOverlayMode_None;
    }
    else {
      ((CCharacter *)(this->m_character))->CopyWeapon(weapon);
      bVar1 = this->m_bReload;
      (this->m_nextWeapon).m_pPointer = nullptr;
      if (bVar1 == true) {
        ((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::Reload();
        this->m_bReload = false;
      }
    }
  }
  return;
}

// 0x23c8e0 InCarStateMachine::CanTargetWeapon
bool InCarStateMachine::CanTargetWeapon() {
  eOverlayMode overlayMode;
  MAreal MVar2;
  bool bVar3;
  bool bVar4;
  CharacterData *pCVar5;
  
  MVar2 = g_fMaxAimTime;
  overlayMode = this->m_overlayMode;
  bVar4 = false;
  if (((overlayMode != eOverlayMode_None) && (overlayMode != eOverlayMode_AimWeapon)) && (overlayMode != eOverlayMode_TargetWeapon)) {
    bVar4 = overlayMode != eOverlayMode_ShootWeapon;
  }
  bVar3 = false;
  if (!bVar4) {
    if (this->m_overlayMode == eOverlayMode_None) {
      if ((uint)(this->m_mode - eMode_HolsterWeapon) < 2) {
        return false;
      }
      pCVar5 = this->m_data;
    }
    else {
      pCVar5 = this->m_data;
    }
    if ((pCVar5->m_requestedShootWeapon == true) || (pCVar5->m_requestedAimWeapon == true)) {
      this->ResetTargetWeapon();
      bVar3 = true;
    }
    else {
      if (this->m_overlayMode == eOverlayMode_TargetWeapon) {
        bVar4 = ((CTarget *)((pCVar5->m_p_target).m_pPointer))->IsValid();
        return bVar4;
      }
      if (this->m_bWeaponTimerOn == true) {
        if (this->m_bOverlayTimerOn != false) {
          return true;
        }
        if (this->m_fOverlayTimer == this->m_fOverlayTimerTarget) {
          this->m_fOverlayTimer = 0.0f;
          this->m_fOverlayTimerTarget = -1.0f;
          return false;
        }
        this->m_bOverlayTimerOn = true;
        this->m_fOverlayTimerTarget = MVar2;
        this->m_fOverlayTimer = 0.0f;
      }
      else {
        this->ResetTargetWeapon();
      }
      bVar3 = true;
    }
  }
  return bVar3;
}

// 0x23c9f8 InCarStateMachine::SwapWeapon
void InCarStateMachine::SwapWeapon() {
	// locals in the PS2 build (incl. inlined callees):
	// eAnimType eChangeWeapon;
  CharacterData *data;
  IWeapon *pIVar2;
  eCharPositionType animPositionType;
  bool validWeapon;
  eAnimType anim;
  
  validWeapon = ((CCharacter *)(this->m_character))->ValidWeapon();
  if (!validWeapon) {
    this->DrawWeapon();
    return;
  }
  data = this->m_data;
  pIVar2 = (data->m_requestedDrawWeapon).m_pPointer;
  if (pIVar2 == nullptr) {
    return;
  }
  (this->m_nextWeapon).m_pPointer = pIVar2;
  animPositionType = data->m_animPositionType;
  if (animPositionType == eCharPositionType_FrontRight) {
LAB_0023ca88:
    anim = eAnimType_ChangeWeaponRight;
  }
  else {
    if (animPositionType < eCharPositionType_RearLeft) {
      anim = eAnimType_Undef;
      if (animPositionType != eCharPositionType_Driver) goto LAB_0023ca90;
    }
    else if (animPositionType != eCharPositionType_RearLeft) {
      anim = eAnimType_Undef;
      if (animPositionType != eCharPositionType_RearRight) goto LAB_0023ca90;
      goto LAB_0023ca88;
    }
    anim = eAnimType_ChangeWeaponLeft;
  }
LAB_0023ca90:
  if (anim == eAnimType_Undef) {
    (this->m_nextWeapon).m_pPointer = nullptr;
    this->HolsterWeapon();
  }
  else {
    this->ResetOverlayAnim();
    this->PlayOverlayAnim(anim, false, -1.0f, 1.0f, 0.0f);
    this->ResetOverlayTimer();
    this->m_overlayMode = eOverlayMode_SwapWeapon;
  }
  return;
}

// 0x23caf8 InCarStateMachine::ReloadWeapon
void InCarStateMachine::ReloadWeapon() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CWeapon *rhs;
	// struct CWeapon *from;
	// struct CWeapon *p;
	// struct IWeapon *from;
  eCharPositionType animPositionType;
  bool bVar2;
  CharacterData *pCVar3;
  eAnimType anim;
  
  if (this->m_bCloseDoorOn == false) {
    this->ResetDoorTimer();
  }
  bVar2 = ((CCharacter *)(this->m_character))->ValidWeapon();
  if (!bVar2) {
    return;
  }
  bVar2 = ((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::CanReload();
  if (!bVar2) {
    return;
  }
  pCVar3 = this->m_data;
  if ((eCharPositionType_RearRight < pCVar3->m_animPositionType) || (pCVar3->m_animPositionType < eCharPositionType_Driver)) {
    (pCVar3->m_requestedDrawWeapon).m_pPointer = (IWeapon *)&pCVar3->m_realWeapon;
    this->m_bReload = true;
    this->SwapWeapon();
    return;
  }
  this->m_bReload = true;
  (this->m_nextWeapon).m_pPointer = (IWeapon *)&pCVar3->m_realWeapon;
  animPositionType = pCVar3->m_animPositionType;
  if (animPositionType == eCharPositionType_FrontRight) {
LAB_0023cbc8:
    anim = eAnimType_PassengerReloadRight;
LAB_0023cbfc:
    this->PlayOverlayAnim(anim, false, -1.0f, 1.0f, 0.0f);
    pCVar3 = this->m_data;
  }
  else {
    if (animPositionType < eCharPositionType_RearLeft) {
      if (animPositionType == eCharPositionType_Driver) {
        anim = eAnimType_DriverReloadLeft;
        goto LAB_0023cbfc;
      }
    }
    else {
      if (animPositionType == eCharPositionType_RearLeft) {
        anim = eAnimType_PassengerReloadLeft;
        goto LAB_0023cbfc;
      }
      if (animPositionType == eCharPositionType_RearRight) goto LAB_0023cbc8;
    }
    this->StopOverlayAnim();
    pCVar3 = this->m_data;
  }
  bVar2 = (&pCVar3->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar2) {
    this->m_overlayMode = eOverlayMode_ReloadWeapon;
  }
  else {
    this->m_overlayMode = eOverlayMode_None;
  }
  return;
}

// 0x23cc68 InCarStateMachine::ReloadWeaponMode
void InCarStateMachine::ReloadWeaponMode() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CWeapon *p;
  bool bVar1;
  CharacterData *pCVar2;
  
  bVar1 = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->IsFinished();
  if (!bVar1) {
    return;
  }
  this->ResetOverlayAnim();
  this->m_overlayMode = eOverlayMode_None;
  bVar1 = ((CCharacter *)(this->m_character))->ValidWeapon();
  if (bVar1) {
    pCVar2 = this->m_data;
    if ((CWeapon *)(this->m_nextWeapon).m_pPointer == &pCVar2->m_realWeapon) {
      ((CWeapon *)(&pCVar2->m_realWeapon))->CWeapon::Reload();
      pCVar2 = this->m_data;
    }
    bVar1 = ((CTarget *)((pCVar2->m_p_target).m_pPointer))->IsValid();
    if (bVar1) {
      if (this->m_overlayMode == eOverlayMode_TargetWeapon) {
        this->m_bReload = false;
        goto LAB_0023cd04;
      }
      this->AimWeapon();
      this->m_overlayMode = eOverlayMode_TargetWeapon;
    }
    else {
      this->AimWeapon();
    }
    this->m_bReload = false;
  }
  else {
    this->m_bReload = false;
  }
LAB_0023cd04:
  (this->m_nextWeapon).m_pPointer = nullptr;
  return;
}

// 0x23cd20 InCarStateMachine::IsReloadRequested
bool InCarStateMachine::IsReloadRequested() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CWeapon *p;
  CharacterData *pCVar1;
  bool bVar2;
  
  bVar2 = ((CCharacter *)(this->m_character))->ValidWeapon();
  if (bVar2) {
    pCVar1 = this->m_data;
    if (pCVar1->m_animPositionType == eCharPositionType_Driver) {
      bVar2 = false;
      if (this->m_bReload == true) {
        bVar2 = (CWeapon *)(this->m_nextWeapon).m_pPointer == &pCVar1->m_realWeapon;
      }
    }
    else if (this->m_bReload == true) {
      bVar2 = (CWeapon *)(this->m_nextWeapon).m_pPointer == &pCVar1->m_realWeapon;
    }
    else {
      bVar2 = false;
      if (this->m_overlayMode == eOverlayMode_ReloadWeapon) {
        bVar2 = (CWeapon *)(this->m_nextWeapon).m_pPointer == &pCVar1->m_realWeapon;
      }
    }
  }
  else {
    bVar2 = false;
  }
  return bVar2;
}

// 0x23cdd0 InCarStateMachine::Die
void InCarStateMachine::Die() {
	ResetDoorTimer();
	this->m_bCloseDoorOn = false;
	eAnimType animType = eAnimType_Slump;
	if (this->m_character->ValidWeapon()) {
		animType = eAnimType_DieFlop;
		if (this->m_mode == eMode_HolsterWeapon) {
			animType = eAnimType_Slump;
		}
	}
	AnimLib__Id deathId = GetIDForAnim(animType, false);
	HAnimClip deathClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(deathId);
	(this->m_data->m_animState).m_state = eAState_Dead;
	if (deathClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
		if ((deathClip.GetFlags() & 1) != 0) {
			// an overlay death animation played over the draw-gun pose, backwards
			PlayFullBodyAnim(eAnimType_DrawGun, false);
			if (this->m_data->m_fullBodyAnim.IsPlaying()) {
				this->m_data->m_fullBodyAnim.PlayBackwards();
				this->m_mode = eMode_Death;
			}
			StopAdditiveAnim(_17InCarStateMachine_s_additiveSlot);
			StopAdditiveAnim(_17InCarStateMachine_s_breatheAdditiveSlot);
			this->m_additiveMode[0] = eAdditiveMode_None;
			this->m_additiveMode[1] = eAdditiveMode_None;
			ResetOverlayAnim();
			CharacterData *data = this->m_data;
			HAnimClip clipCopy = deathClip;
			HAnimInstance played = (data->m_piAnimControl).m_pPointer->PlayAnimation(clipCopy, _17InCarStateMachine_s_overlaySlot, -1.0f);
			data->m_overlayAnim = played;
			if (this->m_data->m_overlayAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
				this->m_data->m_overlayAnimType = eAnimType_DieFlop;
				this->m_mode = eMode_Death;
				this->m_overlayMode = eOverlayMode_None;
			} else {
				this->m_overlayMode = eOverlayMode_None;
				if (this->m_mode != eMode_Death) {
					this->m_mode = eMode_Dead;
				}
			}
			return;
		}
		CharacterData *data = this->m_data;
		HAnimClip clipCopy = deathClip;
		HAnimInstance played = (data->m_piAnimControl).m_pPointer->PlayAnimation(clipCopy, 0, -1.0f);
		data->m_fullBodyAnim = played;
		if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			this->m_data->m_fullBodyAnimType = eAnimType_Slump;
			this->m_mode = eMode_Death;
			StopAdditiveAnim(_17InCarStateMachine_s_additiveSlot);
			StopAdditiveAnim(_17InCarStateMachine_s_breatheAdditiveSlot);
			this->m_additiveMode[0] = eAdditiveMode_None;
			this->m_additiveMode[1] = eAdditiveMode_None;
			ResetOverlayAnim();
			this->m_overlayMode = eOverlayMode_None;
			return;
		}
	}
	StopAdditiveAnim(_17InCarStateMachine_s_additiveSlot);
	StopAdditiveAnim(_17InCarStateMachine_s_breatheAdditiveSlot);
	this->m_additiveMode[0] = eAdditiveMode_None;
	this->m_additiveMode[1] = eAdditiveMode_None;
	ResetOverlayAnim();
	this->m_overlayMode = eOverlayMode_None;
	StopFullBodyAnim();
	this->m_character->InvalidateWeapon();
	(this->m_data->m_animState).m_condition = eACond_Frozen;
	this->m_mode = eMode_Dead;
}

// 0x23d0c0 InCarStateMachine::DeathMode
void InCarStateMachine::DeathMode() {
  bool bVar1;
  CharacterData *pCVar2;
  
  bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar1) {
    bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished();
    if (!bVar1) {
      return;
    }
    this->StopFullBodyAnim();
    bVar1 = (&this->m_data->m_overlayAnim)->__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (!bVar1) {
      pCVar2 = this->m_data;
      goto LAB_0023d138;
    }
  }
  else {
    bVar1 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (!bVar1) {
      pCVar2 = this->m_data;
      goto LAB_0023d15c;
    }
    pCVar2 = this->m_data;
LAB_0023d138:
    bVar1 = ((HAnimInstance *)(&pCVar2->m_overlayAnim))->IsFinished();
    if (!bVar1) {
      return;
    }
    this->StopOverlayAnim();
  }
  ((CCharacter *)(this->m_character))->InvalidateWeapon();
  pCVar2 = this->m_data;
LAB_0023d15c:
  (pCVar2->m_animState).m_condition = eACond_Frozen;
  this->m_mode = eMode_Dead;
  return;
}

// 0x23d180 InCarStateMachine::HandleEvents
void InCarStateMachine::HandleEvents() {
	uint32 events = (this->m_data->m_piAnimControl).m_pPointer->GetAnimationEvents();
	if (events == 0) {
		return;
	}
	if ((events & 2) != 0) {
		if (this->m_bSmashWindow == true) {
			SmashWindow(true);
		}
		CAutoPtr_IWeapon_int_ weapon;
		weapon.m_pPointer = (this->m_nextWeapon).m_pPointer;
		if (weapon.m_pPointer == nullptr) {
			if (this->m_overlayMode != eOverlayMode_SwapWeapon && this->m_overlayMode != eOverlayMode_ReloadWeapon) {
				this->m_character->InvalidateWeapon();
				(this->m_data->m_p_target).m_pPointer->Invalidate();
				this->m_data->m_weaponAnimType = eWeaponAnimType_None;
				this->m_data->m_weaponPropLocator = (uint32)_13CharacterData_s_idPropNone;
			}
		} else if (this->m_bReload == false) {
			this->m_character->CopyWeapon(weapon);
			if (this->m_character->ValidWeapon() && this->m_data->m_realWeapon.CanReload()) {
				this->m_data->m_realWeapon.Reload();
				if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
					MAv4 position = this->m_character->GetPosition();
					((CGunSoundManager *)(_7hamster_g_aSingletons[99]))->Reload(position, this->m_data->m_realWeapon.GetWeaponType());
				}
			}
			(this->m_nextWeapon).m_pPointer = nullptr;
		} else {
			this->m_data->m_realWeapon.Reload();
			this->m_bReload = false;
			(this->m_nextWeapon).m_pPointer = nullptr;
		}
	}
	if ((events & 8) != 0) {
		this->m_character->InvalidateWeapon();
		(this->m_data->m_p_target).m_pPointer->Invalidate();
	}
	if ((events & 0x2000000) != 0 && (this->m_nextWeapon).m_pPointer != nullptr) {
		if (this->m_bReload == true) {
			this->m_data->m_realWeapon.Reload();
			this->m_bReload = false;
		}
		(this->m_nextWeapon).m_pPointer = nullptr;
	}
}

// 0x23d360 InCarStateMachine::SmashWindow
void InCarStateMachine::SmashWindow(bool bDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// ePartSubType doorPart;
	// eCharPositionType ePosition;
	// ePartSubType doorPanel;
	// struct sSmashWindowMessage msg;
  CharacterData *pCVar1;
  eCharPositionType ePosition;
  IVehicle *pIVar3;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  ePartSubType stype;
  sSmashWindowMessage msg;
  
  pCVar1 = this->m_data;
  if ((pCVar1->m_vehicle).m_pPointer == (IVehicle *)0x0) {
    return;
  }
  if (this->m_bSmashWindow != true) {
    return;
  }
  stype = PST_NONE;
  if (bDoor) {
    ePosition = pCVar1->m_animPositionType;
    if (ePosition == eCharPositionType_FrontRight) {
      stype = PST_FRDOOR;
    }
    else if (ePosition < eCharPositionType_RearLeft) {
      if (ePosition == eCharPositionType_Driver) {
        stype = PST_FLDOOR;
      }
      else {
        stype = PST_NONE;
      }
    }
    else if (ePosition == eCharPositionType_RearLeft) {
      stype = PST_BLDOOR;
    }
    else {
      stype = PST_NONE;
      if (ePosition == eCharPositionType_RearRight) {
        stype = PST_BRDOOR;
      }
    }
  }
  else {
    switch(pCVar1->m_animPositionType) {
    case eCharPositionType_Driver:
    case eCharPositionType_FrontRight:
      stype = PST_BONNET;
      break;
    case eCharPositionType_RearLeft:
    case eCharPositionType_RearRight:
      stype = PST_BOOT;
    }
  }
  if (stype != PST_NONE) {
    pIVar3 = (pCVar1->m_vehicle).m_pPointer;
    this_00 = (pIVar3)->GetSpecification();
    ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, stype);
    pIVar3 = (this->m_data->m_vehicle).m_pPointer;
    (pIVar3)->GetSpecification();
    msg.data.state = (eWindowState__549_22637)(eSmashed);
    msg.msgid = eMsgSmashWindow;
    pIVar3 = (this->m_data->m_vehicle).m_pPointer;
    msg.data.panel = stype;
    (pIVar3)->SendVehicleMessage(*((IVehicleMessage *)&msg));
  }
  this->m_bSmashWindow = false;
  return;
}

// 0x23d4e0 InCarStateMachine::LockDoor
void InCarStateMachine::LockDoor() {
	// locals in the PS2 build (incl. inlined callees):
	// eCharPositionType ePosition;
	// ePartSubType doorPanel;
	// int32 doorPartID;
	// eState doorDamageState;
	// struct sPanelFlagInstruction_eMsgPanelNoLoose_ msg;
	// struct sPanelFlagInstruction_eMsgPanelNoDetach_ msgDetach;
	// bool bIgnore;
	// MAreal doorAngle;
	// struct sOpenCarDoorInstruction closeSwinging;
	// MAreal istart;
  eCharPositionType ePosition;
  IVehicle *pIVar2;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  int32 index;
  IVehicleDamagePart *pIVar4;
  eState doorDamageState;
  ePartSubType stype;
  uint32_t doorPartID;
  sPanelFlagInstruction_eMsgPanelNoLoose_ msg;
  IVehicleMessage IStack_70;
  ePartSubType doorPanel;
  uint8_t uStack_68;
  bool bIgnore;
  sPanelFlagInstruction_eMsgPanelNoDetach_ msgDetach;
  
  if ((this->m_data->m_vehicle).m_pPointer != (IVehicle *)0x0) {
    ePosition = this->m_data->m_animPositionType;
    if (ePosition == eCharPositionType_FrontRight) {
      stype = PST_FRDOOR;
    }
    else if (ePosition < eCharPositionType_RearLeft) {
      stype = PST_NONE;
      if (ePosition == eCharPositionType_Driver) {
        stype = PST_FLDOOR;
      }
    }
    else if (ePosition == eCharPositionType_RearLeft) {
      stype = PST_BLDOOR;
    }
    else {
      stype = PST_NONE;
      if (ePosition == eCharPositionType_RearRight) {
        stype = PST_BRDOOR;
      }
    }
    if (stype != PST_NONE) {
      pIVar2 = (this->m_data->m_vehicle).m_pPointer;
      this_00 = (pIVar2)->GetSpecification();
      index = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, stype);
      if (index != -1) {
        pIVar2 = (this->m_data->m_vehicle).m_pPointer;
        pIVar4 = (pIVar2)->GetDamagePart(index);
        msg.data.panelid = stype;
        msgDetach.data.panelid = stype;
        if (pIVar4 == (IVehicleDamagePart *)0x0) {
          msg.data.onoff = true;
          msg.msgid = eMsgPanelNoLoose;
          pIVar2 = (this->m_data->m_vehicle).m_pPointer;
          (pIVar2)->SendVehicleMessage(*((IVehicleMessage *)&msg));
          msgDetach.msgid = eMsgPanelNoDetach;
          msgDetach.data.onoff = true;
          pIVar2 = (this->m_data->m_vehicle).m_pPointer;
          (pIVar2)->SendVehicleMessage(*((IVehicleMessage *)&msgDetach));
        }
        else {
          doorDamageState = (pIVar4)->GetState();
          if (doorDamageState == eNormal) {
            msg.data.onoff = true;
            msg.msgid = eMsgPanelNoLoose;
            pIVar2 = (this->m_data->m_vehicle).m_pPointer;
            (pIVar2)->SendVehicleMessage(*((IVehicleMessage *)&msg));
            IStack_70.msgid = eMsgPanelNoDetach;
            uStack_68 = 1;
            pIVar2 = (this->m_data->m_vehicle).m_pPointer;
            doorPanel = stype;
            (pIVar2)->SendVehicleMessage(IStack_70);
          }
          else if (doorDamageState == eLoose) {
            bIgnore = false;
            AP_LNSET<0,1>(doorPartID, false);
            AP_LNSET<1,3>(doorPartID, 0);
            pIVar2 = (this->m_data->m_vehicle).m_pPointer;
            (pIVar2)->GetDoorOpenPosition(index, stype, bIgnore, (sDoorAnimationState *)0x0);
            pIVar2 = (this->m_data->m_vehicle).m_pPointer;
            (pIVar2)->ForceDPStateChange(index, eNormal, (PHobject *)0x0, false);
            msg.data.onoff = true;
            msg.msgid = eMsgPanelNoDetach;
            pIVar2 = (this->m_data->m_vehicle).m_pPointer;
            (pIVar2)->SendVehicleMessage(*((IVehicleMessage *)&msg));
            msgDetach.msgid = eMsgOpenCarDoor;
            pIVar2 = (this->m_data->m_vehicle).m_pPointer;
            AP_LNSET<4,4>(msgDetach.data, doorPartID);
            (pIVar2)->SendVehicleMessage(*((IVehicleMessage *)&msgDetach));
          }
        }
      }
    }
  }
  return;
}

// 0x23d810 InCarStateMachine::UnlockDoor
void InCarStateMachine::UnlockDoor() {
	// locals in the PS2 build (incl. inlined callees):
	// eCharPositionType ePosition;
	// ePartSubType doorPanel;
	// struct sPanelFlagInstruction_eMsgPanelNoLoose_ msg;
	// struct sPanelFlagInstruction_eMsgPanelNoDetach_ msgDetach;
  eCharPositionType ePosition;
  IVehicle *pIVar2;
  ePartSubType doorPanel;
  sPanelFlagInstruction_eMsgPanelNoLoose_ msg;
  sPanelFlagInstruction_eMsgPanelNoDetach_ msgDetach;
  
  if ((this->m_data->m_vehicle).m_pPointer != (IVehicle *)0x0) {
    ePosition = this->m_data->m_animPositionType;
    if (ePosition == eCharPositionType_FrontRight) {
      doorPanel = PST_FRDOOR;
    }
    else if (ePosition < eCharPositionType_RearLeft) {
      doorPanel = PST_NONE;
      if (ePosition == eCharPositionType_Driver) {
        doorPanel = PST_FLDOOR;
      }
    }
    else if (ePosition == eCharPositionType_RearLeft) {
      doorPanel = PST_BLDOOR;
    }
    else {
      doorPanel = PST_NONE;
      if (ePosition == eCharPositionType_RearRight) {
        doorPanel = PST_BRDOOR;
      }
    }
    if (doorPanel != PST_NONE) {
      msg.data.onoff = false;
      msg.msgid = eMsgPanelNoLoose;
      pIVar2 = (this->m_data->m_vehicle).m_pPointer;
      msg.data.panelid = doorPanel;
      (pIVar2)->SendVehicleMessage(*((IVehicleMessage *)&msg));
      msgDetach.msgid = eMsgPanelNoDetach;
      msgDetach.data.onoff = false;
      pIVar2 = (this->m_data->m_vehicle).m_pPointer;
      msgDetach.data.panelid = doorPanel;
      (pIVar2)->SendVehicleMessage(*((IVehicleMessage *)&msgDetach));
    }
  }
  return;
}

// 0x23d900 InCarStateMachine::CloseAllDoors
void InCarStateMachine::CloseAllDoors(bool bIgnoreSeatDoor, bool bIgnoreDoorState) {
	if ((this->m_data->m_vehicle).m_pPointer == nullptr) {
		return;
	}
	CCharacterManager *characterManager = (CCharacterManager *)(_7hamster_g_aSingletons[0x71]);
	EVehicleDoor ignoredDoor = EVehicleDoor_Undef;
	if (bIgnoreSeatDoor) {
		ignoredDoor = this->m_data->m_door;
	}
	EVehicleDoor driverDoor = CharacterData::VehicleAnimationPositionToDoor(eCharPositionType_Driver);
	if (!bIgnoreSeatDoor) {
		if (ignoredDoor == EVehicleDoor_Undef) {
			EVehicleDoor currentDoor = this->m_data->m_door;
			if ((currentDoor == driverDoor || currentDoor == EVehicleDoor_FrontRight) &&
			    this->m_overlayMode < eOverlayMode_Mission) {
				CAutoPtr_ICharacter_int_ occupant =
					characterManager->FindEnterExitCharacterInVehicle(this->m_data->m_vehicle, driverDoor);
				if (occupant.m_pPointer == nullptr) {
					SetCloseDoorMode(false);
					ignoredDoor = this->m_data->m_door;
				}
			}
		}
	}
	if (this->m_data->m_door != driverDoor) {
		driverDoor = EVehicleDoor_Undef;
	}
	eCharPositionType type = eCharPositionType_Driver;
	do {
		EVehicleDoor door = CharacterData::VehicleAnimationPositionToDoor(type);
		bool consider = false;
		if (door > EVehicleDoor_None && door != ignoredDoor) {
			consider = door != driverDoor;
		}
		if (consider) {
			CAutoPtr_ICharacter_int_ occupant =
				characterManager->FindEnterExitCharacterInVehicle(this->m_data->m_vehicle, door);
			if (occupant.m_pPointer == nullptr) {
				IVehicle *vehicle = (this->m_data->m_vehicle).m_pPointer;
				CAutoPtr_ICharacter_int_ seated;
				if (door == EVehicleDoor_FrontLeft) {
					seated = vehicle->GetDriver();
				} else if (door < EVehicleDoor_FrontLeft || EVehicleDoor_MiddleRight < door) {
					seated = vehicle->GetDriver();
				} else {
					seated = vehicle->GetPassenger(door);
				}
				if (seated.m_pPointer == nullptr) {
					ePartSubType partSubType;
					if (type == eCharPositionType_FrontRight) {
						partSubType = PST_FRDOOR;
					} else if (eCharPositionType_FrontRight < type) {
						partSubType = PST_BLDOOR;
						if (type != eCharPositionType_RearLeft) {
							partSubType = PST_NONE;
							if (type == eCharPositionType_RearRight) {
								partSubType = PST_BRDOOR;
							}
						}
					} else {
						partSubType = PST_NONE;
						if (type == eCharPositionType_Driver) {
							partSubType = PST_FLDOOR;
						}
					}
					vehicle = (this->m_data->m_vehicle).m_pPointer;
					CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle->GetSpecification();
					int32 index = ((CVehicleSpecification *)spec.m_pPointer)->GetDamagingPartIndex(PT_PANEL, partSubType);
					if (index != -1) {
						eState state = eNormal;
						vehicle = (this->m_data->m_vehicle).m_pPointer;
						IVehicleDamagePart *damagePart = vehicle->GetDamagePart(index);
						if (damagePart != nullptr) {
							state = damagePart->GetState();
						}
						if (state == eNormal || state == eLoose || (bIgnoreDoorState && state != eDetached)) {
							bool isHeld = false;
							sDoorAnimationState doorAnimationState;
							vehicle = (this->m_data->m_vehicle).m_pPointer;
							float openPosition = vehicle->GetDoorOpenPosition(index, partSubType, isHeld, &doorAnimationState);
							if (damagePart != nullptr) {
								state = damagePart->GetState();
							}
							if ((state == eNormal || state == eLoose) && openPosition != 0.0f) {
								float closeTime = bIgnoreSeatDoor ? 0.6f : 0.4f;
								if (closeTime < doorAnimationState.timeleft || doorAnimationState.endangle != 0.0f ||
								    doorAnimationState.duration == 0.0f) {
									sOpenCarDoorInstruction closeDoor;
									closeDoor.msgid = eMsgOpenCarDoor;
									closeDoor.data.isslidingdoor = 0;
									closeDoor.data.fForceNonPhysical = 0;
									closeDoor.data.fForcePhysical = 0;
									closeDoor.data.fBlendToPhysics = 0;
									closeDoor.data.fBlendFromPhysics = 0;
									closeDoor.data.endangle = 0.0f;
									closeDoor.data.partID = partSubType;
									closeDoor.data.delay = -3.4028235e38f;
									closeDoor.data.time = closeTime;
									closeDoor.data.startangle = openPosition;
									(this->m_data->m_vehicle).m_pPointer->SendVehicleMessage(closeDoor);
								}
							}
						}
					}
				}
			}
		}
		type = (eCharPositionType)(type + eCharPositionType_Driver);
	} while (type <= eCharPositionType_FrontRight);
}

// 0x23dd40 InCarStateMachine::CloseDoor
bool InCarStateMachine::CloseDoor(EVehicleDoor door) {
	if (door < EVehicleDoor_FrontLeft) {
		return false;
	}
	CAutoPtr_ICharacter_int_ occupant =
		((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->FindEnterExitCharacterInVehicle(this->m_data->m_vehicle, door);
	if (occupant.m_pPointer == nullptr) {
		if (this->m_overlayMode < eOverlayMode_Mission) {
			SetCloseDoorMode(false);
		}
		return true;
	}
	return (CCharacter *)occupant.m_pPointer == this->m_character;
}

// 0x23ddc0 InCarStateMachine::SetCloseDoorMode
void InCarStateMachine::SetCloseDoorMode(bool bEnforce) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 doorPartID;
	// bool dummy;
	// eState doorDamageState;
	// MAreal closeTime;
	// struct sOpenCarDoorInstruction closeOpen;
	// ePartSubType ipid;
	// MAreal itime;
	// MAreal istart;
  IVehicle *pIVar1;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  int32 index;
  IVehicleDamagePart *pIVar3;
  eState doorDamageState;
  CharacterData *pCVar5;
  float fVar6;
  bool dummy;
  sOpenCarDoorInstruction closeOpen;
  
  if (this->m_overlayMode != eOverlayMode_CloseDoor) {
    if (this->m_doorPart == PST_NONE) {
      this->m_doorAngle = 0.0f;
    }
    else {
      pIVar1 = (this->m_data->m_vehicle).m_pPointer;
      this_00 = (pIVar1)->GetSpecification();
      index = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, this->m_doorPart);
      if (index != -1) {
        doorDamageState = eNormal;
        pIVar1 = (this->m_data->m_vehicle).m_pPointer;
        pIVar3 = (pIVar1)->GetDamagePart(index);
        if (pIVar3 != (IVehicleDamagePart *)0x0) {
          doorDamageState = (pIVar3)->GetState();
        }
        if (doorDamageState == eNormal) {
          pCVar5 = this->m_data;
        }
        else {
          if ((doorDamageState != eLoose) && (doorDamageState == eDetached)) {
            return;
          }
          pCVar5 = this->m_data;
        }
        pIVar1 = (pCVar5->m_vehicle).m_pPointer;
        fVar6 = (pIVar1)->GetDoorOpenPosition(index, this->m_doorPart, dummy, (sDoorAnimationState *)0x0);
        this->m_doorAngle = ABS(fVar6);
        if ((bEnforce) && (ABS(fVar6) == 0.0f)) {
          this->m_doorAngle = 0.8f;
        }
        if (pIVar3 != (IVehicleDamagePart *)0x0) {
          doorDamageState = (pIVar3)->GetState();
        }
        if (((doorDamageState == eNormal) || (doorDamageState == eLoose)) && (closeOpen.data.startangle = this->m_doorAngle, 0.0f <= closeOpen.data.startangle)) {
          if (0.5f <= closeOpen.data.startangle) {
            fVar6 = (closeOpen.data.startangle - 0.5f) + (closeOpen.data.startangle - 0.5f);
            this->PlayOverlayAnim(eAnimType_CloseDoor, false, -1.0f, 1.0f, 0.0f);
            closeOpen.data.delay = ApRo<4, 0xff, 0xff, 0x7f, 0xff>();
            closeOpen.data.startangle = this->m_doorAngle;
            closeOpen.data.partID = this->m_doorPart;
            closeOpen.data.isslidingdoor = 0;
            closeOpen.data.fForceNonPhysical = 0;
            closeOpen.data.fForcePhysical = 0;
            closeOpen.data.fBlendToPhysics = 0;
            closeOpen.data.fBlendFromPhysics = 0;
            this->m_overlayMode = eOverlayMode_CloseDoor;
            closeOpen.msgid = eMsgOpenCarDoor;
            closeOpen.data.endangle = 0.8f;
            pIVar1 = (this->m_data->m_vehicle).m_pPointer;
            closeOpen.data.time = fVar6;
            (pIVar1)->SendVehicleMessage(*((IVehicleMessage *)&closeOpen));
            this->m_bCloseDoorOn = true;
            this->SetDoorTimer(fVar6 + 0.033333335f);
          }
          else {
            fVar6 = closeOpen.data.startangle * 0.75f;
            if (1e-05f < fVar6) {
              closeOpen.data.partID = this->m_doorPart;
              closeOpen.data.isslidingdoor = 0;
              closeOpen.data.fForceNonPhysical = 0;
              closeOpen.data.fForcePhysical = 0;
              closeOpen.data.fBlendToPhysics = 0;
              closeOpen.data.fBlendFromPhysics = 0;
              closeOpen.msgid = eMsgOpenCarDoor;
              closeOpen.data.delay = ApRo<4, 0xff, 0xff, 0x7f, 0xff>();
              closeOpen.data.endangle = 0.0f;
              pIVar1 = (this->m_data->m_vehicle).m_pPointer;
              closeOpen.data.time = fVar6;
              (pIVar1)->SendVehicleMessage(*((IVehicleMessage *)&closeOpen));
              this->m_bCloseDoorOn = true;
              this->SetDoorTimer(fVar6 + 0.033333335f);
            }
            this->m_overlayMode = eOverlayMode_None;
          }
        }
      }
    }
  }
  return;
}

// 0x23e130 InCarStateMachine::CloseDoorMode
void InCarStateMachine::CloseDoorMode() {
	// locals in the PS2 build (incl. inlined callees):
	// bool dummy;
	// MAreal angleDuration;
	// MAreal closeTime;
	// struct sOpenCarDoorInstruction closeOpen;
	// ePartSubType ipid;
	// MAreal itime;
	// MAreal istart;
  IVehicle *pIVar1;
  bool bVar3;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  int32 partID;
  float fVar4;
  float fVar5;
  bool dummy;
  sOpenCarDoorInstruction closeOpen;
  
  bVar3 = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::IsFinished();
  if (bVar3) {
    bVar3 = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::IsPlayingForwards();
    if (bVar3) {
      fVar5 = 0.0f;
      pIVar1 = (this->m_data->m_vehicle).m_pPointer;
      this_00 = (pIVar1)->GetSpecification();
      partID = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, this->m_doorPart);
      pIVar1 = (this->m_data->m_vehicle).m_pPointer;
      fVar4 = (pIVar1)->GetDoorOpenPosition(partID, this->m_doorPart, dummy, (sDoorAnimationState *)0x0);
      this->m_doorAngle = ABS(fVar4);
      if (ABS(fVar4) == fVar5) {
        this->m_doorAngle = 0.8f;
      }
      fVar4 = this->m_doorAngle * 0.75f;
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, BITCAST(float,BITCAST(int,fVar4) * (uint)(0.2f < fVar4) | (uint)(0.2f >= fVar4) * 0x3e4ccccd));
      this->m_data->m_overlayAnimType = eAnimType_None;
      closeOpen.data.partID = this->m_doorPart;
      closeOpen.data.startangle = this->m_doorAngle;
      closeOpen.msgid = eMsgOpenCarDoor;
      closeOpen.data.delay = ApRo<4, 0xff, 0xff, 0x7f, 0xff>();
      closeOpen.data.isslidingdoor = 0;
      closeOpen.data.fForceNonPhysical = 0;
      closeOpen.data.fForcePhysical = 0;
      closeOpen.data.fBlendToPhysics = 0;
      closeOpen.data.fBlendFromPhysics = 0;
      pIVar1 = (this->m_data->m_vehicle).m_pPointer;
      closeOpen.data.time = fVar4 * 1.05f;
      closeOpen.data.endangle = fVar5;
      (pIVar1)->SendVehicleMessage(*((IVehicleMessage *)&closeOpen));
      this->m_bCloseDoorOn = true;
      this->SetDoorTimer(fVar4 * 1.05f + 0.033333335f);
      this->m_overlayMode = eOverlayMode_None;
    }
    else {
      this->m_bCloseDoorOn = false;
      this->ResetDoorTimer();
      this->ResetOverlayAnim();
      this->m_overlayMode = eOverlayMode_None;
    }
  }
  return;
}

// 0x23e310 InCarStateMachine::EnteredVehicle
void InCarStateMachine::EnteredVehicle(bool bCloseDoor, bool bNoWeapon) {
	// locals in the PS2 build (incl. inlined callees):
	// eCharPositionType ePosition;
	// ePartSubType doorPanel;
  eCharPositionType ePosition;
  CAutoPtr_HAnimControl_int_ piAnimCon;
  bool bVar3;
  CAutoPtr_IVehicle_int_ CVar4;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  EFactoryType EVar5;
  MAv2 *pMVar6;
  uint32 uVar7;
  ePartSubType doorPanel;
  CharacterData *pCVar9;
  
  (this->m_data->m_animState).m_condition = eACond_Sitting;
  this->m_bSmashWindow = false;
  CVar4 = (this->m_character)->GetVehicle();
  this_00 = ((CVar4.m_pPointer))->GetSpecification();
  EVar5 = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
  this->m_bOnBike = EVar5 == EFactoryType_Bike_Handling;
  CVar4 = (this->m_character)->GetVehicle();
  pMVar6 = getDoorAnimAimSpaceBounds(CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(CVar4.m_pPointer)},this->m_data->m_door);
  if (pMVar6 == (MAv2 *)0x0) {
    pCVar9 = this->m_data;
  }
  else {
    *(uint64_t *)(this->m_vAimMinBound).m_Vector.v = *(uint64_t *)(pMVar6->m_Vector).v;
    *(uint64_t *)(this->m_vAimMaxBound).m_Vector.v = *(uint64_t *)pMVar6[1].m_Vector.v;
    pCVar9 = this->m_data;
  }
  bVar3 = false;
  if (pCVar9->m_animPositionType == eCharPositionType_Driver) {
    bVar3 = pCVar9->m_eRoleInLife == eCharacterRole_Player;
  }
  this->m_bWeaponTimerOn = bVar3;
  (this->m_character)->InvalidateLookAt(true);
  bVar3 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
  if (bVar3) {
    if (bNoWeapon) {
      ((CCharacter *)(this->m_character))->CCharacter::InvalidateWeapon();
      this->m_data->m_weaponAnimType = eWeaponAnimType_None;
      uVar7 = ((uint32)(_13CharacterData_s_idPropNone));
      this->m_data->m_weaponPropLocator = uVar7;
      pCVar9 = this->m_data;
    }
    else {
      pCVar9 = this->m_data;
    }
  }
  else {
    pCVar9 = this->m_data;
  }
  ePosition = pCVar9->m_animPositionType;
  if (ePosition == eCharPositionType_FrontRight) {
    doorPanel = PST_FRDOOR;
LAB_0023e4a0:
    this->m_doorAngle = 0.0f;
  }
  else {
    if (eCharPositionType_FrontRight < ePosition) {
      if (ePosition == eCharPositionType_RearLeft) {
        doorPanel = PST_BLDOOR;
      }
      else {
        doorPanel = PST_NONE;
        if (ePosition == eCharPositionType_RearRight) {
          doorPanel = PST_BRDOOR;
        }
      }
      goto LAB_0023e4a0;
    }
    doorPanel = PST_NONE;
    if (ePosition == eCharPositionType_Driver) {
      doorPanel = PST_FLDOOR;
      goto LAB_0023e4a0;
    }
    this->m_doorAngle = 0.0f;
  }
  this->m_bCloseDoorOn = false;
  this->m_doorPart = doorPanel;
  this->PlayFullBodyAnim(eAnimType_StandardPose, true);
  if (this->m_data->m_animDriveType == None) {
    this->SetIdleMode(false);
  }
  else {
    if (bCloseDoor) {
      this->SetCloseDoorMode(true);
    }
    bVar3 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
    if (bVar3) {
      this->DrawWeapon();
      pCVar9 = this->m_data;
      goto LAB_0023e590;
    }
    if (this->m_data->m_animPositionType != eCharPositionType_Driver) {
      this->SetIdleMode(true);
      pCVar9 = this->m_data;
      goto LAB_0023e590;
    }
    (this->m_data->m_animState).m_condition = eACond_Sitting;
    (this->m_data->m_animState).m_state = eAState_Drive;
    this->PlayFullBodyAnimAtAlpha(eAnimType_SteerForwards, 0.5f, 0.0f);
    if (this->m_doorAngle == 0.0f) {
      this->StopOverlayAnim();
      this->ResetOverlayTimer();
      this->m_overlayMode = eOverlayMode_None;
      this->m_mode = eMode_Drive;
    }
    else {
      this->m_mode = eMode_Drive;
    }
  }
  pCVar9 = this->m_data;
LAB_0023e590:
  piAnimCon.m_pPointer = (pCVar9->m_piAnimControl).m_pPointer;
  if (piAnimCon.m_pPointer != (HAnimControl *)0x0) {
    ((CCharacterRendering *)(&pCVar9->m_CharacterRendering))->CCharacterRendering::Initialise(pCVar9->m_characterType, piAnimCon)
    ;
  }
  return;
}

// 0x23e5c8 InCarStateMachine::ExitVehicleImmediate
void InCarStateMachine::ExitVehicleImmediate(EVehicleDoor exitDoor, eCharacterOrientation exitOrientation, struct MAm4 *pExitM) {
	if (this->m_data == nullptr || this->m_character == nullptr) {
		return;
	}
	CAutoPtr_IVehicle_int_ piVehicle = this->m_character->GetVehicle();
	if (piVehicle.m_pPointer == nullptr) {
		piVehicle = this->m_character->GetEnteringVehicle();
	} else {
		// stop the vehicle: handbrake on, everything else released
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
		piVehicle.m_pPointer->SendManipulationPacket(packet);
		if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
			sSimpleInstruction_eMsgDriverExitVehicle_ msg;
			msg.msgid = eMsgDriverExitVehicle;
			piVehicle.m_pPointer->SendVehicleMessage(msg);
		}
	}
	if (piVehicle.m_pPointer == nullptr) {
		return;
	}

	this->m_data->m_requestedEnterExitReason = eChangeVehicle_Teleport;
	CharacterData *data = this->m_data;
	EDriverEmbarkationState embarkation = data->m_embarkationState;
	if (embarkation == EDriverEmbarkationState_Driving) {
		if (data->m_enterExitReason == eChangeVehicle_None) {
			this->m_character->NotifyObservers(ENotification_StartedAttemptingToGetOut, data->m_door, EDetails_None);
		}
		CAutoPtr_IVehicle_int_ entering = this->m_character->GetEnteringVehicle();
		if (entering.m_pPointer == nullptr) {
			this->m_character->SetEnteringVehicle(piVehicle, EVehicleDoor_Undef);
		} else {
			entering = this->m_character->GetEnteringVehicle();
			if (entering.m_pPointer != piVehicle.m_pPointer) {
				this->m_character->ReleaseEnteringVehicle(true);
				this->m_character->SetEnteringVehicle(piVehicle, EVehicleDoor_Undef);
			}
		}
		this->m_data->m_embarkationState = EDriverEmbarkationState_AttemptingToGetOut;
		data = this->m_data;
		AP_SET4(data->m_requestedUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		data = this->m_data;
		AP_SET4(data->m_requestedOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		data = this->m_data;
		embarkation = data->m_embarkationState;
	}
	if (embarkation == EDriverEmbarkationState_AttemptingToGetOut) {
		if (data->m_enterExitReason == eChangeVehicle_None) {
			data->m_enterExitReason = data->m_requestedEnterExitReason;
			this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
			this->m_character->NotifyObservers(ENotification_StartedGettingOut, this->m_data->m_door, EDetails_None);
			data = this->m_data;
		}
		data->m_embarkationState = EDriverEmbarkationState_GettingOut;
	} else {
		data->m_enterExitReason = data->m_requestedEnterExitReason;
		this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
	}
	this->m_character->InvalidateLookAt(true);
	this->m_data->m_requestedReloadWeapon = false;
	this->m_data->m_requestedHolsterWeapon = false;
	this->m_data->m_requestedShootWeapon = false;
	this->m_data->m_requestedAimWeapon = false;
	this->m_character->InvalidateWeapon();
	this->m_data->m_weaponAnimType = eWeaponAnimType_None;
	this->m_data->m_weaponPropLocator = (uint32)_13CharacterData_s_idPropNone;
	this->m_character->NotifyObservers(ENotification_OutOfVehicle, this->m_data->m_door, EDetails_None);
	this->m_data->m_enterExitReason = eChangeVehicle_Undef;
	this->m_data->m_animDriveType = None;
	this->m_data->m_animPositionType = eCharPositionType_GenericPosition;
	this->m_data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
	this->m_bOnBike = false;
	this->m_bSmashWindow = false;
	CAutoPtr_const_IVehicle_int_ constVehicle;
	constVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
	MAv2 *bounds = getDoorAnimAimSpaceBounds(constVehicle, this->m_data->m_door);
	if (bounds != nullptr) {
		this->m_vAimMinBound = bounds[0];
		this->m_vAimMaxBound = bounds[1];
	}
	UnlockDoor();
	this->m_bWeaponTimerOn = false;
	ResetOverlayTimer();
	ResetTimer();
	ResetOverlayTimer();
	ResetAdditiveTimer();
	ResetDoorTimer();
	this->m_bCloseDoorOn = false;
	this->m_bCloseDoorRequested = false;
	(this->m_nextWeapon).m_pPointer = nullptr;
	this->m_bReload = false;
	ResetBreatheAdditiveAnim();
	ResetAdditiveAnim();
	ResetOverlayAnim();
	StopFullBodyAnim();
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_fullSlot, 1.0f);
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_overlaySlot, 1.0f);
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_additiveSlot, 1.0f);
	data = this->m_data;
	this->m_mode = eMode_None;
	this->m_overlayMode = eOverlayMode_None;
	this->m_additiveMode[0] = eAdditiveMode_None;
	this->m_additiveMode[1] = eAdditiveMode_None;
	(data->m_animState).m_condition = eACond_None;
	eAnimState state = eAState_Dead;
	if ((this->m_data->m_animState).m_state != eAState_Dead) {
		state = eAState_None;
	}
	(this->m_data->m_animState).m_state = state;
	this->m_data->m_onFootStateMachine.ExitedVehicle(pExitM);
	(this->m_data->m_piAttachMatrix).m_pPointer = nullptr;
	data = this->m_data;
	AP_SET4(data->m_v4AttachOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
}

// 0x23ea40 ExitVehicleCheck
bool ExitVehicleCheck(struct CAutoPtr_const_IVehicle_int_ piVehicle, struct CAutoPtr_CCharacter_int_ pCharacter, EVehicleDoor door, MAv4ref vUp, MAv4ref vExitEnd, struct MAv4 *pvExitUp, struct MAv4 *pvExitHeading, struct MAv4 *pvExitEnd, eCharacterOrientation *pOrientType, struct MAv4 *pvVehicleUp) {
	if (piVehicle.m_pPointer == nullptr || door < EVehicleDoor_FrontLeft || 3 < door) {
		return false;
	}
	IVehicle *vehicle = (IVehicle *)piVehicle.m_pPointer;
	CCharacter *character = pCharacter.m_pPointer;
	bool classify = pOrientType != nullptr && *pOrientType != eCharacterOrientation_Bad;
	const float *upIn = AP_F4(vUp.m_Vector);
	const float *targetIn = AP_F4(vExitEnd.m_Vector);
	MAv4 exitStartPosition;
	AP_SET4(exitStartPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	MAv4 exitEndPosition;
	AP_SET4(exitEndPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	float *exitStart = AP_F4(exitStartPosition.m_Vector);
	float *exitEnd = AP_F4(exitEndPosition.m_Vector);
	MAm4 vehicleM = vehicle->GetMatrix();
	const float *vRow0 = AP_F4(vehicleM.m_Matrix.col[0]);
	const float *vRow1 = AP_F4(vehicleM.m_Matrix.col[1]);
	const float *vRow2 = AP_F4(vehicleM.m_Matrix.col[2]);
	const float *vRow3 = AP_F4(vehicleM.m_Matrix.col[3]);
	MAv3 vehicleSize = vehicle->GetVehicleSize();
	const float *size = AP_F4(vehicleSize.m_Vector);
	float reach = (size[0] < size[1] ? size[1] : size[0]) * 1.7320510f;   // diagonal of the vehicle's footprint
	// the physics object of the vehicle, which the probes ignore
	auto physicsObject = [&]() -> PHobject * {
		return ((IHandlingInternal *)vehicle->GetHandling().m_pPointer)->GetPhysicsObject();
	};
	// v * m for a row vector v
	auto transform = [](const MAm4 &m, const float *v, float *out) {
		for (int i = 0; i < 4; i++) {
			float acc = AP_F4(m.m_Matrix.col[0])[i] * v[0];
			acc += AP_F4(m.m_Matrix.col[1])[i] * v[1];
			acc += AP_F4(m.m_Matrix.col[2])[i] * v[2];
			acc += AP_F4(m.m_Matrix.col[3])[i] * v[3];
			out[i] = acc;
		}
	};
	auto writeVector = [](MAv4 *out, float a, float b, float c, float d) {
		if (out != nullptr) {
			AP_SET4(out->m_Vector, a, b, c, d);
		}
	};

	// where the character starts: the given position, or the door's animation start
	MAv4 animationStart;
	if (targetIn[0] * targetIn[0] + targetIn[1] * targetIn[1] + targetIn[2] * targetIn[2] + targetIn[3] * targetIn[3] < 1e-05f) {
		bool noDoor = false;
		ePartSubType stype = PST_NONE;
		eCharPositionType position = CharacterData::DoorToVehicleAnimationPosition(door);
		if (position == eCharPositionType_FrontRight) {
			stype = PST_FRDOOR;
		} else if (position == eCharPositionType_RearLeft) {
			stype = PST_BLDOOR;
		} else if (position == eCharPositionType_RearRight) {
			stype = PST_BRDOOR;
		} else if (position == eCharPositionType_Driver) {
			stype = PST_FLDOOR;
		}
		CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle->GetSpecification();
		int32 partID = ((CVehicleSpecification *)spec.m_pPointer)->GetDamagingPartIndex(PT_PANEL, stype);
		if (partID == -1) {
			noDoor = true;
		} else {
			vehicle->GetDoorOpenPosition(partID, stype, noDoor, nullptr);
		}
		animationStart = getDoorAnimStartWorldSpacePosition(piVehicle, door, nullptr, !noDoor);
	} else {
		animationStart.m_Vector = vExitEnd.m_Vector;
	}
	MAm4 vehicleInvM;
	vehicleInvM.invertRotateTranslate(vehicleM);
	// the start position in the vehicle's frame
	float startLocal[4];
	transform(vehicleInvM, AP_F4(animationStart.m_Vector), startLocal);

	// the up vector of the ground under the vehicle (up to three probes, 45 degrees apart)
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	memset(&lineParams, 0, sizeof(lineParams));
	memset(&checkResult, 0, sizeof(checkResult));
	float *pt = AP_F4(lineParams.point.m_Vector);
	float *dir = AP_F4(lineParams.direction.m_Vector);
	float *nrm = AP_F4(checkResult.normal.m_Vector);
	lineParams.exclude = physicsObject();
	MAv4 vehicleTerrainUp;
	vehicleTerrainUp.m_Vector = vUp.m_Vector;
	float *terrainUp = AP_F4(vehicleTerrainUp.m_Vector);
	auto probe = [&]() {
		phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);
	};
	// the point 0.2 ahead of the vehicle, turned by 'yaw' about its up axis
	auto probeFrom = [&](float yaw) {
		MAm4 turn;
		turn.setYRotation(yaw);
		MAm4 turned = vehicleM * turn;
		for (int i = 0; i < 3; i++) {
			pt[i] = 0.0f + AP_F4(turned.m_Matrix.col[0])[i] * 0.0f + AP_F4(turned.m_Matrix.col[1])[i] * 0.0f +
			        AP_F4(turned.m_Matrix.col[2])[i] * 0.2f + AP_F4(turned.m_Matrix.col[3])[i] * 1.0f;
		}
		pt[3] = 0.0f;
	};
	float cosAngle = vu0_cos(0.0f);
	if (classify) {
		AP_SET4(lineParams.point.m_Vector, vRow3[0], vRow3[1], vRow3[2], 0.0f);
		lineParams.length = reach * 0.5f + 0.3f;
		AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
		lineParams.lineCheck = 0x20;
		probe();
		if (checkResult.result == 2) {
			float length = sqrtf(nrm[0] * nrm[0] + nrm[1] * nrm[1] + nrm[2] * nrm[2]);
			float scale = 1.0f / length;
			AP_SET4(vehicleTerrainUp.m_Vector, nrm[0] * scale, nrm[1] * scale, nrm[2] * scale, 0.0f);
			probeFrom(0.78539824f);
			probe();
			if (checkResult.result == 2) {
				bool useVehicleUp = true;
				if (vu0_cos(0.087266475f) <= terrainUp[0] * nrm[0] + terrainUp[1] * nrm[1] + terrainUp[2] * nrm[2]) {
					probeFrom(-0.78539824f);
					probe();
					if (checkResult.result == 2) {
						useVehicleUp = terrainUp[0] * nrm[0] + terrainUp[1] * nrm[1] + terrainUp[2] * nrm[2] < vu0_cos(0.087266475f);
					} else {
						useVehicleUp = false;
					}
				}
				if (useVehicleUp) {
					vehicleTerrainUp.m_Vector = vehicleM.m_Matrix.col[1];
				}
			}
		} else {
			terrainUp[1] = 1.0f;
		}
		// the vehicle's frame relative to the terrain frame
		float cross[4];
		cross[0] = terrainUp[1] * vRow2[2] - vRow2[1] * terrainUp[2];
		cross[1] = terrainUp[2] * vRow2[0] - vRow2[2] * terrainUp[0];
		cross[2] = terrainUp[0] * vRow2[1] - vRow2[0] * terrainUp[1];
		cross[3] = 0.0f;
		MAm4 terrainM;
		AP_SET4(terrainM.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		if (cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2] + cross[3] * cross[3] < 0.0001f) {
			AP_SET4(terrainM.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		} else {
			float scale = 1.0f / sqrtf(cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2] + cross[3] * cross[3]);
			AP_SET4(terrainM.m_Matrix.col[0], cross[0] * scale, cross[1] * scale, cross[2] * scale, cross[3] * scale);
		}
		terrainM.m_Matrix.col[1] = vehicleTerrainUp.m_Vector;
		const float *r = AP_F4(terrainM.m_Matrix.col[0]);
		AP_SET4(terrainM.m_Matrix.col[2], r[1] * terrainUp[2] - terrainUp[1] * r[2], r[2] * terrainUp[0] - terrainUp[2] * r[0],
		        r[0] * terrainUp[1] - terrainUp[0] * r[1], 0.0f);
		MAm4 vehicleRelM;
		vehicleRelM.getTranspose(terrainM);
		AP_SET4(vehicleRelM.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 0.0f);
		MAm4 relative = vehicleM * vehicleRelM;
		const float *relUp = AP_F4(relative.m_Matrix.col[1]);
		cosAngle = relUp[0] * upIn[0] + relUp[1] * upIn[1] + relUp[2] * upIn[2] + relUp[3] * upIn[3];
	}
	if (pvVehicleUp != nullptr) {
		*pvVehicleUp = vehicleTerrainUp;
	}
	if ((g_fInCarExitAngle < 0.0f ? -g_fInCarExitAngle : g_fInCarExitAngle) <= 360.0f) {
		cosAngle = vu0_cos(g_fInCarExitAngle * 0.017453294f);
	}
	CCharacter *charPtr = character;
	const eCharacterOrientation *unusedOrientation = pOrientType;
	(void)unusedOrientation;
	(void)charPtr;
	float *exitUpOut = pvExitUp != nullptr ? AP_F4(pvExitUp->m_Vector) : nullptr;
	(void)exitUpOut;
	auto handlingObject = [&]() -> PHobject * { return physicsObject(); };
	(void)handlingObject;
	float fVar51 = upIn[0], fVar17 = upIn[1], upZ = upIn[2], upW = upIn[3];
	float fVar58 = targetIn[0], fVar53 = targetIn[1], targetZ = targetIn[2], targetW = targetIn[3];
	float fVar59 = startLocal[0], fVar4 = startLocal[1], fVar5 = startLocal[2], fVar6 = startLocal[3];
	float fVar55 = size[0], fVar31 = size[1];
	float fVar57 = reach;
	(void)fVar51; (void)fVar17; (void)upZ; (void)upW; (void)fVar58; (void)fVar53;
	(void)targetZ; (void)targetW; (void)fVar59; (void)fVar4; (void)fVar5; (void)fVar6;
	(void)fVar55; (void)fVar31; (void)fVar57;
	float fVar12, fVar50, fVar52, fVar54, fVar56, fVar68, fVar63, fVar65, fVar66;
	auto setUp = [&](const float *v) { writeVector(pvExitUp, v[0], v[1], v[2], v[3]); };
	MAv4 seatedPosition;
	MAv4 vehicleStartPosition;
	MAv4 exitDirection;
	AP_SET4(exitDirection.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	const float vUpLanes[4] = { upIn[0], upIn[1], upIn[2], upIn[3] };

	if (cosAngle < vu0_cos(0.26179942f) && cosAngle < vu0_cos(0.9599312f)) {
		// more than 55 degrees off upright
		if (!(cosAngle <= vu0_cos(2.7925272f))) {
			if (cosAngle <= vu0_cos(0.9599312f) && vu0_cos(2.1816618f) <= cosAngle) {
				// ---- on its side ----
				setUp(vUpLanes);
				if (pOrientType != nullptr) {
					*pOrientType = eCharacterOrientation_OnSide;
				}
				exitStartPosition = character->GetPosition();
				exitEndPosition = getSideStandVehicleSpacePosition(piVehicle, door);
				fVar51 = 0.0f;
				if (sqrtf(exitEnd[0] * exitEnd[0] + exitEnd[1] * exitEnd[1] + exitEnd[2] * exitEnd[2] + fVar51 * fVar51) < 1e-05f) {
					GetSeatedOffset(piVehicle, door, seatedPosition);
					float *seated = AP_F4(seatedPosition.m_Vector);
					if (door == 0 || door == 2) {
						seated[0] = fVar55 * 0.5f + 0.3f;
					} else if (door == 1 || door == 3) {
						seated[0] = -(fVar31 * 0.5f + 0.3f);
					}
					exitEnd[1] = fVar4 * 0.25f + seated[1] * 0.75f;
					exitEnd[0] = seated[0];
					exitEnd[2] = fVar5 * 0.25f + seated[2] * 0.75f;
					exitEnd[3] = fVar6;
				}
				{
					float world[4];
					transform(vehicleM, exitEnd, world);
					exitEnd[0] = world[0];
					exitEnd[1] = world[1];
					exitEnd[2] = world[2];
					exitEnd[3] = world[3];
				}
				fVar53 = (door == 0 || door == 2) ? 1.0f : -1.0f;
				fVar51 = exitEnd[0] - exitStart[0];
				fVar17 = exitEnd[1] - exitStart[1];
				fVar58 = exitEnd[2] - exitStart[2];
				fVar56 = exitEnd[3] - exitStart[3];
				fVar59 = vRow0[0] * fVar53 + vRow1[0] * 0.0f + vRow2[0] * 0.0f + vRow3[0] * 0.0f;
				fVar50 = vRow0[1] * fVar53 + vRow1[1] * 0.0f + vRow2[1] * 0.0f + vRow3[1] * 0.0f;
				fVar53 = vRow0[2] * fVar53 + vRow1[2] * 0.0f + vRow2[2] * 0.0f + vRow3[2] * 0.0f;
				lineParams.exclude = physicsObject();
				AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], 0.0f);
				AP_SET4(lineParams.direction.m_Vector, 0.0f + fVar59, 0.0f + fVar50, 0.0f + fVar53, 0.0f);
				lineParams.length = 1.3f;
				lineParams.lineCheck = 0xcb;
				probe();
				if (checkResult.result == 0) {
					lineParams.lineCheck = 0x1fb;
					AP_SET4(lineParams.point.m_Vector, 0.0f + exitStart[0], 0.0f + exitStart[1], 0.0f + exitStart[2], 0.0f);
					lineParams.length = sqrtf(fVar51 * fVar51 + fVar17 * fVar17 + fVar58 * fVar58 + 0.0f * 0.0f);
					fVar53 = 1.0f / lineParams.length;
					AP_SET4(lineParams.direction.m_Vector, 0.0f + fVar51 * fVar53, 0.0f + fVar17 * fVar53,
					        0.0f + fVar58 * fVar53, 0.0f);
					probe();
					if (checkResult.result == 0) {
						writeVector(pvExitEnd, exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3]);
						checkResult.result = 2;
					} else {
						writeVector(pvExitEnd, exitStart[0], exitStart[1], exitStart[2], exitStart[3]);
					}
					if (pvExitHeading != nullptr) {
						fVar53 = 1.0f / sqrtf(fVar51 * fVar51 + fVar17 * fVar17 + fVar58 * fVar58 + fVar56 * fVar56);
						writeVector(pvExitHeading, fVar51 * fVar53, fVar17 * fVar53, fVar58 * fVar53, fVar56 * fVar53);
					}
				} else {
					writeVector(pvExitEnd, exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3]);
					if (checkResult.hitObj != nullptr || checkResult.hitStatic != nullptr) {
						checkResult.result = 0;
					}
					fVar54 = 1.0f / sqrtf(fVar51 * fVar51 + fVar17 * fVar17 + fVar58 * fVar58 + 0.0f * 0.0f);
					if (pvExitHeading != nullptr) {
						writeVector(pvExitHeading, fVar51 * fVar54, fVar17 * fVar54, fVar58 * fVar54, fVar56 * fVar54);
					}
					if (nrm[0] * (0.0f + fVar59) + nrm[1] * (0.0f + fVar50) + nrm[2] * (0.0f + fVar53) < 1e-05f) {
						checkResult.result = 2;
					}
				}
				return checkResult.result != 2;
			}
			// ---- tilted over by 125..160 degrees ----
			setUp(vUpLanes);
			if (pOrientType != nullptr) {
				*pOrientType = eCharacterOrientation_Tilted;
			}
			if (pvExitEnd != nullptr) {
				GetSeatedOffset(piVehicle, door, exitEndPosition);
				fVar51 = 1.0f;
				float tiltedX = vRow0[0] * exitEnd[0] + vRow1[0] * exitEnd[1] + vRow2[0] * exitEnd[2] + vRow3[0] * (fVar51 - fVar51) + vRow3[0];
				float tiltedY = (fVar55 < fVar31 ? fVar31 : fVar55) * 1.4142135f * 0.5f + vRow3[1];
				float tiltedZ = vRow0[2] * exitEnd[0] + vRow1[2] * exitEnd[1] + vRow2[2] * exitEnd[2] + vRow3[2] * (fVar51 - fVar51) + vRow3[2];
				writeVector(pvExitEnd, tiltedX, tiltedY, tiltedZ, fVar51 * fVar51);
			}
			writeVector(pvExitHeading, vRow2[0], vRow2[1], vRow2[2], vRow2[3]);
			return true;
		}
		// ---- upside down (160 degrees or more) ----
		writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
		if (pOrientType != nullptr) {
			*pOrientType = eCharacterOrientation_Inverted;
		}
		// the ground point the last terrain probe found
		fVar58 = 1.0f;
		exitStart[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar58;
		exitStart[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar58;
		exitStart[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar58;
		exitStart[3] = fVar58 - fVar58;
		{
			MAv4 characterPosition = character->GetPosition();
			AP_SET4(lineParams.point.m_Vector, 0.0f + AP_F4(characterPosition.m_Vector)[0],
			        0.0f + AP_F4(characterPosition.m_Vector)[1], 0.0f + AP_F4(characterPosition.m_Vector)[2], 0.0f);
		}
		fVar58 = fVar57 * 0.5f + 0.3f;
		lineParams.lineCheck = 0x20;
		AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
		lineParams.length = fVar58;
		probe();
		if (checkResult.result == 2) {
			fVar53 = 1.0f;
			exitStart[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar53;
			exitStart[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar53;
			exitStart[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar53;
			exitStart[3] = fVar53 - fVar53;
		}
		GetSeatedOffset(piVehicle, door, vehicleStartPosition);
		float *vehicleStart = AP_F4(vehicleStartPosition.m_Vector);
		{
			float local[4] = { fVar59, fVar4, vehicleStart[2], fVar6 };
			transform(vehicleM, local, exitEnd);
		}
		lineParams.exclude = physicsObject();
		AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], 0.0f);
		AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
		lineParams.lineCheck = 0x20;
		lineParams.length = fVar58;
		probe();
		fVar53 = 1.0f;
		if (checkResult.result == 2) {
			fVar12 = 0.15f;
			exitStart[1] = exitStart[1] + 0.15f;
			exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar53;
			exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar53;
			exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar53;
			fVar59 = exitEnd[0] - exitStart[0];
			fVar50 = exitEnd[1] - exitStart[1];
			fVar56 = exitEnd[2] - exitStart[2];
			fVar68 = (fVar53 - fVar53) - exitStart[3];
			exitEnd[3] = fVar53 - fVar53;
			writeVector(pvExitUp, nrm[0] * fVar53, nrm[1] * fVar53, nrm[2] * fVar53, fVar53 - fVar53);
			AP_SET4(lineParams.point.m_Vector, 0.0f + exitStart[0], 0.0f + exitStart[1], 0.0f + exitStart[2], fVar53 - fVar53);
			lineParams.lineCheck = 0x1fb;
			fVar54 = sqrtf(fVar59 * fVar59 + fVar50 * fVar50 + fVar56 * fVar56 + (fVar53 - fVar53) * (fVar53 - fVar53));
			fVar52 = 1.0f / fVar54;
			lineParams.length = fVar54 + 0.4f;
			AP_SET4(lineParams.direction.m_Vector, 0.0f + fVar59 * fVar52, 0.0f + fVar50 * fVar52, 0.0f + fVar56 * fVar52,
			        fVar53 - fVar53);
			probe();
			fVar53 = 1.0f;
			bool seatEnd = true;      // 'the exit point is outside the vehicle' until shown otherwise
			if (checkResult.result == 2) {
				bool outside = true;
				fVar50 = (pt[0] + dir[0] * checkResult.intercept) * fVar53;
				fVar12 = (pt[1] + dir[1] * checkResult.intercept) * fVar53;
				fVar52 = (pt[2] + dir[2] * checkResult.intercept) * fVar53;
				{
					MAm4 relative;
					relative.invertRotateTranslate(vehicleM);
					fVar58 = fVar53 * fVar53;
					float hit[4] = { fVar50, fVar12, fVar52, fVar58 };
					float local[4];
					transform(relative, hit, local);
					if (1e-05f < fVar55 * 0.5f - (local[0] < 0.0f ? -local[0] : local[0]) &&
					    1e-05f < fVar31 * 0.5f - (local[1] < 0.0f ? -local[1] : local[1]) &&
					    1e-05f < size[2] * 0.5f - (local[2] < 0.0f ? -local[2] : local[2])) {
						outside = false;
					}
				}
				if (outside) {
					if (checkResult.hitObj == nullptr) {
						if (vu0_cos(0.78539824f) <= nrm[0] * (0.0f + fVar51) + nrm[1] * (0.0f + fVar17) + nrm[2] * (0.0f + upZ)) {
							checkResult.result = 0;
						}
					} else {
						checkResult.result = 2;
					}
					writeVector(pvExitEnd, fVar50, fVar12, fVar52, fVar53 * fVar53);
					seatEnd = false;
				}
			} else {
				AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], fVar53 - fVar53);
				lineParams.length = 1.3f;
				lineParams.lineCheck = 0x1fb;
				AP_SET4(lineParams.direction.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
				probe();
				if (checkResult.result == 2) {
					if (checkResult.intercept <= fVar12) {
						checkResult.result = 0;
					}
					if (checkResult.result == 2) {
						float local[4] = { 0.0f, vehicleStart[1], vehicleStart[2], vehicleStart[3] };
						transform(vehicleM, local, exitEnd);
						lineParams.exclude = nullptr;
						AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], fVar53 - fVar53);
						AP_SET4(lineParams.direction.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
						lineParams.lineCheck = 0x1ff;
						lineParams.length = fVar58;
						probe();
						if (checkResult.result == 2) {
							fVar51 = fVar53;
							writeVector(pvExitEnd, (pt[0] + dir[0] * checkResult.intercept) * fVar51,
							            (pt[1] + dir[1] * checkResult.intercept) * fVar51 + fVar12,
							            (pt[2] + dir[2] * checkResult.intercept) * fVar51, fVar51 * fVar51);
						} else {
							if (pvExitEnd != nullptr) {
								MAm4 characterMatrix = character->GetMatrix();
								pvExitEnd->m_Vector = characterMatrix.m_Matrix.col[3];
							}
							checkResult.result = 2;
						}
						writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
						seatEnd = true;
						// fall to the heading computation below
						goto exitHeading;
					}
				}
			}
			if (seatEnd) {
				// the exit point stays where it was
				writeVector(pvExitEnd, exitEnd[0], exitEnd[1], exitEnd[2], fVar53 * fVar53);
			}
		exitHeading:
			if (pvExitHeading != nullptr) {
				fVar51 = fVar53 / sqrtf(fVar59 * fVar59 + 0.0f + fVar56 * fVar56 + fVar68 * fVar68);
				writeVector(pvExitHeading, fVar59 * fVar51, fVar51 * 0.0f, fVar56 * fVar51, fVar68 * fVar51);
			}
			return checkResult.result != 2;
		}
		// the probe below the character found nothing
		fVar51 = exitEnd[0] - exitStart[0];
		fVar17 = exitStart[1] - exitStart[1];
		fVar58 = exitEnd[2] - exitStart[2];
		fVar59 = exitEnd[3] - exitStart[3];
		writeVector(pvExitEnd, exitEnd[0], exitStart[1], exitEnd[2], exitEnd[3]);
		if (pvExitHeading != nullptr) {
			fVar53 = 1.0f / sqrtf(fVar51 * fVar51 + fVar17 * fVar17 + fVar58 * fVar58 + fVar59 * fVar59);
			writeVector(pvExitHeading, fVar51 * fVar53, fVar17 * fVar53, fVar58 * fVar53, fVar59 * fVar53);
		}
		return true;
	}
	// ---- 55 degrees or less off upright ----
	bool tilted = cosAngle < vu0_cos(0.26179942f);     // more than 15 degrees: the character leans out
	exitEnd[0] = fVar59;
	exitEnd[1] = fVar4;
	exitEnd[2] = fVar5;
	exitEnd[3] = fVar6;
	GetSeatedOffset(piVehicle, door, exitStartPosition);
	{
		float local[4] = { exitStart[0], exitStart[1], exitStart[2], exitStart[3] };
		transform(vehicleM, local, exitStart);
		float localEnd[4] = { exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3] };
		transform(vehicleM, localEnd, exitEnd);
	}
	float *exitDirectionLanes = AP_F4(exitDirection.m_Vector);
	for (int i = 0; i < 4; i++) {
		exitDirectionLanes[i] = exitEnd[i] - exitStart[i];
	}
	lineParams.lineCheck = 0xcb;
	AP_SET4(lineParams.point.m_Vector, 0.0f + exitStart[0], 0.0f + exitStart[1], 0.0f + exitStart[2], 1.0f - 1.0f);
	fVar56 = sqrtf(exitDirectionLanes[0] * exitDirectionLanes[0] + exitDirectionLanes[1] * exitDirectionLanes[1] +
	               exitDirectionLanes[2] * exitDirectionLanes[2] + (1.0f - 1.0f) * (1.0f - 1.0f));
	fVar50 = 1.0f / fVar56;
	AP_SET4(lineParams.direction.m_Vector, 0.0f + exitDirectionLanes[0] * fVar50, 0.0f + exitDirectionLanes[1] * fVar50,
	        0.0f + exitDirectionLanes[2] * fVar50, 1.0f - 1.0f);
	lineParams.length = tilted ? fVar56 * 1.1875f : fVar56 * 1.375f;
	probe();
	fVar12 = nrm[3];
	fVar68 = nrm[2];
	fVar56 = nrm[1];
	fVar50 = nrm[0];
	fVar52 = 1.0f;
	if (pvExitUp != nullptr) {
		if (checkResult.result == 2) {
			if (checkResult.hitObj == nullptr) {
				writeVector(pvExitUp, nrm[0] * fVar52, nrm[1] * fVar52, nrm[2] * fVar52, fVar52 - fVar52);
			} else {
				writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
			}
		} else {
			writeVector(pvExitUp, fVar51, fVar17, upZ, upW);
		}
	}
	if (pOrientType != nullptr) {
		*pOrientType = tilted ? eCharacterOrientation_Tilted : eCharacterOrientation_Upright;
	}
	MAv4 exitObjectPosition;
	float *exitObject = AP_F4(exitObjectPosition.m_Vector);
	PHstatus PVar32;
	bool bVar3;
	if (checkResult.result == 2) {
		if (checkResult.hitObj != nullptr) {
			// the probe ran into a physics object
			exitObject[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar52;
			exitObject[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar52;
			exitObject[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar52;
			exitObject[3] = fVar52 * fVar52;
			PHobject *vehicleObject = physicsObject();
			checkResult.result = 0;
			if (checkResult.hitObj != vehicleObject) {
				OBobject *multiBase = phObjectGetMultiBase((OBobject *)checkResult.hitObj);
				checkResult.result = 2;
				if ((PHobject *)multiBase == vehicleObject) {
					checkResult.result = 0;
				}
			}
			if (checkResult.result == 0) {
				if (checkResult.hitObj != vehicleObject) {
					checkResult.hitObj = nullptr;
					PVar32 = 0;
					if (vehicleObject != nullptr) {
						goto afterObjectCheck;
					}
				}
				PVar32 = character->InsideVehicle(vehicleObject, &exitObjectPosition, 0.0f, false) ? 2 : 0;
			} else {
				bool inside = character->InsidePhysicsObject(checkResult.hitObj, exitObjectPosition, true);
				checkResult.result = inside ? 2 : 0;
				if (checkResult.result != 0) {
					goto finish;
				}
				fVar51 = exitEnd[1] - exitObject[1];
				if ((exitEnd[0] - exitObject[0]) * (exitEnd[0] - exitObject[0]) + fVar51 * fVar51 +
				        (exitEnd[2] - exitObject[2]) * (exitEnd[2] - exitObject[2]) < 0.36f) {
					if ((fVar51 < 0.0f ? -fVar51 : fVar51) < 0.6f) {
						checkResult.result = 2;
					} else {
						checkResult.result = 0;
					}
				} else {
					checkResult.result = 0;
				}
				PVar32 = checkResult.result;
			}
		afterObjectCheck:
			checkResult.result = PVar32;
			if (checkResult.result == 0) {
				exitEnd[1] = exitObject[1];
				exitEnd[0] = exitObject[0];
				exitEnd[2] = exitObject[2];
				exitEnd[3] = exitObject[3];
			}
			goto finish;
		}
		// the probe ran into static geometry
		float slope = nrm[0] * (0.0f + fVar51) + nrm[1] * (0.0f + fVar17) + nrm[2] * (0.0f + upZ);
		bVar3 = true;
		if (slope < vu0_cos(0.78539824f)) {
			bVar3 = false;
			if (vu0_cos(0.78539824f) <= terrainUp[0] * fVar51 + terrainUp[1] * fVar17 + terrainUp[2] * upZ +
			                                terrainUp[3] * upW) {
				bVar3 = true;
			}
		}
		if (bVar3) {
			float hitX = (pt[0] + dir[0] * checkResult.intercept) * fVar52;
			float hitY = (pt[1] + dir[1] * checkResult.intercept) * fVar52;
			float hitZ = (pt[2] + dir[2] * checkResult.intercept) * fVar52;
			float localY = AP_F4(vehicleInvM.m_Matrix.col[0])[1] * hitX + AP_F4(vehicleInvM.m_Matrix.col[1])[1] * hitY +
			               AP_F4(vehicleInvM.m_Matrix.col[2])[1] * hitZ + AP_F4(vehicleInvM.m_Matrix.col[3])[1] * fVar52 * fVar52;
			float localZ = AP_F4(vehicleInvM.m_Matrix.col[0])[2] * hitX + AP_F4(vehicleInvM.m_Matrix.col[1])[2] * hitY +
			               AP_F4(vehicleInvM.m_Matrix.col[2])[2] * hitZ + AP_F4(vehicleInvM.m_Matrix.col[3])[2] * fVar52 * fVar52;
			if (tilted) {
				exitEnd[1] = hitY;
				exitEnd[0] = hitX;
				exitEnd[2] = hitZ;
				exitEnd[3] = fVar52 * fVar52;
				checkResult.result = nrm[1] <= vu0_cos(0.78539824f) ? 2 : 0;
			} else {
				float side[4] = { 0.0f + fVar51, 0.0f + fVar17, 0.0f + upZ, 1.0f };
				bVar3 = false;
				if (nrm[0] * side[0] + nrm[1] * side[1] + nrm[2] * side[2] < vu0_cos(0.017453294f) &&
				    vu0_cos(0.78539824f) <= nrm[0] * side[0] + nrm[1] * side[1] + nrm[2] * side[2]) {
					bVar3 = true;
				}
				if (bVar3) {
					float zeroW = fVar52 - fVar52;
					fVar17 = AP_F4(vehicleInvM.m_Matrix.col[0])[0] * fVar51 + AP_F4(vehicleInvM.m_Matrix.col[1])[0] * 1.3f +
					         AP_F4(vehicleInvM.m_Matrix.col[2])[0] * upZ + AP_F4(vehicleInvM.m_Matrix.col[3])[0] * zeroW;
					fVar59 = AP_F4(vehicleInvM.m_Matrix.col[0])[1] * fVar51 + AP_F4(vehicleInvM.m_Matrix.col[1])[1] * 1.3f +
					         AP_F4(vehicleInvM.m_Matrix.col[2])[1] * upZ + AP_F4(vehicleInvM.m_Matrix.col[3])[1] * zeroW;
					fVar51 = AP_F4(vehicleInvM.m_Matrix.col[0])[2] * fVar51 + AP_F4(vehicleInvM.m_Matrix.col[1])[2] * 1.3f +
					         AP_F4(vehicleInvM.m_Matrix.col[2])[2] * upZ + AP_F4(vehicleInvM.m_Matrix.col[3])[2] * zeroW;
					fVar63 = fVar59 * 0.0f - fVar51 * 1.0f;
					fVar65 = fVar51 * 0.0f - fVar17 * 0.0f;
					fVar66 = fVar17 * 1.0f - fVar59 * 0.0f;
					if (door == 0 || door == 2) {
						bVar3 = fVar63 * 0.0f + fVar65 * 0.0f + fVar66 * 1.0f + (fVar52 - fVar52) * 0.0f < 0.0f;
					} else {
						bVar3 = 0.0f < fVar63 * 0.0f + fVar65 * 0.0f + fVar66 * 1.0f + (fVar52 - fVar52) * 0.0f;
					}
					float offsetX = fVar55 * 0.5f + 0.4f + g_fInCarExitVehicleCollisionRadiusEpsilon;
					if (!(door == 0 || door == 2)) {
						offsetX = -offsetX;
					}
					if (bVar3) {
						offsetX = offsetX - fVar17;
						localY = (localY + fVar59) - fVar59;
						localZ = (localZ + fVar51) - fVar51;
					}
					float sideLocal[4] = { offsetX, localY, localZ, fVar52 * fVar52 };
					transform(vehicleM, sideLocal, exitEnd);
					lineParams.length = 2.6f;
					AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], fVar52 - fVar52);
					if (0.0f < (0.0f + (hitX - exitEnd[0])) * nrm[0] + (0.0f + (hitY - exitEnd[1])) * nrm[1] +
					               (0.0f + (hitZ - exitEnd[2])) * nrm[2]) {
						dir[1] = -1.0f;
					} else {
						dir[1] = 1.0f;
					}
					dir[0] = 0.0f;
					dir[2] = 0.0f;
					dir[3] = 0.0f;
					lineParams.lineCheck = 0xcb;
					probe();
					fVar51 = 1.0f;
					if (checkResult.result == 2) {
						if ((1.0f - (nrm[0] * fVar50 + nrm[1] * fVar56 + nrm[2] * fVar68) < 0.0f
						         ? -(1.0f - (nrm[0] * fVar50 + nrm[1] * fVar56 + nrm[2] * fVar68))
						         : 1.0f - (nrm[0] * fVar50 + nrm[1] * fVar56 + nrm[2] * fVar68)) < 2e-05f) {
							checkResult.result = 0;
							exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar51;
							exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar51;
							exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar51;
							exitEnd[3] = fVar51 * fVar51;
						}
					} else {
						checkResult.result = 0;
						exitEnd[1] = hitY;
						exitEnd[0] = hitX;
						exitEnd[2] = hitZ;
						exitEnd[3] = fVar51 * fVar51;
					}
				} else {
					exitEnd[2] = fVar5;
					exitEnd[0] = fVar59;
					exitEnd[1] = fVar4;
					exitEnd[3] = fVar6;
					GetSeatedOffset(piVehicle, door, exitStartPosition);
					{
						float local[4] = { exitStart[0], exitStart[1], exitStart[2], exitStart[3] };
						transform(vehicleM, local, exitStart);
						float localEnd[4] = { exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3] };
						transform(vehicleM, localEnd, exitEnd);
					}
					for (int i = 0; i < 4; i++) {
						exitDirectionLanes[i] = exitEnd[i] - exitStart[i];
					}
					lineParams.lineCheck = 0xcb;
					AP_SET4(lineParams.point.m_Vector, 0.0f + exitStart[0], 0.0f + exitStart[1], 0.0f + exitStart[2], 1.0f - 1.0f);
					fVar59 = sqrtf(exitDirectionLanes[0] * exitDirectionLanes[0] + exitDirectionLanes[1] * exitDirectionLanes[1] +
					               exitDirectionLanes[2] * exitDirectionLanes[2] + (1.0f - 1.0f) * (1.0f - 1.0f));
					fVar51 = 1.0f / fVar59;
					lineParams.length = fVar59 * 1.375f;
					AP_SET4(lineParams.direction.m_Vector, 0.0f + exitDirectionLanes[0] * fVar51,
					        0.0f + exitDirectionLanes[1] * fVar51, 0.0f + exitDirectionLanes[2] * fVar51, 1.0f - 1.0f);
					probe();
					fVar53 = nrm[3];
					fVar58 = nrm[2];
					fVar17 = nrm[1];
					fVar51 = nrm[0];
					if (checkResult.result == 2) {
						fVar12 = 1.0f;
						fVar50 = (pt[0] + dir[0] * checkResult.intercept) * fVar12;
						fVar56 = (pt[1] + dir[1] * checkResult.intercept) * fVar12;
						fVar68 = (pt[2] + dir[2] * checkResult.intercept) * fVar12;
						if (checkResult.intercept < fVar59) {
							AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2],
							        fVar12 - fVar12);
							lineParams.length = 2.6f;
							if (0.0f < (0.0f + (fVar50 - exitEnd[0])) * nrm[0] + (0.0f + (fVar56 - exitEnd[1])) * nrm[1] +
							               (0.0f + (fVar68 - exitEnd[2])) * nrm[2]) {
								AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
							} else {
								AP_SET4(lineParams.direction.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
							}
							lineParams.lineCheck = 0xcb;
							probe();
							if (checkResult.result != 2) {
								goto wallClear;
							}
							{
								float flat = 1.0f - (nrm[0] * fVar51 + nrm[1] * fVar17 + nrm[2] * fVar58);
								if ((flat < 0.0f ? -flat : flat) < 2e-05f) {
									checkResult.result = 0;
									fVar51 = 1.0f;
									exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar51;
									exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar51;
									exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar51;
									exitEnd[3] = fVar51 * fVar51;
								}
							}
						} else {
						wallClear:
							checkResult.result = 0;
							exitEnd[1] = fVar56;
							exitEnd[0] = fVar50;
							exitEnd[2] = fVar68;
							exitEnd[3] = 1.0f * 1.0f;
						}
						if (checkResult.result == 0 && checkResult.hitObj == nullptr) {
							if (checkResult.hitStatic == nullptr) {
								if (nrm[1] <= vu0_cos(0.78539824f)) {
									writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
									checkResult.result = 2;
									goto afterFloorTest;
								}
							} else {
								if (nrm[1] <= vu0_cos(0.78539824f)) {
									writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
									checkResult.result = 2;
									goto afterFloorTest;
								}
							}
							if (pvExitUp != nullptr) {
								fVar59 = 1.0f;
								fVar51 = nrm[0] * fVar59;
								fVar17 = nrm[1] * fVar59;
								fVar58 = nrm[2] * fVar59;
								fVar53 = fVar59 - fVar59;
								fVar59 = fVar59 / sqrtf(fVar51 * fVar51 + fVar17 * fVar17 + fVar58 * fVar58 + fVar53 * fVar53);
								writeVector(pvExitUp, fVar51 * fVar59, fVar17 * fVar59, fVar58 * fVar59, fVar53 * fVar59);
							}
						} else if (pvExitUp != nullptr) {
							writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
						}
					}
				}
			}
		afterFloorTest:
		if (checkResult.result == 0) {
			if (s_fVehicleEntryCheckUseExpensiveCylinderCollision == true) {
				// a cylinder at the exit point against everything, up to four contacts
				PHWorlCollisionResult cylinderCollisionResult[4];
				PHCylinderCollisionParams cylinderParams;
				PHCylinderCollisionResult cylinderResult;
				memset(cylinderCollisionResult, 0, sizeof(cylinderCollisionResult));
				memset(&cylinderParams, 0, sizeof(cylinderParams));
				memset(&cylinderResult, 0, sizeof(cylinderResult));
				cylinderParams.m_objects_types = ePHOTAll;
				AP_SET4(cylinderParams.m_position.m_Vector, 0.0f + exitEnd[0], exitEnd[1] + 1.05f, 0.0f + exitEnd[2], 1.0f - 1.0f);
				cylinderParams.m_height = 0.65f;
				cylinderParams.m_radius = 0.4f;
				cylinderParams.m_collision = cylinderCollisionResult;
				cylinderParams.m_max_collisions = 4;
				BPStaticOverlaps *overlaps = character->GetBPStaticOverlaps();
				phCylinderCollisionWithWorld(g_physics_engine, &cylinderParams, &cylinderResult, overlaps, nullptr);
				if (cylinderResult.m_result == 2) {
					bool contact = false;
					PHobject *vehicleObject = physicsObject();
					for (uint i = 0; i < cylinderResult.m_num_collisions && !contact; i++) {
						PHWorlCollisionResult &collision = cylinderResult.m_collision[i];
						float normalY = AP_F4(collision.normal.m_Vector)[1];
						if (collision.collisionObject != nullptr) {
							bool ownVehicle = collision.collisionObject == vehicleObject;
							if (!ownVehicle) {
								OBobject *multiBase = phObjectGetMultiBase((OBobject *)collision.collisionObject);
								ownVehicle = (PHobject *)multiBase == vehicleObject;
							}
							if (!ownVehicle) {
								contact = true;
								if (!character->InsidePhysicsObject(collision.collisionObject, exitEndPosition, true)) {
									contact = normalY <= vu0_cos(0.78539824f);
								}
								// a contact found here ends the search for this entry
								goto nextContact;
							}
							if (character->InsideVehicle(vehicleObject, &exitEndPosition, 0.2f, true)) {
								contact = true;
							}
						}
					nextContact:
						if (!contact) {
							if (collision.collisionStatic == nullptr) {
								if (collision.collisionObject != nullptr) {
									continue;
								}
							}
							if (normalY <= vu0_cos(0.78539824f)) {
								contact = true;
							}
						}
					}
					checkResult.result = contact ? 2 : 0;
				}
			} else {
				PHWorlCollisionResult cylinderResult;
				memset(&cylinderResult, 0, sizeof(cylinderResult));
				MAv3 cylinderPosition;
				AP_SET4(cylinderPosition.m_Vector, 0.0f + exitEnd[0], exitEnd[1] + 1.05f, 0.0f + exitEnd[2], 1.0f - 1.0f);
				BPStaticOverlaps *overlaps = character->GetBPStaticOverlaps();
				int contacts = phCylinderCollisionWithWorld(g_physics_engine, &cylinderPosition, 0.65f, 0.4f, &cylinderResult,
				                                            eCheapCollision, ePHOTAll, overlaps, nullptr);
				float cylinderNormalY = AP_F4(cylinderResult.normal.m_Vector)[1];
				if (contacts != 0) {
					if (cylinderResult.collisionObject == nullptr) {
						checkResult.result = cylinderNormalY < vu0_cos(0.78539824f) ? 2 : 0;
					} else {
						PHobject *vehicleObject = physicsObject();
						int state = 0;
						if (cylinderResult.collisionObject != vehicleObject) {
							OBobject *multiBase = phObjectGetMultiBase((OBobject *)cylinderResult.collisionObject);
							state = (PHobject *)multiBase == vehicleObject ? 0 : 2;
						}
						checkResult.result = state;
						bool inside;
						if (checkResult.result == 0) {
							inside = character->InsideVehicle(vehicleObject, &exitEndPosition, 0.2f, true);
						} else {
							inside = character->InsidePhysicsObject(cylinderResult.collisionObject, exitEndPosition, true);
						}
						checkResult.result = inside ? 2 : 0;
					}
					if (checkResult.result == 2) {
						if (cylinderResult.collisionStatic == nullptr && cylinderResult.collisionObject != nullptr) {
							goto cylinderDone;
						}
						checkResult.result = cylinderNormalY < vu0_cos(0.78539824f) ? 2 : 0;
					}
				}
			}
		cylinderDone:
			// (the PS2 code re-tests 'blocked below the seat' here, with no effect)
			;
		}
	}
	} else {
		// the probe along the exit direction found nothing
		auto steerInOrOut = [&]() {};
		(void)steerInOrOut;
		if (tilted) {
			lineParams.exclude = physicsObject();
			AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], 0.0f);
			lineParams.length = fVar57 * 0.5f + 0.3f;
			AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
			lineParams.lineCheck = 0x20;
			probe();
			if (checkResult.result == 2) {
				fVar59 = 1.0f;
				if (checkResult.hitObj == nullptr) {
					writeVector(pvExitUp, nrm[0] * fVar59, nrm[1] * fVar59, nrm[2] * fVar59, fVar59 - fVar59);
					if (vu0_cos(0.78539824f) <= nrm[0] * (0.0f + fVar51) + nrm[1] * (0.0f + fVar17) + nrm[2] * (0.0f + upZ)) {
						fVar51 = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
						fVar17 = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
						fVar50 = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
						CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle->GetSpecification();
						int driveType = (int)((CVehicleSpecification *)spec.m_pPointer)->GetDriveType();
						bool allowed = true;
						if (driveType == 4) {
							if (fVar58 * fVar58 + fVar53 * fVar53 + targetZ * targetZ +
							        targetW * targetW < 1e-05f) {
								allowed = exitEnd[1] - 0.97499996f <= fVar17 + 0.15f;
							}
						} else {
							allowed = fVar17 + 0.15f < exitStart[1] - 0.325f;
						}
						if (!allowed) {
							goto finish;
						}
						checkResult.result = 0;
						exitEnd[1] = fVar17;
						exitEnd[0] = fVar51;
						exitEnd[2] = fVar50;
						exitEnd[3] = fVar59 * fVar59;
					}
				} else {
					exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
					exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
					exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
					exitEnd[3] = fVar59 * fVar59;
					writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
				}
			} else {
				exitEnd[1] = exitStart[1];
				lineParams.exclude = physicsObject();
				AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], 1.0f - 1.0f);
				lineParams.length = 1.5999999f;
				AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
				lineParams.lineCheck = 0x20;
				probe();
				if (checkResult.result == 2) {
					fVar59 = 1.0f;
					if (checkResult.hitObj == nullptr) {
						writeVector(pvExitUp, nrm[0] * fVar59, nrm[1] * fVar59, nrm[2] * fVar59, fVar59 - fVar59);
						if (vu0_cos(0.78539824f) <= nrm[0] * (0.0f + fVar51) + nrm[1] * (0.0f + fVar17) + nrm[2] * (0.0f + upZ)) {
							fVar51 = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
							if (1e-05f <= fVar58 * fVar58 + fVar53 * fVar53 + targetZ * targetZ +
							                  targetW * targetW ||
							    exitEnd[1] - 0.97499996f <= fVar51 + 0.15f) {
								exitEnd[1] = fVar51;
								exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
								exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
								exitEnd[3] = fVar59 * fVar59;
								checkResult.result = 0;
							}
						}
					} else {
						exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
						exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
						exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
						exitEnd[3] = fVar59 * fVar59;
						writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
					}
				}
				writeVector(pvExitEnd, exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3]);
				writeVector(pvExitHeading, exitDirectionLanes[0], exitDirectionLanes[1], exitDirectionLanes[2], exitDirectionLanes[3]);
			}
		} else {
			lineParams.exclude = physicsObject();
			AP_SET4(lineParams.point.m_Vector, 0.0f + exitEnd[0], 0.0f + exitEnd[1], 0.0f + exitEnd[2], 1.0f - 1.0f);
			lineParams.length = fVar57 * 0.5f + 1.3f + 0.3f;
			lineParams.lineCheck = 0x20;
			AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
			probe();
			fVar59 = 1.0f;
			if (checkResult.result == 2) {
				if (checkResult.hitObj == nullptr) {
					writeVector(pvExitUp, nrm[0] * fVar59, nrm[1] * fVar59, nrm[2] * fVar59, fVar59 - fVar59);
					if (vu0_cos(0.78539824f) <= nrm[0] * (0.0f + fVar51) + nrm[1] * (0.0f + fVar17) + nrm[2] * (0.0f + upZ)) {
						fVar51 = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
						if (1e-05f <= fVar58 * fVar58 + fVar53 * fVar53 + targetZ * targetZ +
						                  targetW * targetW ||
						    exitEnd[1] - 0.97499996f <= fVar51 + 0.15f) {
							exitEnd[1] = fVar51;
							exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
							exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
							exitEnd[3] = fVar59 * fVar59;
							checkResult.result = 0;
						}
					}
				} else {
					exitEnd[1] = (pt[1] + dir[1] * checkResult.intercept) * fVar59;
					exitEnd[0] = (pt[0] + dir[0] * checkResult.intercept) * fVar59;
					exitEnd[2] = (pt[2] + dir[2] * checkResult.intercept) * fVar59;
					exitEnd[3] = fVar59 * fVar59;
					writeVector(pvExitUp, terrainUp[0], terrainUp[1], terrainUp[2], terrainUp[3]);
				}
			} else {
				checkResult.result = 2;
			}
			if (checkResult.result == 0) {
				PHWorlCollisionResult cylinderResult;
				memset(&cylinderResult, 0, sizeof(cylinderResult));
				MAv3 cylinderPosition;
				AP_SET4(cylinderPosition.m_Vector, 0.0f + exitEnd[0], exitEnd[1] + 1.05f, 0.0f + exitEnd[2], fVar59 - fVar59);
				BPStaticOverlaps *overlaps = character->GetBPStaticOverlaps();
				int contacts = phCylinderCollisionWithWorld(g_physics_engine, &cylinderPosition, 0.65f, 0.4f, &cylinderResult,
				                                            eCheapCollision, ePHOTAll, overlaps, nullptr);
				float cylinderNormalY = AP_F4(cylinderResult.normal.m_Vector)[1];
				if (contacts != 0) {
					if (cylinderResult.collisionObject == nullptr) {
						checkResult.result = cylinderNormalY < vu0_cos(0.78539824f) ? 2 : 0;
					} else {
						PHobject *vehicleObject = physicsObject();
						int state = 0;
						if (cylinderResult.collisionObject != vehicleObject) {
							OBobject *multiBase = phObjectGetMultiBase((OBobject *)cylinderResult.collisionObject);
							state = (PHobject *)multiBase == vehicleObject ? 0 : 2;
						}
						checkResult.result = state;
						bool inside;
						if (checkResult.result == 0) {
							inside = character->InsideVehicle(vehicleObject, &exitEndPosition, 0.0f, false);
						} else {
							inside = character->InsidePhysicsObject(cylinderResult.collisionObject, exitEndPosition, true);
						}
						checkResult.result = inside ? 2 : 0;
					}
					if (checkResult.result == 2) {
						if (cylinderResult.collisionStatic == nullptr && cylinderResult.collisionObject != nullptr) {
							goto finish;
						}
						checkResult.result = cylinderNormalY < vu0_cos(0.78539824f) ? 2 : 0;
					}
				}
			}
		}
	}
finish:
	writeVector(pvExitEnd, exitEnd[0], exitEnd[1], exitEnd[2], exitEnd[3]);
	writeVector(pvExitHeading, exitDirectionLanes[0], exitDirectionLanes[1], exitDirectionLanes[2], exitDirectionLanes[3]);
	return checkResult.result != 2;
}

// 0x241bc0 InCarStateMachine::ExitVehicleGetDoor
EVehicleDoor InCarStateMachine::ExitVehicleGetDoor(struct MAv4 &vExitUp, struct MAv4 &vExitHeading, struct MAv4 &vExitEnd, eCharacterOrientation &orientType, struct MAv4 &vVehicleUp) {
	MAv4 vExitSeat;
	MAv4 vExitTarget;
	AP_SET4(vExitSeat.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(vExitTarget.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	MAv4 vUp;
	AP_SET4(vUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	IVehicle *vehicle = (this->m_data->m_vehicle).m_pPointer;
	CAutoPtr_const_IVehicle_int_ constVehicle;
	constVehicle.m_pPointer = vehicle;
	CAutoPtr_CCharacter_int_ characterPtr;
	characterPtr.m_pPointer = this->m_character;

	EVehicleDoor door = this->m_data->m_door;
	ePartSubType doorPart = DoorToDoorPart(door);
	eAnimType exitAnim = (eAnimType)-2;
	if (this->m_data->m_requestedEnterExitReason == eChangeVehicle_ForcedExit) {
		exitAnim = this->m_character->IsDead() ? (eAnimType)0x98 : (eAnimType)0x9a;
	} else {
		MAreal speed = vehicle->GetSpeed();
		if (_13CharacterData_s_fMinExitVehicleToBailSpeed <= (speed < 0.0f ? -speed : speed)) {
			exitAnim = (eAnimType)0x9f;
		}
	}

	// the door counts as blocked while the vehicle is upright and the door can't open 0.8 / 0.65 of the way
	auto isDoorBlocked = [&](ePartSubType part) {
		MAm4 matrix = (this->m_data->m_vehicle).m_pPointer->GetMatrix();
		if (0.0f < AP_F4(matrix.m_Matrix.col[1])[1]) {
			IVehicle *v = (this->m_data->m_vehicle).m_pPointer;
			if (v->IsDoorBlocked(part, 0.8f)) {
				return true;
			}
			if (v->IsDoorBlocked(part, 0.65f)) {
				return true;
			}
		}
		return false;
	};
	// where the character would end up leaving by 'exitDoor', then ExitVehicleCheck
	auto exitIsBlocked = [&](EVehicleDoor exitDoor) {
		if (exitAnim == (eAnimType)-2) {
			AP_SET4(vExitTarget.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		} else {
			MAv4 root = CharacterData::GetAnimationRootTranslation(this->m_data, exitAnim, exitDoor);
			CAutoPtr_const_IVehicle_int_ seatVehicle;
			seatVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
			GetSeatedOffset(seatVehicle, exitDoor, vExitSeat);
			float s[4];
			for (int i = 0; i < 3; i++) {
				s[i] = AP_F4(root.m_Vector)[i] + AP_F4(vExitSeat.m_Vector)[i];
			}
			s[3] = 1.0f;
			MAm4 matrix = (this->m_data->m_vehicle).m_pPointer->GetMatrix();
			for (int i = 0; i < 4; i++) {
				float acc = AP_F4(matrix.m_Matrix.col[0])[i] * s[0];
				acc += AP_F4(matrix.m_Matrix.col[1])[i] * s[1];
				acc += AP_F4(matrix.m_Matrix.col[2])[i] * s[2];
				acc += AP_F4(matrix.m_Matrix.col[3])[i] * s[3];
				AP_F4(vExitTarget.m_Vector)[i] = acc;
			}
		}
		constVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
		bool blocked = !ExitVehicleCheck(constVehicle, characterPtr, exitDoor, vUp, vExitTarget, &vExitUp,
		                                 &vExitHeading, &vExitEnd, &orientType, &vVehicleUp);
		return blocked;
	};

	bool blocked = isDoorBlocked(doorPart);
	if (!blocked) {
		blocked = exitIsBlocked(door);
		if (this->m_data->m_requestedEnterExitReason != eChangeVehicle_ForcedExit && !blocked) {
			CAutoPtr_ICharacter_int_ other = this->m_character->GetCharacterByCollision(vExitEnd, 1e-05f);
			blocked = other.m_pPointer != nullptr;
		}
		if (!blocked) {
			return door;
		}
	}

	// the first choice is no good: try the door on the other side
	switch (door) {
	case EVehicleDoor_FrontLeft: door = EVehicleDoor_FrontRight; break;
	case EVehicleDoor_FrontRight: door = EVehicleDoor_None; break;
	case EVehicleDoor_MiddleLeft: door = EVehicleDoor_MiddleRight; break;
	case EVehicleDoor_MiddleRight: door = EVehicleDoor_MiddleLeft; break;
	case EVehicleDoor_SideBackLeft: door = EVehicleDoor_SideBackRight; break;
	case EVehicleDoor_SideBackRight: door = EVehicleDoor_SideBackLeft; break;
	case EVehicleDoor_BackLeft: door = EVehicleDoor_BackRight; break;
	case EVehicleDoor_BackRight: door = EVehicleDoor_BackLeft; break;
	default: door = EVehicleDoor_Undef; break;
	}
	if (door > EVehicleDoor_None) {
		doorPart = DoorToDoorPart(door);
		if (isDoorBlocked(doorPart)) {
			door = EVehicleDoor_None;
		}
		if (door > EVehicleDoor_None) {
			blocked = exitIsBlocked(door);
			if (this->m_data->m_requestedEnterExitReason != eChangeVehicle_ForcedExit && !blocked) {
				CAutoPtr_ICharacter_int_ other = this->m_character->GetCharacterByCollision(vExitEnd, 1e-05f);
				blocked = other.m_pPointer != nullptr;
			}
			if (blocked) {
				door = EVehicleDoor_None;
			}
		}
	}
	return door;
}

// 0x242128 InCarStateMachine::SeatVacant
bool InCarStateMachine::SeatVacant(EVehicleDoor door) {
	bool vacant;
	if (door == EVehicleDoor_FrontLeft) {
		IVehicle *vehicle = (this->m_data->m_vehicle).m_pPointer;
		CAutoPtr_ICharacter_int_ driver = vehicle->GetDriver();
		vacant = driver.m_pPointer == nullptr;
	} else {
		vacant = true;
		CAutoPtr_ICharacter_int_ passengers[6];
		for (int i = 0; i < 6; i++) {
			passengers[i].m_pPointer = nullptr;
		}
		IVehicle *vehicle = (this->m_data->m_vehicle).m_pPointer;
		uint count = vehicle->GetPassengers(passengers, 6);
		for (uint i = 0; i < count; i++) {
			vacant = door != passengers[i].m_pPointer->GetVehicleDoor();
			if (!vacant) {
				break;
			}
		}
		if (vacant) {
			CAutoPtr_ICharacter_int_ occupant =
				((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->FindEnterExitCharacterInVehicle(this->m_data->m_vehicle, door);
			if (occupant.m_pPointer != nullptr) {
				vacant = false;
			}
		}
	}
	return vacant;
}

// 0x242268 InCarStateMachine::ExitVehicleDoorGetUpRelative
bool InCarStateMachine::ExitVehicleDoorGetUpRelative(struct CAutoPtr_const_IVehicle_int_ piVehicle, EVehicleDoor door, struct MAv4 &vVehicleUp) {
	MAv4 vUp;
	AP_SET4(vUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	if (piVehicle.m_pPointer == nullptr || door < EVehicleDoor_FrontLeft) {
		AP_SET4(vVehicleUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		return false;
	}
	MAm4 vehicleM = piVehicle.m_pPointer->GetMatrix();
	MAv3 vehicleSize = piVehicle.m_pPointer->GetVehicleSize();
	MAv4 doorPosition = getDoorAnimStartWorldSpacePosition(piVehicle, door, &vehicleM, true);
	CAutoPtr_IHandling_int_ handling = ((IVehicle *)piVehicle.m_pPointer)->GetHandling();

	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	memset(&lineParams, 0, sizeof(lineParams));
	memset(&checkResult, 0, sizeof(checkResult));
	lineParams.exclude = ((IHandlingInternal *)handling.m_pPointer)->GetPhysicsObject();
	lineParams.length = AP_F4(vehicleSize.m_Vector)[1] + 0.3f;
	// vadd vf0+ (asm 0x242394; y += 0.15 happens before it)
	AP_SET4(lineParams.point.m_Vector, vu0_add(0.0f, AP_F4(doorPosition.m_Vector)[0]),
	        vu0_add(0.0f, AP_F4(doorPosition.m_Vector)[1] + 0.15f), vu0_add(0.0f, AP_F4(doorPosition.m_Vector)[2]), 0.0f);
	lineParams.lineCheck = 0xcf;
	AP_F4(lineParams.direction.m_Vector)[0] = 0.0f;
	AP_F4(lineParams.direction.m_Vector)[1] = -1.0f;
	AP_F4(lineParams.direction.m_Vector)[2] = 0.0f;
	phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);

	if (checkResult.result != 2) {
		AP_SET4(vVehicleUp.m_Vector, AP_F4(vUp.m_Vector)[0], AP_F4(vUp.m_Vector)[1], AP_F4(vUp.m_Vector)[2], AP_F4(vUp.m_Vector)[3]);
		return false;
	}
	if (checkResult.hitStatic != nullptr) {
		MAm4 staticM;
		if ((int)checkResult.hitStatic->m_position_x < 0) {
			staticM = checkResult.hitStatic->GetRotationOnlyTransform();
		} else {
			float *transform = phInstanceTransform(checkResult.hitStatic);
			memcpy(&staticM, transform, sizeof(staticM));
		}
		MAm3 staticRot = MAm3::construct(staticM);
		for (int i = 0; i < 3; i++) {   // vadd vf0+ on the columns (asm 0x242460, 0x242468, 0x24248c)
			AP_F4(vVehicleUp.m_Vector)[i] = staticRot.m_Matrix.f[1][0] * vu0_add(0.0f, AP_F4(vehicleM.m_Matrix.col[i])[0]) +
			                                 staticRot.m_Matrix.f[1][1] * vu0_add(0.0f, AP_F4(vehicleM.m_Matrix.col[i])[1]) +
			                                 staticRot.m_Matrix.f[1][2] * vu0_add(0.0f, AP_F4(vehicleM.m_Matrix.col[i])[2]);
		}
		AP_F4(vVehicleUp.m_Vector)[3] = AP_F4(vUp.m_Vector)[3];
		return true;
	}
	for (int i = 0; i < 3; i++) {   // vadd vf0+ on the columns (asm 0x2424fc, 0x242508, 0x242554)
		AP_F4(vUp.m_Vector)[i] = AP_F4(checkResult.normal.m_Vector)[0] * vu0_add(0.0f, AP_F4(vehicleM.m_Matrix.col[i])[0]) +
		                         AP_F4(checkResult.normal.m_Vector)[1] * vu0_add(0.0f, AP_F4(vehicleM.m_Matrix.col[i])[1]) +
		                         AP_F4(checkResult.normal.m_Vector)[2] * vu0_add(0.0f, AP_F4(vehicleM.m_Matrix.col[i])[2]);
	}
	AP_SET4(vVehicleUp.m_Vector, AP_F4(vUp.m_Vector)[0], AP_F4(vUp.m_Vector)[1], AP_F4(vUp.m_Vector)[2], AP_F4(vUp.m_Vector)[3]);
	return true;
}

// 0x2425c0 InCarStateMachine::ExitVehicleDoorGetFloor
bool InCarStateMachine::ExitVehicleDoorGetFloor(struct CAutoPtr_const_IVehicle_int_ piVehicle, EVehicleDoor door, MAv4ref vUp, MAv4ref vVehicleUp, MAreal fExitRelativeHeading, struct MAv4 *pvExitUp, struct MAv4 *pvExitHeading, struct MAv4 *pvExitEnd) {
	if (piVehicle.m_pPointer == nullptr || door < EVehicleDoor_FrontLeft) {
		return false;
	}
	MAm4 vehicleM = piVehicle.m_pPointer->GetMatrix();
	MAv3 vehicleSize = piVehicle.m_pPointer->GetVehicleSize();
	float *size = AP_F4(vehicleSize.m_Vector);
	float exitReach = (size[1] > size[0] ? size[1] : size[0]) * 1.732051f;

	// the exit frame: the heading offset, turned to the vehicle's side and made upright
	MAm4 exitM;
	AP_SET4(exitM.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(exitM.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(exitM.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(exitM.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	if (1e-05f < (fExitRelativeHeading < 0.0f ? -fExitRelativeHeading : fExitRelativeHeading)) {
		exitM.setYRotation(fExitRelativeHeading);
		const float *v = AP_F4(vehicleM.m_Matrix.col[2]);
		float row[4];
		for (int i = 0; i < 4; i++) {
			row[i] = AP_F4(exitM.m_Matrix.col[0])[i] * v[0];
			row[i] += AP_F4(exitM.m_Matrix.col[1])[i] * v[1];
			row[i] += AP_F4(exitM.m_Matrix.col[2])[i] * v[2];
			row[i] += AP_F4(exitM.m_Matrix.col[3])[i] * v[3];
		}
		AP_SET4(exitM.m_Matrix.col[2], row[0], row[1], row[2], row[3]);
	} else {
		exitM.m_Matrix.col[2] = vehicleM.m_Matrix.col[2];
	}
	MAm4 upright = this->m_character->GetMatrixByUpWithHeading(exitM, vVehicleUp);
	exitM.m_Matrix.col[0] = upright.m_Matrix.col[0];
	exitM.m_Matrix.col[1] = upright.m_Matrix.col[1];
	exitM.m_Matrix.col[2] = upright.m_Matrix.col[2];
	exitM.m_Matrix.col[3] = vehicleM.m_Matrix.col[3];

	float halfReach = exitReach * 0.5f;
	MAv4 exitStartPosition;
	CAutoPtr_const_IVehicleSpecification_int_ spec = piVehicle.m_pPointer->GetSpecification();
	GetSeatedOffset(spec, exitM, door, exitStartPosition);
	MAv4 exitDoorPosition = getDoorAnimStartWorldSpacePosition(piVehicle, door, &exitM, true);
	AP_F4(exitDoorPosition.m_Vector)[1] = AP_F4(exitStartPosition.m_Vector)[1];

	// first line: straight down from the door position
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	memset(&lineParams, 0, sizeof(lineParams));
	memset(&checkResult, 0, sizeof(checkResult));
	lineParams.exclude = ((IHandlingInternal *)piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	// vadd vf0+ (asm 0x242874)
	AP_SET4(lineParams.point.m_Vector, vu0_add(0.0f, AP_F4(exitDoorPosition.m_Vector)[0]),
	        vu0_add(0.0f, AP_F4(exitDoorPosition.m_Vector)[1]), vu0_add(0.0f, AP_F4(exitDoorPosition.m_Vector)[2]), 0.0f);
	AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
	lineParams.length = halfReach + 1.3f + 0.3f;
	lineParams.lineCheck = 0x20;
	phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);
	if (checkResult.result != 2) {
		return checkResult.result != 2;
	}
	if (pvExitUp != nullptr) {
		float *normal = AP_F4(checkResult.normal.m_Vector);
		AP_SET4(pvExitUp->m_Vector, normal[0], normal[1], normal[2], 0.0f);
	}
	// where the line hit the floor
	float *point = AP_F4(lineParams.point.m_Vector);
	float *direction = AP_F4(lineParams.direction.m_Vector);
	float floorHit[4];
	for (int i = 0; i < 3; i++) {
		floorHit[i] = point[i] + direction[i] * checkResult.intercept;
	}
	floorHit[3] = 1.0f;
	float toFloor[4];
	for (int i = 0; i < 4; i++) {
		toFloor[i] = floorHit[i] - AP_F4(exitStartPosition.m_Vector)[i];
	}
	float toFloorLength = sqrtf(toFloor[0] * toFloor[0] + toFloor[1] * toFloor[1] + toFloor[2] * toFloor[2]);

	// second line: from the seat to the floor point, to see whether something is in the way
	lineParams.exclude = ((IHandlingInternal *)piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	float inverseToFloor = 1.0f / toFloorLength;
	// vadd vf0+ (asm 0x2429d4 point, 0x2429e4 direction)
	AP_SET4(lineParams.point.m_Vector, vu0_add(0.0f, AP_F4(exitStartPosition.m_Vector)[0]),
	        vu0_add(0.0f, AP_F4(exitStartPosition.m_Vector)[1]), vu0_add(0.0f, AP_F4(exitStartPosition.m_Vector)[2]), 0.0f);
	AP_SET4(lineParams.direction.m_Vector, vu0_add(0.0f, toFloor[0] * inverseToFloor),
	        vu0_add(0.0f, toFloor[1] * inverseToFloor), vu0_add(0.0f, toFloor[2] * inverseToFloor), 0.0f);
	lineParams.length = halfReach + 0.4f + 0.02f;
	lineParams.lineCheck = 0x1ff;
	phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);

	if (checkResult.result != 2) {
		// nothing in the way
		if (pvExitEnd != nullptr) {
			AP_SET4(pvExitEnd->m_Vector, floorHit[0], floorHit[1], floorHit[2], 1.0f);
		}
		if (pvExitHeading != nullptr) {
			toFloor[1] = 0.0f;
			float inverseHorizontal = 1.0f / sqrtf(toFloor[0] * toFloor[0] + toFloor[2] * toFloor[2]);
			AP_SET4(pvExitHeading->m_Vector, toFloor[0] * inverseHorizontal, toFloor[1] * inverseHorizontal,
			        toFloor[2] * inverseHorizontal, toFloor[3] * inverseHorizontal);
		}
		checkResult.result = 0;
		return checkResult.result != 2;
	}
	if (checkResult.hitObj != nullptr) {
		return checkResult.result != 2;
	}

	// the line hit static geometry: where, in the vehicle's frame?
	float exitPosition[4];
	float *point2 = AP_F4(lineParams.point.m_Vector);
	float *direction2 = AP_F4(lineParams.direction.m_Vector);
	for (int i = 0; i < 3; i++) {
		exitPosition[i] = point2[i] + direction2[i] * checkResult.intercept;
	}
	exitPosition[3] = 1.0f;
	MAm4 vehicleInvM;
	vehicleInvM.invertRotateTranslate(vehicleM);
	float local[4];
	for (int i = 0; i < 4; i++) {
		local[i] = AP_F4(vehicleInvM.m_Matrix.col[0])[i] * exitPosition[0];
		local[i] += AP_F4(vehicleInvM.m_Matrix.col[1])[i] * exitPosition[1];
		local[i] += AP_F4(vehicleInvM.m_Matrix.col[2])[i] * exitPosition[2];
		local[i] += AP_F4(vehicleInvM.m_Matrix.col[3])[i] * exitPosition[3];
	}
	bool outsideVehicle = true;
	float limitX = size[0] * 0.5f - (local[0] < 0.0f ? -local[0] : local[0]);
	if (1e-05f < limitX) {
		float limitY = size[1] * 0.5f - (local[1] < 0.0f ? -local[1] : local[1]);
		if (1e-05f < limitY) {
			float limitZ = size[2] * 0.5f - (local[2] < 0.0f ? -local[2] : local[2]);
			if (1e-05f < limitZ) {
				outsideVehicle = false;
			}
		}
	}
	if (!outsideVehicle) {
		return checkResult.result != 2;
	}
	if (checkResult.hitObj == nullptr) {
		// a slope the character can stand on is not an obstacle
		float *up = AP_F4(vUp.m_Vector);
		float *normal = AP_F4(checkResult.normal.m_Vector);
		float dot = normal[0] * up[0] + normal[1] * up[1] + normal[2] * up[2];
		if (vu0_cos(0.78539824f) <= dot) {
			checkResult.result = 0;
		}
	} else {
		checkResult.result = 2;
	}
	if (pvExitEnd != nullptr) {
		AP_SET4(pvExitEnd->m_Vector, exitPosition[0], exitPosition[1], exitPosition[2], 1.0f);
	}
	if (pvExitHeading != nullptr) {
		float heading[4];
		for (int i = 0; i < 4; i++) {
			heading[i] = exitPosition[i] - AP_F4(exitStartPosition.m_Vector)[i];
		}
		heading[1] = 0.0f;
		float inverseHorizontal = 1.0f / sqrtf(heading[0] * heading[0] + heading[2] * heading[2]);
		AP_SET4(pvExitHeading->m_Vector, heading[0] * inverseHorizontal, heading[1] * inverseHorizontal,
		        heading[2] * inverseHorizontal, heading[3] * inverseHorizontal);
	}
	return checkResult.result != 2;
}

// 0x242cb8 ExitVehicleIsLowSlungVehicle
bool ExitVehicleIsLowSlungVehicle(struct CAutoPtr_IVehicle_int_ piVehicle) {
	// function-local statics in the PS2 build: s_lowSlungVehicleNames = { "citation" }, s_nLowSlungVehicleNames = 1
	static const char *const s_lowSlungVehicleNames[] = { "citation" };
	static const int s_nLowSlungVehicleNames = 1;
	if (piVehicle.m_pPointer == nullptr) {
		return false;
	}
	if (piVehicle.m_pPointer->GetSpecification().m_pPointer == nullptr) {
		return false;
	}
	int found = -1;
	CAutoPtr_const_IVehicleSpecification_int_ spec = piVehicle.m_pPointer->GetSpecification();
	tVehicleModelUID muid = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
	char vehicleName[32];
	GetVehicleNameFromID(muid, vehicleName, 0x20);
	for (int i = 0; i < s_nLowSlungVehicleNames && found == -1; i++) {
		for (char *c = vehicleName; *c != '\0'; c++) {
			if (*c >= 'A' && *c <= 'Z') {
				*c = (char)(*c + ('a' - 'A'));
			}
		}
		if (strcmp(vehicleName, s_lowSlungVehicleNames[i]) == 0) {
			found = i;
		}
	}
	return found != -1;
}

// 0x242db0 ExitVehicleNoWheels
bool ExitVehicleNoWheels(struct CAutoPtr_IVehicle_int_ piVehicle, bool bShotWheels, bool bDetachedWheels) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_IVehicleSpecification_int_ piVehicleSpecification;
	// uint16 wheel;
	// uint i;
	// eWheelIndex i;
  bool bVar1;
  CAutoPtr_const_IVehicleSpecification_int_ CVar2;
  uint uVar3;
  uint uVar4;
  eWheelIndex i;
  int *piVar5;
  
  if ((piVehicle.m_pPointer == (IVehicle *)0x0) || (CVar2 = ((piVehicle.m_pPointer))->GetSpecification(), CVar2.m_pPointer == (IVehicleSpecification *)0x0)) {
    bVar1 = false;
  }
  else {
    piVar5 = (CVar2.m_pPointer)->m_bWheelIsValid;
    uVar4 = 0;
    i = eWheelFR;
    do {
      uVar3 = 1 << (i & 0x1f);
      uVar4 = uVar4 | uVar3 & 0xffff;
      if (*piVar5 == 0) {
LAB_00242e90:
        uVar4 = uVar4 & ~uVar3;
      }
      else {
        if (bShotWheels) {
          bVar1 = ((piVehicle.m_pPointer))->IsWheelShot(i);
          if (bVar1) {
            uVar4 = uVar4 & ~uVar3;
          }
        }
        if (bDetachedWheels) {
          bVar1 = ((piVehicle.m_pPointer))->IsWheelDetached(i);
          uVar3 = 1 << (i & 0x1f);
          if (bVar1) goto LAB_00242e90;
        }
      }
      i = (eWheelIndex)(i + eWheelBR);
      piVar5 = piVar5 + 1;
    } while (i < eMaxWheels);
    bVar1 = uVar4 == 0;
  }
  return bVar1;
}

// 0x242ed8 InCarStateMachine::ExitVehicle
void InCarStateMachine::ExitVehicle() {
	if (this->m_character->GetEnteringVehicle().m_pPointer != nullptr) {
		return;
	}
	CAutoPtr_IVehicle_int_ piVehicle = this->m_character->GetVehicle();
	IVehicle *vehicle = piVehicle.m_pPointer;
	MAv4 vExitUp;
	AP_SET4(vExitUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	MAv4 characterHeading = this->m_character->GetHeadingVector();
	MAv4 vExitHeading = this->m_character->GetHeadingVector();
	MAv4 vExitPosition = this->m_character->GetPosition();
	eCharacterOrientation exitOrientation = eCharacterOrientation_Undef;
	MAv4 vExitVehicleUp;
	AP_SET4(vExitVehicleUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	if (vehicle != nullptr) {
		MAm4 vehicleMatrix = vehicle->GetMatrix();
		vExitVehicleUp.m_Vector = vehicleMatrix.m_Matrix.col[1];
	}
	bool teleport = false;       // leave the vehicle at once, at the exit position
	uint64_t cancel = 0x3f80000000000000ull;   // 1 = the exit is refused; the compiler's register holds junk until it is set
	bool floorUsed = false;
	float velocitySq = 0.0f;
	if (vehicle != nullptr) {
		MAv4 velocity = vehicle->GetVelocity();
		const float *v = AP_F4(velocity.m_Vector);
		velocitySq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3];
	}
	auto speedAbove = [&](float speed) { return speed * speed <= velocitySq; };
	EVehicleDoor door = EVehicleDoor_Undef;
	if (vehicle != nullptr) {
		bool isPlayer = this->m_data->m_eRoleInLife == eCharacterRole_Player;
		if (isPlayer) {
			door = ExitVehicleGetDoor(vExitUp, vExitHeading, vExitPosition, exitOrientation, vExitVehicleUp);
			if (door < EVehicleDoor_FrontLeft) {
				if (door != this->m_data->m_door) {
					cancel = 1;
					if (speedAbove(this->m_character->GetMaximumExitVehicleToIdleSpeed())) {
						return;
					}
				}
				if (vehicle->QueryVehicleDeathState() != eVDSAlive) {
					teleport = true;
					cancel = 0;
				} else {
					if (1.0f <= vehicle->QueryVehicleDamage(true)) {
						teleport = true;
						cancel = 0;
					} else if ((uint64_t)vehicle->IsImmobilised() == cancel) {
						teleport = true;
						cancel = 0;
					}
					if (ExitVehicleIsLowSlungVehicle(piVehicle) && ExitVehicleNoWheels(piVehicle, true, true)) {
						teleport = true;
						cancel = 0;
					}
				}
				if (!teleport) {
					switch (exitOrientation) {
					case eCharacterOrientation_Upright:
						if (speedAbove(this->m_character->GetMinimumExitVehicleToBailSpeed())) {
							cancel = 0;
						}
						break;
					case eCharacterOrientation_Inverted:
					case eCharacterOrientation_OnSide:
					case eCharacterOrientation_Tilted:
						teleport = true;
						cancel = 0;
						break;
					default:
						break;
					}
				}
				if (cancel == 1) {
					return;
				}
				if (teleport) {
					MAv4 safePosition = vExitPosition;
					if (FindSafeTeleportPosition(safePosition)) {
						vExitPosition = safePosition;
					}
				}
			}
			if (!teleport && door != this->m_data->m_door) {
				if (speedAbove(this->m_character->GetMinimumExitVehicleToBailSpeed())) {
					return;
				}
				if (vehicle->QueryVehicleDeathState() == eVDSAlive) {
					if (!SeatVacant(door)) {
						if (exitOrientation == eCharacterOrientation_Upright) {
							return;
						}
						if (exitOrientation != eCharacterOrientation_OnSide) {
							return;
						}
						// on its side: try to get out through the floor
						float angle = 0.0f;
						EVehicleDoor seatDoor = this->m_data->m_door;
						if (seatDoor == EVehicleDoor_FrontRight || seatDoor == EVehicleDoor_MiddleRight) {
							angle = 1.0471977f;
						} else if (seatDoor == EVehicleDoor_FrontLeft || seatDoor == EVehicleDoor_MiddleLeft) {
							angle = -1.0471977f;
						}
						MAv4 up;
						AP_SET4(up.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
						CAutoPtr_const_IVehicle_int_ constVehicle;
						constVehicle.m_pPointer = vehicle;
						if (ExitVehicleDoorGetFloor(constVehicle, seatDoor, up, vExitVehicleUp, angle, &vExitUp,
						                            &vExitHeading, &vExitPosition)) {
							floorUsed = true;
							exitOrientation = eCharacterOrientation_Inverted;
						} else {
							teleport = true;
						}
					}
				} else if (!SeatVacant(door)) {
					teleport = exitOrientation != eCharacterOrientation_Upright;
				}
			}
		} else {
			door = ExitVehicleGetDoor(vExitUp, vExitHeading, vExitPosition, exitOrientation, vExitVehicleUp);
			teleport = door < EVehicleDoor_FrontLeft;
			if (!teleport && door != this->m_data->m_door) {
				if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
					if (CharacterData::DoorToVehicleAnimationPosition(door) != eCharPositionType_Driver) {
						teleport = !SeatVacant(door);
					}
				} else if (CharacterData::DoorToVehicleAnimationPosition(door) == eCharPositionType_Driver) {
					teleport = vehicle->GetDriver().m_pPointer != nullptr;
				}
			}
		}
		if (!teleport) {
			if (exitOrientation == eCharacterOrientation_Upright) {
				bool isPlayer2 = this->m_data->m_eRoleInLife == eCharacterRole_Player;
				CAutoPtr_const_IVehicle_int_ constVehicle;
				constVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
				float limit = vu0_cos(0.52359885f);
				if (ExitVehicleDoorGetUpRelative(constVehicle, door, vExitUp)) {
					// a steep slope under the door: only the AI gives up and teleports out
					if (AP_F4(vExitUp.m_Vector)[1] <= limit) {
						teleport = !isPlayer2;
					}
				} else {
					float idleSpeed = this->m_character->GetMaximumExitVehicleToIdleSpeed();
					if (velocitySq <= idleSpeed * idleSpeed) {
						teleport = !floorUsed || !isPlayer2;
					}
				}
			} else if (exitOrientation == eCharacterOrientation_OnSide) {
				teleport = floorUsed;
			} else if (exitOrientation == eCharacterOrientation_Inverted) {
				// keep going with the floor exit
			} else if (exitOrientation < eCharacterOrientation_Tilted) {
				teleport = true;
			} else {
				teleport = true;
				if (exitOrientation == eCharacterOrientation_Tilted) {
					teleport = door == EVehicleDoor_None;
				}
			}
		}
		// a vehicle that is tipped over must be nearly still before the character climbs out
		if (exitOrientation != eCharacterOrientation_Upright && exitOrientation > eCharacterOrientation_None &&
		    exitOrientation < (eCharacterOrientation)5) {
			IHandlingInternal *handling = (IHandlingInternal *)vehicle->GetHandling().m_pPointer;
			OBobject *physicsObject = (OBobject *)handling->GetPhysicsObject();
			if (physicsObject != nullptr) {
				MAv3 angularVelocity;
				AP_SET4(angularVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
				float maxIdleSq = this->m_character->GetMaximumExitVehicleToIdleSpeed() *
				                  this->m_character->GetMaximumExitVehicleToIdleSpeed();
				float maxAngularVelocity = g_fInCarStateMachineMaxExitAngularVelocityDegrees;
				float limit;
				if (maxIdleSq < velocitySq) {
					limit = (maxAngularVelocity == -3.4028235e38f) ? 0.17453295f : maxAngularVelocity * 0.017453294f;
				} else {
					limit = (maxAngularVelocity == -3.4028235e38f) ? 0.087266475f : maxAngularVelocity * 0.008726647f;
				}
				phObjectGetAngularVelocity(physicsObject, &angularVelocity);
				const float *w = AP_F4(angularVelocity.m_Vector);
				if (limit * limit < w[0] * w[0] + w[1] * w[1] + w[2] * w[2]) {
					return;
				}
			}
		}
	} else {
		door = this->m_data->m_door;
	}

	if (teleport) {
		// out at once: build the exit frame and hand over to ExitVehicleImmediate
		MAm4 exitM;
		AP_SET4(exitM.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(exitM.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(exitM.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(exitM.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		if (exitOrientation != eCharacterOrientation_OnSide) {
			AP_SET4(vExitUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		} else {
			float sign = 0.0f;
			bool setUp = true;
			if (door == EVehicleDoor_FrontLeft || door == EVehicleDoor_MiddleLeft) {
				sign = 1.0f;
			} else if (door == EVehicleDoor_FrontRight || door == EVehicleDoor_MiddleRight) {
				sign = -1.0f;
			} else {
				setUp = false;
			}
			if (setUp) {
				MAm4 vehicleMatrix = vehicle->GetMatrix();
				for (int i = 0; i < 4; i++) {
					float acc = AP_F4(vehicleMatrix.m_Matrix.col[0])[i] * sign;
					acc += AP_F4(vehicleMatrix.m_Matrix.col[1])[i] * 0.0f;
					acc += AP_F4(vehicleMatrix.m_Matrix.col[2])[i] * 0.0f;
					acc += AP_F4(vehicleMatrix.m_Matrix.col[3])[i] * 0.0f;
					AP_F4(vExitUp.m_Vector)[i] = acc;
				}
			}
			MAm4 vehicleMatrix = vehicle->GetMatrix();
			for (int i = 0; i < 4; i++) {
				float acc = AP_F4(vehicleMatrix.m_Matrix.col[0])[i] * 0.0f;
				acc += AP_F4(vehicleMatrix.m_Matrix.col[1])[i] * 0.0f;
				acc += AP_F4(vehicleMatrix.m_Matrix.col[2])[i] * -1.0f;
				acc += AP_F4(vehicleMatrix.m_Matrix.col[3])[i] * 0.0f;
				AP_F4(vExitHeading.m_Vector)[i] = acc;
			}
		}
		exitM.m_Matrix.col[2] = vExitHeading.m_Vector;
		MAm4 upright = this->m_character->GetMatrixByUpWithHeading(exitM, vExitUp);
		exitM.m_Matrix.col[0] = upright.m_Matrix.col[0];
		exitM.m_Matrix.col[1] = upright.m_Matrix.col[1];
		exitM.m_Matrix.col[2] = upright.m_Matrix.col[2];
		AP_SET4(exitM.m_Matrix.col[3], AP_F4(vExitPosition.m_Vector)[0], AP_F4(vExitPosition.m_Vector)[1],
		        AP_F4(vExitPosition.m_Vector)[2], 1.0f);
		ExitVehicleImmediate(door, exitOrientation, &exitM);
		return;
	}

	// out in the normal way: the get-out animation runs
	CharacterData *data;
	if (vehicle != nullptr) {
		SVehicleManipulationPacket packet;
		packet.fThrust = 0.0f;
		packet.fSteerValue = 0.0f;
		packet.fBurnout = 0.0f;
		packet.fHornVolume = 0.0f;
		packet.fLeanFB = 0.0f;
		packet.bHandbrake = true;
		packet.bNitro = false;
		packet.bAction1 = false;
		packet.bBrakeIsPressed = false;
		vehicle->SendManipulationPacket(packet);
		if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
			sSimpleInstruction_eMsgDriverExitVehicle_ msg;
			msg.msgid = eMsgDriverExitVehicle;
			vehicle->SendVehicleMessage(msg);
		}
	}
	this->m_character->NotifyObservers(ENotification_StartedAttemptingToGetOut, this->m_data->m_door, EDetails_None);
	this->m_data->m_door = door;
	this->m_character->SetEnteringVehicle(piVehicle, door);
	this->m_data->m_embarkationState = EDriverEmbarkationState_AttemptingToGetOut;
	data = this->m_data;
	MAm4 vehicleMatrix;
	if (vehicle != nullptr) {
		vehicleMatrix = vehicle->GetMatrix();
		data->m_requestedUp.m_Vector = vehicleMatrix.m_Matrix.col[1];
		data->m_requestedHeading.m_Vector = vehicleMatrix.m_Matrix.col[2];
		data->m_requestedCentre.m_Vector = vehicleMatrix.m_Matrix.col[3];
	} else {
		AP_SET4(data->m_requestedUp.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedCentre.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	AP_SET4(data->m_requestedOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	data->m_requestedTargetUp = vExitUp;
	AP_SET4(data->m_requestedTargetHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(data->m_requestedTargetFacing.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	data->m_requestedTargetOrientation = vehicle != nullptr ? exitOrientation : eCharacterOrientation_Undef;
	eCharacterOrientation targetOrientation = data->m_requestedTargetOrientation;
	bool smashFromAbove = !floorUsed;
	auto setTargetHeading = [&](const MAv4 &heading) {
		data->m_requestedTargetHeading = heading;
		data->m_requestedTargetFacing = heading;
	};
	if (targetOrientation == eCharacterOrientation_OnSide) {
		AP_SET4(data->m_requestedUp.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedCentre.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		this->m_bSmashWindow = true;
		SmashWindow(smashFromAbove);
		float headingZ;
		if (vehicle == nullptr) {
			data->m_requestedTargetCentre = vExitPosition;
			headingZ = 1.0f;
		} else {
			MAm4 matrix = vehicle->GetMatrix();
			MAm4 inverse;
			inverse.invertRotateTranslate(matrix);
			AP_F4(vExitPosition.m_Vector)[3] = 1.0f;
			for (int i = 0; i < 4; i++) {
				float acc = AP_F4(inverse.m_Matrix.col[0])[i] * AP_F4(vExitPosition.m_Vector)[0];
				acc += AP_F4(inverse.m_Matrix.col[1])[i] * AP_F4(vExitPosition.m_Vector)[1];
				acc += AP_F4(inverse.m_Matrix.col[2])[i] * AP_F4(vExitPosition.m_Vector)[2];
				acc += AP_F4(inverse.m_Matrix.col[3])[i] * AP_F4(vExitPosition.m_Vector)[3];
				AP_F4(data->m_requestedTargetCentre.m_Vector)[i] = acc;
			}
			for (int i = 0; i < 4; i++) {
				float acc = AP_F4(inverse.m_Matrix.col[0])[i] * AP_F4(vExitUp.m_Vector)[0];
				acc += AP_F4(inverse.m_Matrix.col[1])[i] * AP_F4(vExitUp.m_Vector)[1];
				acc += AP_F4(inverse.m_Matrix.col[2])[i] * AP_F4(vExitUp.m_Vector)[2];
				acc += AP_F4(inverse.m_Matrix.col[3])[i] * AP_F4(vExitUp.m_Vector)[3];
				AP_F4(data->m_requestedTargetUp.m_Vector)[i] = acc;
			}
			// the exit frame as a quaternion: always zero here (the PS2 code builds it from vf0), so never used
			float x = 0.0f, y = 1.0f;
			if (door == EVehicleDoor_FrontLeft || door == EVehicleDoor_MiddleLeft) {
				x = 1.0f;
				y = 0.0f;
			} else if (door == EVehicleDoor_FrontRight || door == EVehicleDoor_MiddleRight) {
				x = -1.0f;
				y = 0.0f;
			}
			AP_SET4(data->m_requestedTargetUp.m_Vector, x, y, 0.0f, 0.0f);
			headingZ = -1.0f;
		}
		AP_SET4(data->m_requestedTargetHeading.m_Vector, 0.0f, 0.0f, headingZ, 0.0f);
		data->m_requestedTargetFacing = data->m_requestedTargetHeading;
	} else if (targetOrientation == eCharacterOrientation_Inverted) {
		this->m_bSmashWindow = true;
		SmashWindow(smashFromAbove);
		data->m_requestedTargetCentre = vExitPosition;
		setTargetHeading(vExitHeading);
	} else if (targetOrientation == eCharacterOrientation_Tilted) {
		this->m_bSmashWindow = true;
		SmashWindow(smashFromAbove);
		data->m_requestedTargetCentre = vExitPosition;
		setTargetHeading(characterHeading);
	} else {
		AP_SET4(data->m_requestedUp.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(data->m_requestedCentre.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		data->m_requestedTargetCentre = vExitPosition;
		AP_SET4(data->m_requestedTargetUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		setTargetHeading(characterHeading);
	}

	this->m_character->InvalidateLookAt(true);
	this->m_data->m_requestedReloadWeapon = false;
	this->m_data->m_requestedHolsterWeapon = false;
	this->m_data->m_requestedShootWeapon = false;
	this->m_data->m_requestedAimWeapon = false;
	this->m_character->InvalidateWeapon();
	this->m_data->m_weaponAnimType = eWeaponAnimType_None;
	this->m_data->m_weaponPropLocator = (uint32)_13CharacterData_s_idPropNone;
	this->m_data->m_enterExitReason = this->m_data->m_requestedEnterExitReason;
	this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
	IVehicle *currentVehicle = (this->m_data->m_vehicle).m_pPointer;
	MAreal speed = currentVehicle->GetSpeed();
	this->m_character->NotifyObservers(ENotification_StartedGettingOut, this->m_data->m_door,
	                                   (EDetails)(_13CharacterData_s_fMinExitVehicleToBailSpeed <= (speed < 0.0f ? -speed : speed)));
	this->m_data->m_embarkationState = EDriverEmbarkationState_GettingOut;
	this->m_bOnBike = false;
	this->m_bSmashWindow = false;
	UnlockDoor();
	this->m_bWeaponTimerOn = false;
	ResetOverlayTimer();
	ResetDoorTimer();
	this->m_bCloseDoorOn = false;
	this->m_bCloseDoorRequested = false;
	(this->m_nextWeapon).m_pPointer = nullptr;
	this->m_bReload = false;
	ResetBreatheAdditiveAnim();
	ResetAdditiveAnim();
	ResetOverlayAnim();
	StopFullBodyAnim();
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_fullSlot, 1.0f);
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_overlaySlot, 1.0f);
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_additiveSlot, 1.0f);
	data = this->m_data;
	this->m_mode = eMode_None;
	this->m_overlayMode = eOverlayMode_None;
	this->m_additiveMode[0] = eAdditiveMode_None;
	this->m_additiveMode[1] = eAdditiveMode_None;
	(data->m_animState).m_condition = eACond_None;
	eAnimState state = eAState_Dead;
	if ((this->m_data->m_animState).m_state != eAState_Dead) {
		state = eAState_None;
	}
	(this->m_data->m_animState).m_state = state;
	this->m_data->m_onFootStateMachine.ReadyToExitVehicle();
}

// 0x2441a8 InCarStateMachine::OverlayIdleMode
void InCarStateMachine::OverlayIdleMode() {
  bool bVar1;
  MAreal *pMVar2;
  MAreal maRand2;
  float fVar4;
  
  bVar1 = (&this->m_data->m_overlayAnim)->__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar1) {
    if (this->m_bOverlayTimerOn == false) {
      pMVar2 = &this->m_fOverlayTimerTarget;
      if (this->m_fOverlayTimer == this->m_fOverlayTimerTarget) {
        this->PlayOverlayAnim(eAnimType_Idle, true, -1.0f, 1.0f, 0.0f);
        this->ResetOverlayTimer();
      }
      else {
        if (1e-05f < this->m_fSeed) {
          maRand2 = maRand();
          fVar4 = maRand2 / this->m_fSeed;
        }
        else {
          fVar4 = maRand();
        }
        *pMVar2 = fVar4 * 10.0f + 5.0f;
        fVar4 = this->m_fOverlayTimerTarget;
        if (5.0f <= fVar4) {
          *pMVar2 = BITCAST(MAreal,BITCAST(int,fVar4) * (uint)(fVar4 < 15.0f) | (uint)(fVar4 >= 15.0f) * 0x41700000);
        }
        else {
          *pMVar2 = 5.0f;
        }
        this->m_bOverlayTimerOn = true;
        this->m_fOverlayTimer = 0.0f;
      }
    }
  }
  else {
    bVar1 = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->IsFinished();
    if (bVar1) {
      this->StopOverlayAnim();
    }
  }
  return;
}

// 0x244318 InCarStateMachine::BreatheMode
void InCarStateMachine::BreatheMode() {
	if (this->m_data->m_breatheAdditiveAnim.__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		if (this->m_bAdditiveTimerOn == false) {
			if (this->m_fAdditiveTimer == this->m_fAdditiveTimerTarget) {
				AnimLib__Id breatheId = GetIDForAnim(eAnimType_Breathing, false);
				HAnimClip breatheClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(breatheId);
				if (breatheClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
					PlayBreatheAdditiveAnim(eAnimType_Breathing, true, _17InCarStateMachine_s_breatheAdditiveSlot, 1.0f, 0.0f);
				}
				this->m_fAdditiveTimerTarget = -1.0f;
			} else {
				float target = (maRand() / this->m_fSeed) * 3.5f;
				this->m_fAdditiveTimerTarget = target;
				float clamped;
				if (1.5749999f <= target) {
					clamped = (target < 3.9375f) ? target : 3.9375f;
				} else {
					clamped = 3.9375f;
				}
				this->m_fAdditiveTimerTarget = clamped;
				this->m_bAdditiveTimerOn = true;
				this->m_fAdditiveTimer = 0.0f;
			}
		}
	} else if (this->m_data->m_breatheAdditiveAnim.IsFinished()) {
		PlayBreatheAdditiveAnim(eAnimType_Breathing, false, _17InCarStateMachine_s_breatheAdditiveSlot, 1.0f, 0.0f);
	}
}

// 0x2444a0 InCarStateMachine::OverlayShuntMode
void InCarStateMachine::OverlayShuntMode() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fDoIdle;
  eCharPositionType animPositionType;
  bool bVar2;
  float fDoIdle;
  MAreal MVar4;
  
  bVar2 = (&this->m_data->m_overlayAnim)->__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar2) {
    if (this->m_bOverlayTimerOn != false) {
      return;
    }
    if (this->m_fOverlayTimer != this->m_fOverlayTimerTarget) {
      MVar4 = 2.0f;
      animPositionType = this->m_data->m_animPositionType;
      this->m_bOverlayTimerOn = true;
      if (animPositionType == eCharPositionType_Driver) {
        MVar4 = 0.2f;
      }
      this->m_fOverlayTimerTarget = MVar4;
      goto LAB_002445f8;
    }
    if (1e-05f < this->m_fSeed) {
      MVar4 = maRand();
      fDoIdle = MVar4 / this->m_fSeed;
    }
    else {
      fDoIdle = 0.0f;
    }
    if (0.95f <= fDoIdle) {
      this->PlayOverlayAnim(eAnimType_Idle, true, -1.0f, 1.0f, 0.0f);
      this->m_overlayMode = eOverlayMode_None;
      goto LAB_002445e0;
    }
  }
  else {
    bVar2 = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->IsFinished();
    if (!bVar2) {
      return;
    }
    if (this->m_bOverlayTimerOn != false) {
      return;
    }
    if (this->m_fOverlayTimer != this->m_fOverlayTimerTarget) {
      this->m_fOverlayTimerTarget = 0.0f;
      this->m_bOverlayTimerOn = true;
LAB_002445f8:
      this->m_fOverlayTimer = 0.0f;
      return;
    }
    this->ResetOverlayAnim();
  }
  this->m_overlayMode = eOverlayMode_None;
LAB_002445e0:
  this->ResetOverlayTimer();
  return;
}

// 0x244610 InCarStateMachine::IsCrashAcceleration
bool InCarStateMachine::IsCrashAcceleration(MAreal &fCrash, struct CAutoPtr_const_IQueryHandling_int_ piQH, bool bAiming) {
	if (piQH.m_pPointer == nullptr) {
		fCrash = -3.4028235e38f;
		return false;
	}
	const float *accel = AP_F4(this->m_v4Accel.m_Vector);
	const float *prevVel = AP_F4(this->m_v4PrevVel.m_Vector);
	float accelSq = accel[0] * accel[0] + accel[1] * accel[1] + accel[2] * accel[2];
	float limit = bAiming ? 196.06001f : 294.09003f;
	limit = limit * g_fInCarStateMachineShuntG;
	if (!(limit * limit < accelSq)) {
		fCrash = 0.0f;
		return false;
	}
	float accelLength = sqrtf(accelSq);
	float dot = accel[0] * prevVel[0] + accel[1] * prevVel[1] + accel[2] * prevVel[2] + accel[3] * prevVel[3];
	float prevForward = prevVel[2];
	float prevLength = sqrtf(prevVel[0] * prevVel[0] + prevVel[1] * prevVel[1] + prevVel[2] * prevVel[2]);
	float crash;
	if (0.0f < prevForward) {
		if (dot < 0.0f) {
			if (!(dot / (accelLength * prevLength) <= vu0_cos(2.0943954f))) {
				fCrash = 0.0f;
				return false;
			}
			crash = accelLength / limit;
		} else if (dot <= 0.0f) {
			fCrash = 0.0f;
			return false;
		} else {
			if (!(dot / (accelLength * prevLength) <= vu0_cos(1.0471977f))) {
				fCrash = 0.0f;
				return false;
			}
			crash = -accelLength / limit;
		}
	} else if (0.0f <= prevForward) {
		fCrash = 0.0f;
		return false;
	} else {
		if (0.0f <= dot) {
			fCrash = 0.0f;
			return false;
		}
		if (!(dot / (accelLength * prevLength) <= vu0_cos(2.0943954f))) {
			fCrash = 0.0f;
			return false;
		}
		crash = -accelLength / limit;
	}
	fCrash = crash;
	if (1.25f < crash) {
		fCrash = 1.25f;
	} else if (crash < -1.25f) {
		fCrash = -1.25f;
	}
	return true;
}

// 0x2448b0 InCarStateMachine::ShootWeapon
void InCarStateMachine::ShootWeapon() {
	if ((uint)(this->m_overlayMode - eOverlayMode_AimWeapon) < 3) {
		if (this->m_data->m_overlayAnim.IsPlaying()) {
			MAv4 basePosition;
			MAv4 direction;
			if ((this->m_data->m_p_target).m_pPointer->IsValid()) {
				// shoot at the target
				basePosition = this->m_character->GetShootPosition();
				MAv4 targetPosition = (this->m_data->m_p_target).m_pPointer->GetPosition();
				float *base = AP_F4(basePosition.m_Vector);
				float *to = AP_F4(targetPosition.m_Vector);
				float delta[4];
				for (int i = 0; i < 4; i++) {
					delta[i] = to[i] - base[i];
				}
				float lengthSq = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] + delta[3] * delta[3];
				float inverseLength = 1.0f / sqrtf(lengthSq);
				for (int i = 0; i < 4; i++) {
					AP_F4(direction.m_Vector)[i] = delta[i] * inverseLength;
				}
			} else {
				// shoot along the line of sight
				direction = this->m_character->GetLineOfSight();
				basePosition = this->m_character->GetShootPosition();
			}
			Ckillkillkill *killer = (Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]);
			CAutoPtr_ICharacter_int_ shooter;
			shooter.m_pPointer = (ICharacter *)this->m_character;
			if (this->m_data->m_requestedCheckTarget == false) {
				CAutoPtr_const_ICharacter_int_ ignore;
				ignore.m_pPointer = (ICharacter *)this->m_character;
				killer->FakeShoot(basePosition, direction, this->m_character->GetWeaponType(), ignore);
			} else {
				CAutoPtr_IWeapon_int_ weapon;
				weapon.m_pPointer = (IWeapon *)&this->m_data->m_realWeapon;
				CAutoPtr_const_BallisticsInfo_int_ ballistics;
				ballistics.m_pPointer = nullptr;
				killer->Shoot(basePosition, direction, weapon, shooter, this->m_data->m_requestedAngularInaccuracy, ballistics);
				this->m_data->m_realWeapon.Shoot();
			}
			// shooting interrupts the breathing additive
			if (this->m_additiveMode[1] == eAdditiveMode_Breathe) {
				eAnimType breatheType;
				if (this->m_data->m_breatheAdditiveAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
					(this->m_data->m_piAnimControl).m_pPointer->StopAnimation(this->m_data->m_breatheAdditiveAnim);
					breatheType = eAnimType_None;
				} else {
					breatheType = eAnimType_Undef;
				}
				this->m_data->m_breatheAdditiveAnimType = breatheType;
				ResetAdditiveTimer();
				this->m_additiveMode[1] = eAdditiveMode_None;
			}
			CharacterData *data = this->m_data;
			if ((uint)(data->m_additiveAnimType + 2) < 2) {
				long recoilAnim;
				eCharPositionType position = data->m_animPositionType;
				if (position == eCharPositionType_Driver) {
					recoilAnim = data->m_realWeapon.IsAutomatic() ? 0xe2 : 0xe1;
				} else if (position < eCharPositionType_Driver) {
					recoilAnim = -1;
				} else {
					recoilAnim = -1;
					if (position < eCharPositionType_BackLeft) {
						recoilAnim = data->m_realWeapon.IsAutomatic() ? 0xe4 : 0xe3;
					}
				}
				if (recoilAnim != -1) {
					(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_additiveSlot, 1.0f);
					MAreal duration = PlayAdditiveAnim((eAnimType)recoilAnim, false, _17InCarStateMachine_s_additiveSlot, 1.0f, 0.0f);
					if (0.0f < duration) {
						ResetAdditiveTimer();
						this->m_bAdditiveTimerOn = true;
						this->m_fAdditiveTimerTarget = duration * 1.125f;
						this->m_data->m_additiveAnim.SetPlaybackSpeed(2.0f);
						this->m_additiveMode[0] = eAdditiveMode_Recoil;
					} else {
						this->m_additiveMode[0] = eAdditiveMode_None;
					}
				}
			}
			// muzzle flash and shell effects for the prop in hand
			data = this->m_data;
			if (data->m_weaponPropLocator != (uint32)_13CharacterData_s_idPropNone) {
				EPropLocatorType propLocator = EPropLocatorType_RightHand_1;
				MAm4 characterMatrix = this->m_character->GetMatrix();
				MAv4 lineOfSight = this->m_character->GetLineOfSight();
				if (this->m_data->m_weaponPropLocator == (uint32)_13CharacterData_s_idPropLeftHand) {
					propLocator = EPropLocatorType_LeftHand_1;
				}
				EWeapons weaponType = this->m_character->GetWeaponType();
				type__6_11361 gadget = this->m_character->GetWeaponGadget();
				ELodHint lod = this->m_data->m_lastDrawLod;
				bool firstPerson = lod == ELodHint_DontDraw || lod == ELodHint_DrawShadowOnly;
				data->m_CharacterRendering.FireWeapon(characterMatrix, lineOfSight, propLocator, weaponType, gadget, firstPerson);
			}
		}
	} else {
		eMode mode = this->m_mode;
		if (mode != eMode_HolsterWeapon && mode != eMode_DrawWeapon && mode != eMode_ReloadWeapon) {
			ResetOverlayTimer();
			if ((this->m_data->m_p_target).m_pPointer->IsValid()) {
				if (this->m_overlayMode != eOverlayMode_TargetWeapon) {
					AimWeapon();
					this->m_overlayMode = eOverlayMode_TargetWeapon;
				}
			} else {
				AimWeapon();
			}
		}
	}
}

// 0x244d60 InCarStateMachine::GetClipTimeFromDirection
MAreal InCarStateMachine::GetClipTimeFromDirection(struct MAm4 &m, MAv4ref dir) {
	eCharPositionType position = this->m_data->m_animPositionType;
	if (position == eCharPositionType_GenericPosition) {
		return -256.0f;
	}
	// the time of the clip when the character looks straight ahead, per seat
	float defaultTime;
	if (position == eCharPositionType_FrontRight || position == eCharPositionType_Driver) {
		defaultTime = g_fZeroAimHeadTime;
	} else if (position == eCharPositionType_RearLeft) {
		defaultTime = 1.0f;
	} else if (position == eCharPositionType_RearRight) {
		defaultTime = 0.0f;
	} else {
		defaultTime = -256.0f;
	}
	if (defaultTime == -256.0f) {
		return defaultTime;
	}
	if (eCharPositionType_BackRight < this->m_data->m_animPositionType) {
		return defaultTime;
	}
	// direction in the character's frame (rotation part transposed, like MAm4::getTranspose without the w column)
	const float *r0 = AP_F4(m.m_Matrix.col[0]);
	const float *r1 = AP_F4(m.m_Matrix.col[1]);
	const float *r2 = AP_F4(m.m_Matrix.col[2]);
	const float *r3 = AP_F4(m.m_Matrix.col[3]);
	const float *d = AP_F4(dir.m_Vector);
	float local[4];
	local[0] = r0[0] * d[0] + r0[1] * d[1] + r0[2] * d[2] + r3[0] * d[3];
	local[1] = r1[0] * d[0] + r1[1] * d[1] + r1[2] * d[2] + r3[1] * d[3];
	local[2] = r2[0] * d[0] + r2[1] * d[1] + r2[2] * d[2] + r3[2] * d[3];
	local[3] = r0[3] * d[0] + r1[3] * d[1] + r2[3] * d[2] + r3[3] * d[3];
	if (local[0] * local[0] + local[1] * local[1] + local[2] * local[2] + local[3] * local[3] < 9.9999994e-11f) {
		return defaultTime;
	}
	position = this->m_data->m_animPositionType;
	MAreal angle = 0.0f;
	if (position == eCharPositionType_FrontRight || position == eCharPositionType_Driver ||
	    position == eCharPositionType_RearLeft || position == eCharPositionType_RearRight) {
		angle = maATan2(-local[0], local[2]);
	}
	if (1.5707964f < angle) {
		if (s_fPosMinAimHeadingAngle[position] < -3.1415927f && s_fPosMaxAimHeadingAngle[position] < angle) {
			angle = angle - 6.2831855f;
		}
	} else if (angle < -1.5707964f) {
		if (3.1415927f < s_fPosMaxAimHeadingAngle[position] && angle < s_fPosMinAimHeadingAngle[position]) {
			angle = angle + 6.2831855f;
		}
	}
	float time = (angle - s_fPosMinAimHeadingAngle[position]) /
	             (s_fPosMaxAimHeadingAngle[position] - s_fPosMinAimHeadingAngle[position]);
	if (position == eCharPositionType_FrontRight || position == eCharPositionType_RearRight) {
		return 1.0f - time;
	}
	return time;
}

// 0x245090 InCarStateMachine::GetClipTimeFromTarget
MAreal InCarStateMachine::GetClipTimeFromTarget(struct MAm4 &m, MAv4ref target, MAv4ref off) {
	eCharPositionType position = this->m_data->m_animPositionType;
	if (position == eCharPositionType_GenericPosition) {
		return -256.0f;
	}
	// the time of the clip when the character looks straight ahead, per seat
	float defaultTime;
	if (position == eCharPositionType_FrontRight || position == eCharPositionType_Driver) {
		defaultTime = g_fZeroAimHeadTime;
	} else if (position == eCharPositionType_RearLeft || position == eCharPositionType_RearRight) {
		defaultTime = 1.0f;
	} else {
		defaultTime = -256.0f;
	}
	if (defaultTime == -256.0f) {
		return defaultTime;
	}
	if (eCharPositionType_BackRight < this->m_data->m_animPositionType) {
		return defaultTime;
	}
	// target relative to the character, in the character's frame
	const float *r0 = AP_F4(m.m_Matrix.col[0]);
	const float *r1 = AP_F4(m.m_Matrix.col[1]);
	const float *r2 = AP_F4(m.m_Matrix.col[2]);
	const float *r3 = AP_F4(m.m_Matrix.col[3]);
	const float *t = AP_F4(target.m_Vector);
	const float *o = AP_F4(off.m_Vector);
	float diff[4];
	for (int i = 0; i < 4; i++) {
		diff[i] = t[i] - r3[i];
	}
	float local[4];
	// transpose off-diagonal is vadd vf0+ (asm 0x245154-0x24519c)
	local[0] = (r0[0] * diff[0] + vu0_add(0.0f, r0[1]) * diff[1] + vu0_add(0.0f, r0[2]) * diff[2] + r3[0] * diff[3]) - o[0];
	local[1] = (vu0_add(0.0f, r1[0]) * diff[0] + r1[1] * diff[1] + vu0_add(0.0f, r1[2]) * diff[2] + r3[1] * diff[3]) - o[1];
	local[2] = (vu0_add(0.0f, r2[0]) * diff[0] + vu0_add(0.0f, r2[1]) * diff[1] + r2[2] * diff[2] + r3[2] * diff[3]) - o[2];
	local[3] = (r0[3] * diff[0] + r1[3] * diff[1] + r2[3] * diff[2] + r3[3] * diff[3]) - o[3];
	if (local[0] * local[0] + local[1] * local[1] + local[2] * local[2] + local[3] * local[3] < 9.9999994e-11f) {
		return defaultTime;
	}
	position = this->m_data->m_animPositionType;
	float dir[2] = { 0.0f, 0.0f };
	if (position == eCharPositionType_FrontRight || position == eCharPositionType_Driver ||
	    position == eCharPositionType_RearLeft || position == eCharPositionType_RearRight) {
		float x = -local[0];
		float length = sqrtf(local[2] * local[2] + x * x);
		dir[1] = x / length;
		dir[0] = local[2] / length;
	}
	// MAv2 'is zero' test: |v - 0| < max(1, |2v|) * 5e-6 on both axes
	float scale0 = fabsf(dir[0] + dir[0]);
	float scale1 = fabsf(dir[1] + dir[1]);
	bool isZero = fabsf(dir[0] - 0.0f) < (1.0f < scale0 ? scale0 : 1.0f) * 5e-06f &&
	              fabsf(dir[1] - 0.0f) < (1.0f < scale1 ? scale1 : 1.0f) * 5e-06f;
	MAreal angle = isZero ? 0.0f : maATan2(dir[1], dir[0]);
	if (1.5707964f < angle) {
		if (s_fPosMinAimHeadingAngle[position] < -3.1415927f && s_fPosMaxAimHeadingAngle[position] < angle) {
			angle = angle - 6.2831855f;
		}
	} else if (angle < -1.5707964f) {
		if (3.1415927f < s_fPosMaxAimHeadingAngle[position] && angle < s_fPosMinAimHeadingAngle[position]) {
			angle = angle + 6.2831855f;
		}
	}
	float time = (angle - s_fPosMinAimHeadingAngle[position]) /
	             (s_fPosMaxAimHeadingAngle[position] - s_fPosMinAimHeadingAngle[position]);
	if (position == eCharPositionType_FrontRight || position == eCharPositionType_RearRight) {
		return 1.0f - time;
	}
	return time;
}

// 0x245510 InCarStateMachine::GetClipBlendFromTarget
MAreal InCarStateMachine::GetClipBlendFromTarget(struct MAm4 &m, MAv4ref target, MAv4ref off) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fPitch;
	// struct MAm4 m4WorldToCharacter;
	// MAreal result;
	// struct MAv4 vDir;
	// MAreal x;
	// MAreal fResult;
	auto *m__p = &m;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  MAreal MVar8;
  float fVar9;
  MAm4 m4WorldToCharacter;
  
  fVar3 = AP_F4(target.m_Vector)[0];
  fVar4 = AP_F4(target.m_Vector)[1];
  fVar5 = AP_F4(target.m_Vector)[2];
  fVar6 = AP_F4(target.m_Vector)[3];
  fVar9 = 1.0f;
  ((MAm4 *)(&m4WorldToCharacter))->MAm4::invertRotateTranslate(*(m__p));
  fVar1 = (AP_F4(m4WorldToCharacter.m_Matrix.col[0])[0] * fVar3 + AP_F4(m4WorldToCharacter.m_Matrix.col[1])[0] * fVar4 + AP_F4(m4WorldToCharacter.m_Matrix.col[2])[0] * fVar5 + AP_F4(m4WorldToCharacter.m_Matrix.col[3])[0] * fVar6) - AP_F4(off.m_Vector)[0];
  fVar7 = (AP_F4(m4WorldToCharacter.m_Matrix.col[0])[1] * fVar3 + AP_F4(m4WorldToCharacter.m_Matrix.col[1])[1] * fVar4 + AP_F4(m4WorldToCharacter.m_Matrix.col[2])[1] * fVar5 + AP_F4(m4WorldToCharacter.m_Matrix.col[3])[1] * fVar6) - AP_F4(off.m_Vector)[1];
  fVar2 = (AP_F4(m4WorldToCharacter.m_Matrix.col[0])[2] * fVar3 + AP_F4(m4WorldToCharacter.m_Matrix.col[1])[2] * fVar4 + AP_F4(m4WorldToCharacter.m_Matrix.col[2])[2] * fVar5 + AP_F4(m4WorldToCharacter.m_Matrix.col[3])[2] * fVar6) - AP_F4(off.m_Vector)[2];
  fVar3 = (AP_F4(m4WorldToCharacter.m_Matrix.col[0])[3] * fVar3 + AP_F4(m4WorldToCharacter.m_Matrix.col[1])[3] * fVar4 + AP_F4(m4WorldToCharacter.m_Matrix.col[2])[3] * fVar5 + AP_F4(m4WorldToCharacter.m_Matrix.col[3])[3] * fVar6) - AP_F4(off.m_Vector)[3];
  MVar8 = 0.0f;
  if (9.9999994e-11f <= fVar1 * fVar1 + fVar7 * fVar7 + fVar2 * fVar2 + fVar3 * fVar3) {
    fVar7 = fVar7 * (fVar9 / SQRT(fVar1 * fVar1 + fVar7 * fVar7 + fVar2 * fVar2 + fVar3 * fVar3));
    if (2.3841858e-07f < ABS(fVar7)) {
      if (fVar7 < 0.0f) {
        fVar7 = -fVar7;
        MVar8 = (((fVar7 * -0.0187293f + 0.074261f) * fVar7 - 0.2121144f) * fVar7 + 1.5707288f) *
                SQRT(1.0f - fVar7) - 1.5707964f;
      }
      else {
        MVar8 = 1.5707964f -
                (((fVar7 * -0.0187293f + 0.074261f) * fVar7 - 0.2121144f) * fVar7 + 1.5707288f) *
                SQRT(1.0f - fVar7);
      }
    }
    else {
      MVar8 = g_fMaxAimPitchAngle;
      if (fVar7 <= 0.0f) {
        MVar8 = g_fMinAimPitchAngle;
      }
    }
  }
  return (MVar8 - g_fMinAimPitchAngle) / (g_fMaxAimPitchAngle - g_fMinAimPitchAngle);
}

// 0x245718 InCarStateMachine::AimWeapon
void InCarStateMachine::AimWeapon() {
	if (this->m_overlayMode == eOverlayMode_AimWeapon) {
		return;
	}
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(1, 1.0f);
	ResetOverlayTimer();
	AnimLib__Id low = GetIDForAnim(eAnimType_AimLow, true);
	AnimLib__Id high = GetIDForAnim(eAnimType_AimHigh, true);
	HAnimClip lowClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(low);
	HAnimClip highClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(high);
	if (lowClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
		CharacterData *data = this->m_data;
		HAnimClip lowCopy = lowClip;
		HAnimInstance played = (data->m_piAnimControl).m_pPointer->PlayAnimation(lowCopy, _17InCarStateMachine_s_overlaySlot, -1.0f);
		data->m_overlayAnim = played;
		this->m_data->m_overlayAnim.DisableTimerUpdates();
		MAreal pitch = ((this->m_data->m_cLineOfSight).m_fCurrentLOSPitch - g_fMinAimPitchAngle) /
		               (g_fMaxAimPitchAngle - g_fMinAimPitchAngle);
		MAm4 characterMatrix = this->m_character->GetMatrix();
		MAv4 lineOfSight = this->m_character->GetLineOfSight();
		MAreal time = GetClipTimeFromDirection(characterMatrix, lineOfSight);
		if (time == -256.0f) {
			time = 0.5f;
		}
		if (this->m_data->m_overlayAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			HAnimClip highCopy = highClip;
			this->m_data->m_overlayAnim.AddClip(highCopy);
			float clampedPitch = 0.0f;
			float clampedTime = 0.0f;
			if (0.0f <= pitch) {
				clampedPitch = (pitch < 1.0f) ? pitch : 1.0f;
			}
			if (0.0f <= time) {
				clampedTime = (time < 1.0f) ? time : 1.0f;
			}
			float blend[2];
			blend[1] = 1.0f - clampedPitch;
			blend[0] = 1.0f - blend[1];
			this->m_data->m_overlayAnim.SetNormalisedClipBlends(blend, 2, false, true);
			this->m_data->m_overlayAnim.SetInputDrivenClipTime(clampedTime, 0, true);
			this->m_data->m_overlayAnim.SetInputDrivenClipTime(clampedTime, 1, true);
		}
	}
	this->m_overlayMode = eOverlayMode_AimWeapon;
}

// 0x245a28 InCarStateMachine::AimWeaponMode
void InCarStateMachine::AimWeaponMode() {
	if (!this->m_data->m_overlayAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		return;
	}
	float losPitch = (this->m_data->m_cLineOfSight).m_fCurrentLOSPitch;
	MAreal pitch;
	if ((this->m_data->m_p_target).m_pPointer->IsValid()) {
		MAm4 characterMatrix = this->m_character->GetMatrix();
		MAv4 targetPosition = (this->m_data->m_p_target).m_pPointer->GetPosition();
		MAv4 &shootOffset = this->m_character->GetShootPositionOffset();
		pitch = GetClipBlendFromTarget(characterMatrix, targetPosition, shootOffset);
	} else {
		pitch = (losPitch - g_fMinAimPitchAngle) / (g_fMaxAimPitchAngle - g_fMinAimPitchAngle);
	}
	MAreal clipTime;
	if ((this->m_data->m_p_target).m_pPointer->IsValid()) {
		MAm4 characterMatrix = this->m_character->GetMatrix();
		MAv4 targetPosition = (this->m_data->m_p_target).m_pPointer->GetPosition();
		MAv4 &shootOffset = this->m_character->GetShootPositionOffset();
		clipTime = GetClipTimeFromTarget(characterMatrix, targetPosition, shootOffset);
	} else {
		MAm4 characterMatrix = this->m_character->GetMatrix();
		MAv4 lineOfSight = this->m_character->GetLineOfSight();
		clipTime = GetClipTimeFromDirection(characterMatrix, lineOfSight);
	}
	float time = 0.5f;
	if (clipTime != -256.0f) {
		time = clipTime;
	}
	float blendPitch = 0.0f;
	if (0.0f <= pitch) {
		blendPitch = (pitch < 1.0f) ? pitch : 1.0f;
	}
	float blendTime = 0.0f;
	if (0.0f <= time) {
		blendTime = (time < 1.0f) ? time : 1.0f;
	}
	if (!(this->m_data->m_p_target).m_pPointer->IsValid()) {
		blendPitch = 1.0f - blendPitch;
	}
	if (1.0f < blendPitch) {
		blendPitch = 1.0f;
	}
	if (blendPitch < 0.0f) {
		blendPitch = 0.0f;
	}
	float blend[2];
	blend[0] = 1.0f - blendPitch;
	blend[1] = blendPitch;
	this->m_data->m_overlayAnim.SetNormalisedClipBlends(blend, 2, false, true);
	this->m_data->m_overlayAnim.SetInputDrivenClipTime(blendTime, 0, true);
	this->m_data->m_overlayAnim.SetInputDrivenClipTime(blendTime, 1, true);
}

// 0x245cf8 InCarStateMachine::PlayBindPoseAnim
void InCarStateMachine::PlayBindPoseAnim() {
	eAnimType bindPose = eAnimType_Bind;
	uint32 hash = GetBestHashCode(eCharAnimType_GenericCharacter, this->m_data->m_skinGenericAnimType,
	                              None, eWeaponAnimType_None, eCharPositionType_GenericPosition,
	                              bindPose, false);
	if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		this->m_data->m_fullBodyAnim.EnableTimerUpdates();
		(this->m_data->m_piAnimControl).m_pPointer->StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	CharacterData *data = this->m_data;
	HAnimControl *animControl = (data->m_piAnimControl).m_pPointer;
	AnimLib__Id id(hash);
	HAnimInstance played = animControl->PlayAnimation(id, _17InCarStateMachine_s_fullSlot, -1.0f);
	data->m_fullBodyAnim = played;
	if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	} else {
		this->m_data->m_fullBodyAnimType = bindPose;
	}
}

// 0x245e30 InCarStateMachine::PlayFullBodyAnim
void InCarStateMachine::PlayFullBodyAnim(eAnimType anim, bool bReset) {
	CharacterData *data = this->m_data;
	AnimLib__Id id((uint32)0);
	if (data->m_animDriveType != None) {
		uint32 hash = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                              data->m_animDriveType, data->m_weaponAnimType,
		                              data->m_animPositionType, anim, false);
		id.m_hashedName = hash;
	}
	HAnimControl *animControl = (this->m_data->m_piAnimControl).m_pPointer;
	if (animControl != nullptr) {
		StopFullBodyAnim();
		if ((uint32)id == 0) {
			PlayBindPoseAnim();
		} else {
			data = this->m_data;
			float blendIn = bReset ? 0.0f : -1.0f;
			HAnimInstance played = animControl->PlayAnimation(id, _17InCarStateMachine_s_fullSlot, blendIn);
			data->m_fullBodyAnim = played;
			if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
				this->m_data->m_fullBodyAnimType = eAnimType_Undef;
				PlayBindPoseAnim();
			} else {
				this->m_data->m_fullBodyAnimType = anim;
			}
		}
	}
}

// 0x245fb8 InCarStateMachine::PlayFullBodyAnimAtAlpha
void InCarStateMachine::PlayFullBodyAnimAtAlpha(eAnimType anim, MAreal alpha, MAreal blendDuration) {
	CharacterData *data = this->m_data;
	AnimLib__Id id((uint32)0);
	if (data->m_animDriveType != None) {
		id.m_hashedName = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                                  data->m_animDriveType, data->m_weaponAnimType,
		                                  data->m_animPositionType, anim, false);
	}
	if ((uint32)id == 0) {
		StopFullBodyAnim();
		PlayBindPoseAnim();
	}
	bool needsPlay = true;
	if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		HAnimClip clip = this->m_data->m_fullBodyAnim.GetClip(0);
		if (clip.GetId() == id) {
			needsPlay = false;
			if (this->m_data->m_fullBodyAnim.IsTimeDriven()) {
				this->m_data->m_fullBodyAnim.DisableTimerUpdates();
			}
		}
	}
	if (needsPlay) {
		PlayFullBodyAnim(anim, blendDuration == 0.0f);
		this->m_data->m_fullBodyAnim.DisableTimerUpdates();
		HAnimClip newClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(id);
		if (blendDuration == -1.0f) {
			if (newClip.GetBlendInTime() <= 0.0f) {
				this->m_data->m_fullBodyAnim.SetBlendIn(0.2f);
			}
		} else {
			this->m_data->m_fullBodyAnim.SetBlendIn(blendDuration);
		}
	}
	this->m_data->m_fullBodyAnim.SetInputDrivenClipTime(alpha, 0, blendDuration == 0.0f);
}

// 0x2462e8 InCarStateMachine::PlayOverlayAnim
void InCarStateMachine::PlayOverlayAnim(eAnimType anim, bool bTerminal, MAreal fBlendOut, MAreal fSpeed, MAreal fStart) {
	CharacterData *data = this->m_data;
	AnimLib__Id id((uint32)0);
	if (data->m_animDriveType != None) {
		id.m_hashedName = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                                  data->m_animDriveType, data->m_weaponAnimType,
		                                  data->m_animPositionType, anim, true);
	}
	HAnimControl *animControl = (this->m_data->m_piAnimControl).m_pPointer;
	StopOverlayAnim();
	if ((uint32)id == 0) {
		PlayBindPoseAnim();
		return;
	}
	if (bTerminal) {
		animControl->PlayTerminalAnimation(id, _17InCarStateMachine_s_overlaySlot, fSpeed, fStart);
		this->m_data->m_overlayAnim.__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	} else {
		data = this->m_data;
		HAnimInstance played = animControl->PlayAnimation(id, _17InCarStateMachine_s_overlaySlot, -1.0f);
		data->m_overlayAnim = played;
		if (this->m_data->m_overlayAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			this->m_data->m_overlayAnim.SetPlaybackSpeed(fSpeed);
			this->m_data->m_overlayAnim.SetClipTime(fStart);
		}
	}
	if (this->m_data->m_overlayAnim.IsUnstarted()) {
		this->m_data->m_overlayAnimType = eAnimType_None;
		PlayFullBodyAnim(eAnimType_StandardPose, false);
	} else {
		this->m_data->m_overlayAnimType = anim;
	}
}

// 0x246500 InCarStateMachine::ResetOverlayAnim
MAreal InCarStateMachine::ResetOverlayAnim() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal duration;
	// struct HAnimClip clip;
  HAnimControl *this_00;
  bool bVar1;
  uint32 uVar2;
  eAnimType eVar3;
  CharacterData *pCVar4;
  MAreal MVar5;
  float fVar6;
  float fVar7;
  HAnimClip clip;
  
  fVar7 = 0.0f;
  this_00 = (this->m_data->m_piAnimControl).m_pPointer;
  bVar1 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (!bVar1) {
    pCVar4 = this->m_data;
    eVar3 = eAnimType_Undef;
    goto LAB_002467c8;
  }
  fVar7 = 0.2f;
  bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  pCVar4 = this->m_data;
  if (bVar1) {
    bVar1 = ((HAnimInstance *)(&pCVar4->m_fullBodyAnim))->HAnimInstance::IsPlaying();
    if (bVar1) {
      fVar6 = 0.0f;
      MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetPlaybackSpeed();
      if ((MVar5 != fVar6) && (bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted(), !bVar1)) {
        clip = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClip(0);
        uVar2 = ((HAnimClip *)(&clip))->HAnimClip::GetFlags();
        if ((uVar2 & 6) == 0) {
          MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetPlaybackSpeed();
          if (fVar6 < MVar5) {
            MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
            if (MVar5 == -1.0f) goto LAB_002466bc;
            bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsPlayingForwards();
            if (!bVar1) goto LAB_00246664;
LAB_00246688:
            fVar7 = ((HAnimClip *)(&clip))->HAnimClip::GetDuration();
            MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
            fVar7 = fVar7 * (1.0f - MVar5);
          }
          else {
            MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
            if (MVar5 == -1.0f) {
LAB_002466bc:
              fVar7 = ((HAnimClip *)(&clip))->HAnimClip::GetDuration();
            }
            else {
              bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsPlayingForwards();
              if (!bVar1) goto LAB_00246688;
LAB_00246664:
              fVar7 = ((HAnimClip *)(&clip))->HAnimClip::GetDuration();
              MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
              fVar7 = fVar7 * MVar5;
            }
          }
          MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetPlaybackSpeed();
          fVar7 = fVar7 / ABS(MVar5);
        }
        else {
          uVar2 = ((HAnimClip *)(&clip))->HAnimClip::GetFlags();
          if ((uVar2 & 2) != 0) {
            fVar7 = ((HAnimClip *)(&clip))->HAnimClip::GetDuration();
            MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetPlaybackSpeed();
            fVar7 = (fVar7 / ABS(MVar5)) * 0.5f;
          }
        }
        ((HAnimClip *)(&clip))->~HAnimClip();
      }
    }
    if (0.2f < fVar7) {
      fVar7 = 0.2f;
    }
    if (fVar7 < 0.008333334f) {
      fVar7 = 0.008333334f;
    }
    pCVar4 = this->m_data;
  }
  bVar1 = ((HAnimInstance *)(&pCVar4->m_overlayAnim))->HAnimInstance::IsInputDriven();
  if (bVar1) {
    ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::EnableTimerUpdates();
    pCVar4 = this->m_data;
  }
  else {
    pCVar4 = this->m_data;
  }
  ((HAnimControl *)(this_00))->HAnimControl::RemoveAnimation(pCVar4->m_overlayAnim, fVar7);
  pCVar4 = this->m_data;
  eVar3 = eAnimType_None;
LAB_002467c8:
  pCVar4->m_overlayAnimType = eVar3;
  return fVar7;
}

// 0x2467f0 InCarStateMachine::PlayAdditiveAnim
MAreal InCarStateMachine::PlayAdditiveAnim(eAnimType anim, bool bTerminal, MAint additiveSlot, MAreal fSpeed, MAreal fStart) {
	MAreal duration = 0.0f;
	CharacterData *data = this->m_data;
	AnimLib__Id id((uint32)0);
	if (data->m_animDriveType != None) {
		id.m_hashedName = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                                  data->m_animDriveType, data->m_weaponAnimType,
		                                  data->m_animPositionType, anim, true);
	}
	HAnimControl *animControl = (this->m_data->m_piAnimControl).m_pPointer;
	if (animControl == nullptr) {
		return 0.0f;
	}
	StopAdditiveAnim(_17InCarStateMachine_s_additiveSlot);
	if ((uint32)id != 0) {
		if (bTerminal) {
			animControl->PlayTerminalAnimation(id, additiveSlot, fSpeed, fStart);
			this->m_data->m_additiveAnim.__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		} else {
			data = this->m_data;
			HAnimInstance played = animControl->PlayAnimation(id, additiveSlot, -1.0f);
			data->m_additiveAnim = played;
			if (this->m_data->m_additiveAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
				this->m_data->m_additiveAnim.SetPlaybackSpeed(fSpeed);
				this->m_data->m_additiveAnim.SetClipTime(fStart);
			}
		}
		HAnimClip clip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(id);
		if (clip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
			duration = clip.GetDuration();
			this->m_data->m_additiveAnimType = anim;
		} else {
			duration = 0.0f;
			this->m_data->m_additiveAnimType = eAnimType_Undef;
		}
	}
	return duration;
}

// 0x246a40 InCarStateMachine::PlayBreatheAdditiveAnim
MAreal InCarStateMachine::PlayBreatheAdditiveAnim(eAnimType anim, bool bTerminal, MAint additiveSlot, MAreal fSpeed, MAreal fStart) {
	MAreal duration = 0.0f;
	CharacterData *data = this->m_data;
	AnimLib__Id id((uint32)0);
	if (data->m_animDriveType != None) {
		id.m_hashedName = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                                  data->m_animDriveType, data->m_weaponAnimType,
		                                  data->m_animPositionType, anim, true);
	}
	HAnimControl *animControl = (this->m_data->m_piAnimControl).m_pPointer;
	if (animControl == nullptr) {
		return 0.0f;
	}
	StopBreatheAdditiveAnim(_17InCarStateMachine_s_breatheAdditiveSlot);
	if ((uint32)id != 0) {
		if (bTerminal) {
			animControl->PlayTerminalAnimation(id, additiveSlot, fSpeed, fStart);
			this->m_data->m_additiveAnim.__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		} else {
			data = this->m_data;
			HAnimInstance played = animControl->PlayAnimation(id, additiveSlot, -1.0f);
			data->m_breatheAdditiveAnim = played;
		}
		HAnimClip clip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(id);
		if (clip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
			duration = clip.GetDuration();
			this->m_data->m_breatheAdditiveAnimType = anim;
		} else {
			duration = 0.0f;
			this->m_data->m_breatheAdditiveAnimType = eAnimType_Undef;
		}
	}
	return duration;
}

// 0x246e08 InCarStateMachine::InCarStateMachine
InCarStateMachine::InCarStateMachine() {
  (this->m_vAimMinBound).m_Vector.v[1] = 0.0f;
  (this->m_vAimMinBound).m_Vector.v[0] = 0.0f;
  (this->m_vAimMaxBound).m_Vector.v[1] = 0.0f;
  (this->m_vAimMaxBound).m_Vector.v[0] = 0.0f;
  this->m_data = nullptr;
  this->m_character = nullptr;
}

// 0x246e28 InCarStateMachine::~InCarStateMachine
InCarStateMachine::~InCarStateMachine() {
  this->m_data = nullptr;
  this->m_character = nullptr;
  return;
}

// 0x246e58 InCarStateMachine::StepMode
void InCarStateMachine::StepMode(eMode m) {
  if (eMode_Dead < m) goto override_jmp_00246e80_case_0;
                    /* WARNING: Switch is manually overridden */
  switch(m) {
  case eMode_Idle:
    this->IdleMode();
    break;
  case eMode_Drive:
    this->DriveMode();
    break;
  case eMode_Mission:
    this->MissionMode();
    break;
  case eMode_DrawWeapon:
    this->DrawWeaponMode();
    break;
  case eMode_HolsterWeapon:
    this->HolsterWeaponMode();
    break;
  case eMode_ReloadWeapon:
    this->ReloadWeaponMode();
    break;
  case eMode_Death:
    this->DeathMode();
    break;
  case eMode_Dead:
    this->DeadMode();
  case eMode_None:
override_jmp_00246e80_case_0:
  }
  return;
}

// 0x246f10 InCarStateMachine::StepOverlayMode
void InCarStateMachine::StepOverlayMode(eOverlayMode o) {
  if (eOverlayMode_ReloadWeapon < o) goto override_jmp_00246f38_case_0;
                    /* WARNING: Switch is manually overridden */
  switch(o) {
  case eOverlayMode_Idle:
    this->OverlayIdleMode();
    break;
  case eOverlayMode_Mission:
    this->OverlayMissionMode();
    break;
  case eOverlayMode_CloseDoor:
    this->CloseDoorMode();
    break;
  case eOverlayMode_Shunt:
    this->OverlayShuntMode();
    break;
  case eOverlayMode_AimWeapon:
    this->AimWeaponMode();
    break;
  case eOverlayMode_TargetWeapon:
    this->TargetWeaponMode();
    break;
  case eOverlayMode_ShootWeapon:
    this->ShootWeaponMode();
    break;
  case eOverlayMode_SwapWeapon:
    this->SwapWeaponMode();
    break;
  case eOverlayMode_ReloadWeapon:
    this->ReloadWeaponMode();
  case eOverlayMode_None:
override_jmp_00246f38_case_0:
  }
  return;
}

// 0x246fd8 InCarStateMachine::StepAdditiveMode
void InCarStateMachine::StepAdditiveMode(eAdditiveMode a, MAint additiveMode) {
	// locals in the PS2 build (incl. inlined callees):
	// MAint additiveMode;
  MAint additiveSlot;
  bool bVar1;
  
  if (a == eAdditiveMode_Breathe) {
    this->BreatheMode();
  }
  else if ((1 < (int)a) && (a == eAdditiveMode_Recoil)) {
    bVar1 = (&this->m_data->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      bVar1 = ((HAnimInstance *)(&this->m_data->m_additiveAnim))->IsFinished();
      additiveSlot = _17InCarStateMachine_s_additiveSlot;
      if (bVar1) {
        this->m_additiveMode[additiveMode] = eAdditiveMode_None;
        this->StopAdditiveAnim(additiveSlot);
      }
    }
    else {
      this->m_additiveMode[additiveMode] = eAdditiveMode_None;
    }
  }
  return;
}

// 0x247090 InCarStateMachine::ResetAdditiveModes
void InCarStateMachine::ResetAdditiveModes() {
  this->m_additiveMode[1] = eAdditiveMode_None;
  this->m_additiveMode[0] = eAdditiveMode_None;
  return;
}

// 0x2470a0 InCarStateMachine::NeedToStepCharacter
bool InCarStateMachine::NeedToStepCharacter() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_overlayMode != eOverlayMode_None) || (eMode_Drive < this->m_mode)) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x2470c8 InCarStateMachine::IsShooting
bool InCarStateMachine::IsShooting() {
  bool bVar1;
  
  bVar1 = false;
  if ((uint)(this->m_overlayMode - eOverlayMode_AimWeapon) < 2) {
    bVar1 = this->m_additiveMode[0] == eAdditiveMode_Recoil;
  }
  return bVar1;
}

// 0x2470f8 InCarStateMachine::IsStrafing
bool InCarStateMachine::IsStrafing() {
  return this->m_overlayMode == eOverlayMode_TargetWeapon;
}

// 0x247108 InCarStateMachine::IsAiming
bool InCarStateMachine::IsAiming() {
  return this->m_overlayMode == eOverlayMode_AimWeapon;
}

// 0x247118 InCarStateMachine::CanTargetPosition
bool InCarStateMachine::CanTargetPosition(struct MAm4 &m, MAv4ref position, MAv4ref offset, bool bState) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fTarget;
	auto *m__p = &m;
  unsigned __int128 auVar1;
  bool bVar2;
  MAreal MVar3;
  float fTarget;
  
  auVar1 = (unsigned __int128)0x0;
  if (((!bState) || (this->m_overlayMode == eOverlayMode_TargetWeapon)) || (bVar2 = false, this->m_overlayMode == eOverlayMode_AimWeapon)) {
    MVar3 = this->GetClipTimeFromTarget(*(m__p), position, offset);
    bVar2 = false;
    if (MVar3 != -256.0f) {
      fTarget = 0.0f;
      if (MVar3 < 0.0f) {
        return false;
      }
      if (MVar3 <= 1.0f) {
        MVar3 = this->GetClipBlendFromTarget(*(m__p), AP_VEC<MAv4ref>((auVar1 | (unsigned __int128)position.m_Vector)), AP_VEC<MAv4ref>((auVar1 | (unsigned __int128)offset.m_Vector)));
        bVar2 = false;
        if ((fTarget <= MVar3) && (MVar3 <= 1.0f)) {
          bVar2 = true;
        }
      }
    }
  }
  return bVar2;
}

// 0x247228 InCarStateMachine::SetDriveMode
void InCarStateMachine::SetDriveMode(bool bReset) {
  (this->m_data->m_animState).m_condition = eACond_Sitting;
  (this->m_data->m_animState).m_state = eAState_Drive;
  if (bReset) {
    this->PlayFullBodyAnimAtAlpha(eAnimType_SteerForwards, 0.5f, 0.0f);
  }
  if (this->m_doorAngle == 0.0f) {
    this->StopOverlayAnim();
    this->ResetOverlayTimer();
    this->m_overlayMode = eOverlayMode_None;
    this->m_mode = eMode_Drive;
  }
  else {
    this->m_mode = eMode_Drive;
  }
  return;
}

// 0x2472c0 InCarStateMachine::MissionMode
void InCarStateMachine::MissionMode() {
  bool bVar1;
  
  bVar1 = ((CCharacter *)(this->m_character))->StillPlayingMissionAnimations();
  if ((!bVar1) && (bVar1 = ((CCharacter *)(this->m_character))->ShouldPlayNewMissionAnimations(), !bVar1)) {
    this->ResetFullBodyAnim();
    this->ResetOverlayAnim();
    bVar1 = ((CCharacter *)(this->m_character))->ValidWeapon();
    if (bVar1) {
      this->DrawWeapon();
    }
    else if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
      (this->m_data->m_animState).m_condition = eACond_Sitting;
      (this->m_data->m_animState).m_state = eAState_Drive;
      if (this->m_doorAngle == 0.0f) {
        this->StopOverlayAnim();
        this->ResetOverlayTimer();
        this->m_overlayMode = eOverlayMode_None;
        this->m_mode = eMode_Drive;
      }
      else {
        this->m_mode = eMode_Drive;
      }
    }
    else {
      this->SetIdleMode(false);
    }
  }
  return;
}

// 0x247398 InCarStateMachine::OverlayMissionMode
void InCarStateMachine::OverlayMissionMode() {
  return;
}

// 0x2473a0 InCarStateMachine::CanDrawWeapon
bool InCarStateMachine::CanDrawWeapon() {
  switch(this->m_data->m_animDriveType) {
  case SportsCar:
  case Sedan:
  case Pickup:
  case Truck:
  case Generic:
  case FWD:
    return true;
  default:
    return false;
  }
}

// 0x2473e0 InCarStateMachine::IsWeaponRequested
bool InCarStateMachine::IsWeaponRequested() {
  return (this->m_nextWeapon).m_pPointer != nullptr;
}

// 0x2473f0 InCarStateMachine::CanUseWeapon
bool InCarStateMachine::CanUseWeapon() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bUsingWeapon;
  CharacterData *data;
  bool bUsingWeapon;
  
  data = this->m_data;
  if (data->m_animPositionType == eCharPositionType_Driver) {
    bUsingWeapon = data->m_fullBodyAnimType == eAnimType_SteerForwardsReverse;
  }
  else if ((data->m_fullBodyAnimType == eAnimType_DrawGun) || (bUsingWeapon = false, data->m_fullBodyAnimType == eAnimType_DrawnGunPose)) {
    bUsingWeapon = true;
  }
  if (!bUsingWeapon) {
    return bUsingWeapon;
  }
  if (this->m_bWeaponTimerOn != true) {
    return true;
  }
  if (this->m_bOverlayTimerOn != true) {
    if (this->m_bOverlayTimerOn != false) {
      return false;
    }
    if (1u < (uint)(this->m_overlayMode - eOverlayMode_SwapWeapon)) {
      return false;
    }
  }
  return true;
}

// 0x247488 InCarStateMachine::IsWeaponChanging
bool InCarStateMachine::IsWeaponChanging() {
  return (uint)(this->m_overlayMode - eOverlayMode_SwapWeapon) < 2;
}

// 0x247498 InCarStateMachine::CancelTargetWeapon
void InCarStateMachine::CancelTargetWeapon() {
  if (this->m_overlayMode != eOverlayMode_None) {
    if (this->m_overlayMode == eOverlayMode_TargetWeapon) {
      this->ResetTargetWeapon();
      this->m_overlayMode = eOverlayMode_None;
      this->ResetOverlayAnim();
    }
    else {
      this->ResetTargetWeapon();
      this->m_overlayMode = eOverlayMode_None;
      this->ResetOverlayAnim();
    }
  }
  return;
}

// 0x247500 InCarStateMachine::TargetWeapon
void InCarStateMachine::TargetWeapon() {
  if (this->m_overlayMode != eOverlayMode_TargetWeapon) {
    this->AimWeapon();
    this->m_overlayMode = eOverlayMode_TargetWeapon;
  }
  return;
}

// 0x247548 InCarStateMachine::TargetWeaponMode
void InCarStateMachine::TargetWeaponMode() {
  this->AimWeaponMode();
  return;
}

// 0x247568 InCarStateMachine::ResetTargetWeapon
void InCarStateMachine::ResetTargetWeapon() {
  this->ResetOverlayTimer();
  return;
}

// 0x247588 InCarStateMachine::SwapWeaponMode
void InCarStateMachine::SwapWeaponMode() {
  bool bVar1;
  
  bVar1 = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->IsFinished();
  if (bVar1) {
    this->ResetOverlayAnim();
    this->m_overlayMode = eOverlayMode_None;
    this->m_bReload = false;
    bVar1 = ((CCharacter *)(this->m_character))->ValidWeapon();
    if (bVar1) {
      bVar1 = ((CTarget *)((this->m_data->m_p_target).m_pPointer))->IsValid();
      if (bVar1) {
        if (this->m_overlayMode != eOverlayMode_TargetWeapon) {
          this->AimWeapon();
          this->m_overlayMode = eOverlayMode_TargetWeapon;
        }
      }
      else {
        this->AimWeapon();
      }
    }
  }
  return;
}

// 0x247620 InCarStateMachine::IsReloading
bool InCarStateMachine::IsReloading() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CWeapon *p;
  bool bVar1;
  
  bVar1 = ((CCharacter *)(this->m_character))->ValidWeapon();
  if (bVar1) {
    if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
      bVar1 = false;
      if (this->m_overlayMode == eOverlayMode_SwapWeapon) {
        if ((CWeapon *)(this->m_nextWeapon).m_pPointer == &this->m_data->m_realWeapon) {
          bVar1 = true;
        }
        else {
          if (this->m_bReload != true) {
            return false;
          }
          bVar1 = true;
        }
      }
    }
    else {
      bVar1 = this->m_overlayMode == eOverlayMode_ReloadWeapon;
    }
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

// 0x2476a8 InCarStateMachine::IsHolstering
bool InCarStateMachine::IsHolstering() {
  return this->m_mode == eMode_HolsterWeapon;
}

// 0x2476b8 InCarStateMachine::DeadMode
void InCarStateMachine::DeadMode() {
  return;
}

// 0x2476c0 DoorPanelFromPosition
ePartSubType DoorPanelFromPosition(eCharPositionType ePosition) {
	// locals in the PS2 build (incl. inlined callees):
	// ePartSubType doorPanel;
  if (ePosition == eCharPositionType_FrontRight) {
    return PST_FRDOOR;
  }
  if (ePosition < eCharPositionType_RearLeft) {
    if (ePosition == eCharPositionType_Driver) {
      return PST_FLDOOR;
    }
  }
  else {
    if (ePosition == eCharPositionType_RearLeft) {
      return PST_BLDOOR;
    }
    if (ePosition == eCharPositionType_RearRight) {
      return PST_BRDOOR;
    }
  }
  return PST_NONE;
}

// 0x247720 InCarStateMachine::SetOverlayIdleMode
void InCarStateMachine::SetOverlayIdleMode() {
  this->m_overlayMode = eOverlayMode_Idle;
  this->ResetOverlayTimer();
  this->OverlayIdleMode();
  return;
}

// 0x247758 InCarStateMachine::SetBreatheMode
void InCarStateMachine::SetBreatheMode() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fClipStart;
  MAreal newAlpha;
  bool bVar1;
  MAreal maRand2;
  
  if (this->m_additiveMode[1] != eAdditiveMode_Breathe) {
    this->PlayBreatheAdditiveAnim(eAnimType_Breathing, false, _17InCarStateMachine_s_breatheAdditiveSlot, 1.0f, 0.0f);
    bVar1 = (&this->m_data->m_breatheAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      maRand2 = maRand();
      newAlpha = 0.8f;
      if (maRand2 <= 0.8f) {
        newAlpha = BITCAST(MAreal,BITCAST(int,maRand2) * (uint)(0.0f < maRand2));
      }
      ((HAnimInstance *)(&this->m_data->m_breatheAdditiveAnim))->SetClipTime(newAlpha);
    }
    this->m_additiveMode[1] = eAdditiveMode_Breathe;
  }
  return;
}

// 0x247818 InCarStateMachine::SetOverlayShuntMode
void InCarStateMachine::SetOverlayShuntMode(MAreal fAnimSpeed, bool bAiming) {
	if (this->m_overlayMode == eOverlayMode_Shunt) {
		return;
	}
	if (fAnimSpeed <= -3.4028235e38f) {
		return;
	}
	eAnimType anim;
	if (bAiming) {
		if (fAnimSpeed <= 0.0f) {
			if (fAnimSpeed < 0.0f) {
				PlayOverlayAnim(eAnimType_AimShuntRear, false, 0.2f, -fAnimSpeed, 0.0f);
			}
			this->m_overlayMode = eOverlayMode_Shunt;
			ResetOverlayTimer();
			return;
		}
		anim = eAnimType_AimShunt;
	} else {
		anim = eAnimType_Shunt;
		if (fAnimSpeed <= 0.0f) {
			if (0.0f <= fAnimSpeed) {
				this->m_overlayMode = eOverlayMode_Shunt;
				ResetOverlayTimer();
				return;
			}
			fAnimSpeed = -fAnimSpeed;
			anim = eAnimType_ShuntRear;
		}
	}
	PlayOverlayAnim(anim, false, 0.2f, fAnimSpeed, 0.0f);
	this->m_overlayMode = eOverlayMode_Shunt;
	ResetOverlayTimer();
}

// 0x247930 InCarStateMachine::ShootWeaponMode
void InCarStateMachine::ShootWeaponMode() {
  this->AimWeaponMode();
  this->m_overlayMode = eOverlayMode_AimWeapon;
  return;
}

// 0x247968 InCarStateMachine::CancelAimWeapon
void InCarStateMachine::CancelAimWeapon() {
  if (this->m_overlayMode != eOverlayMode_None) {
    if (this->m_overlayMode == eOverlayMode_TargetWeapon) {
      this->ResetTargetWeapon();
      this->m_overlayMode = eOverlayMode_None;
      this->ResetOverlayAnim();
    }
    else {
      this->ResetTargetWeapon();
      this->m_overlayMode = eOverlayMode_None;
      this->ResetOverlayAnim();
    }
  }
  return;
}

// 0x2479d0 InCarStateMachine::ResetTimer
void InCarStateMachine::ResetTimer() {
  this->m_fTimer = 0.0f;
  this->m_fTimerTarget = -1.0f;
  this->m_bTimerOn = false;
  return;
}

// 0x2479e8 InCarStateMachine::ResetOverlayTimer
void InCarStateMachine::ResetOverlayTimer() {
  this->m_bOverlayTimerOn = false;
  this->m_fOverlayTimerTarget = -1.0f;
  this->m_fOverlayTimer = 0.0f;
  return;
}

// 0x247a00 InCarStateMachine::ResetAdditiveTimer
void InCarStateMachine::ResetAdditiveTimer() {
  this->m_fAdditiveTimer = 0.0f;
  this->m_fAdditiveTimerTarget = -1.0f;
  this->m_bAdditiveTimerOn = false;
  return;
}

// 0x247a18 InCarStateMachine::ResetDoorTimer
void InCarStateMachine::ResetDoorTimer() {
  this->m_fdoorTimer = 0.0f;
  this->m_fdoorTimerTarget = -1.0f;
  this->m_bdoorTimerOn = false;
  return;
}

// 0x247a30 InCarStateMachine::SetDoorTimer
void InCarStateMachine::SetDoorTimer(MAreal fTimerTarget) {
  if (fTimerTarget < 0.0f) {
    this->m_fdoorTimer = 0.0f;
    this->m_fdoorTimerTarget = -1.0f;
    this->m_bdoorTimerOn = false;
    return;
  }
  this->m_fdoorTimerTarget = fTimerTarget;
  this->m_bdoorTimerOn = true;
  this->m_fdoorTimer = 0.0f;
  return;
}

// 0x247a78 InCarStateMachine::GetIDForAnim
struct AnimLib__Id InCarStateMachine::GetIDForAnim(eAnimType animType, bool overlay) {
	CharacterData *data = this->m_data;
	AnimLib__Id id((uint32)0);
	if (data->m_animDriveType != None) {
		id.m_hashedName = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                                  data->m_animDriveType, data->m_weaponAnimType,
		                                  data->m_animPositionType, animType, overlay);
	}
	return id;
}

// 0x247b00 InCarStateMachine::ResetFullBodyAnim
void InCarStateMachine::ResetFullBodyAnim() {
  HAnimControl *this_00;
  bool bVar1;
  eAnimType eVar2;
  CharacterData *pCVar3;
  
  this_00 = (this->m_data->m_piAnimControl).m_pPointer;
  if (this_00 != (HAnimControl *)0x0) {
    bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)(this_00))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
      pCVar3 = this->m_data;
      eVar2 = eAnimType_None;
    }
    else {
      pCVar3 = this->m_data;
      eVar2 = eAnimType_Undef;
    }
    pCVar3->m_fullBodyAnimType = eVar2;
  }
  return;
}

// 0x247b70 InCarStateMachine::StopFullBodyAnim
void InCarStateMachine::StopFullBodyAnim() {
  HAnimControl *this_00;
  bool bVar1;
  eAnimType eVar2;
  CharacterData *pCVar3;
  
  this_00 = (this->m_data->m_piAnimControl).m_pPointer;
  if (this_00 != (HAnimControl *)0x0) {
    bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)(this_00))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
      pCVar3 = this->m_data;
      eVar2 = eAnimType_None;
    }
    else {
      pCVar3 = this->m_data;
      eVar2 = eAnimType_Undef;
    }
    pCVar3->m_fullBodyAnimType = eVar2;
  }
  return;
}

// 0x247be0 InCarStateMachine::StopOverlayAnim
void InCarStateMachine::StopOverlayAnim() {
  HAnimControl *this_00;
  bool bVar1;
  eAnimType eVar2;
  CharacterData *pCVar3;
  
  this_00 = (this->m_data->m_piAnimControl).m_pPointer;
  bVar1 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar1) {
    ((HAnimControl *)(this_00))->HAnimControl::StopAnimation(this->m_data->m_overlayAnim);
    pCVar3 = this->m_data;
    eVar2 = eAnimType_None;
  }
  else {
    pCVar3 = this->m_data;
    eVar2 = eAnimType_Undef;
  }
  pCVar3->m_overlayAnimType = eVar2;
  return;
}

// 0x247c48 InCarStateMachine::StopAdditiveAnim
void InCarStateMachine::StopAdditiveAnim(MAint additiveSlot) {
  HAnimControl *this_00;
  bool bVar1;
  eAnimType eVar2;
  CharacterData *pCVar3;
  
  this_00 = (this->m_data->m_piAnimControl).m_pPointer;
  if (this_00 != (HAnimControl *)0x0) {
    bVar1 = (&this->m_data->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)(this_00))->HAnimControl::StopAnimation(this->m_data->m_additiveAnim);
      pCVar3 = this->m_data;
      eVar2 = eAnimType_None;
    }
    else {
      pCVar3 = this->m_data;
      eVar2 = eAnimType_Undef;
    }
    pCVar3->m_additiveAnimType = eVar2;
  }
  return;
}

// 0x247cb8 InCarStateMachine::ResetAdditiveAnim
void InCarStateMachine::ResetAdditiveAnim() {
  HAnimControl *this_00;
  bool bVar1;
  eAnimType eVar2;
  CharacterData *pCVar3;
  
  this_00 = (this->m_data->m_piAnimControl).m_pPointer;
  if (this_00 != (HAnimControl *)0x0) {
    bVar1 = (&this->m_data->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)(this_00))->HAnimControl::RemoveAnimation(this->m_data->m_additiveAnim, 0.2f);
      pCVar3 = this->m_data;
      eVar2 = eAnimType_None;
    }
    else {
      pCVar3 = this->m_data;
      eVar2 = eAnimType_Undef;
    }
    pCVar3->m_additiveAnimType = eVar2;
  }
  return;
}

// 0x247d30 InCarStateMachine::StopBreatheAdditiveAnim
void InCarStateMachine::StopBreatheAdditiveAnim(MAint additiveSlot) {
  HAnimControl *this_00;
  bool bVar1;
  eAnimType eVar2;
  CharacterData *pCVar3;
  
  this_00 = (this->m_data->m_piAnimControl).m_pPointer;
  if (this_00 != (HAnimControl *)0x0) {
    bVar1 = (&this->m_data->m_breatheAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)(this_00))->HAnimControl::StopAnimation(this->m_data->m_breatheAdditiveAnim);
      pCVar3 = this->m_data;
      eVar2 = eAnimType_None;
    }
    else {
      pCVar3 = this->m_data;
      eVar2 = eAnimType_Undef;
    }
    pCVar3->m_breatheAdditiveAnimType = eVar2;
  }
  return;
}

// 0x247da0 InCarStateMachine::ResetBreatheAdditiveAnim
void InCarStateMachine::ResetBreatheAdditiveAnim() {
  HAnimControl *this_00;
  bool bVar1;
  uint32 uVar2;
  eAnimType eVar3;
  CharacterData *pCVar4;
  HAnimClip aHStack_30 [4];
  
  this_00 = (this->m_data->m_piAnimControl).m_pPointer;
  if (this_00 != (HAnimControl *)0x0) {
    bVar1 = (&this->m_data->m_breatheAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      aHStack_30[0] = ((HAnimInstance *)(&this->m_data->m_breatheAdditiveAnim))->HAnimInstance::GetClip(0);
      uVar2 = ((HAnimClip *)(aHStack_30))->HAnimClip::GetFlags();
      ((HAnimClip *)(aHStack_30))->~HAnimClip();
      if ((uVar2 & 2) == 0) {
        ((HAnimControl *)(this_00))->HAnimControl::RemoveAnimation(this->m_data->m_breatheAdditiveAnim, 0.2f);
        pCVar4 = this->m_data;
      }
      else {
        ((HAnimControl *)(this_00))->HAnimControl::StopAnimation(this->m_data->m_breatheAdditiveAnim);
        pCVar4 = this->m_data;
      }
      eVar3 = eAnimType_None;
    }
    else {
      pCVar4 = this->m_data;
      eVar3 = eAnimType_Undef;
    }
    pCVar4->m_breatheAdditiveAnimType = eVar3;
  }
  return;
}

