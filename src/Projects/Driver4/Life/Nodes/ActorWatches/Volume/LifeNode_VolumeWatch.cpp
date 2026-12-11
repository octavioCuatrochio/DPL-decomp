// STATUS: PARTIAL tester gap: 0x1c2948 StatusCheck and 0x1c2d18 OnUpdate pass most trials; failing trials are port crashes (null/garbage vptr virtual calls) where PS2 returns normally
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Volume/LifeNode_VolumeWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Volume/LifeNode_VolumeWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c2850 CLifeNode_VolumeWatch::OnEnable
void CLifeNode_VolumeWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool initStatus;
	// bool on;
  char cVar1;
  bool bVar2;
  bool statusCheck;
  ICharacter *pIVar4;
  
  bVar2 = (this)->IsEnabled();
  if (bVar2) {
    return;
  }
  pIVar4 = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerCharacter();
  if (pIVar4 != nullptr) {
    pIVar4 = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerCharacter();
    bVar2 = (pIVar4)->IsDead();
    if (bVar2) {
      return;
    }
  }
  statusCheck = this->StatusCheck();
  bVar2 = this->m_bIncludeInitialSuccess;
  (this->m_stateChanger).m_state = statusCheck;
  (this->m_stateChanger).m_bInitialised = true;
  if (bVar2 != false) {
    if (!statusCheck) {
      cVar1 = this->m_bIncludeInitialFail;
      goto LAB_001c2908;
    }
    wireToFire = eWire_Success;
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  cVar1 = this->m_bIncludeInitialFail;
LAB_001c2908:
  if (((cVar1 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_bSingleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1c2948 CLifeNode_VolumeWatch::StatusCheck
bool CLifeNode_VolumeWatch::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IGetPosition__int_ piGetPosition;
	// struct MAv4 vehiclePosition;
	// bool usePlayerVehiclePosition;
	// struct MAv4 pos;
	// float dist;
	// bool inTheZone;
	// struct QueryGameInterface_IGetPosition_ *result;
	// struct ILifeActor *p;
	bool usePlayerVehiclePosition = false;
	MAv4 pos;
	MAv4 vehiclePosition;
	memset(&pos, 0, sizeof(pos));
	memset(&vehiclePosition, 0, sizeof(vehiclePosition));
	ILifeActor *volumeActor = this->m_pVolumeActor.m_pPointer;
	CAutoPtr_IQueryActorInterface_int_ zoneQ = volumeActor->QueryInterface(EActorInterface_Zone);
	IZone *zone = static_cast<IZone *>(zoneQ.m_pPointer);
	ILifeActor *testActor = this->m_pTestActor.m_pPointer;
	CAutoPtr_IQueryActorInterface_int_ posQ = testActor->QueryInterface(EActorInterface_GetPosition);
	IGetPosition *piGetPosition = nullptr;
	if (posQ.m_pPointer != nullptr) {
		piGetPosition = static_cast<QueryGameInterface_IGetPosition_ *>(posQ.m_pPointer);
	}
	testActor = this->m_pTestActor.m_pPointer;
	EFactoryType factoryType = testActor->hamsterFactoryType();
	if (factoryType == EFactoryType_LifeActor_Character) {
		ILifeInstance_Character *instance = static_cast<CLifeActor_Character *>(this->m_pTestActor.m_pPointer)->m_piCharacterInstance.m_pPointer;
		CAutoPtr_IVehicle_int_ vehicle = instance->IVehiclePtr();
		if (vehicle.m_pPointer != nullptr) {
			usePlayerVehiclePosition = true;
			vehicle = instance->IVehiclePtr();
			IMovingObject *moving = static_cast<IMovingObject *>(vehicle.m_pPointer);
			vehiclePosition = moving->GetPosition();
		}
	}
	pos = piGetPosition->GetPosition();
	bool inTheZone = false;
	float dist = zone->GetDistanceFrom(pos);
	if (dist <= 0.0f) {
		inTheZone = true;
	}
	if (inTheZone) {
		this->m_sleep = 0;
		return true;
	}
	if (usePlayerVehiclePosition) {
		dist = zone->GetDistanceFrom(vehiclePosition);
		if (dist <= 0.0f) {
			inTheZone = true;
		}
	}
	if (inTheZone) {
		this->m_sleep = 0;
		return true;
	}
	// cvt.w.s: truncate toward zero
	int sleep = (int)dist;
	this->m_sleep = sleep;
	if (sleep > 0x78) {
		this->m_sleep = 0x78;
	}
	return false;
}

// 0x1c2c40 CLifeNode_VolumeWatch::OnInitialise
void CLifeNode_VolumeWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
	this->m_bIncludeInitialFail = false;
	this->m_bIncludeInitialSuccess = false;
	this->m_bSingleShot = false;
	this->m_pTestActor.m_pPointer = nullptr;
	this->m_pVolumeActor.m_pPointer = nullptr;
	propertiesStream.m_pPointer->GetWireCollection("pWireCollection", this->m_wireCollection);
	propertiesStream.m_pPointer->GetActor("Actor", this->m_pTestActor);
	propertiesStream.m_pPointer->GetActor("Volume", this->m_pVolumeActor);
	int flags = 0;
	propertiesStream.m_pPointer->GetFlags("Flags", flags);
	this->m_bIncludeInitialSuccess = (flags >> 2) & 1;
	this->m_bSingleShot = flags & 1;
	this->m_bIncludeInitialFail = (flags >> 3) & 1;
}

// 0x1c2d10 CLifeNode_VolumeWatch::OnDisable
void CLifeNode_VolumeWatch::OnDisable() {
  return;
}

// 0x1c2d18 CLifeNode_VolumeWatch::OnUpdate
int CLifeNode_VolumeWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  bool bVar1;
  bool statusCheck;
  ICharacter *pIVar3;
  int iVar4;
  
  pIVar3 = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerCharacter();
  if (pIVar3 == nullptr) {
    iVar4 = this->m_sleep;
  }
  else {
    pIVar3 = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerCharacter();
    bVar1 = (pIVar3)->IsDead();
    if (bVar1) {
      return 0x78;
    }
    iVar4 = this->m_sleep;
  }
  if (iVar4 == 0) {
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
      if (this->m_bSingleShot != false) {
        enabled = false;
      }
    }
  }
  else {
    this->m_sleep = iVar4 + -1;
  }
  return 1;
}

