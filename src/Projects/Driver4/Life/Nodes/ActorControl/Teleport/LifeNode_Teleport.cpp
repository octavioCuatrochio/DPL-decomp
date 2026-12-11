// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/Teleport/LifeNode_Teleport.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/Teleport/LifeNode_Teleport.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c65b8 CLifeNode_Teleport::OnInitialise
void CLifeNode_Teleport::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// int seat;
  uint32_t uVar1;
  int seat;
  
  this->m_pActor.m_pPointer = 0;
  this->m_pTargetActor.m_pPointer = 0;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Actor", *(((CAutoPtr_ILifeActor_int_ *)&this->m_pActor)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Target", *(((CAutoPtr_ILifeActor_int_ *)&this->m_pTargetActor)))
  ;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Vehicle Seat", seat);
  switch(seat) {
  case 1:
    (*(uint32_t *)&this->m_seat) = 0;
    return;
  case 2:
    uVar1 = 1;
    break;
  case 3:
    uVar1 = 2;
    break;
  case 4:
    uVar1 = 3;
    break;
  default:
    uVar1 = 0xffffffff;
    break;
  case 7:
    uVar1 = 6;
    break;
  case 8:
    uVar1 = 7;
  }
  (*(uint32_t *)&this->m_seat) = uVar1;
  return;
}

// 0x1c66a0 CLifeNode_Teleport::TeleportToVehicle
void CLifeNode_Teleport::TeleportToVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ playerActor;
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	// struct ILifeActor *p;
	CAutoPtr_ILifeActor_int_ playerActor = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayerActor();
	if (playerActor.m_pPointer == this->m_pActor.m_pPointer) {
		float health = static_cast<CLifeActor_Character *>(playerActor.m_pPointer)->health();
		if (0.0f < health) {
			CLifeActor_Vehicle *vehicleActor = static_cast<CLifeActor_Vehicle *>(this->m_pTargetActor.m_pPointer);
			CAutoPtr_IVehicle_int_ pVehicle = vehicleActor->IVehiclePtr();
			if (pVehicle.m_pPointer == nullptr) {
				ILifeInstance_Vehicle *instance = vehicleActor->m_piVehicleInstance.m_pPointer;
				bool created = false;
				if (instance != nullptr) {
					created = instance->IsCreated();
				}
				if (created) {
					this->m_bTeleportDone = false;
					return;
				}
			}
			this->m_bTeleportDone = true;
			((ITeleport *)_7hamster_g_aSingletons[0x96])->TeleportIntoVehicle(pVehicle, this->m_seat);
			((IStateHandler *)_7hamster_g_aSingletons[0x91])->SetNextState(EStateType_Teleport);
		}
	}
}

// 0x1c67b0 CLifeNode_Teleport::TeleportToMarker
void CLifeNode_Teleport::TeleportToMarker() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ playerActor;
	// struct MAm4 matrix;
	CAutoPtr_ILifeActor_int_ playerActor = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayerActor();
	MAm4 matrix = static_cast<CLifeActor_Marker *>(this->m_pTargetActor.m_pPointer)->GetMatrix();
	if (playerActor.m_pPointer == this->m_pActor.m_pPointer) {
		float health = static_cast<CLifeActor_Character *>(playerActor.m_pPointer)->health();
		if (0.0f < health) {
			((ITeleport *)_7hamster_g_aSingletons[0x96])->RequestTeleport(matrix, this->m_activity != 1);
			((IStateHandler *)_7hamster_g_aSingletons[0x91])->SetNextState(EStateType_Teleport);
		}
	}
}

// 0x1c68b0 CLifeNode_Teleport::OnEnable
void CLifeNode_Teleport::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType type;
  ILifeActor *pIVar1;
  bool isEnabled;
  EFactoryType hamsterFactoryType2;
  
  isEnabled = (this)->IsEnabled();
  if (!isEnabled) {
    pIVar1 = (this->m_pTargetActor).m_pPointer;
    this->m_bTeleportDone = true;
    hamsterFactoryType2 = (pIVar1)->hamsterFactoryType();
    if (hamsterFactoryType2 == EFactoryType_LifeActor_Vehicle) {
      this->TeleportToVehicle();
    }
    else if (hamsterFactoryType2 == EFactoryType_LifeActor_Marker) {
      this->TeleportToMarker();
    }
  }
  return;
}

// 0x1c6940 CLifeNode_Teleport::OnDisable
void CLifeNode_Teleport::OnDisable() {
  return;
}

// 0x1c6948 CLifeNode_Teleport::OnUpdate
int CLifeNode_Teleport::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType type;
  ILifeActor *pIVar1;
  EFactoryType hamsterFactoryType2;
  
  if (this->m_bTeleportDone == false) {
    pIVar1 = (this->m_pTargetActor).m_pPointer;
    hamsterFactoryType2 = (pIVar1)->hamsterFactoryType();
    if (hamsterFactoryType2 == EFactoryType_LifeActor_Vehicle) {
      this->TeleportToVehicle();
    }
    else if (hamsterFactoryType2 == EFactoryType_LifeActor_Marker) {
      this->TeleportToMarker();
    }
  }
  else {
    enabled = false;
    wireToFire = eWire_Success;
  }
  return 1;
}

