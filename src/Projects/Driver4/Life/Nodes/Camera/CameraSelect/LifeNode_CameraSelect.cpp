// STATUS: PORTED untested: 0x1cbec0(ActivateFPSCam: PS2 crashes on random inputs; reviewed twice: CreateObject(Camera_FPS), GetFactoryName, m_Camera=ptr, Initialise() -> false: SHamsterDelete + null, true: SetOverrideCamera(cam,0))
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Camera/CameraSelect/LifeNode_CameraSelect.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Camera/CameraSelect/LifeNode_CameraSelect.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <math.h>

// 0x1cb7b0 CLifeNode_CameraSelect::OnInitialise
void CLifeNode_CameraSelect::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal duration;
	// MAreal blendTime;
	// float speedTemp;
	// blendTime / duration / speedTemp are consecutive stack slots (uninitialised on the PS2: stay zero if GetScalar fails)
	float scalars[3] = {0.0f, 0.0f, 0.0f};
	CLifePropertyStream *props = propertiesStream.m_pPointer;
	m_cameraType = -1;
	props->GetEnum((char *)"Camera Type", m_cameraType);
	props->GetActor((char *)"Target", m_targetActor);
	props->GetEnum((char *)"Vehicle Position", m_vehiclePosition);
	props->GetScalar((char *)"Blend From Time", scalars[0]);
	props->GetScalar((char *)"Duration", scalars[1]);
	m_fSpeed = 1.0f;
	scalars[2] = 1.0f;
	if (props->GetScalar((char *)"Speed", scalars[2])) {
		if (scalars[2] <= 0.0f) {
			scalars[2] = 1.0f;
		}
		m_fSpeed = scalars[2];
	}
	props->GetScalar((char *)"Zoom", m_fZoom);
	props->GetScalar((char *)"Motion Blur", m_fMotionBlur);
	m_Camera.m_pPointer = nullptr;
	m_steps = 0;
	float blendScaled = vu0_mul(scalars[0], 120.0f);
	float durationScaled = vu0_mul(scalars[1], 120.0f);
	m_blendSteps = (int)blendScaled;
	m_stepsToDeath = (int)durationScaled;
}

// 0x1cb900 CLifeNode_CameraSelect::OnEnable
void CLifeNode_CameraSelect::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  int iVar1;
  bool bVar2;
  GameCamera *pGVar3;
  
  bVar2 = (this)->IsEnabled();
  if (!bVar2) {
    iVar1 = this->m_cameraType;
    if (iVar1 == 4) {
      pGVar3 = GameCamera::GetInstance();
      ((GameCamera *)(pGVar3))->GameCamera::SetOverrideCamera(CAutoPtr_ICamera_int_{(decltype(CAutoPtr_ICamera_int_::m_pPointer))(0x0)}, 0);
      pGVar3 = GameCamera::GetInstance();
      ((GameCamera *)(pGVar3))->GameCamera::SetIGCSFovMultiplier(1.0f);
      speed__SetMasterSpeedMultiplier(1.0f);
    }
    else if (iVar1 == 3) {
      ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::EnableOverlays(false);
      ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::EnableOverheadMap(false);
      this->ActivateThrillCam();
    }
    else {
      if (iVar1 == 2) {
        this->ActivateVehicleCam();
      }
      else {
        if (iVar1 != 1) {
          if (iVar1 == 5) {
            this->ActivateFPSCam();
            pGVar3 = GameCamera::GetInstance();
            ((GameCamera *)(pGVar3))->GameCamera::SetIGCSFovMultiplier(this->m_fZoom);
            speed__SetMasterSpeedMultiplier(this->m_fSpeed);
            return;
          }
          return;
        }
        this->ActivateCameraActor();
      }
      pGVar3 = GameCamera::GetInstance();
      ((GameCamera *)(pGVar3))->GameCamera::SetIGCSFovMultiplier(this->m_fZoom);
      speed__SetMasterSpeedMultiplier(this->m_fSpeed);
    }
  }
  return;
}

