// STATUS: PORTED (retest 2026-12-11: RESULT OK)
// bucket: broken   PS2 file: Projects/Driver4/Simulation/Audio/VehicleSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/VehicleSoundManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x223158 CVehicleSoundManager::CVehicleSoundManager
CVehicleSoundManager::CVehicleSoundManager() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// members (8 CVehicleSound, 8 CVirtualVehicleSound) are constructed by the compiler, as on the PS2
	this->m_scanDelay = 1;
	for (uint i = 0; i < 8; i++) {
		this->m_sFullFatSounds[i].piVehicle.m_pPointer = nullptr;
		this->m_sFullFatSounds[i].bHighPriority = false;
		this->m_sFullFatSounds[i].iPingOutDelay = 0;
	}
	for (uint i = 0; i < 8; i++) this->m_sVirtualSounds[i].piVehicle.m_pPointer = nullptr;
}

// 0x223238 CVehicleSoundManager::~CVehicleSoundManager
CVehicleSoundManager::~CVehicleSoundManager() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	for (uint i = 0; i < 8; i++) this->m_sFullFatSounds[i].piVehicle.m_pPointer = nullptr;
	for (uint i = 0; i < 8; i++) this->m_sVirtualSounds[i].piVehicle.m_pPointer = nullptr;
	// member destructors (virtual sounds 7..0, then full-fat sounds 7..0) run after the body, as on the PS2
}

