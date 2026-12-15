// STATUS: PORTED note: 0x11e4d0 AIChaseManagerPtr FAILs only for garbage index >= 3 (array has 3 elements; the pointer lands in other fields, PC layout differs); one-line match of asm
// note (regression 2026-12-11): AIChaseManagerPtr FAILs only for garbage indices past the array (PS2 stride 0x140 vs PC stride); Step now binds GetLifeProgression() by reference
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarAIManager/AICopCarAIManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarAIManager/AICopCarAIManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include <string.h>

// 0x11ca80 AICopCarAIManagerClass::AICopCarAIManagerClass
AICopCarAIManagerClass::AICopCarAIManagerClass()
    : theAISearchRouteFinderRoadMap(AI__Game__driver4Ptr()->m_AIAtlas),
      theAISearchMacroPathFinderCellMap(true, eHeuristicType_LengthSquared),
      theAISearchMicroPathFinderCellMap(true, eHeuristicType_LengthUnderEstimate) {
	// PS2: vtable store, then the three AIChaseManagerClass constructors (members, built by C++ before this body)
	this->m_ui8MaxNumChaseAntiTargets = 0;
	this->m_ui8NumChaseAntiTargets = 0;
	this->m_ui8UpdateInterval = 0;
	this->m_ui8IntervalTimer = 0;
	this->m_ui8CurrentCopToUpdate = 0;
	this->m_bTargetSet = false;
	this->m_bCopCarActive = false;
	this->m_ui8MaxNumChaseCoordinators = 6;
	this->m_ui8MaxNumChaseTargets = 6;
	this->m_ui8MaxNumChaseAIs = 5;
	this->m_ui8MaxNumChasePursuers = 5;
	this->m_routeFinderMemory.m_pMemory = nullptr;
	this->m_routeFinderMemory.m_pFirstUsed = nullptr;
	this->m_pathFinderMemory.m_pMemory = nullptr;
	this->m_pathFinderMemory.m_pFirstUsed = nullptr;
	this->m_thePortalList.m_ui8UpperPortalIndex = 0xff;
	fuz_inline::init(this->m_thePortalList.m_thePortalList);
	this->m_thePortalList.m_ui8LowerPortalIndex = 0;
	this->m_HamsterRandom.seed(0x1e22b);
}

// 0x11cbf0 AICopCarAIManagerClass::~AICopCarAIManagerClass
AICopCarAIManagerClass::~AICopCarAIManagerClass() {
	this->CleanupAllChaseManagers();
	{
		fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderCellMapPortalClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ first;
		fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderCellMapPortalClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ last;
		first.debug.ptr = this->m_thePortalList.m_thePortalList.m_end.next;
		last.debug.ptr = &this->m_thePortalList.m_thePortalList.m_end;
		void_fuz__memory_op__resolve_trivial_false___destruct_iterator_range_fuz__fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderCellMapPortalClass__16__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____(first, last);
	}
	if (this->m_pathFinderMemory.m_pMemory != nullptr) {
		__builtin_vec_delete(this->m_pathFinderMemory.m_pMemory);
	}
	if (this->m_routeFinderMemory.m_pMemory != nullptr) {
		__builtin_vec_delete(this->m_routeFinderMemory.m_pMemory);
	}
	// PS2: the three AIChaseManagerClass destructors run here (members, destroyed by C++ after this body)
}

