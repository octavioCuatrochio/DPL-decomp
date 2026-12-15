// STATUS: PORTED untested: 0x11eb60(PS2 crashed) 0x11eca0(PS2 crashed) 0x11ed10(PS2 crashed) 0x11ed80(PS2 crashed) 0x11efe8(PS2 crashed) 0x11f550(PS2 crashed) 0x11f6b8(PS2 crashed) 0x11f720(PS2 crashed) | all asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarAIManager/AICopCarAIManagerChaseManager/AICopCarAIManagerChaseManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarAIManager/AICopCarAIManagerChaseManager/AICopCarAIManagerChaseManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// The inlined fixed_list::clear(): pop the last element `size` times (size read once), each node onto the free list.
template <class List> static void chase_clear_list(List &list) {
	int i = (int)list.m_allocator.m_size - 1;
	while (i != -1) {
		fixed_list_node_pointers *node = list.m_end.prev;
		i = i - 1;
		fixed_list_node_pointers *prev = node->prev;
		node->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = node;
		size_t size = list.m_allocator.m_size;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = size - 1;
		prev->next = &list.m_end;
		list.m_end.prev = prev;
	}
}

// 0x11e508 AIChaseManagerClass::AIChaseManagerClass
AIChaseManagerClass::AIChaseManagerClass() {
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  
  pfVar1 = &(this->m_theChaseCarAIMap).m_list.m_end;
  pfVar2 = &(this->m_theChaseCarCoordinatorMap).m_list.m_end;
  pfVar3 = &(this->m_theChaseCarAntiTargetList).m_end;
  (this->m_theChaseCarCoordinatorMap).m_list.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_theChaseCarCoordinatorMap;
  (this->m_theChaseCarAIMap).m_list.m_end.prev = pfVar1;
  (this->m_theChaseCarCoordinatorMap).m_list.m_end.prev = pfVar2;
  (this->m_theChaseCarAntiTargetList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_theChaseCarAntiTargetList;
  (this->m_theChaseCarAntiTargetList).m_end.prev = pfVar3;
  (this->m_theChaseCarAIMap).m_list.m_allocator.m_num_freed = 0;
  (this->m_theChaseCarAIMap).m_list.m_allocator.m_size = 0;
  (this->m_theChaseCarAIMap).m_list.m_allocator.m_next_free = (fixed_list_node_pointers *)this;
  (this->m_theChaseCarAIMap).m_list.m_end.next = pfVar1;
  (this->m_theChaseCarCoordinatorMap).m_list.m_allocator.m_num_freed = 0;
  (this->m_theChaseCarCoordinatorMap).m_list.m_allocator.m_size = 0;
  (this->m_theChaseCarCoordinatorMap).m_list.m_end.next = pfVar2;
  (this->m_theChaseCarAntiTargetList).m_allocator.m_num_freed = 0;
  (this->m_theChaseCarAntiTargetList).m_allocator.m_size = 0;
  (this->m_theChaseCarAntiTargetList).m_end.next = pfVar3;
  this->m_ui8NumChaseAIs = '\0';
  this->m_ui8NumChaseCoordinators = '\0';
}

// 0x11e568 AIChaseManagerClass::~AIChaseManagerClass
AIChaseManagerClass::~AIChaseManagerClass() {
	void_hamster__SHamsterDelete d;
	for (fixed_list_node_pointers *it = m_theChaseCarCoordinatorMap.m_list.m_end.next; it != &m_theChaseCarCoordinatorMap.m_list.m_end; it = it->next) {
		d(fuz_inline::value<fuz_inline::node_t<decltype(m_theChaseCarCoordinatorMap.m_list)>>(it).second.m_pPointer);
	}
	chase_clear_list(m_theChaseCarCoordinatorMap.m_list);
	for (fixed_list_node_pointers *it = m_theChaseCarAIMap.m_list.m_end.next; it != &m_theChaseCarAIMap.m_list.m_end; it = it->next) {
		d(fuz_inline::value<fuz_inline::node_t<decltype(m_theChaseCarAIMap.m_list)>>(it).second.m_pPointer);
	}
	chase_clear_list(m_theChaseCarAIMap.m_list);
	chase_clear_list(m_theChaseCarAntiTargetList);
}

// 0x11e808 AIChaseManagerClass::UpdateAllCoordinators
uint8 AIChaseManagerClass::UpdateAllCoordinators() {
	uint8 count = 0;
	void_hamster__SHamsterDelete d;
	fixed_list_node_pointers *it = m_theChaseCarCoordinatorMap.m_list.m_end.next;
	while (it != &m_theChaseCarCoordinatorMap.m_list.m_end) {
		AICopCarCoordinatorClass *coordinator = fuz_inline::value<fuz_inline::node_t<decltype(m_theChaseCarCoordinatorMap.m_list)>>(it).second.m_pPointer;
		if (coordinator == nullptr) {
			fixed_list_node_pointers *next = it->next;
			fuz_inline::erase(m_theChaseCarCoordinatorMap.m_list, it);
			it = next;
			count = count + 1;
		} else if (coordinator->m_ui8NumCops == 0) {
			d(coordinator);
			fixed_list_node_pointers *next = it->next;
			fuz_inline::erase(m_theChaseCarCoordinatorMap.m_list, it);
			m_ui8NumChaseCoordinators = m_ui8NumChaseCoordinators - 1;
			it = next;
			count = count + 1;
		} else {
			coordinator->Update();
			it = it->next;
		}
	}
	return count;
}

// 0x11e938 AIChaseManagerClass::Cleanup
void AIChaseManagerClass::Cleanup() {
	void_hamster__SHamsterDelete d;
	for (fixed_list_node_pointers *it = m_theChaseCarCoordinatorMap.m_list.m_end.next; it != &m_theChaseCarCoordinatorMap.m_list.m_end; it = it->next) {
		if (fuz_inline::value<fuz_inline::node_t<decltype(m_theChaseCarCoordinatorMap.m_list)>>(it).second.m_pPointer != nullptr) {
			d(fuz_inline::value<fuz_inline::node_t<decltype(m_theChaseCarCoordinatorMap.m_list)>>(it).second.m_pPointer);
		}
	}
	chase_clear_list(m_theChaseCarCoordinatorMap.m_list);
	for (fixed_list_node_pointers *it = m_theChaseCarAIMap.m_list.m_end.next; it != &m_theChaseCarAIMap.m_list.m_end; it = it->next) {
		auto &entry = fuz_inline::value<fuz_inline::node_t<decltype(m_theChaseCarAIMap.m_list)>>(it);
		if (entry.second.m_pPointer != nullptr) {
			if (entry.first.m_pPointer->ePursuerType == 0) {
				CAutoPtr_IVehicle_int_ vehicle = entry.first.m_pPointer->m_piPursuerCharacter.m_pPointer->GetVehicle();
				if (vehicle.m_pPointer != nullptr) {
					AIManagerAICivilianCarManagerRemoveVehicle(vehicle);
				}
			}
			d(entry.second.m_pPointer);
		}
	}
	chase_clear_list(m_theChaseCarAIMap.m_list);
	chase_clear_list(m_theChaseCarAntiTargetList);
}

// 0x11eb60 AIChaseManagerClass::GetChaseCarAIPtr
struct CAutoPtr_AICopCarAIClass_int_ AIChaseManagerClass::GetChaseCarAIPtr(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer) {
	CAutoPtr_AIChasePursuerClass_int_ key = piPursuer;
	auto range = m_theChaseCarAIMap.equal_range__c(key);
	fixed_list_node_pointers *it = range.first.debug.ptr;
	if (range.first.debug.ptr == range.second.debug.ptr) it = &m_theChaseCarAIMap.m_list.m_end;
	if (it != &m_theChaseCarAIMap.m_list.m_end) {
		return fuz_inline::value<fuz_inline::node_t<decltype(m_theChaseCarAIMap.m_list)>>(it).second;
	}
	return CAutoPtr_AICopCarAIClass_int_{nullptr};
}

// 0x11ebc0 AIChaseManagerClass::GetNearestChasePursuer
struct CAutoPtr_const_AIChasePursuerClass_int_ AIChaseManagerClass::GetNearestChasePursuer(struct MAv3 &positionToCheck, MAreal &outDistanceSquared) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_AIChasePursuerClass_int_ currentClosestChasePursuer;
	// MAreal currentClosestDistSquared;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChasePursuerClass_int__hamster__CAutoPtr_AICopCarAIClass_int____5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ chaseCarAIMapIterator;
	// struct AIChasePursuerClass *p;
	// struct AIChasePursuerClass *from;
	// struct MAv3 &rhs;
	// struct MAv3 dummy;
	// MAreal result;
	auto *positionToCheck__p = &positionToCheck;
	auto *outDistanceSquared__p = &outDistanceSquared;
  AIChasePursuerClass *pAVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  fixed_list_node_pointers *pfVar6;
  MAv4 MVar7;
  fixed_list_node_pointers *pfVar8;
  fixed_list_node_pointers *pfVar9;
  AIChasePursuerClass *pAVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  
  fVar11 = 0.0f;
  fVar12 = 0.0f;
  fVar13 = 0.0f;
  pfVar9 = &(this->m_theChaseCarAIMap).m_list.m_end;
  pAVar10 = (AIChasePursuerClass *)0x0;
  pfVar8 = (this->m_theChaseCarAIMap).m_list.m_end.next;
  fVar5 = 999999.0f;
  if (pfVar8 != pfVar9) {
    pfVar6 = pfVar8[1].next;
    while( true ) {
      pAVar1 = (AIChasePursuerClass *)pfVar8[1].prev;
      MVar7 = ((AIChasePursuerClass *)((AIChasePursuerClass *)pfVar6->prev))->AIChasePursuerClass::GetPursuerPosition();
      fVar2 = (fVar11 + AP_F4(MVar7.m_Vector)[0]) - AP_F4(positionToCheck__p->m_Vector)[0];
      fVar3 = (fVar12 + AP_F4(MVar7.m_Vector)[1]) - AP_F4(positionToCheck__p->m_Vector)[1];
      fVar4 = (fVar13 + AP_F4(MVar7.m_Vector)[2]) - AP_F4(positionToCheck__p->m_Vector)[2];
      fVar2 = fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4;
      pfVar8 = pfVar8->next;
      if (fVar2 < fVar5) {
        fVar5 = fVar2;
        pAVar10 = pAVar1;
      }
      if (pfVar8 == pfVar9) break;
      pfVar6 = pfVar8[1].next;
    }
  }
  *outDistanceSquared__p = fVar5;
  return CAutoPtr_const_AIChasePursuerClass_int_{(decltype(CAutoPtr_const_AIChasePursuerClass_int_::m_pPointer))(pAVar10)};
}

