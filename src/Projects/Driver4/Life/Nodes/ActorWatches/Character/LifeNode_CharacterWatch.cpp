// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Character/LifeNode_CharacterWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Character/LifeNode_CharacterWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c17b0 CLifeNode_CharacterWatch::OnInitialise
void CLifeNode_CharacterWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
	// struct CAutoPtr_ILifeActor_int_ actor;
	// struct ILifeActor *p;
  int iVar1;
  AIFelonySystemPatrolCarTypeEnum AVar2;
  CAutoPtr_ILifeActor_int_ actor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  actor.m_pPointer = nullptr;
  int flags = 0;
  
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Character", actor);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Watchover", this->m_watchover);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Value", this->m_value);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
  iVar1 = this->m_watchover;
  this->m_bSingleShot = (bool)((byte)flags & 1);
  this->m_bInclInitSuccess = (bool)((byte)(flags >> 2) & 1);
  this->m_bInclInitFail = (bool)((byte)(flags >> 3) & 1);
  this->m_characterHealth = -1.0f;
  (this->m_pCharacterActor).m_pPointer = static_cast<CLifeActor_Character *>(actor.m_pPointer);
  this->m_eFelonyType = E_PATROLCARTYPE_NONE;
  if (iVar1 < 4) {
    AVar2 = E_PATROLCARTYPE_NONE;
  }
  else {
    if (iVar1 < 7) {
      this->m_eFelonyType = E_PATROLCARTYPE_COP;
      return;
    }
    AVar2 = E_PATROLCARTYPE_NONE;
    if (iVar1 == 7) {
      AVar2 = E_PATROLCARTYPE_GOON;
    }
  }
  this->m_eFelonyType = AVar2;
  return;
}

// 0x1c18b8 CLifeNode_CharacterWatch::CheckWatchOverStatus
bool CLifeNode_CharacterWatch::CheckWatchOverStatus() {
	// locals in the PS2 build (incl. inlined callees):
	// bool statusWatch;
  bool statusWatch;
  MAreal MVar2;
  
  statusWatch = false;
  switch(this->m_watchover) {
  case 1:
    MVar2 = this->GetCharacterHealth();
    statusWatch = MVar2 <= this->m_value;
    break;
  case 2:
    MVar2 = this->GetCharacterHealth();
    statusWatch = this->m_characterHealth < MVar2;
    break;
  case 3:
    MVar2 = this->GetCharacterHealth();
    statusWatch = MVar2 < this->m_characterHealth;
    break;
  case 4:
    MVar2 = ((CLifeActor_Character *)((this->m_pCharacterActor).m_pPointer))->GetFelony(this->m_eFelonyType);
    statusWatch = this->m_value <= MVar2;
    break;
  case 5:
    MVar2 = ((CLifeActor_Character *)((this->m_pCharacterActor).m_pPointer))->GetFelony(this->m_eFelonyType);
    statusWatch = this->m_characterFelony < MVar2;
    break;
  case 6:
    MVar2 = ((CLifeActor_Character *)((this->m_pCharacterActor).m_pPointer))->GetFelony(this->m_eFelonyType);
    statusWatch = MVar2 < this->m_characterFelony;
    break;
  case 7:
    MVar2 = ((CLifeActor_Character *)((this->m_pCharacterActor).m_pPointer))->GetFelony(this->m_eFelonyType);
    statusWatch = this->m_value <= MVar2;
    break;
  case 8:
    statusWatch = ((CLifeActor_Character *)((this->m_pCharacterActor).m_pPointer))->HasATail();
    return statusWatch;
  case 9:
    MVar2 = this->GetSpeed();
    statusWatch = MVar2 <= this->m_value;
  }
  return statusWatch;
}

// 0x1c19f8 CLifeNode_CharacterWatch::GetSpeed
MAreal CLifeNode_CharacterWatch::GetSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal speed;
	// struct CAutoPtr_const_ILifeInstance_Character_int_ piCharacter;
	// struct ILifeInstance_Character *result;
	MAreal speed = 0.0f;
	IQueryActorInterface *q = this->m_pCharacterActor.m_pPointer->QueryInterface(EActorInterface_Atom).m_pPointer;
	if (q != nullptr) {
		ILifeInstance_Character *piCharacter = static_cast<ILifeInstance_Character *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(q)));
		if (piCharacter != nullptr) {
			CCharacter *character = piCharacter->GetCharacter();
			float value;
			if (this->m_pCharacterActor.m_pPointer->IVehiclePtr().m_pPointer == nullptr) {
				value = character->GetSpeed();
			} else {
				if (piCharacter == nullptr) {
					return 0.0f;
				}
				IVehicle *vehicle = this->m_pCharacterActor.m_pPointer->IVehiclePtr().m_pPointer;
				value = static_cast<IMovingObject *>(vehicle)->GetSpeed();
			}
			speed = value * 2.237f;
		}
	}
	return speed;
}

// 0x1c1c18 CLifeNode_CharacterWatch::OnEnable
void CLifeNode_CharacterWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
	// bool on;
  bool bInclInitSuccess;
  char cVar2;
  bool checkWatchOverStatus;
  MAreal MVar4;
  
  MVar4 = this->GetCharacterHealth();
  this->m_characterHealth = MVar4;
  if (this->m_watchover - 4U < 4) {
    MVar4 = ((CLifeActor_Character *)((this->m_pCharacterActor).m_pPointer))->GetFelony(E_PATROLCARTYPE_COP);
    this->m_characterFelony = MVar4;
  }
  checkWatchOverStatus = this->CheckWatchOverStatus();
  bInclInitSuccess = this->m_bInclInitSuccess;
  (this->m_stateChanger).m_state = checkWatchOverStatus;
  (this->m_stateChanger).m_bInitialised = true;
  if (bInclInitSuccess != false) {
    if (!checkWatchOverStatus) {
      cVar2 = this->m_bInclInitFail;
      goto LAB_001c1ca0;
    }
    wireToFire = eWire_Success;
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_bInclInitFail;
LAB_001c1ca0:
  if (((cVar2 != '\0') && (!checkWatchOverStatus)) && (wireToFire = eWire_Fail, this->m_bSingleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1c1ce0 CLifeNode_CharacterWatch::OnDisable
void CLifeNode_CharacterWatch::OnDisable() {
  return;
}

// 0x1c1ce8 CLifeNode_CharacterWatch::OnUpdate
int CLifeNode_CharacterWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  bool bVar1;
  bool checkWatchOverStatus;
  
  checkWatchOverStatus = this->CheckWatchOverStatus();
  bVar1 = (this->m_stateChanger).m_state;
  (this->m_stateChanger).m_state = checkWatchOverStatus;
  if (checkWatchOverStatus != bVar1) {
    if (checkWatchOverStatus) {
      wireToFire = eWire_Success;
    }
    else {
      wireToFire = eWire_Fail;
    }
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  return 10;
}

// 0x1c1d58 CLifeNode_CharacterWatch::GetCharacterHealth
MAreal CLifeNode_CharacterWatch::GetCharacterHealth() {
  float health2;
  
  health2 = ((CLifeActor_Character *)((this->m_pCharacterActor).m_pPointer))->health();
  return health2;
}

