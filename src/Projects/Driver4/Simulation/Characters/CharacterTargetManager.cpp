// STATUS: PORTED untested: 0x238c28(PS2 out-of-bounds on every trial) 0x238d30(PS2 out-of-bounds / world too large); hand-reviewed against asm
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Characters/CharacterTargetManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/CharacterTargetManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cmath>
#include <cstring>

// VU0: |pos - centre| (dot ((x+y)+z)+w, PS2 sqrt.s = sqrt(|x|)) <= radius; NaN gives false
static inline bool ctmWithinRadius(const MAv4 &position, const float *centre, float fRadius) {
	const float *p = AP_F4(position.m_Vector);
	float d[4];
	for (int l = 0; l < 4; l++) { d[l] = p[l] - centre[l]; d[l] = d[l] * d[l]; }
	float distance = sqrtf(fabsf(((d[0] + d[1]) + d[2]) + d[3]));
	return distance <= fRadius;
}

// 0x238c28 CCharacterTargetManager::CreateTarget
struct CAutoPtr_CTarget_int_ CCharacterTargetManager::CreateTarget() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  CTarget *pCVar1;
  CTarget *pCVar2;
  
  pCVar2 = (CTarget *)(hamster__CreateObject(EFactoryType_CharacterTarget));
  hamster__GetFactoryName(EFactoryType_CharacterTarget);
  pCVar1 = (this->m_p_targetHead).m_pPointer;
  if (pCVar1 != (CTarget *)0x0) {
    (pCVar1->m_p_targetPrev).m_pPointer = pCVar2;
  }
  (pCVar2->m_p_targetNext).m_pPointer = (this->m_p_targetHead).m_pPointer;
  (this->m_p_targetHead).m_pPointer = pCVar2;
  this->m_uiNumTargets = this->m_uiNumTargets + 1;
  return CAutoPtr_CTarget_int_{(decltype(CAutoPtr_CTarget_int_::m_pPointer))(pCVar2)};
}

// 0x238c90 CCharacterTargetManager::DeleteTarget
void CCharacterTargetManager::DeleteTarget(struct CAutoPtr_CTarget_int_ &target) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CTarget_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_CTarget_int_ &r;
  CTarget *pCVar1;
  CTarget *pCVar2;
  void_hamster__SHamsterDelete d;
  
  pCVar2 = target.m_pPointer;
  pCVar1 = (pCVar2->m_p_targetPrev).m_pPointer;
  if (pCVar1 == nullptr) {
    pCVar2 = (pCVar2->m_p_targetNext).m_pPointer;
    if (pCVar2 == nullptr) {
      (this->m_p_targetHead).m_pPointer = nullptr;
    }
    else {
      (this->m_p_targetHead).m_pPointer = pCVar2;
    }
  }
  else {
    (pCVar1->m_p_targetNext).m_pPointer = (pCVar2->m_p_targetNext).m_pPointer;
  }
  pCVar2 = (target.m_pPointer->m_p_targetNext).m_pPointer;
  if (pCVar2 == nullptr) {
    pCVar2 = target.m_pPointer;
  }
  else {
    (pCVar2->m_p_targetPrev).m_pPointer = (target.m_pPointer->m_p_targetPrev).m_pPointer;
    pCVar2 = target.m_pPointer;
  }
  (pCVar2->m_p_targetNext).m_pPointer = nullptr;
  (target.m_pPointer->m_p_targetPrev).m_pPointer = nullptr;
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(target.m_pPointer);
  target.m_pPointer = nullptr;
  this->m_uiNumTargets = this->m_uiNumTargets - 1;
  return;
}

