// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Ai/Vehicle/AIVehicle.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Vehicle/AIVehicle.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38b958 AIVehiclePostCollisionCallbackHandleClass::~AIVehiclePostCollisionCallbackHandleClass
AIVehiclePostCollisionCallbackHandleClass::~AIVehiclePostCollisionCallbackHandleClass() {

  return;
}

// 0x38b988 AIVehicleClass::AIVehicleClass
AIVehicleClass::AIVehicleClass(int hamsterRandomSeed, int tint) {
	// locals in the PS2 build (incl. inlined callees):
	// int seed;
	// int i;
  int *piVar1;
  uint uVar2;
  int iVar3;
  
  (this->m_driver3VehicleAutoPtr).m_pPointer = nullptr;

  iVar3 = 0x10;

  this->m_tint = tint;
  this->m_responsibleForDriver3Vehicle = true;
  ((HamsterRandomClass *)(&this->m_hamsterRandom))->seed(0x1e22b);
  this->m_bIsBorrowed = false;
  this->m_bHasEverBeenBorrowed = false;
  this->m_postCollisionCallBacked = false;
  this->m_maximumPostCollisionCallBackImpulseMagnitudeSquared = 0.0f;
  this->m_ui8PostCollisionCountdown = '\0';
  this->m_driverIsDead = false;
  (this->m_climbingCharacterAutoPtr).m_pPointer = nullptr;
  this->m_weaponDischargedTowards = false;
  this->m_failedHijack = false;
  this->m_awayFromJourney = false;
  new ((void *)(&this->m_AIVehiclePostCollisionCallbackHandle)) AIVehiclePostCollisionCallbackHandleClass();
  (this->m_hamsterRandom).m_index = 0;
  uVar2 = hamsterRandomSeed | 1;
  piVar1 = (this->m_hamsterRandom).m_state;
  do {
    *piVar1 = uVar2;
    iVar3 = iVar3 + -1;
    piVar1 = piVar1 + 1;
    uVar2 = uVar2 * 0x1e0f3 + 0x23ec4e;
  } while (-1 < iVar3);
  iVar3 = 0x13;
  do {
    iVar3 = iVar3 + -1;
    ((HamsterRandomClass *)(&this->m_hamsterRandom))->asInt32();
  } while (-1 < iVar3);
}