// 0x11cce8 AICopCarAIManagerClass::Initialise
void AICopCarAIManagerClass::Initialise() {
	// FixedSizeAllocator::Initialise (route finder), element count 1000
	this->m_routeFinderMemory.m_MaxElements = 1000;
	FSA_ELEMENT__14_32101 *routeElements = (FSA_ELEMENT__14_32101 *)__builtin_vec_new(sizeof(FSA_ELEMENT__14_32101) * 1000);
	for (unsigned int i = 0; i < 1000; i++) {
		routeElements[i].UserType.m_pParent = nullptr;
		routeElements[i].UserType.m_pChild = nullptr;
		routeElements[i].UserType.m_G = 0.0f;
		routeElements[i].UserType.m_H = 0.0f;
		routeElements[i].UserType.m_F = 0.0f;
		new ((void *)&routeElements[i].UserType.m_StateRep) AISearchRouteFinderStateClass();
	}
	this->m_routeFinderMemory.m_pMemory = routeElements;
	this->m_routeFinderMemory.m_pFirstFree = routeElements;
	memset((void *)routeElements, 0, this->m_routeFinderMemory.m_MaxElements * sizeof(FSA_ELEMENT__14_32101));
	{
		FSA_ELEMENT__14_32101 *elements = (FSA_ELEMENT__14_32101 *)this->m_routeFinderMemory.m_pFirstFree;
		unsigned int count = this->m_routeFinderMemory.m_MaxElements;
		for (unsigned int i = 0; i < count; i++) {
			elements[i].pPrev = (i == 0) ? (FSA_ELEMENT__14_32101 *)nullptr : &elements[i - 1];
			elements[i].pNext = &elements[i + 1];
		}
		((FSA_ELEMENT__14_32101 *)this->m_routeFinderMemory.m_pFirstFree)->pPrev = nullptr;
		if (count != 0) {
			elements[count - 1].pNext = nullptr;
		}
	}
	// FixedSizeAllocator::Initialise (path finder), element count 1000
	this->m_pathFinderMemory.m_MaxElements = 1000;
	FSA_ELEMENT *pathElements = (FSA_ELEMENT *)__builtin_vec_new(sizeof(FSA_ELEMENT) * 1000);
	for (unsigned int i = 0; i < 1000; i++) {
		pathElements[i].UserType.m_pParent = nullptr;
		pathElements[i].UserType.m_pChild = nullptr;
		pathElements[i].UserType.m_G = 0.0f;
		pathElements[i].UserType.m_H = 0.0f;
		pathElements[i].UserType.m_F = 0.0f;
		pathElements[i].UserType.m_StateRep.m_PositionVector.m_s = 0.0f;
		pathElements[i].UserType.m_StateRep.m_PositionVector.m_t = 0.0f;
		pathElements[i].UserType.m_StateRep.m_CellMapCoords.m_s = 0;
		pathElements[i].UserType.m_StateRep.m_CellMapCoords.m_t = 0;
		pathElements[i].UserType.m_StateRep.m_ui8PortalIndex = 0xff;
	}
	this->m_pathFinderMemory.m_pMemory = pathElements;
	this->m_pathFinderMemory.m_pFirstFree = pathElements;
	memset(pathElements, 0, this->m_pathFinderMemory.m_MaxElements * sizeof(FSA_ELEMENT));
	{
		FSA_ELEMENT *elements = this->m_pathFinderMemory.m_pFirstFree;
		unsigned int count = this->m_pathFinderMemory.m_MaxElements;
		for (unsigned int i = 0; i < count; i++) {
			elements[i].pPrev = (i == 0) ? (FSA_ELEMENT *)nullptr : &elements[i - 1];
			elements[i].pNext = &elements[i + 1];
		}
		this->m_pathFinderMemory.m_pFirstFree->pPrev = nullptr;
		if (count != 0) {
			elements[count - 1].pNext = nullptr;
		}
	}
	this->theAISearchMacroPathFinderCellMap.m_thePortalListPointer = &this->m_thePortalList;
	this->theAISearchMicroPathFinderCellMap.m_thePortalListPointer = &this->m_thePortalList;
	this->UpdateCellMapData();
}

// 0x11cf30 AICopCarAIManagerClass::Step
void AICopCarAIManagerClass::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// int currentLifeEventID;
	// uint8 iterateCount;
	// uint32 inPermittedRoadsSubSetArraySize;
	// uint32 currentChaseCarTypeAsInt;
	// int8 chaseAIToFlagSafeDevirt;
	// int8 chaseAIToMacroUpdate;
	// int8 chaseAIToMicroUpdate;
	// int8 chaseAIToDriveUpdate;
  byte bVar1;
  CLifeProgression *this_00;
  int iVar2;
  AI__Road__Class **ppCVar3;
  unsigned int uVar4;
  int8 chaseAIToMacroUpdate;
  uint8 chaseAIToMicroUpdate;
  AIChaseManagerClass *this_01;
  uint uVar5;
  uint8 iterateCount;
  
  (this)->UpdateCellMapData();
  if (this->m_bCopCarActive == false) {
    return;
  }
  CLifeProgression &__rv613182 = (GetLifeProgression());
  this_00 = &__rv613182;
  iVar2 = ((CLifeProgression *)(this_00))->CLifeProgression::GetActiveLifeEventID();
  if (iVar2 == 0xd1) {
LAB_0011cffc:
    ppCVar3 = _Q42AI4Game2GP9Manhattan_roadPtrArray;
    uVar4 = _Q42AI4Game2GP9Manhattan_positionArraySize;
  }
  else if (iVar2 < 0xd2) {
    if ((iVar2 != 0x56) && (iVar2 != 0x5c)) {
      (this->theAISearchRouteFinderRoadMap).m_permittedRoadsSubSetArrayPtr = (AI__Road__Class **)0x0;
      goto LAB_0011d028;
    }
    ppCVar3 = _Q42AI4Game2GP9NewJersey_roadPtrArray;
    uVar4 = _Q42AI4Game2GP9NewJersey_positionArraySize;
  }
  else {
    if (iVar2 != 0xf6) {
      if (iVar2 < 0xf7) {
        if (iVar2 == 0xd2) goto LAB_0011d010;
        (this->theAISearchRouteFinderRoadMap).m_permittedRoadsSubSetArrayPtr =
             (AI__Road__Class **)0x0;
      }
      else {
        if (iVar2 == 0x159) goto LAB_0011cffc;
        (this->theAISearchRouteFinderRoadMap).m_permittedRoadsSubSetArrayPtr =
             (AI__Road__Class **)0x0;
      }
LAB_0011d028:
      (this->theAISearchRouteFinderRoadMap).m_ui32PermittedRoadsSubSetArraySize = 0;
      goto LAB_0011d02c;
    }
LAB_0011d010:
    ppCVar3 = _Q42AI4Game2GP8Brooklyn_roadPtrArray;
    uVar4 = _Q42AI4Game2GP8Brooklyn_positionArraySize;
  }
  (this->theAISearchRouteFinderRoadMap).m_permittedRoadsSubSetArrayPtr = ppCVar3;
  (this->theAISearchRouteFinderRoadMap).m_ui32PermittedRoadsSubSetArraySize = uVar4;