// 0x238d30 CCharacterTargetManager::AcquireTargets
uint32 CCharacterTargetManager::AcquireTargets(struct MAv4 vecCentre, float fRadius) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiNumAIVehicles;
	// uint32 uiNumAICharacters;
	// TTargetableCharacters &targetableCharacters;
	// TTargetableVehicles &targetableVehicles;
	// TTargetableProps &targetableProps;
	// TTargetableHelicopters &targetableHelicopters;
	// struct CNetworkCharacter *p_NetCharacter;
	// struct CNetworkVehicle *p_NetVehicle;
	// struct fixed_vector_hamster__CAutoPtr_PedestrianClass_int__32_ri__fuz_container_failure_policy_ pedsPtr;
	// struct CAutoPtr_PedestrianClass_int_ *itCurrent;
	// uint32 i;
	// MAreal result;
	// uint i;
	// size_t index;
	// uint128_t t2;
	// uint128_t t1;
	// struct MAv4 dummy;
	// struct MAv3 vecPos3;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// size_t size;
	// int32 currentPatrolCarTypeAsInt;
	// uint32 uiNumFelVehicles;
	// uint32 uiNumFelCharacters;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ p_felVehicle;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ p_felCharacter;
	// Hand-written from the asm (0x238d30)
	float centre[4];
	memcpy(centre, AP_F4(vecCentre.m_Vector), 16);
	this->m_uiTargetArrayCount = 0;
	uint32 uiNumAIVehicles = ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerNumberOfAIVehicles();
	for (uint32 i = 0; i < uiNumAIVehicles; i++) {
		AIVehicleClass *p_aiVehicle = ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerAIVehicle(i);
		if (ctmWithinRadius(p_aiVehicle->position(), centre, fRadius) && this->m_uiTargetArrayCount < 0x20) {
			CAutoPtr_AIVehicleClass_int_ ptr;
			ptr.m_pPointer = p_aiVehicle;
			this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsAIVehicle(ptr);
			this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
		}
	}
	uint32 uiNumAICharacters = ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->numberOfAIManagerCharacters();
	for (uint32 i = 0; i < uiNumAICharacters; i++) {
		AIManagerCharacterClass *p_aiCharacter = ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerCharacterPtr(i);
		ICharacter *character = p_aiCharacter->AIManagerCharacterCharacterAutoPtr().m_pPointer;
		if (character == nullptr) continue;
		if (character->GetVehicle().m_pPointer != nullptr) continue;
		ICharacter *character2 = p_aiCharacter->AIManagerCharacterCharacterAutoPtr().m_pPointer;
		MAv4 position = static_cast<IMovingObject *>(character2)->GetPosition();
		if (ctmWithinRadius(position, centre, fRadius) && this->m_uiTargetArrayCount < 0x20) {
			CAutoPtr_AIManagerCharacterClass_int_ ptr;
			ptr.m_pPointer = p_aiCharacter;
			this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsAICharacter(ptr);
			this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
		}
	}
	TTargetableCharacters &targetableCharacters = ((CTargetManager *)_7hamster_g_aSingletons[0xb2])->GetTargetableLifeSystemCharacters();
	for (uint32 i = 0; i < (uint32)targetableCharacters.m_size; i++) {
		CLifeInstance_Character *p_lsCharacter = targetableCharacters.m_array[i].m_pPointer;
		if (p_lsCharacter->inVehicle()) continue;
		MAv4 &position = p_lsCharacter->initialPosition();
		if (ctmWithinRadius(position, centre, fRadius) && this->m_uiTargetArrayCount < 0x20) {
			CAutoPtr_CLifeInstance_Character_int_ ptr;
			ptr.m_pPointer = p_lsCharacter;
			this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsLifeSystemCharacter(ptr);
			this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
		}
	}
	TTargetableVehicles &targetableVehicles = ((CTargetManager *)_7hamster_g_aSingletons[0xb2])->GetTargetableLifeSystemVehicles();
	for (uint32 i = 0; i < (uint32)targetableVehicles.m_size; i++) {
		CLifeInstance_Vehicle *p_lsVehicle = targetableVehicles.m_array[i].m_pPointer;
		if (ctmWithinRadius(p_lsVehicle->position(0), centre, fRadius) && this->m_uiTargetArrayCount < 0x20) {
			CAutoPtr_CLifeInstance_Vehicle_int_ ptr;
			ptr.m_pPointer = p_lsVehicle;
			this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsLifeSystemVehicle(ptr);
			this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
		}
	}
	TTargetableProps &targetableProps = ((CTargetManager *)_7hamster_g_aSingletons[0xb2])->GetTargetableLifeSystemProps();
	for (uint32 i = 0; i < (uint32)targetableProps.m_size; i++) {
		ILifeActor_Prop *p_lsProp = targetableProps.m_array[i].m_pPointer;
		if (ctmWithinRadius(p_lsProp->GetPosition(), centre, fRadius) && this->m_uiTargetArrayCount < 0x20) {
			CAutoPtr_ILifeActor_Prop_int_ ptr;
			ptr.m_pPointer = p_lsProp;
			this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsLifeSystemProp(ptr);
			this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
		}
	}
	TTargetableHelicopters &targetableHelicopters = ((CTargetManager *)_7hamster_g_aSingletons[0xb2])->GetTargetableLifeSystemHelicopters();
	for (uint32 i = 0; i < (uint32)targetableHelicopters.m_size; i++) {
		CLifeActor_Helicopter *p_lsHelicopter = targetableHelicopters.m_array[i].m_pPointer;
		if (ctmWithinRadius(p_lsHelicopter->GetPosition(), centre, fRadius) && this->m_uiTargetArrayCount < 0x20) {
			CAutoPtr_CLifeActor_Helicopter_int_ ptr;
			ptr.m_pPointer = p_lsHelicopter;
			this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsLifeSystemHelicopter(ptr);
			this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
		}
	}
	// network characters: the inlined position is (0,0,0,0)
	for (CNetworkCharacter *p_NetCharacter = _17CNetworkCharacter_m_Head; p_NetCharacter != nullptr; p_NetCharacter = p_NetCharacter->m_Next) {
		MAv4 position;
		AP_SET4(position.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		if (ctmWithinRadius(position, centre, fRadius) && this->m_uiTargetArrayCount < 0x20) {
			this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsNetworkCharacter(p_NetCharacter);
			this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
		}
	}
	// network vehicles: the inlined position is (0,0,0,1)
	for (CNetworkVehicle *p_NetVehicle = _15CNetworkVehicle_m_Head; p_NetVehicle != nullptr; p_NetVehicle = p_NetVehicle->m_Next) {
		MAv4 position;
		AP_SET4(position.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		if (ctmWithinRadius(position, centre, fRadius) && this->m_uiTargetArrayCount < 0x20) {
			this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsNetworkVehicle(p_NetVehicle);
			this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
		}
	}
	// local copy of the pedestrian list (inlined fixed_vector copy)
	AIPedestrianManager *pedestrianManager = (AIPedestrianManager *)_7hamster_g_aSingletons[0x26];
	uint32 pedCount = (uint32)pedestrianManager->m_tPedestrian.m_size;
	PedestrianClass *pedsPtr[32];
	for (uint32 i = 0; i < pedCount; i++) pedsPtr[i] = pedestrianManager->m_tPedestrian.m_array[i].m_pPointer;
	for (uint32 i = 0; i < pedCount; i++) {
		PedestrianClass *pedestrian = pedsPtr[i];
		if (pedestrian == nullptr) continue;
		if (pedestrian->m_childOf != 0) continue;
		MAv4 position = static_cast<IMovingObject *>(static_cast<ICharacter *>(pedestrian->m_pCCharacter.m_pPointer))->GetPosition();
		if (!ctmWithinRadius(position, centre, fRadius)) continue;
		if (this->m_uiTargetArrayCount < 0x20) {
			CAutoPtr_PedestrianClass_int_ ptr;
			ptr.m_pPointer = pedestrian;
			this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsPedestrian(ptr);
			this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
		}
	}
	for (int carType = 0; carType < 2; carType++) {
		AIFelonySystemFelonyManagerClass *felonyManager = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
		uint32 uiNumFelVehicles = felonyManager->GetNumPatrolVehicles((AIFelonySystemPatrolCarTypeEnum)carType);
		for (uint32 i = 0; i < uiNumFelVehicles; i++) {
			AIFelonySystemPatrolVehicleClass *p_felVehicle = ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetPatrolVehicle(i, (AIFelonySystemPatrolCarTypeEnum)carType).m_pPointer;
			IVehicle *vehicle = p_felVehicle->m_piVehicle.m_pPointer;
			if (vehicle != nullptr) {
				MAv4 position = static_cast<IMovingObject *>(vehicle)->GetPosition();
				if (ctmWithinRadius(position, centre, fRadius) && this->m_uiTargetArrayCount < 0x20) {
					CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ ptr;
					ptr.m_pPointer = p_felVehicle;
					this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsFelonyVehicle(ptr);
					this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
				}
			} else {
				AIFelonySystemPatrolCharacterClass *driver = p_felVehicle->m_piVehicleDriver.m_pPointer;
				if (driver == nullptr) continue;
				AIChasePursuerClass *pursuer = driver->m_theChasePurser.m_pPointer;
				if ((int)pursuer->ePursuerType != 2) continue;   // E_PURSUERTYPE_HELICOPTER
				MAv4 position = pursuer->GetPursuerPosition();
				if (ctmWithinRadius(position, centre, fRadius) && this->m_uiTargetArrayCount < 0x20) {
					CAutoPtr_AIHelicopterClass_int_ ptr;
					ptr.m_pPointer = p_felVehicle->m_piVehicleDriver.m_pPointer->m_theChasePurser.m_pPointer->m_piPursuerHelicopter.m_pPointer;
					this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsFelonyHelicopter(ptr);
					this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
				}
			}
		}
		uint32 uiNumFelCharacters = ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetNumPatrolCharacters((AIFelonySystemPatrolCarTypeEnum)carType);
		for (uint32 i = 0; i < uiNumFelCharacters; i++) {
			AIFelonySystemPatrolCharacterClass *p_felCharacter = ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetPatrolCharacter(i, (AIFelonySystemPatrolCarTypeEnum)carType).m_pPointer;
			AIChasePursuerClass *pursuer = p_felCharacter->m_theChasePurser.m_pPointer;
			if ((int)pursuer->ePursuerType != 0) continue;   // E_PURSUERTYPE_CHARACTER
			if (static_cast<ICharacter *>(pursuer->m_piPursuerCharacter.m_pPointer)->GetVehicle().m_pPointer != nullptr) continue;
			MAv4 position = pursuer->GetPursuerPosition();
			if (ctmWithinRadius(position, centre, fRadius) && this->m_uiTargetArrayCount < 0x20) {
				CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ ptr;
				ptr.m_pPointer = p_felCharacter;
				this->m_a_targetArray[this->m_uiTargetArrayCount].SetAsFelonyCharacter(ptr);
				this->m_uiTargetArrayCount = this->m_uiTargetArrayCount + 1;
			}
		}
	}
	return this->m_uiTargetArrayCount;
}

// 0x239868 CCharacterTargetManager::AssignParentCharacter
void CCharacterTargetManager::AssignParentCharacter(struct CAutoPtr_ICharacter_int_ piCharacter, struct CAutoPtr_CTarget_int_ p_target) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiNumAICharacters;
	// TTargetableCharacters &targetableCharacters;
	// uint32 uiNumFelCharacters;
	// uint32 i;
	// uint i;
	// size_t index;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ p_felCharacter;
	// Hand-written from the asm (0x239868)
	uint32 uiNumAICharacters = ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->numberOfAIManagerCharacters();
	for (uint32 i = 0; i < uiNumAICharacters; i++) {
		AIManagerCharacterClass *p_aiCharacter = ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerCharacterPtr(i);
		if (p_aiCharacter->AIManagerCharacterCharacterAutoPtr().m_pPointer == piCharacter.m_pPointer) {
			CAutoPtr_AIManagerCharacterClass_int_ ptr;
			ptr.m_pPointer = p_aiCharacter;
			p_target.m_pPointer->SetAsAICharacter(ptr);
			return;
		}
	}
	TTargetableCharacters &targetableCharacters = ((CTargetManager *)_7hamster_g_aSingletons[0xb2])->GetTargetableLifeSystemCharacters();
	for (uint32 i = 0; i < (uint32)targetableCharacters.m_size; i++) {
		CLifeInstance_Character *p_lsCharacter = targetableCharacters.m_array[i].m_pPointer;
		CCharacter *character = p_lsCharacter->GetCharacter();
		if (static_cast<ICharacter *>(character) == piCharacter.m_pPointer) {
			CAutoPtr_CLifeInstance_Character_int_ ptr;
			ptr.m_pPointer = p_lsCharacter;
			p_target.m_pPointer->SetAsLifeSystemCharacter(ptr);
			return;
		}
	}
	uint32 uiNumFelCharacters = ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetNumPatrolCharacters((AIFelonySystemPatrolCarTypeEnum)0);
	for (uint32 i = 0; i < uiNumFelCharacters; i++) {
		CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ p_felCharacter = ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetPatrolCharacter(i, (AIFelonySystemPatrolCarTypeEnum)0);
		if (static_cast<ICharacter *>(p_felCharacter.m_pPointer->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer) == piCharacter.m_pPointer) {
			p_target.m_pPointer->SetAsFelonyCharacter(p_felCharacter);
			return;
		}
	}
}