// 0x11eca0 AIChaseManagerClass::StartChaseAI
void AIChaseManagerClass::StartChaseAI(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer) {
	CAutoPtr_AIChasePursuerClass_int_ key = piPursuer;
	auto range = m_theChaseCarAIMap.equal_range__c(key);
	fixed_list_node_pointers *it = range.first.debug.ptr;
	if (range.first.debug.ptr == range.second.debug.ptr) it = &m_theChaseCarAIMap.m_list.m_end;
	if (it == &m_theChaseCarAIMap.m_list.m_end) return;
	AICopCarAIClass *ai = fuz_inline::value<fuz_inline::node_t<decltype(m_theChaseCarAIMap.m_list)>>(it).second.m_pPointer;
	if (ai != nullptr) ai->StartCop();
}

// 0x11ed10 AIChaseManagerClass::StopChaseAI
void AIChaseManagerClass::StopChaseAI(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer) {
	CAutoPtr_AIChasePursuerClass_int_ key = piPursuer;
	auto range = m_theChaseCarAIMap.equal_range__c(key);
	fixed_list_node_pointers *it = range.first.debug.ptr;
	if (range.first.debug.ptr == range.second.debug.ptr) it = &m_theChaseCarAIMap.m_list.m_end;
	if (it == &m_theChaseCarAIMap.m_list.m_end) return;
	AICopCarAIClass *ai = fuz_inline::value<fuz_inline::node_t<decltype(m_theChaseCarAIMap.m_list)>>(it).second.m_pPointer;
	if (ai != nullptr) ai->StopCop();
}