// 0x1cba50 CLifeNode_CameraSelect::OnDisable
void CLifeNode_CameraSelect::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
  GameCamera *this_00;
  void_hamster__SHamsterDelete d;
  
  this->m_steps = 0;
  if ((this->m_Camera).m_pPointer != (ICamera *)0x0) {
    if ((this->m_cameraType == 3) && (g_bGameReloading == false)) {
      ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::EnableOverlays(true);
      ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::EnableOverheadMap(true);
    }
    this_00 = GameCamera::GetInstance();
    ((GameCamera *)(this_00))->GameCamera::SetOverrideCamera(CAutoPtr_ICamera_int_{(decltype(CAutoPtr_ICamera_int_::m_pPointer))(0x0)}, 0);
    d = void_hamster__SHamsterDelete();
    (&d)->operator()((this->m_Camera).m_pPointer);
    (this->m_Camera).m_pPointer = (ICamera *)0x0;
  }
  return;
}

// 0x1cbae8 CLifeNode_CameraSelect::ActivateThrillCam
void CLifeNode_CameraSelect::ActivateThrillCam() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeInstance_Vehicle_int_ piVehicleInst;
	// struct ILifeInstance_Vehicle *result;
	// struct ILifeActor *p;
	// struct ILifeInstance_Character *p;
	// struct ILifeInstance_Character *from;
	// struct CAutoPtr_const_IVehicleSpecification_int_ targetActorCharacterActorVehicleSpecificationPtr;
	// struct CAutoPtr_const_IHandlingInternal_int_ targetActorCharacterActorVehicleHandlingInternalPtr;
	// float fDistance;
	// struct MAm4 vehicleMatrix;
	// struct MAv4 pos;
	// MAreal z;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal result;
	// MAreal dummy;
	// creator_function_return_type p;
	if (m_targetActor.m_pPointer == nullptr) {
		return;
	}
	ICamera *camera;
	CAutoPtr_IQueryActorInterface_int_ stats = m_targetActor.m_pPointer->QueryInterface(EActorInterface_VehicleStats);
	if (stats.m_pPointer != nullptr) {
		CAutoPtr_IQueryActorInterface_int_ atom = m_targetActor.m_pPointer->QueryInterface(EActorInterface_Atom);
		ILifeInstance_Vehicle *vehicleInst = nullptr;
		if (atom.m_pPointer != nullptr) {
			vehicleInst = static_cast<ILifeInstance_Vehicle *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(atom.m_pPointer)));
		}
		if (vehicleInst == nullptr) {
			return;
		}
		CAutoPtr_IVehicle_int_ vehicle = vehicleInst->IVehiclePtr();
		if (vehicle.m_pPointer == nullptr) {
			return;
		}
		camera = camera__CreateThrillCam(CAutoPtr_const_IVehicle_int_{vehicle.m_pPointer}, m_fZoom, m_fMotionBlur, m_fSpeed, 0.0f);
	} else {
		if (m_targetActor.m_pPointer->hamsterFactoryType() != EFactoryType_LifeActor_Character) {
			return;
		}
		CLifeActor_Character *actor = (CLifeActor_Character *)m_targetActor.m_pPointer;
		if (actor->m_piCharacterInstance.m_pPointer == nullptr) {
			return;
		}
		CCharacter *character = actor->m_piCharacterInstance.m_pPointer->GetCharacter();
		if (character == nullptr) {
			return;
		}
		CAutoPtr_CLifeActor_Vehicle_int_ vehActor = actor->actorVehiclePtr();
		if (vehActor.m_pPointer == nullptr) {
			camera = camera__CreateCharacterThrillCam(CAutoPtr_const_ICharacter_int_{static_cast<ICharacter *>(character)}, m_fZoom, m_fMotionBlur, m_fSpeed, 0.0f);
		} else {
			if (vehActor.m_pPointer->m_piVehicleInstance.m_pPointer == nullptr) {
				return;
			}
			CAutoPtr_IVehicle_int_ vehicle = vehActor.m_pPointer->m_piVehicleInstance.m_pPointer->IVehiclePtr();
			if (vehicle.m_pPointer == nullptr) {
				return;
			}
			CAutoPtr_const_IVehicleSpecification_int_ piSpec = vehActor.m_pPointer->vehicleSpecificationPtr();
			CAutoPtr_const_IHandlingInternal_int_ piHandling = vehActor.m_pPointer->handlingInternalPtr();
			if (piSpec.m_pPointer == nullptr) {
				return;
			}
			if (piHandling.m_pPointer == nullptr) {
				return;
			}
			CVehicleSpecification *spec = (CVehicleSpecification *)piSpec.m_pPointer;
			uint32 bits0 = spec->GetHandlingParams()->m_TweakVals[0xf8].data;
			uint32 bits1 = spec->GetHandlingParams()->m_TweakVals[0xf9].data;
			uint32 bits2 = spec->GetHandlingParams()->m_TweakVals[0xfa].data;
			float tweak[4];
			memcpy(&tweak[0], &bits0, 4);
			memcpy(&tweak[1], &bits1, 4);
			memcpy(&tweak[2], &bits2, 4);
			tweak[3] = 0.0f;
			float camPos[4], offset4[4];
			memcpy(camPos, &spec->m_CameraPositions[1], 16);
			for (int i = 0; i < 4; i++) offset4[i] = vu0_add(camPos[i], tweak[i]);
			float sum = vu0_add(vu0_add(vu0_add(vu0_mul(offset4[0], offset4[0]), vu0_mul(offset4[1], offset4[1])), vu0_mul(offset4[2], offset4[2])), vu0_mul(offset4[3], offset4[3]));
			float fDistance = sqrtf(fabsf(sum)) * 6.0f;  // PS2 FPU: sqrt of |x|
			unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
			MAm4 vehicleMatrix = vehActor.m_pPointer->matrix(gameStepIndex);
			MAv4 velocityPerStep = vehActor.m_pPointer->m_positionChangePerGameStep;
			MAv4 position = vehActor.m_pPointer->position(gameStepIndex);
			PHobject *ignore = static_cast<IHandlingInternal *>(piHandling.m_pPointer)->GetPhysicsObject();
			float vel[4], objVel[4];
			memcpy(vel, &velocityPerStep, 16);
			for (int i = 0; i < 4; i++) objVel[i] = vu0_mul(vel[i], 120.0f);
			float matrixF[16];
			memcpy(matrixF, &vehicleMatrix, sizeof(matrixF));
			MAv4 forward, velocity;
			memcpy(&forward, &matrixF[8], 16);
			memcpy(&velocity, objVel, 16);
			MAv4 placed = camera__AutoPlaceCamera(position, forward, velocity, fDistance, ignore, EAutoPlaceCamera_IgnoreSmashables);
			CTrackingCamera *tracking = (CTrackingCamera *)hamster__CreateObject(EFactoryType_Camera_Tracking);
			hamster__GetFactoryName(EFactoryType_Camera_Tracking);
			CAutoPtr_const_IGetPosition_int_ piInterest;
			CAutoPtr_const_ILodHint_int_ piLOD;
			piInterest.m_pPointer = static_cast<IGetPosition *>(character);
			piLOD.m_pPointer = static_cast<ILodHint *>(vehicle.m_pPointer);
			camera = tracking->Initialise(placed, piInterest, m_fZoom, m_fMotionBlur, m_fSpeed, 0.0f, piLOD, ELodHint_AlwaysHigh, 4);
		}
	}
	m_Camera.m_pPointer = camera;
	GameCamera::GetInstance()->SetOverrideCamera(CAutoPtr_ICamera_int_{m_Camera.m_pPointer}, 0);
}