// 0x239b48 CCharacterTargetManager::~CCharacterTargetManager
CCharacterTargetManager::~CCharacterTargetManager() {
  CCharacterTargetManager *pCVar1;
  CCharacterTargetManager *this_00;
  
  hamster__DeleteCageObject(ECageType_CharacterTarget);
  this_00 = this + 1;
  pCVar1 = this;
  if (this != (CCharacterTargetManager *)0xfffffff0) {
    while ((CCharacterTargetManager *)this->m_a_targetArray != this_00) {
      this_00 = (CCharacterTargetManager *)(pCVar1->m_a_targetArray + 0x1f);
      (((CTarget *)this_00))->~CTarget();
      pCVar1 = (CCharacterTargetManager *)(pCVar1[-1].m_a_targetArray + 0x1f);
    }
  }
  return;
}

// 0x239bd0 CCharacterTargetManager::Notify_Deletion
void CCharacterTargetManager::Notify_Deletion(void *p_vDeleted, ETargetType eType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CTarget_int_ p_target;
  CTarget *this_00;
  
  for (this_00 = (this->m_p_targetHead).m_pPointer; this_00 != nullptr; this_00 = (this_00->m_p_targetNext).m_pPointer) {
    this_00->InvalidateIfMatches(p_vDeleted, eType);
  }
  return;
}

