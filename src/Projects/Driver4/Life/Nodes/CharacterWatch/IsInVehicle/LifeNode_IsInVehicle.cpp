// STATUS: PORTED untested: 0x1b5670(PS2 crashes on all random inputs: null character instance) 0x1b5ac8(calls StatusCheck) 0x1b5b68(calls StatusCheck) | all untested asm-reviewed line by line 2026-12-12
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/CharacterWatch/IsInVehicle/LifeNode_IsInVehicle.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/CharacterWatch/IsInVehicle/LifeNode_IsInVehicle.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b54d0 CLifeNode_IsInVehicle::OnInitialise
void CLifeNode_IsInVehicle::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int vehicleClass;
	// int includeEnteringOrExiting;
	// int includeOnTopOf;
	// int flags;
		int vehicleClass = 0;
	int includeEnteringOrExiting = 0;
	int includeOnTopOf = 0;
	int flags = 0;
	CLifePropertyStream *ps = propertiesStream.m_pPointer;
	ps->GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
	ps->GetActor((char *)"Character", this->m_pCharacterActor);
	ps->GetOptionalActor((char *)"Vehicle", this->m_pVehicleActor);
	ps->GetEnum((char *)"Vehicle Class", vehicleClass);
	ps->GetEnum((char *)"Position", this->m_seatPosition);
	includeEnteringOrExiting = 0;
	ps->GetEnum((char *)"Entering or Exiting", includeEnteringOrExiting);
	includeOnTopOf = 0;
	this->m_includeEnteringOrExiting = includeEnteringOrExiting == 1;
	ps->GetEnum((char *)"On Top Of", includeOnTopOf);
	this->m_includeOnTopOf = includeOnTopOf == 1;
	ps->GetFlags((char *)"Flags", flags);
	this->m_singleShot = flags & 1;
	this->m_includeInitialSuccess = (flags >> 2) & 1;
	this->m_includeInitialFail = (flags >> 3) & 1;
	switch (vehicleClass) {
	case 1: this->m_vehicleClass = SportsCar; break;
	case 2: this->m_vehicleClass = Truck; break;
	case 3: this->m_vehicleClass = SportsBike; break;
	case 4: this->m_vehicleClass = Generic; break;
	case 5: this->m_vehicleClass = FWD; break;
	case 6: this->m_vehicleClass = Motocross; break;
	case 7: this->m_vehicleClass = Chopper; break;
	default: this->m_vehicleClass = None;
	}
}

// 0x1b5670 CLifeNode_IsInVehicle::StatusCheck
bool CLifeNode_IsInVehicle::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// bool inDesiredVehicle;
	// struct ILifeActor *p;
	// struct ILifeInstance_Vehicle *p;
	// struct ILifeInstance_Vehicle *from;
	// struct CAutoPtr_const_IVehicleSpecification_int_ pSpec;
		CLifeActor_Character *character = static_cast<CLifeActor_Character *>(this->m_pCharacterActor.m_pPointer);
	CAutoPtr_ILifeInstance_Vehicle_int_ charVehicle = character->m_piCharacterInstance.m_pPointer->instanceVehiclePtr();
	CLifeActor_Vehicle *vehicleActor = static_cast<CLifeActor_Vehicle *>(this->m_pVehicleActor.m_pPointer);
	bool inDesiredVehicle;
	if (this->m_includeEnteringOrExiting != false) {
		if (character->GetEmbarkationState() == EDriverEmbarkationState_GettingOut) return false;
		if (character->GetEmbarkationState() == EDriverEmbarkationState_AttemptingToGetOut) return false;
		if (character->IsExitingMissionTruck()) return false;
	}
	if (this->m_includeOnTopOf != false) {
		if (character->standingOnMissionTruck()) return true;
		if (vehicleActor != nullptr) {
			PHobject *floorObj = character->floorPHObjectPtr();
			PHobject *vehObj = vehicleActor->PHobjectPtr();
			if (floorObj == vehObj) return true;
		}
	}
	if (character->inVehicle()) {
		if (this->m_includeEnteringOrExiting != false) {
			if (character->GetEmbarkationState() == EDriverEmbarkationState_GettingOut) return false;
			if (character->GetEmbarkationState() == EDriverEmbarkationState_AttemptingToGetOut) return false;
			if (character->GetEmbarkationState() == EDriverEmbarkationState_OutOfVehicle) return false;
			if (character->IsExitingMissionTruck()) return false;
		}
		EVehicleDoor door = character->vehicleDoor();
		inDesiredVehicle = this->CheckVehicleSeatPosition(door);
		if (!inDesiredVehicle) return false;
		if (this->m_pVehicleActor.m_pPointer != nullptr) {
			if (vehicleActor->m_piVehicleInstance.m_pPointer != charVehicle.m_pPointer) inDesiredVehicle = false;
			return inDesiredVehicle;
		}
		if (this->m_vehicleClass == None) return inDesiredVehicle;
		if (charVehicle.m_pPointer == nullptr) {
			return this->CheckPlayerVehicleType();
		}
		CAutoPtr_IVehicle_int_ veh = charVehicle.m_pPointer->IVehiclePtr();
		CAutoPtr_const_IVehicleSpecification_int_ spec = veh.m_pPointer->GetSpecification();
		Type__6_7852 driveType = spec.m_pPointer->GetDriveType();
		if (driveType != this->m_vehicleClass) inDesiredVehicle = false;
		return inDesiredVehicle;
	}
	if (this->m_includeEnteringOrExiting == false) return false;
	if (character->enteringIVehiclePtr().m_pPointer == nullptr) return false;
	inDesiredVehicle = true;
	if (this->m_pVehicleActor.m_pPointer != nullptr) {
		CAutoPtr_IVehicle_int_ vehPtr = vehicleActor->IVehiclePtr();
		CAutoPtr_const_IVehicle_int_ entering = character->enteringIVehiclePtr();
		return vehPtr.m_pPointer == entering.m_pPointer;
	}
	if (this->m_vehicleClass == None) return true;
	CAutoPtr_const_IVehicle_int_ entering = character->enteringIVehiclePtr();
	CAutoPtr_const_IVehicleSpecification_int_ spec = entering.m_pPointer->GetSpecification();
	Type__6_7852 driveType = spec.m_pPointer->GetDriveType();
	if (driveType != this->m_vehicleClass) inDesiredVehicle = false;
	return inDesiredVehicle;
}