LAB_0011d02c:
  iterateCount = '\0';
  uVar5 = 0;
  this_01 = this->m_theAIChaseManagerArray;
  do {
    ((AIChaseManagerClass *)(this_01))->AIChaseManagerClass::UpdateAllCoordinators();
    iVar2 = -1;
    chaseAIToMacroUpdate = -1;
    chaseAIToMicroUpdate = 0xff;
    if (this->m_ui8IntervalTimer == 0) {
      chaseAIToMicroUpdate = this->m_ui8CurrentCopToUpdate;
      iVar2 = ((char)chaseAIToMicroUpdate + 1) * 0x1000000 >> 0x18;
      if (iVar2 == 5) {
        iVar2 = 0;
      }
      chaseAIToMacroUpdate = (int8)iVar2;
      iVar2 = (iVar2 + 1) * 0x1000000 >> 0x18;
      if (iVar2 == 5) {
        iVar2 = 0;
      }
    }
    ((AIChaseManagerClass *)(this_01))->AIChaseManagerClass::UpdateAllChaseCarAIs(iterateCount, (int8)iVar2, chaseAIToMacroUpdate, chaseAIToMicroUpdate, this->m_ui8IntervalTimer % 5);
    uVar5 = uVar5 + 1;
    this_01 = this_01 + 1;
  } while (uVar5 < 3);
  bVar1 = this->m_ui8IntervalTimer + 1;
  this->m_ui8IntervalTimer = bVar1;
  if (9 < bVar1) {
    this->m_ui8IntervalTimer = '\0';
    bVar1 = this->m_ui8CurrentCopToUpdate + 1;
    this->m_ui8CurrentCopToUpdate = bVar1;
    if (4 < bVar1) {
      this->m_ui8CurrentCopToUpdate = '\0';
    }
  }
  return;
}

// 0x11d100 AICopCarAIManagerClass::RegisterChaseTarget
bool AICopCarAIManagerClass::RegisterChaseTarget(struct CAutoPtr_AIChaseTargetClass_int_ piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr_AIChaseTargetClass_int_ chaseTargetPtr = piChaseTarget;
	auto er = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarCoordinatorMap.equal_range(chaseTargetPtr);
	bool result = true;
	if (er.first.debug.ptr == er.second.debug.ptr) {
		uint32 numTargets = this->GetNumChaseTargets();
		if (numTargets < this->m_ui8MaxNumChaseTargets && this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarCoordinatorMap.m_list.m_allocator.m_size < 6) {
			this->m_theAIChaseManagerArray[chaseCarType].RegisterChaseTarget(piChaseTarget);
			result = true;
		} else {
			result = false;
		}
	}
	return result;
}

// 0x11d1c8 AICopCarAIManagerClass::CreateChaseCoordinator
bool AICopCarAIManagerClass::CreateChaseCoordinator(struct CAutoPtr_AIChaseTargetClass_int_ piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr_AIChaseTargetClass_int_ chaseTargetPtr = piChaseTarget;
	uint32 numCoordinators = this->GetNumChaseCoordinators();
	if (numCoordinators < this->m_ui8MaxNumChaseCoordinators) {
		auto er = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarCoordinatorMap.equal_range(chaseTargetPtr);
		if (er.first.debug.ptr != er.second.debug.ptr) {
			CAutoPtr_AICopCarCoordinatorClass_int_ coordinator = this->m_theAIChaseManagerArray[chaseCarType].GetChaseCoordinatorPtr(piChaseTarget);
			if (coordinator.m_pPointer == nullptr) {
				coordinator.m_pPointer = (AICopCarCoordinatorClass *)hamster__CreateObject(EFactoryType_ChaseCarCoordinator);
				hamster__GetFactoryName(EFactoryType_ChaseCarCoordinator);
				coordinator.m_pPointer->Initialise(this->theAICopCarCoordinatorBehaviourParser, this->theAISearchMacroPathFinderCellMap, this->m_thePortalList, this->theAICopCarCoordinatorSatelliteLibrary, this->m_pathFinderMemory, piChaseTarget);
				this->m_theAIChaseManagerArray[chaseCarType].AddChaseCoordinator(piChaseTarget, coordinator);
				this->m_bTargetSet = true;
				return true;
			}
			return true;
		}
	}
	return false;
}

