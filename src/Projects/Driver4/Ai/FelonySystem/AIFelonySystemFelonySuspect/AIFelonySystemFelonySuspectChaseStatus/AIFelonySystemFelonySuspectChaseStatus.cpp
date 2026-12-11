// STATUS: PORTED untested: 0x138be0(PS2 factory call loops in emulator; reviewed vs asm twice)
// bucket: auto   PS2 file: Projects/Driver4/Ai/FelonySystem/AIFelonySystemFelonySuspect/AIFelonySystemFelonySuspectChaseStatus/AIFelonySystemFelonySuspectChaseStatus.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/FelonySystem/AIFelonySystemFelonySuspect/AIFelonySystemFelonySuspectChaseStatus/AIFelonySystemFelonySuspectChaseStatus.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x138be0 FelonySystemChaseStatusClass::CreateChaseTarget
void FelonySystemChaseStatusClass::CreateChaseTarget(struct CAutoPtr_const_CCharacter_int_ pCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  AIChaseTargetClass *pAVar1;
  
  pAVar1 = (AIChaseTargetClass *)(hamster__CreateObject(EFactoryType_ChaseTarget));
  hamster__GetFactoryName(EFactoryType_ChaseTarget);
  (this->m_theChaseTarget).m_pPointer = pAVar1;
  (pAVar1->m_piTargetCharacter).m_pPointer = pCharacter.m_pPointer;
  *(uint32_t *)&pAVar1->eTargetType = 0;
  (pAVar1->m_piTargetMovingObject).m_pPointer = (IMovingObject *)0x0;
  pAVar1 = (this->m_theChaseTarget).m_pPointer;
  pAVar1->m_ui8BehaviourFlags = pAVar1->m_ui8BehaviourFlags & 0xfb;
  pAVar1 = (this->m_theChaseTarget).m_pPointer;
  pAVar1->m_ui8BehaviourFlags = pAVar1->m_ui8BehaviourFlags & 0xf7;
  pAVar1 = (this->m_theChaseTarget).m_pPointer;
  pAVar1->m_ui8BehaviourFlags = pAVar1->m_ui8BehaviourFlags | 0x20;
  pAVar1 = (this->m_theChaseTarget).m_pPointer;
  pAVar1->m_ui8BehaviourFlags = pAVar1->m_ui8BehaviourFlags & 0xef;
  return;
}

#include <string.h>
static inline float bits_f(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

// 0x138c78 FelonySystemChaseStatusClass::UpdateSuspicion
void FelonySystemChaseStatusClass::UpdateSuspicion() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal rSuspicionLevelIncrement;
	// struct CAutoPtr_IPlayer_int_ piPlayer;
	// struct CAutoPtr_CCharacter_int_ playerCharacterPtr;
	CCharacter *target;
	float f;
	if (m_bHasJustGainedFelony != false && m_bRelevantFelonyLevelIsVehicles == false) {
		m_rSuspicionLevel = 1.0f;
		return;
	}
	if (m_bIsBeingChased != false) {
		if (m_bRelevantFelonyLevelIsVehicles != false) {
			m_rSuspicionLevel = 0.0f;
			return;
		}
		m_rSuspicionLevel = 1.0f;
		return;
	}
	if (m_bIsBeingWatched != false &&
	    (m_bIsWanted != false ||
	     ((CCharacter *)m_theChaseTarget.m_pPointer->m_piTargetCharacter.m_pPointer)->IsCharacterHoldingWeapon())) {
		f = bits_f(0x3ada740e);
		IPlayer *piPlayer = nullptr;
		CLifeSystem *ls = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
		if (ls->GetNumberOfPlayers() != 0) {
			piPlayer = ls->GetPlayer(EPlayer1);
		}
		if (piPlayer != nullptr) {
			CAutoPtr_CCharacter_int_ playerCharacterPtr = piPlayer->GetCharacter();
			CAutoPtr_CTarget_int_ t = playerCharacterPtr.m_pPointer->GetActualTarget();
			if (t.m_pPointer->m_eType == ETarget_FelonyCharacter || t.m_pPointer->m_eType == ETarget_FelonyVehicle) {
				f = bits_f(0x3b5a740e);
			}
		}
		if (m_bIsWanted != false) {
			target = (CCharacter *)m_theChaseTarget.m_pPointer->m_piTargetCharacter.m_pPointer;
			f = f * (625.0f / m_rNearestPatrolEntityDistanceSquared);
			CAutoPtr_IVehicle_int_ veh = target->GetVehicle();
			bool unarmedInVehicle = false;
			if (veh.m_pPointer != nullptr) {
				target = (CCharacter *)m_theChaseTarget.m_pPointer->m_piTargetCharacter.m_pPointer;
				unarmedInVehicle = !target->IsCharacterHoldingWeapon();
			}
			if (unarmedInVehicle) {
				f = f * bits_f(0x3e4ccccd);
			}
		}
		if (!(0.0f < f)) {
			return;
		}
		float s = m_rSuspicionLevel + f;
		m_rSuspicionLevel = s;
		if (1.0f < s) {
			m_rSuspicionLevel = 1.0f;
			m_bRelevantFelonyLevelIsVehicles = false;
		}
		return;
	}
	if (m_bIsWanted != false) {
		if (m_bRelevantFelonyLevelIsVehicles == false) {
			m_rSuspicionLevel = 1.0f;
			return;
		}
	}
	float cur = m_rSuspicionLevel;
	if (!(0.0f < cur)) {
		return;
	}
	float n = cur - bits_f(0x39da740f);
	m_rSuspicionLevel = n;
	if (n < 0.0f) {
		m_rSuspicionLevel = 0.0f;
	}
	return;
}

// 0x139000 FelonySystemChaseStatusClass::~FelonySystemChaseStatusClass
FelonySystemChaseStatusClass::~FelonySystemChaseStatusClass() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIChaseTargetClass_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_AIChaseTargetClass_int_ &r;
  AIChaseTargetClass *pPointer;
  void_hamster__SHamsterDelete d;
  
                    /* end of inlined section */
  ((AI__Cop__Class *)(&_Q22AI3Cop_manager))->AI__Cop__Class::removeFelonSuspect(*(this));
  pPointer = (this->m_theChaseTarget).m_pPointer;
  if (pPointer != (AIChaseTargetClass *)0x0) {
    d = void_hamster__SHamsterDelete();
    (&d)->operator()(pPointer);
  }
  return;
}