// 0x11ed80 AIChaseManagerClass::GetChaseCoordinatorPtr
struct CAutoPtr_AICopCarCoordinatorClass_int_ AIChaseManagerClass::GetChaseCoordinatorPtr(struct CAutoPtr_AIChaseTargetClass_int_ chaseTargetPtr) {
	CAutoPtr_AIChaseTargetClass_int_ key = chaseTargetPtr;
	auto range = m_theChaseCarCoordinatorMap.equal_range__c(key);
	fixed_list_node_pointers *it = range.first.debug.ptr;
	if (range.first.debug.ptr == range.second.debug.ptr) it = &m_theChaseCarCoordinatorMap.m_list.m_end;
	if (it != &m_theChaseCarCoordinatorMap.m_list.m_end) {
		return fuz_inline::value<fuz_inline::node_t<decltype(m_theChaseCarCoordinatorMap.m_list)>>(it).second;
	}
	return CAutoPtr_AICopCarCoordinatorClass_int_{nullptr};
}

// 0x11ede0 AIChaseManagerClass::RegisterChaseAntiTarget
void AIChaseManagerClass::RegisterChaseAntiTarget(struct CAutoPtr_AIChaseAntiTargetClass_int_ inChaseAntiTargetPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_hamster__CAutoPtr_AIChaseAntiTargetClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_AIChaseAntiTargetClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  pfVar1 = (this->m_theChaseCarAntiTargetList).m_allocator.m_next_free;
  if ((this->m_theChaseCarAntiTargetList).m_allocator.m_num_freed == 0) {
    pfVar1[1].prev = (fixed_list_node_pointers *)inChaseAntiTargetPtr.m_pPointer;
    (this->m_theChaseCarAntiTargetList).m_allocator.m_next_free =
         (fixed_list_node_pointers *)&pfVar1[1].next;
  }
  else {
    pfVar2 = ((this->m_theChaseCarAntiTargetList).m_allocator.m_next_free)->prev;
    pfVar1[1].prev = (fixed_list_node_pointers *)inChaseAntiTargetPtr.m_pPointer;
    (this->m_theChaseCarAntiTargetList).m_allocator.m_next_free = pfVar2;
    (this->m_theChaseCarAntiTargetList).m_allocator.m_num_freed =
         (this->m_theChaseCarAntiTargetList).m_allocator.m_num_freed - 1;
  }
  pfVar2 = (this->m_theChaseCarAntiTargetList).m_end.prev;
  (this->m_theChaseCarAntiTargetList).m_allocator.m_size =
       (this->m_theChaseCarAntiTargetList).m_allocator.m_size + 1;
  pfVar1->prev = pfVar2;
  pfVar1->next = &(this->m_theChaseCarAntiTargetList).m_end;
  ((this->m_theChaseCarAntiTargetList).m_end.prev)->next = pfVar1;
  (this->m_theChaseCarAntiTargetList).m_end.prev = pfVar1;
  return;
}