// 0x11d2e8 AICopCarAIManagerClass::CreateChaseAIBehaviour
bool AICopCarAIManagerClass::CreateChaseAIBehaviour(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	unsigned int totalNumChaseAIs = 0;
	for (unsigned int i = 0; i < 3; i++) {
		totalNumChaseAIs += this->m_theAIChaseManagerArray[i].m_ui8NumChaseAIs;
	}
	if (totalNumChaseAIs < this->m_ui8MaxNumChaseAIs) {
		auto er = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAIMap.equal_range(piPursuer);
		if (er.first.debug.ptr != er.second.debug.ptr) {
			CAutoPtr_AICopCarAIClass_int_ copAI = this->m_theAIChaseManagerArray[chaseCarType].GetChaseCarAIPtr(piPursuer);
			if (copAI.m_pPointer != nullptr) {
				return true;
			}
			if (piPursuer.m_pPointer->ePursuerType == E_PURSUERTYPE_CHARACTER) {
				CAutoPtr_IVehicle_int_ vehicle = piPursuer.m_pPointer->m_piPursuerCharacter.m_pPointer->GetVehicle();
				if (vehicle.m_pPointer != nullptr) {
					if (chaseCarType != E_CHASECARTYPE_MISSION) {
						AIManagerAICivilianCarManagerRemoveVehicle(vehicle);
					}
					CAutoPtr_IHandling_int_ handling = vehicle.m_pPointer->GetHandling();
					static_cast<IAIHandlingOverride *>(static_cast<IHandlingInternal *>(handling.m_pPointer))->UseAIOverrideHandling(piPursuer.m_pPointer->m_eCheatSettings);
					static_cast<IVehicleInteractions *>(vehicle.m_pPointer)->SetPhysicsPriority(eVehicleControlCopAISmashingStuff);
					static_cast<IVehicleInteractions *>(vehicle.m_pPointer)->SetRenderingPriority(eVehicleControlCopAISmashingStuff);
					if (piPursuer.m_pPointer->m_bDriveAsCiv != false) {
						handling = vehicle.m_pPointer->GetHandling();
						static_cast<IAIHandlingOverride *>(static_cast<IHandlingInternal *>(handling.m_pPointer))->UseAIOverrideHandling((eCheatSettings)1);
						AICivilianCarAutoPtrClass civilianCar;
						while ((civilianCar = AIManagerAICivilianCarManagerAddVehicle(vehicle, 0x1e22b, false, false, AI__Game__driver4Ptr()->m_AIAtlas)) == nullptr) {
							AIManagerDeleteLeastSignificantVehicle(false);
						}
						civilianCar->m_bJourneyUpdatesAreRequired = false;
						piPursuer.m_pPointer->m_pCivilianCarPtr = civilianCar;
					}
				}
			}
			copAI.m_pPointer = (AICopCarAIClass *)hamster__CreateObject(EFactoryType_Behaviour_CopCarAI);
			hamster__GetFactoryName(EFactoryType_Behaviour_CopCarAI);
			copAI.m_pPointer->Initialise(piPursuer, this->theAISearchRouteFinderRoadMap, this->theAISearchMacroPathFinderCellMap, this->theAISearchMicroPathFinderCellMap, this->m_thePortalList, this->m_routeFinderMemory, this->m_pathFinderMemory);
			this->m_theAIChaseManagerArray[chaseCarType].AddChaseAIBehaviour(piPursuer, copAI);
			this->m_bCopCarActive = true;
			totalNumChaseAIs = 0;
			for (unsigned int i = 0; i < 3; i++) {
				totalNumChaseAIs += this->m_theAIChaseManagerArray[i].m_ui8NumChaseAIs;
			}
			this->m_ui8UpdateInterval = (uint8)(10 / (totalNumChaseAIs & 0xff));
			return true;
		}
	}
	return false;
}

// 0x11d5a0 AICopCarAIManagerClass::DeleteChaseAIBehaviour
void AICopCarAIManagerClass::DeleteChaseAIBehaviour(struct CAutoPtr_AIChasePursuerClass_int_ &piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr_AICopCarAIClass_int_ piChaseCarAI = this->m_theAIChaseManagerArray[chaseCarType].GetChaseCarAIPtr(piPursuer);
	CCharacter *character = piPursuer.m_pPointer->m_piPursuerCharacter.m_pPointer;
	if (character != nullptr) {
		CAutoPtr_IVehicle_int_ vehicle = character->GetVehicle();
		if (vehicle.m_pPointer != nullptr) {
			// asm 0x11d618..0x11d654: vtable slot 2 of IVehicle's primary base (ISendVehicleManipulationPacket) with a
			// zeroed packet, bHandbrake (0x14) = 1: stop the car (the PS2 call trace shows CVehicle::SendManipulationPacket)
			SVehicleManipulationPacket pkt = {};
			pkt.bHandbrake = true;
			vehicle.m_pPointer->SendManipulationPacket(pkt);
			vehicle.m_pPointer->SetEngineTweak(1.0f);
			vehicle.m_pPointer->SetTractionTweak(1.0f);
			CAutoPtr_IHandling_int_ handling = vehicle.m_pPointer->GetHandling();
			static_cast<IAIHandlingOverride *>(static_cast<IHandlingInternal *>(handling.m_pPointer))->UseAIOverrideHandling((eCheatSettings)0);
			if (piPursuer.m_pPointer->m_bDriveAsCiv != false) {
				AIManagerAICivilianCarManagerRemoveVehicle(vehicle);
			}
		}
	}
	if (piChaseCarAI.m_pPointer != nullptr) {
		this->m_theAIChaseManagerArray[chaseCarType].RemoveChaseAIBehaviour(piPursuer);
		unsigned int totalNumChaseAIs = 0;
		for (unsigned int i = 0; i < 3; i++) {
			totalNumChaseAIs += this->m_theAIChaseManagerArray[i].m_ui8NumChaseAIs;
		}
		if (totalNumChaseAIs == 0) {
			this->m_bCopCarActive = false;
		} else {
			totalNumChaseAIs = 0;
			for (unsigned int i = 0; i < 3; i++) {
				totalNumChaseAIs += this->m_theAIChaseManagerArray[i].m_ui8NumChaseAIs;
			}
			this->m_ui8UpdateInterval = (uint8)(10 / (totalNumChaseAIs & 0xff));
		}
	}
}