// 0x1cbe28 CLifeNode_CameraSelect::ActivateMarkerCamera
void CLifeNode_CameraSelect::ActivateMarkerCamera(EFXType eType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeInstance_Vehicle_int_ pVehicleAtom;
	// struct ILifeInstance_Vehicle *result;
	if (m_targetActor.m_pPointer != nullptr) {
		CAutoPtr_IQueryActorInterface_int_ atom = m_targetActor.m_pPointer->QueryInterface(EActorInterface_Atom);
		ILifeInstance_Vehicle *vehicleInst = static_cast<ILifeInstance_Vehicle *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(atom.m_pPointer)));
		CAutoPtr_IVehicle_int_ vehicle = vehicleInst->IVehiclePtr();
		if (vehicle.m_pPointer != nullptr) {
			m_Camera.m_pPointer = camera__CreateCarSpecificationCamera(CAutoPtr_const_IVehicle_int_{vehicle.m_pPointer}, eType);
			GameCamera::GetInstance()->SetOverrideCamera(CAutoPtr_ICamera_int_{m_Camera.m_pPointer}, m_blendSteps);
		}
	}
}

// 0x1cbec0 CLifeNode_CameraSelect::ActivateFPSCam
void CLifeNode_CameraSelect::ActivateFPSCam() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// struct void_hamster__SHamsterDelete d;
	CFPSCamera *fps = (CFPSCamera *)hamster__CreateObject(EFactoryType_Camera_FPS);
	hamster__GetFactoryName(EFactoryType_Camera_FPS);
	m_Camera.m_pPointer = static_cast<ICamera *>(fps);
	if (!fps->Initialise()) {
		void_hamster__SHamsterDelete d;
		d(m_Camera.m_pPointer);
		m_Camera.m_pPointer = nullptr;
	} else {
		GameCamera::GetInstance()->SetOverrideCamera(CAutoPtr_ICamera_int_{m_Camera.m_pPointer}, 0);
	}
}