// 0x223338 CVehicleSoundManager::Step
void CVehicleSoundManager::Step(struct MAv4 &camPos, uint32 loadBalanceFrame) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIVirtualVehicleClass_int_ piList[8];
	// uint count;
	// uint i;
	// bool bFound;
	// uint j;
	// struct CAutoPtr_const_AIVirtualVehicleClass_int_ &lhs;
	// struct AIVirtualVehicleClass *p;
	// struct AIVirtualVehicleClass *from;
	// struct CAutoPtr_IVehicle_int_ piList[8];
	// uint inserted;
	// uint lowestPrio;
	// bool found;
	// struct CAutoPtr_const_IVehicle_int_ &lhs;
	// struct IVehicle *p;
	// struct IVehicle *from;
	// struct CAutoPtr_CCharacter_int_ piChar;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// Hand-written from the asm (0x223338).
	uint32 scan = this->m_scanDelay - 1;
	this->m_scanDelay = scan;
	if (scan == 8) {
		struct CAutoPtr_AIVirtualVehicleClass_int_ piList[8];
		// the PS2 leaves piList uninitialised (CAutoPtr ctor is empty); the callee fills [0, count). Zeroed here for determinism.
		for (int k = 0; k < 8; k++) piList[k].m_pPointer = nullptr;
		uint count = ((AIManagerClass *)_7hamster_g_aSingletons[ESingletonType_AIManager])->GetNearbyActiveVirtualVehicles(camPos, piList, 8, 90.0f);
		for (uint i = 0; i < 8; i++) {
			SVirtualVehicleSound &slot = this->m_sVirtualSounds[i];
			if (slot.piVehicle.m_pPointer == nullptr) continue;
			if (!slot.sound.m_bInUse) {
				slot.piVehicle.m_pPointer = nullptr;
				continue;
			}
			bool bFound = false;
			for (uint j = 0; j < count; j++) {
				AIVirtualVehicleClass *v = piList[j].m_pPointer;
				if (v != nullptr && slot.piVehicle.m_pPointer == v) {
					slot.sound.Reactivate(CAutoPtr_const_AIVirtualVehicleClass_int_{v});
					piList[j].m_pPointer = nullptr;
					bFound = true;
					break;
				}
			}
			if (!bFound) slot.sound.Deactivate(false);
		}
		for (uint i = 0; i < 8; i++) {
			SVirtualVehicleSound &slot = this->m_sVirtualSounds[i];
			if (slot.piVehicle.m_pPointer != nullptr) continue;
			for (uint j = 0; j < count; j++) {
				AIVirtualVehicleClass *v = piList[j].m_pPointer;
				if (v == nullptr) continue;
				if (slot.sound.Activate(CAutoPtr_const_AIVirtualVehicleClass_int_{v})) {
					slot.piVehicle.m_pPointer = piList[j].m_pPointer;
					piList[j].m_pPointer = nullptr;
					break;
				}
			}
		}
	} else if (scan == 0) {
		struct CAutoPtr_IVehicle_int_ piList[8];
		// the PS2 leaves piList uninitialised (CAutoPtr ctor is empty); the callee fills [0, count). Zeroed here for determinism.
		for (int k = 0; k < 8; k++) piList[k].m_pPointer = nullptr;
		uint count = ((CIVehicleManager *)_7hamster_g_aSingletons[ESingletonType_VehicleManager])->GetNearbyVehicles(camPos, piList, 8, 90.0f);
		uint inserted = 0;
		uint lowestPrio = 0;
		for (uint i = 0; i < 8; i++) {
			SFullFatVehicleSound &slot = this->m_sFullFatSounds[i];
			if (slot.piVehicle.m_pPointer == nullptr) continue;
			bool found = false;
			for (uint j = 0; j < count; j++) {
				if (slot.piVehicle.m_pPointer == piList[j].m_pPointer) {
					slot.iPingOutDelay = 0x10;
					found = true;
					piList[j].m_pPointer = nullptr;
					inserted++;
					break;
				}
			}
			if (found) continue;
			if (slot.bHighPriority) continue;
			slot.iPingOutDelay = slot.iPingOutDelay - 1;
			if (slot.iPingOutDelay > 0) continue;
			slot.sound.Deactivate();
			slot.bHighPriority = false;
			slot.piVehicle.m_pPointer = nullptr;
			slot.iPingOutDelay = 0;
		}
		if (inserted != count) {
			for (uint i = 0; i < 8; i++) {
				SFullFatVehicleSound &slot = this->m_sFullFatSounds[i];
				if (slot.piVehicle.m_pPointer != nullptr) {
					if (!slot.bHighPriority && slot.iPingOutDelay < this->m_sFullFatSounds[lowestPrio].iPingOutDelay) lowestPrio = i;
					continue;
				}
				for (uint j = 0; j < count; j++) {
					if (piList[j].m_pPointer == nullptr) continue;
					if (slot.sound.Activate(CAutoPtr_const_IVehicle_int_{piList[j].m_pPointer})) {
						slot.bHighPriority = false;
						inserted++;
						slot.iPingOutDelay = 0x10;
						slot.piVehicle.m_pPointer = piList[j].m_pPointer;
						piList[j].m_pPointer = nullptr;
						break;
					}
				}
			}
			if (inserted != count) {
				IPlayer *pPlayer = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
				if (pPlayer != nullptr) {
					CCharacter *piChar = pPlayer->GetCharacter().m_pPointer;
					if (piChar != nullptr) {
						IVehicle *piVehicle = piChar->GetVehicle().m_pPointer;
						if (piVehicle != nullptr) {
							for (uint j = 0; j < count; j++) {
								if (piList[j].m_pPointer != piVehicle) continue;
								SFullFatVehicleSound &low = this->m_sFullFatSounds[lowestPrio];
								low.sound.Deactivate();
								if (low.sound.Activate(CAutoPtr_const_IVehicle_int_{piList[j].m_pPointer})) {
									low.iPingOutDelay = 0x10;
									low.piVehicle.m_pPointer = piList[j].m_pPointer;
									low.bHighPriority = false;
								}
								break;
							}
						}
					}
				}
			}
		}
		this->m_scanDelay = 0x10;
	}
	if (loadBalanceFrame < 5) {
		// jump table at 0x4400a0
		if (loadBalanceFrame == 0) {
			for (uint i = 0; i < 8; i++) this->m_sFullFatSounds[i].sound.Commit();
			for (uint i = 0; i < 8; i++) this->m_sVirtualSounds[i].sound.Commit();
		} else {
			uint a = (loadBalanceFrame - 1) * 2;
			this->m_sFullFatSounds[a].sound.Update();
			this->m_sFullFatSounds[a + 1].sound.Update();
			this->m_sVirtualSounds[a].sound.Update();
			this->m_sVirtualSounds[a + 1].sound.Update();
		}
	}
}