// 0x11d780 AICopCarAIManagerClass::RegisterChaseAntiTarget
bool AICopCarAIManagerClass::RegisterChaseAntiTarget(struct CAutoPtr_AIChaseAntiTargetClass_int_ pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIChaseAntiTargetClass_int__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  bool bVar1;
  AIChaseAntiTargetClass *pAVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *end2;
  
  if ((this->m_ui8NumChaseAntiTargets < this->m_ui8MaxNumChaseAntiTargets) && (this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAntiTargetList.m_allocator.m_size < 5)) {
    pfVar3 = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAntiTargetList.m_end.next;
                    /* inlined from
                       z:/Projects/Driver4/Ai/NewCopCarAI/AICopCarAIManager/AICopCarAIManagerChaseManager/AICopCarAIManagerChaseManager.h
                        */
    end2 = &this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAntiTargetList.m_end;
    bVar1 = false;
    if (pfVar3 != end2) {
      pAVar2 = (AIChaseAntiTargetClass *)pfVar3[1].prev;
      while (bVar1 = true, pAVar2 != pAntiTarget.m_pPointer) {
        pfVar3 = pfVar3->next;
        if (pfVar3 == end2) {
          bVar1 = false;
          break;
        }
        pAVar2 = (AIChaseAntiTargetClass *)pfVar3[1].prev;
      }
    }
                    /* end of inlined section */
    if (!bVar1) {
      ((AIChaseManagerClass *)(this->m_theAIChaseManagerArray + chaseCarType))->RegisterChaseAntiTarget(pAntiTarget);
      this->m_ui8NumChaseAntiTargets = this->m_ui8NumChaseAntiTargets + '\x01';
    }
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

// 0x11d838 AICopCarAIManagerClass::SetVehicleInPursuit
struct CAutoPtr_AICopCarCoordinatorClass_int_ AICopCarAIManagerClass::SetVehicleInPursuit(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, struct CAutoPtr_AIChaseTargetClass_int_ piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr_AICopCarCoordinatorClass_int_ nullResult;
	nullResult.m_pPointer = nullptr;
	if (piPursuer.m_pPointer->ePursuerType == E_PURSUERTYPE_CHARACTER) {
		CAutoPtr_IVehicle_int_ vehicle = piPursuer.m_pPointer->m_piPursuerCharacter.m_pPointer->GetVehicle();
		if (vehicle.m_pPointer == nullptr) {
			return nullResult;
		}
	}
	if ((int)piChaseTarget.m_pPointer->eTargetType == 2) {
		MAv4 targetPosition = piChaseTarget.m_pPointer->GetTargetPosition();
		float dx = AP_F4(targetPosition.m_Vector)[0] - 0.0f;
		float dy = AP_F4(targetPosition.m_Vector)[1] - 300.0f;
		float dz = AP_F4(targetPosition.m_Vector)[2] - 0.0f;
		float dw = AP_F4(targetPosition.m_Vector)[3] - 1.0f;
		float distanceSquared = dx * dx + dy * dy + dz * dz + dw * dw;
		if (distanceSquared < 100.0f) {
			this->SetVehicleRandomRouteFinding(piPursuer, chaseCarType);
			return nullResult;
		}
	}
	CAutoPtr_AIChasePursuerClass_int_ pursuerKey = piPursuer;
	auto pursuerRange = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAIMap.equal_range(pursuerKey);
	if (pursuerRange.first.debug.ptr == pursuerRange.second.debug.ptr) {
		return nullResult;
	}
	AIChaseManagerClass *chaseManager = &this->m_theAIChaseManagerArray[chaseCarType];
	CAutoPtr_AICopCarAIClass_int_ chaseCarAI = chaseManager->GetChaseCarAIPtr(piPursuer);
	// 0 = lookup/register the target then create + assign (0x11da5c), 1 = assign only (0x11d9a0), 2 = already assigned
	int path = 0;
	if (chaseCarAI.m_pPointer != nullptr) {
		CAutoPtr_AIChaseTargetClass_int_ currentTarget = chaseCarAI.m_pPointer->GetChaseTargetPtr();
		if (currentTarget.m_pPointer == nullptr) {
			path = 1;
		} else if (currentTarget.m_pPointer == piChaseTarget.m_pPointer) {
			path = 2;
		} else {
			chaseManager->UnassignChaseAIFromCoordinator(piPursuer, true);
			path = 1;
		}
	}
	if (path != 2) {
		bool targetRegistered = false;
		for (int attempt = 0; attempt < 2; attempt++) {
			CAutoPtr_AIChaseTargetClass_int_ targetKey = piChaseTarget;
			auto targetRange = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarCoordinatorMap.equal_range(targetKey);
			targetRegistered = true;
			if (targetRange.first.debug.ptr == targetRange.second.debug.ptr) {
				targetRegistered = this->RegisterChaseTarget(piChaseTarget, chaseCarType);
			}
			if (targetRegistered) {
				chaseManager = &this->m_theAIChaseManagerArray[chaseCarType];
				CAutoPtr_AICopCarCoordinatorClass_int_ coordinator = chaseManager->GetChaseCoordinatorPtr(piChaseTarget);
				if (coordinator.m_pPointer == nullptr) {
					this->CreateChaseCoordinator(piChaseTarget, chaseCarType);
				}
				if (path == 0) {
					this->CreateChaseAIBehaviour(piPursuer, chaseCarType);
				}
				chaseManager->AssignChaseAIToCoordinator(piPursuer, piChaseTarget);
				break;
			}
			if (path == 0) {
				return nullResult;
			}
			// the 0x11d9a0 path falls back to the 0x11da5c path when the target cannot be registered
			path = 0;
		}
		if (!targetRegistered) {
			return nullResult;
		}
	} else {
		CAutoPtr_AICopCarCoordinatorClass_int_ coordinator = chaseManager->GetChaseCoordinatorPtr(piChaseTarget);
		coordinator.m_pPointer->m_ui16LastCopCountdown = 0x168;
	}
	return chaseManager->GetChaseCoordinatorPtr(piChaseTarget);
}

// 0x11db70 AICopCarAIManagerClass::SetVehicleRandomRouteFinding
bool AICopCarAIManagerClass::SetVehicleRandomRouteFinding(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	if (piPursuer.m_pPointer->ePursuerType == E_PURSUERTYPE_CHARACTER) {
		CAutoPtr_IVehicle_int_ vehicle = piPursuer.m_pPointer->m_piPursuerCharacter.m_pPointer->GetVehicle();
		if (vehicle.m_pPointer == nullptr) {
			return false;
		}
	}
	CAutoPtr_AIChasePursuerClass_int_ pursuerKey = piPursuer;
	auto er = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAIMap.equal_range(pursuerKey);
	bool result;
	if (er.first.debug.ptr == er.second.debug.ptr) {
		result = false;
	} else {
		CAutoPtr_AICopCarAIClass_int_ chaseCarAI = this->m_theAIChaseManagerArray[chaseCarType].GetChaseCarAIPtr(piPursuer);
		if (chaseCarAI.m_pPointer == nullptr) {
			this->CreateChaseAIBehaviour(piPursuer, chaseCarType);
		} else {
			CAutoPtr_AIChaseTargetClass_int_ target = chaseCarAI.m_pPointer->GetChaseTargetPtr();
			if (target.m_pPointer != nullptr) {
				this->m_theAIChaseManagerArray[chaseCarType].UnassignChaseAIFromCoordinator(piPursuer, false);
				return true;
			}
		}
		result = true;
	}
	return result;
}

// 0x11dc70 AICopCarAIManagerClass::RemoveVehicleFromPursuit
bool AICopCarAIManagerClass::RemoveVehicleFromPursuit(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr_AIChasePursuerClass_int_ pursuerKey = piPursuer;
	auto er = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAIMap.equal_range(pursuerKey);
	bool result;
	if (er.first.debug.ptr == er.second.debug.ptr) {
		result = false;
	} else {
		CAutoPtr_AICopCarAIClass_int_ chaseCarAI = this->m_theAIChaseManagerArray[chaseCarType].GetChaseCarAIPtr(pursuerKey);
		if (chaseCarAI.m_pPointer == nullptr) {
			result = true;
		} else {
			CAutoPtr_AIChaseTargetClass_int_ target = chaseCarAI.m_pPointer->GetChaseTargetPtr();
			if (target.m_pPointer != nullptr) {
				this->m_theAIChaseManagerArray[chaseCarType].UnassignChaseAIFromCoordinator(pursuerKey, true);
			}
			this->DeleteChaseAIBehaviour(pursuerKey, chaseCarType);
			result = true;
		}
	}
	return result;
}

// 0x11de88 AICopCarAIManagerClass::CleanupAllChaseManagers
void AICopCarAIManagerClass::CleanupAllChaseManagers() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 currentChaseCarTypeAsInt;
  AIChaseManagerClass *this_00;
  uint currentChaseCarTypeAsInt;
  
                    /* end of inlined section */
  this_00 = this->m_theAIChaseManagerArray;
  currentChaseCarTypeAsInt = 0;
  do {
    currentChaseCarTypeAsInt = currentChaseCarTypeAsInt + 1;
    this_00->Cleanup();
    this_00 = this_00 + 1;
  } while (currentChaseCarTypeAsInt < 3);
  return;
}

// 0x11ded0 AICopCarAIManagerClass::UnregisterChaseTarget
void AICopCarAIManagerClass::UnregisterChaseTarget(struct CAutoPtr_AIChaseTargetClass_int_ piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr_AIChaseTargetClass_int_ chaseTargetPtr = piChaseTarget;
	auto er = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarCoordinatorMap.equal_range(chaseTargetPtr);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		this->m_theAIChaseManagerArray[chaseCarType].UnregisterChaseTarget(piChaseTarget);
	}
}

