// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Life/Ai/Vehicle/LifeSystem_AIPursuer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Ai/Vehicle/LifeSystem_AIPursuer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <stdio.h>
#include <string.h>

// 0x1d4e00 CLife_AIPursuer::~CLife_AIPursuer
CLife_AIPursuer::~CLife_AIPursuer() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
  ILifeActor *pIVar1;
  EFactoryType hamsterFactoryType2;
  AIChasePursuerClass *pPointer;
  void_hamster__SHamsterDelete d;

  this->m_usedCount = 0;
  pIVar1 = (this->m_characterActor).m_pPointer;
  hamsterFactoryType2 = (pIVar1)->hamsterFactoryType();
  if (hamsterFactoryType2 == EFactoryType_LifeActor_Character) {
    ((CSpoolableMissionObject *)(&this->m_spoolHandler))->Uninitialise(false);
    pPointer = (this->m_pPursuer).m_pPointer;
  }
  else {
    pPointer = (this->m_pPursuer).m_pPointer;
  }
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(pPointer);

  return;
}

// 0x1d4eb0 CLife_AIPursuer::Initialise
void CLife_AIPursuer::Initialise(struct CAutoPtr_ILifeActor_int_ pActor) {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType type;
	// creator_function_return_type p;
	// struct ILifeInstance_Character *result;
	// struct CLife_AIPursuer *pToCopy;
	// struct CLife_AIPursuer *from;
	// struct CLife_AIPursuer *p;
	// struct ISpoolableMissionObject *from;
	// struct ILifeInstance_Character *p;
	this->m_characterActor.m_pPointer = pActor.m_pPointer;
	AIChasePursuerClass *pPursuer = (AIChasePursuerClass *)hamster__CreateObject(EFactoryType_ChasePursuer);
	hamster__GetFactoryName(EFactoryType_ChasePursuer);
	this->m_pPursuer.m_pPointer = pPursuer;
	EFactoryType type = pActor.m_pPointer->hamsterFactoryType();
	if (type == EFactoryType_LifeActor_Character) {
		CAutoPtr_IQueryActorInterface_int_ q = pActor.m_pPointer->QueryInterface(EActorInterface_Atom);
		ILifeInstance_Character *pInstance = static_cast<ILifeInstance_Character *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(q.m_pPointer)));
		this->m_lifePursuerObject.m_pPointer = pInstance;
		pInstance->Touch();
		if (this->m_lifePursuerObject.m_pPointer->GetCharacter() != (CCharacter *)0x0) {
			ILifeInstance_Character *pCharacterInstance = this->m_lifePursuerObject.m_pPointer;
			AIChasePursuerClass *pChase = this->m_pPursuer.m_pPointer;
			CCharacter *pCharacter = pCharacterInstance->GetCharacter();
			PursuerTypeEnum previousType = pChase->ePursuerType;
			pChase->m_piPursuerCharacter.m_pPointer = pCharacter;
			if (previousType == E_PURSUERTYPE_VIRTUAL_VEHICLE) {
				CAutoPtr_AIChasePursuerClass_int_ piPursuer;
				piPursuer.m_pPointer = pChase;
				((ICopCarAIManager *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager])->Notify_PursuerBecomingCharacter(piPursuer, pChase->eChaseCarType);
				pChase->m_piPursuerVirtualVehicle.m_pPointer = nullptr;
			}
			pChase->ePursuerType = E_PURSUERTYPE_CHARACTER;
			pChase->m_ui8StepsSinceDevirtualisationCountdown = 0x78;
		}
		ILifeInstance_Character *pDependee = this->m_lifePursuerObject.m_pPointer;
		CAutoPtr_ISpoolableMissionObject_int_ piCreationObject;
		piCreationObject.m_pPointer = static_cast<ISpoolableMissionObject *>(this);
		CAutoPtr_const_IMovingObject_int_ piMovingObject;
		piMovingObject.m_pPointer = pDependee == nullptr ? nullptr : static_cast<IMovingObject *>(static_cast<QueryGameInterface_IMovingObject_ *>(static_cast<CharacterInstanceActorInterfaces *>(pDependee)));
		CAutoPtr_ISpoolableMissionObject_int_ piDependee;
		piDependee.m_pPointer = pDependee;
		CAutoPtr_IVirtualObject_int_ piVirtualObject;
		piVirtualObject.m_pPointer = static_cast<IVirtualObject *>(this);
		this->m_spoolHandler.Initialise(piCreationObject, piMovingObject, piDependee, piVirtualObject, true);
	} else if (type == EFactoryType_LifeActor_Helicopter) {
		AIChasePursuerClass *pChase = this->m_pPursuer.m_pPointer;
		CAutoPtr_AIHelicopterClass_int_ piHelicopter = ((CLifeActor_Helicopter *)pActor.m_pPointer)->GetAIHelicopterObject();
		pChase->m_piPursuerHelicopter.m_pPointer = piHelicopter.m_pPointer;
		pChase->ePursuerType = E_PURSUERTYPE_HELICOPTER;
	}
	this->m_usedCount = 1;
}