// 0x1b58d8 CLifeNode_IsInVehicle::CheckPlayerVehicleType
bool CLifeNode_IsInVehicle::CheckPlayerVehicleType() {
	// locals in the PS2 build (incl. inlined callees):
	// bool inDesiredVehicle;
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	// struct CAutoPtr_const_IVehicleSpecification_int_ pSpec;
  bool inDesiredVehicle;
  CAutoPtr_ILifeActor_int_ playerActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  ICharacter *playerCharacter;
  CAutoPtr_IVehicle_int_ vehicle;
  CAutoPtr_const_IVehicleSpecification_int_ specification;
  Type__6_7852 driveType;
  
  playerActor = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerActor();
  inDesiredVehicle = false;
  if ((this->m_pCharacterActor).m_pPointer == playerActor.m_pPointer) {
    playerCharacter = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerCharacter();
    vehicle = (playerCharacter)->GetVehicle();
    inDesiredVehicle = false;
    if (vehicle.m_pPointer != nullptr) {
      specification = ((vehicle.m_pPointer))->GetSpecification();
      driveType = ((specification.m_pPointer))->GetDriveType();
      inDesiredVehicle = driveType == this->m_vehicleClass;
    }
  }
  return inDesiredVehicle;
}

// 0x1b5ac8 CLifeNode_IsInVehicle::OnEnable
void CLifeNode_IsInVehicle::OnEnable(bool &enable, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
	// bool on;
  bool includeInitialSuccess;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  includeInitialSuccess = this->m_includeInitialSuccess;
  (this->m_stateChanger).m_state = statusCheck;
  (this->m_stateChanger).m_bInitialised = true;
  if (includeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_includeInitialFail;
      goto LAB_001b5b24;
    }
    wireToFire = eWire_Success;
    if (this->m_singleShot != false) {
      enable = false;
    }
  }
  cVar2 = this->m_includeInitialFail;
LAB_001b5b24:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_singleShot != false)) {
    enable = false;
  }
  return;
}

// 0x1b5b60 CLifeNode_IsInVehicle::OnDisable
void CLifeNode_IsInVehicle::OnDisable() {
  return;
}

// 0x1b5b68 CLifeNode_IsInVehicle::OnUpdate
int CLifeNode_IsInVehicle::OnUpdate(bool &enable, eNodeFireWire &wireToFire) {
  bool bVar1;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  bVar1 = (this->m_stateChanger).m_state;
  (this->m_stateChanger).m_state = statusCheck;
  if (statusCheck != bVar1) {
    if (statusCheck) {
      wireToFire = eWire_Success;
    }
    else {
      wireToFire = eWire_Fail;
    }
    if (this->m_singleShot != false) {
      enable = false;
    }
  }
  return 0x78;
}

// 0x1b5bd8 CLifeNode_IsInVehicle::CheckVehicleSeatPosition
bool CLifeNode_IsInVehicle::CheckVehicleSeatPosition(EVehicleDoor door) {
	// locals in the PS2 build (incl. inlined callees):
	// bool inPosition;
  bool inPosition;
  
  inPosition = false;
  switch(this->m_seatPosition) {
  case 1:
    inPosition = door == EVehicleDoor_FrontLeft;
    break;
  case 2:
    inPosition = door == EVehicleDoor_FrontRight;
    break;
  case 3:
    inPosition = door == EVehicleDoor_MiddleLeft;
    break;
  case 4:
    inPosition = door == EVehicleDoor_MiddleRight;
    break;
  case 5:
    inPosition = true;
    break;
  case 6:
    inPosition = door != EVehicleDoor_FrontLeft;
  }
  return inPosition;
}