// 0x11df50 AICopCarAIManagerClass::DeleteChaseCoordinator
void AICopCarAIManagerClass::DeleteChaseCoordinator(struct CAutoPtr_AIChaseTargetClass_int_ piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AICopCarCoordinatorClass_int_ chaseCoordinatorPtr;
  CAutoPtr_AICopCarCoordinatorClass_int_ chaseCoordinatorPtr;
  uint32 numChaseCoordinators;
  
  chaseCoordinatorPtr = ((AIChaseManagerClass *)(this->m_theAIChaseManagerArray + chaseCarType))->GetChaseCoordinatorPtr(piChaseTarget);
  if (chaseCoordinatorPtr.m_pPointer != nullptr) {
    ((AICopCarCoordinatorClass *)(chaseCoordinatorPtr.m_pPointer))->UnregisterAllCops();
    ((AIChaseManagerClass *)(this->m_theAIChaseManagerArray + chaseCarType))->RemoveChaseCoordinator(piChaseTarget);
    numChaseCoordinators = (this)->GetNumChaseCoordinators();
    if (numChaseCoordinators == 0) {
      this->m_bTargetSet = false;
    }
  }
  return;
}

// 0x11dfd8 AICopCarAIManagerClass::GetChaseCoordinator
struct CAutoPtr_AICopCarCoordinatorClass_int_ AICopCarAIManagerClass::GetChaseCoordinator(struct CAutoPtr_AIChaseTargetClass_int_ piChaseTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
  CAutoPtr_AICopCarCoordinatorClass_int_ CVar1;
  
  CVar1 = ((AIChaseManagerClass *)(this->m_theAIChaseManagerArray + chaseCarType))->AIChaseManagerClass::GetChaseCoordinatorPtr(piChaseTarget);
  return CAutoPtr_AICopCarCoordinatorClass_int_{(decltype(CAutoPtr_AICopCarCoordinatorClass_int_::m_pPointer))(CVar1.m_pPointer)};
}