// 0x11ee50 AIChaseManagerClass::AddChaseCarsToMinimap
void AIChaseManagerClass::AddChaseCarsToMinimap(AIFelonySystemChaseCarTypeEnum chaseCarType) {
	// locals in the PS2 build (incl. inlined callees):
	// bool copAlertStatus;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChasePursuerClass_int__hamster__CAutoPtr_AICopCarAIClass_int____5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct SMapItem item;
  COverheadMap *this_00;
  long lVar1;
  MAv4 MVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  EMapItem EVar5;
  uint32_t uVar6;
  SMapItem item;
  
  uVar6 = EMapIcon_Default;
  this_00 = (*(COverheadMap **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piOHMap.m_pPointer);
  if (chaseCarType == E_CHASECARTYPE_COP) {
    lVar1 = ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->GetCopAlertStatus();
    AP_LNSET<1,3>(uVar6, 0);
    AP_LNSET<0,1>(uVar6, lVar1 == 1);
  }
  pfVar3 = (this->m_theChaseCarAIMap).m_list.m_end.next;
  pfVar4 = &(this->m_theChaseCarAIMap).m_list.m_end;
  if (pfVar3 != pfVar4) {
    EVar5 = EMapItem_GoonCar;
    if (chaseCarType == E_CHASECARTYPE_COP) {
      EVar5 = EMapItem_CopCar;
    }
    do {
      item.utfDescription = (UTF16 *)0x0;
      item.type = EVar5;
      MVar2 = ((AIChasePursuerClass *)((AIChasePursuerClass *)pfVar3[1].prev))->AIChasePursuerClass::GetPursuerPosition();
      AP_F4(item.position.m_Vector)[0] = AP_F4(MVar2.m_Vector)[0];
      AP_F4(item.position.m_Vector)[1] = AP_F4(MVar2.m_Vector)[1];
      AP_F4(item.position.m_Vector)[2] = AP_F4(MVar2.m_Vector)[2];
      AP_F4(item.position.m_Vector)[3] = AP_F4(MVar2.m_Vector)[3];
      item.orientation =
           ((AIChasePursuerClass *)((AIChasePursuerClass *)pfVar3[1].prev))->AIChasePursuerClass::GetPursuerHeading();
      if (chaseCarType == E_CHASECARTYPE_COP) {
        item.subItem.target.eMapIcon = (EMapIcon)(uVar6);
      }
      else {
        item.subItem.target.eMapIcon = EMapIcon_CircuitRace;
      }
      ((COverheadMap *)(this_00))->COverheadMap::AddItem(item);
      pfVar3 = pfVar3->next;
    } while (pfVar3 != pfVar4);
  }
  return;
}

// 0x11ef48 AIChaseManagerClass::Notify_PursuerBecomingVirtualVehicle
void AIChaseManagerClass::Notify_PursuerBecomingVirtualVehicle(struct CAutoPtr_AIChasePursuerClass_int_ inChasePursuer) {
	CAutoPtr_AICopCarAIClass_int_ ai = GetChaseCarAIPtr(inChasePursuer);
	if (ai.m_pPointer == nullptr) return;
	if (inChasePursuer.m_pPointer->m_bDriveAsCiv) {
		CAutoPtr_IVehicle_int_ vehicle = inChasePursuer.m_pPointer->m_piPursuerCharacter.m_pPointer->GetVehicle();
		CAutoPtr_IHandling_int_ handling = vehicle.m_pPointer->GetHandling();
		static_cast<IAIHandlingOverride *>(static_cast<IHandlingInternal *>(handling.m_pPointer))->UseAIOverrideHandling((eCheatSettings)0);
		AIManagerAICivilianCarManagerRemoveVehicle(vehicle);
	} else {
		ai.m_pPointer->ResetPathFinding();
	}
}

// 0x11efe8 AIChaseManagerClass::Notify_PursuerBecomingCharacter
void AIChaseManagerClass::Notify_PursuerBecomingCharacter(struct CAutoPtr_AIChasePursuerClass_int_ inChasePursuer) {
	CAutoPtr_IVehicle_int_ vehicle = inChasePursuer.m_pPointer->m_piPursuerCharacter.m_pPointer->GetVehicle();
	if (vehicle.m_pPointer == nullptr) return;
	static_cast<IAIHandlingOverride *>(vehicle.m_pPointer)->UseAIOverrideHandling(inChasePursuer.m_pPointer->m_eCheatSettings);
	static_cast<IVehicleInteractions *>(vehicle.m_pPointer)->SetPhysicsPriority((eVehiclePriority)6);
	static_cast<IVehicleInteractions *>(vehicle.m_pPointer)->SetRenderingPriority((eVehiclePriority)6);
	CAutoPtr_AICopCarAIClass_int_ ai = GetChaseCarAIPtr(inChasePursuer);
	if (ai.m_pPointer == nullptr) return;
	if (!inChasePursuer.m_pPointer->m_bDriveAsCiv) {
		ai.m_pPointer->ResetRouteFinding();
	} else {
		AI__Civilian__Journey__Class tempJourney;
		ai.m_pPointer->CreateJourneyFromCurrentRoute(tempJourney);
		vehicle = inChasePursuer.m_pPointer->m_piPursuerCharacter.m_pPointer->GetVehicle();
		CAutoPtr_IHandling_int_ handling = vehicle.m_pPointer->GetHandling();
		static_cast<IAIHandlingOverride *>(static_cast<IHandlingInternal *>(handling.m_pPointer))->UseAIOverrideHandling((eCheatSettings)1);
		AICivilianCarAutoPtrClass civCar;
		while ((civCar = AIManagerAICivilianCarManagerAddVehicle(vehicle, tempJourney, 0x1e22b, true, false, false)) == nullptr) {
			AIManagerDeleteLeastSignificantVehicle(false);
			vehicle = inChasePursuer.m_pPointer->m_piPursuerCharacter.m_pPointer->GetVehicle();
		}
		inChasePursuer.m_pPointer->m_pCivilianCarPtr = civCar;
		civCar->journeyRecalculateParameters();
		civCar->m_bJourneyUpdatesAreRequired = false;
	}
}

// 0x11f2c0 AIChaseManagerClass::UpdateAllChaseCarAIs
void AIChaseManagerClass::UpdateAllChaseCarAIs(uint8 &iterateCount, int8 chaseAIToFlagSafeDevirt, int8 chaseAIToMacroUpdate, int8 chaseAIToMicroUpdate, int8 chaseAIToDriveUpdate) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChasePursuerClass_int__hamster__CAutoPtr_AICopCarAIClass_int____5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ copCarAIMapIterator;
  AICopCarAIClass *this_00;
  uint uVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  
                    /* end of inlined section */
  pfVar3 = &(this->m_theChaseCarAIMap).m_list.m_end;
  pfVar2 = (this->m_theChaseCarAIMap).m_list.m_end.next;
  if (pfVar2 != pfVar3) {
    this_00 = (AICopCarAIClass *)pfVar2[1].next;
    while( true ) {
      if (this_00 == nullptr) {
        pfVar2 = pfVar2->next;
      }
      else {
        uVar1 = (uint)*(&iterateCount);
        this_00->CopControl(uVar1 == (int)chaseAIToFlagSafeDevirt, uVar1 == (int)chaseAIToMacroUpdate, uVar1 == (int)chaseAIToMicroUpdate, uVar1 == (int)chaseAIToDriveUpdate);
        iterateCount = iterateCount + '\x01';
        pfVar2 = pfVar2->next;
      }
      if (pfVar2 == pfVar3) break;
      this_00 = (AICopCarAIClass *)pfVar2[1].next;
    }
  }
  return;
}