// 0x239c28 CCharacterTargetManager::CharacterHasLeftVehicle
void CCharacterTargetManager::CharacterHasLeftVehicle(struct CAutoPtr_ICharacter_int_ piCharacter, struct CAutoPtr_IVehicle_int_ piVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CTarget_int_ p_target;
  CAutoPtr_IVehicle_int_ CVar1;
  CAutoPtr_ICharacter_int_ CVar2;
  CAutoPtr_CTarget_int_ p_target;
  
  p_target.m_pPointer = (this->m_p_targetHead).m_pPointer;
  while ((p_target.m_pPointer != nullptr && (CVar1 = ((CTarget *)(p_target.m_pPointer))->GetIVehicle(), CVar1.m_pPointer != piVehicle.m_pPointer))) {
    p_target.m_pPointer = ((p_target.m_pPointer)->m_p_targetNext).m_pPointer;
  }
  if ((p_target.m_pPointer != nullptr) && (CVar2 = ((CTarget *)(p_target.m_pPointer))->GetICharacter(), CVar2.m_pPointer == piCharacter.m_pPointer)) {
    this->AssignParentCharacter(piCharacter, p_target);
  }
  return;
}

// 0x239cc0 CCharacterTargetManager::GetAcquiredTarget
struct CTarget &CCharacterTargetManager::GetAcquiredTarget(uint32 uiTarget) {
  return *(this->m_a_targetArray + uiTarget);
}

// 0x239cd0 CCharacterTargetManager::GetAcquiredTargetPtr
struct CAutoPtr_CTarget_int_ CCharacterTargetManager::GetAcquiredTargetPtr(uint32 uiTarget) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CTarget *pToCopy;
	// struct CTarget *from;
	// struct CTarget *p;
  return CAutoPtr_CTarget_int_{(decltype(CAutoPtr_CTarget_int_::m_pPointer))((this->m_a_targetArray + uiTarget))};
}