// 0x11e000 AICopCarAIManagerClass::RegisterChasePursuer
bool AICopCarAIManagerClass::RegisterChasePursuer(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr_AIChasePursuerClass_int_ pursuerKey = piPursuer;
	auto er = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAIMap.equal_range(pursuerKey);
	bool result = true;
	if (er.first.debug.ptr == er.second.debug.ptr) {
		uint32 numPursuers = this->GetNumChasePursuers();
		if (numPursuers < this->m_ui8MaxNumChasePursuers && this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAIMap.m_list.m_allocator.m_size < 5) {
			this->m_theAIChaseManagerArray[chaseCarType].RegisterChasePursuer(piPursuer);
			result = true;
		} else {
			result = false;
		}
	}
	return result;
}

// 0x11e0c8 AICopCarAIManagerClass::UnregisterChasePursuer
void AICopCarAIManagerClass::UnregisterChasePursuer(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr_AIChasePursuerClass_int_ pursuerKey = piPursuer;
	auto er = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAIMap.equal_range(pursuerKey);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		this->m_theAIChaseManagerArray[chaseCarType].UnregisterChasePursuer(piPursuer);
	}
}

// 0x11e148 AICopCarAIManagerClass::GetChaseCarCoordinator
struct CAutoPtr_AICopCarCoordinatorClass_int_ AICopCarAIManagerClass::GetChaseCarCoordinator(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AICopCarAIClass_int_ chaseCarAIPtr;
	// struct CAutoPtr_AIChaseTargetClass_int_ chaseCarAICurrentChaseTarget;
  CAutoPtr_AICopCarAIClass_int_ chaseCarAIPtr;
  CAutoPtr_AIChaseTargetClass_int_ chaseTargetPtr;
  CAutoPtr_AICopCarCoordinatorClass_int_ CVar1;
  
  chaseCarAIPtr = ((AIChaseManagerClass *)(this->m_theAIChaseManagerArray + chaseCarType))->AIChaseManagerClass::GetChaseCarAIPtr(piPursuer);
  if ((chaseCarAIPtr.m_pPointer == (AICopCarAIClass *)0x0) || (chaseTargetPtr = ((AICopCarAIClass *)(chaseCarAIPtr.m_pPointer))->AICopCarAIClass::GetChaseTargetPtr(), chaseTargetPtr.m_pPointer == (AIChaseTargetClass *)0x0)) {
    CVar1.m_pPointer = (AICopCarCoordinatorClass *)0x0;
  }
  else {
    CVar1 = ((AIChaseManagerClass *)(this->m_theAIChaseManagerArray + chaseCarType))->AIChaseManagerClass::GetChaseCoordinatorPtr(chaseTargetPtr);
  }
  return CAutoPtr_AICopCarCoordinatorClass_int_{(decltype(CAutoPtr_AICopCarCoordinatorClass_int_::m_pPointer))(CVar1.m_pPointer)};
}

// 0x11e1a8 AICopCarAIManagerClass::UnregisterChaseAntiTarget
void AICopCarAIManagerClass::UnregisterChaseAntiTarget(struct CAutoPtr_AIChaseAntiTargetClass_int_ pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIChaseAntiTargetClass_int__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  bool bVar1;
  AIChaseAntiTargetClass *pAVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *end2;
  
  pfVar3 = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAntiTargetList.m_end.next;
                    /* inlined from
                       z:/Projects/Driver4/Ai/NewCopCarAI/AICopCarAIManager/AICopCarAIManagerChaseManager/AICopCarAIManagerChaseManager.h
                        */
  end2 = &this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAntiTargetList.m_end;
  bVar1 = false;
  if (pfVar3 != end2) {
    pAVar2 = (AIChaseAntiTargetClass *)pfVar3[1].prev;
    while (pAVar2 != pAntiTarget.m_pPointer) {
      pfVar3 = pfVar3->next;
      if (pfVar3 == end2) {
        bVar1 = false;
        goto LAB_0011e1fc;
      }
      pAVar2 = (AIChaseAntiTargetClass *)pfVar3[1].prev;
    }
    bVar1 = true;
  }
LAB_0011e1fc:
                    /* end of inlined section */
  if (bVar1) {
    ((AIChaseManagerClass *)(this->m_theAIChaseManagerArray + chaseCarType))->UnregisterChaseAntiTarget(pAntiTarget);
    this->m_ui8NumChaseAntiTargets = this->m_ui8NumChaseAntiTargets + 0xff;
  }
  return;
}