// 0x11f388 AIChaseManagerClass::RegisterChasePursuer
void AIChaseManagerClass::RegisterChasePursuer(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer) {
	CAutoPtr_AIChasePursuerClass_int_ key = piPursuer;
	auto &slot = m_theChaseCarAIMap.operator[](key);
	slot.m_pPointer = nullptr;
}

// 0x11f3b0 AIChaseManagerClass::UnregisterChasePursuer
void AIChaseManagerClass::UnregisterChasePursuer(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer) {
	CAutoPtr_AIChasePursuerClass_int_ key = piPursuer;
	auto range = m_theChaseCarAIMap.equal_range__c(key);
	if (range.first.debug.ptr == range.second.debug.ptr) return;
	fuz_inline::erase(m_theChaseCarAIMap.m_list, range.first.debug.ptr);
}

// 0x11f428 AIChaseManagerClass::AddChaseAIBehaviour
void AIChaseManagerClass::AddChaseAIBehaviour(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, struct CAutoPtr_AICopCarAIClass_int_ inBehaviour) {
	CAutoPtr_AIChasePursuerClass_int_ key = piPursuer;
	auto &slot = m_theChaseCarAIMap.operator[](key);
	slot.m_pPointer = inBehaviour.m_pPointer;
	m_ui8NumChaseAIs = m_ui8NumChaseAIs + 1;
}