// 0x1d5038 CLife_AIPursuer::IsInPursuit
bool CLife_AIPursuer::IsInPursuit() {
	// locals in the PS2 build (incl. inlined callees):
	// bool inPursuit;
	// struct ILifeActor *p;
  ILifeActor *p;
  CLifeActor_Character *this_00;
  EFactoryType hamsterFactoryType2;
  CAutoPtr_IVehicle_int_ CVar4;
  bool inPursuit;
  float health2;
  MAreal queryVehicleDamage;
  
  p = (this->m_characterActor).m_pPointer;
  hamsterFactoryType2 = (p)->hamsterFactoryType();
  inPursuit = true;
  if (hamsterFactoryType2 == EFactoryType_LifeActor_Character) {
    this_00 = (CLifeActor_Character *)(this->m_characterActor).m_pPointer;
    health2 = this_00->health();
    inPursuit = health2 != 0.0f;
    CVar4 = this_00->IVehiclePtr();
    if (CVar4.m_pPointer != nullptr) {
      CVar4 = this_00->IVehiclePtr();
      queryVehicleDamage = ((CVar4.m_pPointer))->QueryVehicleDamage(false);
      inPursuit = queryVehicleDamage != 1.0f && inPursuit;
    }
  }
  return inPursuit;
}

// 0x1d5100 CLife_AIPursuer::Delete
void CLife_AIPursuer::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Helper h;
	// struct SLifeEventDebugging &r;
	// unsigned short utfBuffer[256];
	// UTF16 *dest;
	SLifeEventDebugging &r = ri__singleton_SLifeEventDebugging___get();
	char *pcVar1 = r.p;
	if (pcVar1 != (char *)0x0) {
		uint64 uidHigh = this->m_characterActor.m_pPointer->GetUID();
		uint64 uidLow = this->m_characterActor.m_pPointer->GetUID();
		int size = (int)(((char *)&r + 0xff) - pcVar1);
		snprintf(r.p, size, "AI Pursuer Object is still created. this indicates that the Script is not disabling AI nodes before deleting a character.\n Character UID\n0x%08x%08x", (int)((long)uidHigh >> 32), (int)uidLow);
	}
	if (r.p != (char *)0x0) {
		r.p = r.p + strlen(r.p);
	}
	SLifeEventDebugging &r2 = ri__singleton_SLifeEventDebugging___get();
	if (r2.p == (char *)0x0) {
		r2.buffer[0] = '\0';
		r2.p = r2.buffer;
	} else {
		unsigned short utfBuffer[256];
		unsigned short *dest = utfBuffer;
		const char *src = r2.buffer;
		while (*src != '\0') {
			*dest++ = (unsigned short)(short)*src++;
		}
		*dest = 0;
		((IFramework *)_7hamster_g_aSingletons[EObjectType_Framework])->Abort((UTF16 *)utfBuffer);
	}
}

// 0x1d5248 CLife_AIPursuer::CreateVirtualObject
void CLife_AIPursuer::CreateVirtualObject() {
	ILifeInstance_Character *pInstance = this->m_lifePursuerObject.m_pPointer;
	if (pInstance != nullptr) {
		this->m_virtual.m_Position = static_cast<IGetPosition *>(static_cast<QueryGameInterface_IGetPosition_ *>(static_cast<CharacterInstanceActorInterfaces *>(pInstance)))->GetPosition();
		this->m_virtual.m_fHeading = static_cast<IMovingObject *>(static_cast<QueryGameInterface_IMovingObject_ *>(static_cast<CharacterInstanceActorInterfaces *>(this->m_lifePursuerObject.m_pPointer)))->GetHeading();
		AIChasePursuerClass *pChase = this->m_pPursuer.m_pPointer;
		pChase->m_piPursuerVirtualVehicle.m_pPointer = &this->m_virtual;
		if (pChase->ePursuerType == E_PURSUERTYPE_CHARACTER) {
			CAutoPtr_AIChasePursuerClass_int_ piPursuer;
			piPursuer.m_pPointer = pChase;
			((ICopCarAIManager *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager])->Notify_PursuerBecomingVirtualVehicle(piPursuer, pChase->eChaseCarType);
			pChase->m_piPursuerCharacter.m_pPointer = nullptr;
		}
		pChase->ePursuerType = E_PURSUERTYPE_VIRTUAL_VEHICLE;
		this->m_lifePursuerObject.m_pPointer = nullptr;
	}
}