// 0x1cc080 CLifeNode_CameraSelect::~CLifeNode_CameraSelect
CLifeNode_CameraSelect::~CLifeNode_CameraSelect() {
                    /* end of inlined section */

  this->OnDisable();

  return;
}

// 0x1cc0c8 CLifeNode_CameraSelect::OnUpdate
int CLifeNode_CameraSelect::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  int iVar1;
  
  if ((this->m_cameraType != 5) && (iVar1 = this->m_steps + 1, this->m_steps = iVar1, this->m_stepsToDeath <= iVar1)) {
    (this)->OnDisable();
    enabled = false;
    wireToFire = eWire_Success;
  }
  return 1;
}

// 0x1cc140 CLifeNode_CameraSelect::ActivateVehicleCam
void CLifeNode_CameraSelect::ActivateVehicleCam() {
	// locals in the PS2 build (incl. inlined callees):
	// EFXType eType;
  EFXType eType;
  
  switch(this->m_vehiclePosition) {
  case 1:
    eType = FX_CAMERA_BONNET;
    break;
  case 2:
    eType = FX_CAMERA_BOOT;
    break;
  case 3:
    eType = FX_CAMERA_CHASE;
    break;
  case 4:
    eType = FX_CAMERA_DRIVER;
    break;
  case 5:
    eType = FX_CAMERA_BUMPER;
    break;
  case 6:
    eType = FX_CAMERA_FIRST;
    break;
  case 7:
    eType = FX_CAMERA_LWHEEL;
    break;
  case 8:
    eType = FX_CAMERA_RWHEEL;
    break;
  default:
    goto switchD_001cc170_default;
  }
  this->ActivateMarkerCamera(eType);
switchD_001cc170_default:
  return;
}

// 0x1cc1c8 CLifeNode_CameraSelect::ActivateCameraActor
void CLifeNode_CameraSelect::ActivateCameraActor() {
  CLifeActor_Camera *this_00;
  CAutoPtr_ICamera_int_ CVar1;
  GameCamera *this_01;
  
  this_00 = (CLifeActor_Camera *)(this->m_targetActor).m_pPointer;
  if (this_00 != (CLifeActor_Camera *)0x0) {
    (this_00)->Create();
    CVar1 = ((CLifeActor_Camera *)(this_00))->CLifeActor_Camera::GetCamera();
    (this->m_Camera).m_pPointer = CVar1.m_pPointer;
    this_01 = GameCamera::GetInstance();
    ((GameCamera *)(this_01))->GameCamera::SetOverrideCamera(CAutoPtr_ICamera_int_{(decltype(CAutoPtr_ICamera_int_::m_pPointer))((this->m_Camera).m_pPointer)}, this->m_blendSteps);
  }
  return;
}