// 0x11f470 AIChaseManagerClass::RemoveChaseAIBehaviour
void AIChaseManagerClass::RemoveChaseAIBehaviour(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer) {
	CAutoPtr_AIChasePursuerClass_int_ key = piPursuer;
	void_hamster__SHamsterDelete d;
	d(m_theChaseCarAIMap.operator[](key).m_pPointer);
	m_theChaseCarAIMap.operator[](key).m_pPointer = nullptr;
	m_ui8NumChaseAIs = m_ui8NumChaseAIs - 1;
}

// 0x11f4c8 AIChaseManagerClass::GetChasePursuerPtr
struct CAutoPtr_AIChasePursuerClass_int_ AIChaseManagerClass::GetChasePursuerPtr(uint32 chasePursuerIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChasePursuerClass_int__hamster__CAutoPtr_AICopCarAIClass_int____5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  fixed_list_node_pointers *pfVar1;
  
  pfVar1 = (this->m_theChaseCarAIMap).m_list.m_end.next;
  while( true ) {
    if (pfVar1 == &(this->m_theChaseCarAIMap).m_list.m_end) {
      return CAutoPtr_AIChasePursuerClass_int_{(decltype(CAutoPtr_AIChasePursuerClass_int_::m_pPointer))((AIChasePursuerClass *)0x0)};
    }
    if (chasePursuerIndex == 0) break;
    pfVar1 = pfVar1->next;
    chasePursuerIndex = chasePursuerIndex - 1;
  }
  return CAutoPtr_AIChasePursuerClass_int_{(decltype(CAutoPtr_AIChasePursuerClass_int_::m_pPointer))((AIChasePursuerClass *)pfVar1[1].prev)};
}