// 0x11e238 AICopCarAIManagerClass::GetPursuitType
AIFelonySystemPursuitTypeEnum AICopCarAIManagerClass::GetPursuitType(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr_AIChasePursuerClass_int_ pursuerKey = piPursuer;
	auto er = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAIMap.equal_range(pursuerKey);
	AIFelonySystemPursuitTypeEnum result;
	if (er.first.debug.ptr == er.second.debug.ptr) {
		result = E_PURSUITTYPE_UNALLOCATED;
	} else {
		CAutoPtr_AICopCarAIClass_int_ copCarAIPtr = this->m_theAIChaseManagerArray[chaseCarType].GetChaseCarAIPtr(piPursuer);
		if (copCarAIPtr.m_pPointer == nullptr) {
			result = E_PURSUITTYPE_UNALLOCATED;
		} else {
			CAutoPtr_AIChaseTargetClass_int_ target = copCarAIPtr.m_pPointer->GetChaseTargetPtr();
			result = E_PURSUITTYPE_RANDOM;
			if (target.m_pPointer != nullptr) {
				result = E_PURSUITTYPE_TARGET;
			}
		}
	}
	return result;
}

// 0x11e2e0 AICopCarAIManagerClass::SetPursuerAvoidingAntiTarget
bool AICopCarAIManagerClass::SetPursuerAvoidingAntiTarget(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, struct CAutoPtr_AIChaseAntiTargetClass_int_ pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr_AIChasePursuerClass_int_ pursuerKey = piPursuer;
	auto er = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAIMap.equal_range(pursuerKey);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		CAutoPtr_AICopCarAIClass_int_ copCarAIPtr = this->m_theAIChaseManagerArray[chaseCarType].GetChaseCarAIPtr(piPursuer);
		if (copCarAIPtr.m_pPointer != nullptr && copCarAIPtr.m_pPointer->AddAntiTarget(pAntiTarget)) {
			return true;
		}
	}
	return false;
}

// 0x11e390 AICopCarAIManagerClass::StopPursuerAvoidingAntiTarget
bool AICopCarAIManagerClass::StopPursuerAvoidingAntiTarget(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, struct CAutoPtr_AIChaseAntiTargetClass_int_ pAntiTarget, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	CAutoPtr_AIChasePursuerClass_int_ pursuerKey = piPursuer;
	auto er = this->m_theAIChaseManagerArray[chaseCarType].m_theChaseCarAIMap.equal_range(pursuerKey);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return false;
	}
	CAutoPtr_AICopCarAIClass_int_ copCarAIPtr = this->m_theAIChaseManagerArray[chaseCarType].GetChaseCarAIPtr(piPursuer);
	if (copCarAIPtr.m_pPointer == nullptr) {
		return false;
	}
	copCarAIPtr.m_pPointer->RemoveAntiTarget(pAntiTarget);
	return true;
}

// 0x11e438 AICopCarAIManagerClass::AddChaseCarsToMinimap
void AICopCarAIManagerClass::AddChaseCarsToMinimap() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 currentChaseCarTypeAsInt;
  AIFelonySystemChaseCarTypeEnum chaseCarType;
  AIChaseManagerClass *this_00;
  
  chaseCarType = E_CHASECARTYPE_COP;
  this_00 = this->m_theAIChaseManagerArray;
  do {
    ((AIChaseManagerClass *)(this_00))->AIChaseManagerClass::AddChaseCarsToMinimap(chaseCarType);
    chaseCarType = (AIFelonySystemChaseCarTypeEnum)(chaseCarType + E_CHASECARTYPE_GOON);
    this_00 = this_00 + 1;
  } while ((int)chaseCarType < 3);
  return;
}

// 0x11e480 AICopCarAIManagerClass::Notify_PursuerBecomingVirtualVehicle
void AICopCarAIManagerClass::Notify_PursuerBecomingVirtualVehicle(struct CAutoPtr_AIChasePursuerClass_int_ inChasePursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
  ((AIChaseManagerClass *)(this->m_theAIChaseManagerArray + chaseCarType))->Notify_PursuerBecomingVirtualVehicle(inChasePursuer);
  return;
}

// 0x11e4a8 AICopCarAIManagerClass::Notify_PursuerBecomingCharacter
void AICopCarAIManagerClass::Notify_PursuerBecomingCharacter(struct CAutoPtr_AIChasePursuerClass_int_ inChasePursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
  ((AIChaseManagerClass *)(this->m_theAIChaseManagerArray + chaseCarType))->Notify_PursuerBecomingCharacter(inChasePursuer);
  return;
}

// 0x11e4d0 AICopCarAIManagerClass::AIChaseManagerPtr
struct AIChaseManagerClass *AICopCarAIManagerClass::AIChaseManagerPtr(unsigned int index) {
  return this->m_theAIChaseManagerArray + index;
}