// 0x1d5308 CLife_AIPursuer::DeleteVirtualObject
void CLife_AIPursuer::DeleteVirtualObject() {
	// locals in the PS2 build (incl. inlined callees):
	// struct ILifeInstance_Character *result;
	if (0 < this->m_usedCount) {
		CAutoPtr_IQueryActorInterface_int_ q = this->m_characterActor.m_pPointer->QueryInterface(EActorInterface_Atom);
		ILifeInstance_Character *pInstance = static_cast<ILifeInstance_Character *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(q.m_pPointer)));
		AIChasePursuerClass *pChase = this->m_pPursuer.m_pPointer;
		this->m_lifePursuerObject.m_pPointer = pInstance;
		PursuerTypeEnum previousType;
		pChase->m_piPursuerCharacter.m_pPointer = pInstance->GetCharacter();
		previousType = pChase->ePursuerType;
		if (previousType == E_PURSUERTYPE_VIRTUAL_VEHICLE) {
			CAutoPtr_AIChasePursuerClass_int_ piPursuer;
			piPursuer.m_pPointer = pChase;
			((ICopCarAIManager *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager])->Notify_PursuerBecomingCharacter(piPursuer, pChase->eChaseCarType);
			pChase->m_piPursuerVirtualVehicle.m_pPointer = nullptr;
		}
		pChase->ePursuerType = E_PURSUERTYPE_CHARACTER;
		pChase->m_ui8StepsSinceDevirtualisationCountdown = 0x78;
	}
}

// 0x1d5508 CLife_AIPursuer::IsUsed
bool CLife_AIPursuer::IsUsed() {
  return 0 < this->m_usedCount;
}

// 0x1d5518 CLife_AIPursuer::SetUsed
void CLife_AIPursuer::SetUsed() {
  this->m_usedCount = this->m_usedCount + 1;
  return;
}

// 0x1d5528 CLife_AIPursuer::SetUnused
void CLife_AIPursuer::SetUnused() {
  this->m_usedCount = this->m_usedCount + -1;
  return;
}

// 0x1d5538 CLife_AIPursuer::GetPosition
struct MAv4 CLife_AIPursuer::GetPosition() {
  MAv4 MVar1;
  
  MVar1 = ((AIChasePursuerClass *)((this->m_pPursuer).m_pPointer))->AIChasePursuerClass::GetPursuerPosition();
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x1d5558 CLife_AIPursuer::Create
bool CLife_AIPursuer::Create() {
  return true;
}

// 0x1d5560 CLife_AIPursuer::IsCoreCreatePossible
bool CLife_AIPursuer::IsCoreCreatePossible() {
  return true;
}

// 0x1d5568 CLife_AIPursuer::CoreCreate
void CLife_AIPursuer::CoreCreate() {
  return;
}

// 0x1d5570 CLife_AIPursuer::CoreDelete
void CLife_AIPursuer::CoreDelete() {
  return;
}

// 0x1d5578 CLife_AIPursuer::SetUnowned
void CLife_AIPursuer::SetUnowned() {
  return;
}

// 0x1d5580 CLife_AIPursuer::IsOwned
bool CLife_AIPursuer::IsOwned() {
  return false;
}

// 0x1d5588 CLife_AIPursuer::IsWorldObjectCreated
bool CLife_AIPursuer::IsWorldObjectCreated() {
  return true;
}

// 0x1d5590 CLife_AIPursuer::GetSpoolHandler
struct CSpoolableMissionObject *CLife_AIPursuer::GetSpoolHandler() {
  return &this->m_spoolHandler;
}

// 0x1d5598 CLife_AIPursuer::SafeToDevirtualise
bool CLife_AIPursuer::SafeToDevirtualise() {
  bool bVar1;
  
  bVar1 = false;
  if (((this->m_virtual).m_bIsSafeToDevirtualise2 != false) && ((this->m_virtual).m_bIsSafeToDevirtualise3 != false)) {
    bVar1 = (this->m_virtual).m_bIsSafeToDevirtualise4 != false;
  }
  return bVar1;
}

// 0x1d55c8 CLife_AIPursuer::GetVirtualMovingObject
struct IMovingObject *CLife_AIPursuer::GetVirtualMovingObject() {
  return (IMovingObject *)&this->m_virtual;
}