// 0x11f4f8 AIChaseManagerClass::GetChaseCarAIPtr
struct CAutoPtr_AICopCarAIClass_int_ AIChaseManagerClass::GetChaseCarAIPtr(uint32 chasePursuerIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChasePursuerClass_int__hamster__CAutoPtr_AICopCarAIClass_int____5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  fixed_list_node_pointers *pfVar1;
  
  pfVar1 = (this->m_theChaseCarAIMap).m_list.m_end.next;
  while( true ) {
    if (pfVar1 == &(this->m_theChaseCarAIMap).m_list.m_end) {
      return CAutoPtr_AICopCarAIClass_int_{(decltype(CAutoPtr_AICopCarAIClass_int_::m_pPointer))((AICopCarAIClass *)0x0)};
    }
    if (chasePursuerIndex == 0) break;
    pfVar1 = pfVar1->next;
    chasePursuerIndex = chasePursuerIndex - 1;
  }
  return CAutoPtr_AICopCarAIClass_int_{(decltype(CAutoPtr_AICopCarAIClass_int_::m_pPointer))((AICopCarAIClass *)pfVar1[1].next)};
}

// 0x11f528 AIChaseManagerClass::RegisterChaseTarget
void AIChaseManagerClass::RegisterChaseTarget(struct CAutoPtr_AIChaseTargetClass_int_ inChaseTarget) {
	CAutoPtr_AIChaseTargetClass_int_ key = inChaseTarget;
	auto &slot = m_theChaseCarCoordinatorMap.operator[](key);
	slot.m_pPointer = nullptr;
}

// 0x11f550 AIChaseManagerClass::UnregisterChaseTarget
void AIChaseManagerClass::UnregisterChaseTarget(struct CAutoPtr_AIChaseTargetClass_int_ inChaseTargetPtr) {
	CAutoPtr_AIChaseTargetClass_int_ key = inChaseTargetPtr;
	auto range = m_theChaseCarCoordinatorMap.equal_range__c(key);
	if (range.first.debug.ptr == range.second.debug.ptr) return;
	fuz_inline::erase(m_theChaseCarCoordinatorMap.m_list, range.first.debug.ptr);
}

// 0x11f5c8 AIChaseManagerClass::AddChaseCoordinator
void AIChaseManagerClass::AddChaseCoordinator(struct CAutoPtr_AIChaseTargetClass_int_ inChaseTargetPtr, struct CAutoPtr_AICopCarCoordinatorClass_int_ inCoordinator) {
	CAutoPtr_AIChaseTargetClass_int_ key = inChaseTargetPtr;
	auto &slot = m_theChaseCarCoordinatorMap.operator[](key);
	slot.m_pPointer = inCoordinator.m_pPointer;
	m_ui8NumChaseCoordinators = m_ui8NumChaseCoordinators + 1;
}