// 0x223a60 CVehicleSoundManager::Silence
void CVehicleSoundManager::Silence() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	for (uint i = 0; i < 8; i++) {
		if (this->m_sFullFatSounds[i].piVehicle.m_pPointer != nullptr) {
			this->m_sFullFatSounds[i].sound.Deactivate();
			this->m_sFullFatSounds[i].piVehicle.m_pPointer = nullptr;
			this->m_sFullFatSounds[i].iPingOutDelay = 0;
			this->m_sFullFatSounds[i].bHighPriority = false;
		}
	}
	for (uint i = 0; i < 8; i++) {
		this->m_sVirtualSounds[i].sound.Deactivate(true);
		this->m_sVirtualSounds[i].piVehicle.m_pPointer = nullptr;
	}
}

// 0x223b18 CVehicleSoundManager::RemoveVehicle
void CVehicleSoundManager::RemoveVehicle(struct CAutoPtr_const_IVehicle_int_ piVehicle) {
	if (piVehicle.m_pPointer == nullptr) return;
	for (uint i = 0; i < 8; i++) {
		if (this->m_sFullFatSounds[i].piVehicle.m_pPointer == piVehicle.m_pPointer) {
			this->m_sFullFatSounds[i].sound.Deactivate();
			this->m_sFullFatSounds[i].bHighPriority = false;
			this->m_sFullFatSounds[i].piVehicle.m_pPointer = nullptr;
			this->m_sFullFatSounds[i].iPingOutDelay = 0;
			return;
		}
	}
}

// 0x223b80 CVehicleSoundManager::RemoveVirtualVehicle
void CVehicleSoundManager::RemoveVirtualVehicle(struct CAutoPtr_const_AIVirtualVehicleClass_int_ piVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	if (piVehicle.m_pPointer == nullptr) return;
	for (uint i = 0; i < 8; i++) {
		if (this->m_sVirtualSounds[i].piVehicle.m_pPointer == piVehicle.m_pPointer) {
			this->m_sVirtualSounds[i].sound.Deactivate(false);
			this->m_sVirtualSounds[i].piVehicle.m_pPointer = nullptr;
			return;
		}
	}
}

// 0x223be0 CVehicleSoundManager::HookUp
void CVehicleSoundManager::HookUp(struct CAutoPtr_const_IVehicle_int_ piVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// struct CAutoPtr_const_IVehicle_int_ &lhs;
  uint i;
  
  if (piVehicle.m_pPointer != nullptr) {
    for (i = 0; i < 8; i = i + 1) {
      if (this->m_sFullFatSounds[i].piVehicle.m_pPointer == piVehicle.m_pPointer) {
        ((CVehicleSound *)(&this->m_sFullFatSounds[i].sound))->HookUp(true);
        return;
      }
    }
  }
  return;
}

// 0x223c38 CVehicleSoundManager::UnHook
void CVehicleSoundManager::UnHook(struct CAutoPtr_const_IVehicle_int_ piVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// struct CAutoPtr_const_IVehicle_int_ &lhs;
  uint i;
  
  if (piVehicle.m_pPointer != nullptr) {
    for (i = 0; i < 8; i = i + 1) {
      if (this->m_sFullFatSounds[i].piVehicle.m_pPointer == piVehicle.m_pPointer) {
        ((CVehicleSound *)(&this->m_sFullFatSounds[i].sound))->HookUp(false);
        return;
      }
    }
  }
  return;
}

// 0x223c90 CVehicleSoundManager::OpenDoor
void CVehicleSoundManager::OpenDoor(struct CAutoPtr_const_IVehicle_int_ piVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// struct CAutoPtr_const_IVehicle_int_ &lhs;
  uint i;
  
  if (piVehicle.m_pPointer != nullptr) {
    for (i = 0; i < 8; i = i + 1) {
      if (this->m_sFullFatSounds[i].piVehicle.m_pPointer == piVehicle.m_pPointer) {
        ((CVehicleSound *)(&this->m_sFullFatSounds[i].sound))->DoorOpen(true);
        return;
      }
    }
  }
  return;
}