// 0x11f618 AIChaseManagerClass::RemoveChaseCoordinator
void AIChaseManagerClass::RemoveChaseCoordinator(struct CAutoPtr_AIChaseTargetClass_int_ inChaseTargetPtr) {
	CAutoPtr_AIChaseTargetClass_int_ key = inChaseTargetPtr;
	void_hamster__SHamsterDelete d;
	d(m_theChaseCarCoordinatorMap.operator[](key).m_pPointer);
	m_theChaseCarCoordinatorMap.operator[](key).m_pPointer = nullptr;
	m_ui8NumChaseCoordinators = m_ui8NumChaseCoordinators - 1;
}

// 0x11f690 AIChaseManagerClass::UnregisterChaseAntiTarget
void AIChaseManagerClass::UnregisterChaseAntiTarget(struct CAutoPtr_AIChaseAntiTargetClass_int_ inChaseAntiTargetPtr) {
  CAutoPtr_AIChaseAntiTargetClass_int_ aCStack_20 [4];
  
  aCStack_20[0].m_pPointer = inChaseAntiTargetPtr.m_pPointer;
  ((fuz__fixed_list_hamster__CAutoPtr_AIChaseAntiTargetClass__int___6__ri__fuz_container_failure_policy_ *)(&this->m_theChaseCarAntiTargetList))->fuz__fixed_list_hamster__CAutoPtr_AIChaseAntiTargetClass__int___6__ri__fuz_container_failure_policy_::remove((aCStack_20)[0]);
  return;
}

// 0x11f6b8 AIChaseManagerClass::AssignChaseAIToCoordinator
struct CAutoPtr_AICopCarCoordinatorClass_int_ AIChaseManagerClass::AssignChaseAIToCoordinator(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, struct CAutoPtr_AIChaseTargetClass_int_ chaseTargetPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AICopCarAIClass_int_ chaseCarAIPtr;
	// struct CAutoPtr_AICopCarCoordinatorClass_int_ chaseCarCoordinatorPtr;
  CAutoPtr_AICopCarAIClass_int_ copCarAIPtr;
  CAutoPtr_AICopCarCoordinatorClass_int_ chaseCarCoordinatorPtr;
  
  copCarAIPtr = this->GetChaseCarAIPtr(piPursuer);
  chaseCarCoordinatorPtr = this->GetChaseCoordinatorPtr(chaseTargetPtr);
  ((AICopCarCoordinatorClass *)(chaseCarCoordinatorPtr.m_pPointer))->AICopCarCoordinatorClass::RegisterCop(copCarAIPtr);
  ((AICopCarAIClass *)(copCarAIPtr.m_pPointer))->AICopCarAIClass::SetChaseTargetPtr(chaseTargetPtr);
  return CAutoPtr_AICopCarCoordinatorClass_int_{(decltype(CAutoPtr_AICopCarCoordinatorClass_int_::m_pPointer))(chaseCarCoordinatorPtr.m_pPointer)};
}

// 0x11f720 AIChaseManagerClass::UnassignChaseAIFromCoordinator
bool AIChaseManagerClass::UnassignChaseAIFromCoordinator(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, bool resetRequired) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AICopCarAIClass_int_ chaseCarAIPtr;
  CAutoPtr_AICopCarAIClass_int_ copCarAIPtr;
  CAutoPtr_AIChaseTargetClass_int_ chaseTargetPtr;
  CAutoPtr_AICopCarCoordinatorClass_int_ this_00;
  
  copCarAIPtr = this->GetChaseCarAIPtr(piPursuer);
  chaseTargetPtr = ((AICopCarAIClass *)(copCarAIPtr.m_pPointer))->AICopCarAIClass::GetChaseTargetPtr();
  this_00 = this->GetChaseCoordinatorPtr(chaseTargetPtr);
  ((AICopCarCoordinatorClass *)(this_00.m_pPointer))->AICopCarCoordinatorClass::UnregisterCop(copCarAIPtr);
  if (resetRequired) {
    ((AICopCarAIClass *)(copCarAIPtr.m_pPointer))->AICopCarAIClass::Reset();
  }
  ((AICopCarAIClass *)(copCarAIPtr.m_pPointer))->AICopCarAIClass::SetChaseTargetPtr(CAutoPtr_AIChaseTargetClass_int_{(decltype(CAutoPtr_AIChaseTargetClass_int_::m_pPointer))(0x0)});
  return true;
}

