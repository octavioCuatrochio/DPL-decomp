// STATUS: PORTED untested: 0x393a68(PS2 crashed) 0x393f08(PS2 crashed) 0x394250 0x3944c8 0x394528 0x394620 0x3946d0 0x3947d0(PS2 crashed on random inputs) | all untested asm-reviewed line by line 2026-12-12 (offsets verified)
// bucket: auto   PS2 file: Projects/Driver4/Ai/FelonySystem/AIFelonySystemFelonyManager/AIFelonySystemFelonyManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/FelonySystem/AIFelonySystemFelonyManager/AIFelonySystemFelonyManager.h
#include "dpl.h"

typedef struct fixed_node_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__fuz__fixed_list_node_pointers_ SuspectMapNode;
typedef struct fixed_node_pair_const_hamster__CAutoPtr_const_IVehicle_int__float__fuz__fixed_list_node_pointers_ VehicleMapNode;

// Inlined PS2 idiom: equal_range(key); an empty range means "end".
template <class Map, class Key>
static struct fixed_list_node_pointers *FindNodeOrEnd(Map &map, Key &key) {
	auto er = map.equal_range(key);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return &map.m_list.m_end;
	}
	return er.first.debug.ptr;
}

static AIFelonySystemFelonySuspectClass &SuspectOf(struct fixed_list_node_pointers *node) {
	return ((SuspectMapNode *)node)->value.second;
}

// Inlined fixed_node_allocator deallocation (free list is chained through node->prev).
template <class Alloc>
static void ReleaseNode(Alloc &alloc, struct fixed_list_node_pointers *node) {
	node->prev = alloc.m_next_free;
	alloc.m_next_free = node;
	alloc.m_num_freed = alloc.m_num_freed + 1;
	alloc.m_size = alloc.m_size - 1;
}

// Inlined fixed_list::erase of one node.
template <class List>
static void EraseNode(List &list, struct fixed_list_node_pointers *node) {
	struct fixed_list_node_pointers *prev = node->prev;
	struct fixed_list_node_pointers *next = node->next;
	prev->next = next;
	next->prev = prev;
	ReleaseNode(list.m_allocator, node);
}

// Inlined fixed_list::clear (pop_back size() times).
template <class List>
static void ClearList(List &list) {
	int count = (int)list.m_allocator.m_size - 1;
	if (count != -1) {
		do {
			struct fixed_list_node_pointers *node = list.m_end.prev;
			count--;
			struct fixed_list_node_pointers *newBack = node->prev;
			ReleaseNode(list.m_allocator, node);
			newBack->next = &list.m_end;
			list.m_end.prev = newBack;
		} while (count != -1);
	}
}

static MAreal ClampUnit(MAreal value) {
	if (value < 0.0f) {
		return 0.0f;
	}
	if (1.0f < value) {
		return 1.0f;
	}
	return value;
}

// 0x393768 AIFelonySystemFelonyManagerClass::Notify_VehiclePingOut
void AIFelonySystemFelonyManagerClass::Notify_VehiclePingOut(struct CAutoPtr_const_IVehicle_int_ vehiclePingingOut) {
	if (vehiclePingingOut.m_pPointer == 0) {
		return;
	}
	auto er = m_FelonyVehicleMap.equal_range(vehiclePingingOut);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		EraseNode(m_FelonyVehicleMap.m_list, er.first.debug.ptr);
	}
	struct CAutoPtr_const_IMovingObject_int_ target = m_theAnonymousFelonyEvent.m_AnonymousFelonyEventChaseTarget.GetTargetMovingObject();
	if (target.m_pPointer == (const IMovingObject *)vehiclePingingOut.m_pPointer) {
		struct CAutoPtr_AIChaseTargetClass_int_ anonymousTarget;
		anonymousTarget.m_pPointer = &m_theAnonymousFelonyEvent.m_AnonymousFelonyEventChaseTarget;
		((AICopCarAIManagerClass *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager])->DeleteChaseCoordinator(anonymousTarget, (AIFelonySystemChaseCarTypeEnum)0);
		((AICopCarAIManagerClass *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager])->DeleteChaseCoordinator(anonymousTarget, (AIFelonySystemChaseCarTypeEnum)1);
		m_theAnonymousFelonyEvent.m_AnonymousFelonyEventChaseTarget.m_piTargetCharacter.m_pPointer = 0;
		m_theAnonymousFelonyEvent.m_eStatus = E_AFS_CLOSED;
		m_theAnonymousFelonyEvent.m_AnonymousFelonyEventChaseTarget.m_piTargetMovingObject.m_pPointer = 0;
		m_theAnonymousFelonyEvent.m_AnonymousFelonyEventChaseTarget.eTargetType = (TargetTypeEnum)3;
	}
	if (m_pPlayersLastVehicle.m_pPointer == vehiclePingingOut.m_pPointer) {
		m_pPlayersLastVehicle.m_pPointer = 0;
	}
}

// 0x393880 AIFelonySystemFelonyManagerClass::GetCopAlertStatus
AIFelonySystemCopAlertStatusEnum AIFelonySystemFelonyManagerClass::GetCopAlertStatus() {
	return m_eCopAlertStatus;
}

// 0x393888 AIFelonySystemFelonyManagerClass::IsCharacterRegistered
bool AIFelonySystemFelonyManagerClass::IsCharacterRegistered(struct CAutoPtr_const_ICharacter_int_ inCharacter) {
	auto er = m_FelonySuspectsMap.equal_range__c(inCharacter);
	return er.first.debug.ptr != er.second.debug.ptr;
}

// 0x3938c0 AIFelonySystemFelonyManagerClass::GetFelonIndex
int32 AIFelonySystemFelonyManagerClass::GetFelonIndex(struct CAutoPtr_const_ICharacter_int_ inCharacter) {
	struct fixed_list_node_pointers *node = m_FelonySuspectsMap.m_list.m_end.next;
	int32 felonIndex = 0;
	while (node != &m_FelonySuspectsMap.m_list.m_end) {
		if (((SuspectMapNode *)node)->value.first.m_pPointer == inCharacter.m_pPointer) {
			return felonIndex;
		}
		node = node->next;
		felonIndex++;
	}
	return -1;
}

// 0x393908 AIFelonySystemFelonyManagerClass::GetNumFelons
uint32 AIFelonySystemFelonyManagerClass::GetNumFelons() {
	return m_FelonySuspectsMap.m_list.m_allocator.m_size;
}

// 0x393910 AIFelonySystemFelonyManagerClass::GetFelonCharacterPointer
struct CAutoPtr_const_ICharacter_int_ AIFelonySystemFelonyManagerClass::GetFelonCharacterPointer(uint32 felonIndex) {
	struct fixed_list_node_pointers *node = m_FelonySuspectsMap.m_list.m_end.next;
	struct CAutoPtr_const_ICharacter_int_ result;
	result.m_pPointer = 0;
	while (node != &m_FelonySuspectsMap.m_list.m_end) {
		if (felonIndex == 0) {
			result.m_pPointer = ((SuspectMapNode *)node)->value.first.m_pPointer;
			break;
		}
		node = node->next;
		felonIndex--;
	}
	return result;
}

// 0x3939f0 AIFelonySystemFelonyManagerClass::GetFelonVehicle
struct CAutoPtr_const_IVehicle_int_ AIFelonySystemFelonyManagerClass::GetFelonVehicle(struct CAutoPtr_const_ICharacter_int_ inCharacter) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	struct CAutoPtr_const_IVehicle_int_ result;
	result.m_pPointer = 0;
	if (node != &m_FelonySuspectsMap.m_list.m_end) {
		result.m_pPointer = SuspectOf(node).m_pCharacter.m_pPointer->GetVehicle__c().m_pPointer;
	}
	return result;
}

// 0x393a68 AIFelonySystemFelonyManagerClass::GetCopFelonyLevel
MAreal AIFelonySystemFelonyManagerClass::GetCopFelonyLevel(struct CAutoPtr_const_ICharacter_int_ inCharacter) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return 0.0f;
	}
	return SuspectOf(node).m_ChaseStatusArray[0].m_rVehicleFelonyLevel + SuspectOf(node).m_ChaseStatusArray[0].m_rWeaponFelonyLevel;
}

// 0x393ad8 AIFelonySystemFelonyManagerClass::GetGoonFelonyLevel
MAreal AIFelonySystemFelonyManagerClass::GetGoonFelonyLevel(struct CAutoPtr_const_ICharacter_int_ inCharacter) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return 0.0f;
	}
	return SuspectOf(node).m_ChaseStatusArray[1].m_rVehicleFelonyLevel + SuspectOf(node).m_ChaseStatusArray[1].m_rWeaponFelonyLevel;
}

// 0x393b48 AIFelonySystemFelonyManagerClass::GetFelonyLevel
MAreal AIFelonySystemFelonyManagerClass::GetFelonyLevel(struct CAutoPtr_const_ICharacter_int_ inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return 0.0f;
	}
	return SuspectOf(node).m_ChaseStatusArray[inPatrolCarType].m_rVehicleFelonyLevel + SuspectOf(node).m_ChaseStatusArray[inPatrolCarType].m_rWeaponFelonyLevel;
}

// 0x393bd8 AIFelonySystemFelonyManagerClass::SetFelonyLevel
void AIFelonySystemFelonyManagerClass::SetFelonyLevel(struct CAutoPtr_const_ICharacter_int_ inCharacter, MAreal inFelonyLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	inFelonyLevel = ClampUnit(inFelonyLevel);
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return;
	}
	AIFelonySystemFelonySuspectClass &suspect = SuspectOf(node);
	FelonySystemChaseStatusClass &chase = suspect.m_ChaseStatusArray[inPatrolCarType];
	chase.m_rVehicleFelonyLevel = inFelonyLevel * 0.5f;
	chase.m_rWeaponFelonyLevel = inFelonyLevel * 0.5f;
	if (inFelonyLevel == 0.0f) {
		chase.m_rSuspicionLevel = 0.0f;
		chase.m_bIsWanted = false;
		chase.m_ui16TimeAtLarge = 0;
		if (inPatrolCarType == E_PATROLCARTYPE_COP) {
			suspect.m_VehicleFelonyStatusArray[16].m_bFelonyStatus = false;
			suspect.m_VehicleFelonyStatusArray[16].m_bFelonyFlag = false;
		}
		return;
	}
	chase.m_bIsWanted = true;
	struct ICharacter *character = (struct ICharacter *)inCharacter.m_pPointer;
	bool setFull;
	if (character->GetVehicle().m_pPointer == 0) {
		setFull = true;
	} else {
		struct IVehicle *vehicle = character->GetVehicle().m_pPointer;
		struct CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle->GetSpecification();
		eVehicleType vehicleClass = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleClass();
		setFull = (vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped);
	}
	if (setFull) {
		chase.m_rSuspicionLevel = 1.0f;
	}
}

// 0x393d80 AIFelonySystemFelonyManagerClass::GetFelonsVehicleFelonyLevel
MAreal AIFelonySystemFelonyManagerClass::GetFelonsVehicleFelonyLevel(struct CAutoPtr_const_ICharacter_int_ inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return 0.0f;
	}
	return SuspectOf(node).m_ChaseStatusArray[inPatrolCarType].m_rCurrentVehiclesFelonyLevel;
}

// 0x393e00 AIFelonySystemFelonyManagerClass::SetFelonsVehicleFelonyLevel
void AIFelonySystemFelonyManagerClass::SetFelonsVehicleFelonyLevel(struct CAutoPtr_const_ICharacter_int_ inCharacter, MAreal inVehicleFelonyLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	inVehicleFelonyLevel = ClampUnit(inVehicleFelonyLevel);
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node != &m_FelonySuspectsMap.m_list.m_end) {
		AIFelonySystemFelonySuspectClass &suspect = SuspectOf(node);
		FelonySystemChaseStatusClass &chase = suspect.m_ChaseStatusArray[inPatrolCarType];
		MAreal weaponLevel = chase.m_rWeaponFelonyLevel;
		chase.m_rVehicleFelonyLevel = inVehicleFelonyLevel;
		if (1.0f < inVehicleFelonyLevel + weaponLevel) {
			chase.m_rWeaponFelonyLevel = 1.0f - inVehicleFelonyLevel;
		}
		if (inPatrolCarType == E_PATROLCARTYPE_COP && inVehicleFelonyLevel == 0.0f && suspect.m_ChaseStatusArray[0].m_bRelevantFelonyLevelIsVehicles) {
			suspect.m_VehicleFelonyStatusArray[16].m_bFelonyStatus = false;
			suspect.m_ChaseStatusArray[0].m_ui16TimeAtLarge = 0;
			suspect.m_VehicleFelonyStatusArray[16].m_bFelonyFlag = false;
		}
	}
}

// 0x393f08 AIFelonySystemFelonyManagerClass::GetVehicleFelonyLevel
MAreal AIFelonySystemFelonyManagerClass::GetVehicleFelonyLevel(struct CAutoPtr_const_IVehicle_int_ inVehicle, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonyVehicleMap, inVehicle);
	if (node != &m_FelonyVehicleMap.m_list.m_end) {
		return ((VehicleMapNode *)node)->value.second;
	}
	struct CAutoPtr_ICharacter_int_ driver = ((struct IVehicle *)inVehicle.m_pPointer)->GetDriver();
	if (driver.m_pPointer != 0) {
		for (struct fixed_list_node_pointers *j = m_FelonySuspectsMap.m_list.m_end.next; j != &m_FelonySuspectsMap.m_list.m_end; j = j->next) {
			if ((struct ICharacter *)((SuspectMapNode *)j)->value.first.m_pPointer == driver.m_pPointer) {
				return SuspectOf(j).m_ChaseStatusArray[inPatrolCarType].m_rCurrentVehiclesFelonyLevel;
			}
		}
	}
	return 0.0f;
}

// 0x3940a8 AIFelonySystemFelonyManagerClass::SetVehicleFelonyLevel
void AIFelonySystemFelonyManagerClass::SetVehicleFelonyLevel(struct CAutoPtr_const_IVehicle_int_ inVehicle, MAreal inVehicleFelonyLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	inVehicleFelonyLevel = ClampUnit(inVehicleFelonyLevel);
	struct CAutoPtr_const_IVehicle_int_ key = inVehicle;
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonyVehicleMap, key);
	if (node == &m_FelonyVehicleMap.m_list.m_end) {
		for (struct fixed_list_node_pointers *j = m_FelonySuspectsMap.m_list.m_end.next; j != &m_FelonySuspectsMap.m_list.m_end; j = j->next) {
			struct ICharacter *character = (struct ICharacter *)((SuspectMapNode *)j)->value.first.m_pPointer;
			struct IVehicle *vehicle = character->GetVehicle().m_pPointer;
			if (vehicle != 0 && vehicle == (struct IVehicle *)key.m_pPointer) {
				SuspectOf(j).m_ChaseStatusArray[inPatrolCarType].m_rCurrentVehiclesFelonyLevel = inVehicleFelonyLevel;
				return;
			}
		}
		if (0.0f < inVehicleFelonyLevel && m_FelonyVehicleMap.m_list.m_allocator.m_size < 20) {
			m_FelonyVehicleMap[key] = inVehicleFelonyLevel;
		}
	} else if (0.0f < inVehicleFelonyLevel) {
		((VehicleMapNode *)node)->value.second = inVehicleFelonyLevel;
	} else {
		EraseNode(m_FelonyVehicleMap.m_list, node);
	}
}

// 0x394250 AIFelonySystemFelonyManagerClass::GetSuspicionLevel
MAreal AIFelonySystemFelonyManagerClass::GetSuspicionLevel(struct CAutoPtr_const_ICharacter_int_ inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return 0.0f;
	}
	return SuspectOf(node).m_ChaseStatusArray[inPatrolCarType].m_rSuspicionLevel;
}

// 0x3942d0 AIFelonySystemFelonyManagerClass::SetSuspicionLevel
void AIFelonySystemFelonyManagerClass::SetSuspicionLevel(struct CAutoPtr_const_ICharacter_int_ inCharacter, MAreal inSuspicionLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	inSuspicionLevel = ClampUnit(inSuspicionLevel);
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node != &m_FelonySuspectsMap.m_list.m_end) {
		SuspectOf(node).m_ChaseStatusArray[inPatrolCarType].m_rSuspicionLevel = inSuspicionLevel;
	}
}

// 0x394380 AIFelonySystemFelonyManagerClass::GetRelevantFelonyLevelIsVehicles
bool AIFelonySystemFelonyManagerClass::GetRelevantFelonyLevelIsVehicles(struct CAutoPtr_const_ICharacter_int_ inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return false;
	}
	return SuspectOf(node).m_ChaseStatusArray[inPatrolCarType].m_bRelevantFelonyLevelIsVehicles;
}

// 0x394400 AIFelonySystemFelonyManagerClass::GetCopTimeAtLarge
uint16 AIFelonySystemFelonyManagerClass::GetCopTimeAtLarge(struct CAutoPtr_const_ICharacter_int_ inCharacter) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return 0;
	}
	return SuspectOf(node).m_ChaseStatusArray[0].m_ui16TimeAtLarge;
}

// 0x394460 AIFelonySystemFelonyManagerClass::SetCopTimeAtLarge
void AIFelonySystemFelonyManagerClass::SetCopTimeAtLarge(struct CAutoPtr_const_ICharacter_int_ inCharacter, uint16 inTimeAtLarge) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node != &m_FelonySuspectsMap.m_list.m_end) {
		SuspectOf(node).m_ChaseStatusArray[0].m_ui16TimeAtLarge = inTimeAtLarge;
	}
}

// 0x3944c8 AIFelonySystemFelonyManagerClass::GetGoonTimeAtLarge
uint16 AIFelonySystemFelonyManagerClass::GetGoonTimeAtLarge(struct CAutoPtr_const_ICharacter_int_ inCharacter) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return 0;
	}
	return SuspectOf(node).m_ChaseStatusArray[1].m_ui16TimeAtLarge;
}

// 0x394528 AIFelonySystemFelonyManagerClass::SetGoonTimeAtLarge
void AIFelonySystemFelonyManagerClass::SetGoonTimeAtLarge(struct CAutoPtr_const_ICharacter_int_ inCharacter, uint16 inTimeAtLarge) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node != &m_FelonySuspectsMap.m_list.m_end) {
		SuspectOf(node).m_ChaseStatusArray[1].m_ui16TimeAtLarge = inTimeAtLarge;
	}
}

// 0x394590 AIFelonySystemFelonyManagerClass::GetChaseCarBehaviourFlag
bool AIFelonySystemFelonyManagerClass::GetChaseCarBehaviourFlag(struct CAutoPtr_const_ICharacter_int_ inCharacter, behaviourFlagMaskEnum inBehaviourFlagMask, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return false;
	}
	return (SuspectOf(node).m_ChaseStatusArray[inPatrolCarType].m_theChaseTarget.m_pPointer->m_ui8BehaviourFlags & inBehaviourFlagMask) != 0;
}

// 0x394620 AIFelonySystemFelonyManagerClass::SetChaseCarBehaviourFlag
void AIFelonySystemFelonyManagerClass::SetChaseCarBehaviourFlag(struct CAutoPtr_const_ICharacter_int_ inCharacter, bool inBehaviourFlagValue, behaviourFlagMaskEnum inBehaviourFlagMask, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node != &m_FelonySuspectsMap.m_list.m_end) {
		AIChaseTargetClass *chaseTarget = SuspectOf(node).m_ChaseStatusArray[inPatrolCarType].m_theChaseTarget.m_pPointer;
		if (inBehaviourFlagValue) {
			chaseTarget->m_ui8BehaviourFlags = chaseTarget->m_ui8BehaviourFlags | (uint8)inBehaviourFlagMask;
		} else {
			chaseTarget->m_ui8BehaviourFlags = chaseTarget->m_ui8BehaviourFlags & ~(uint8)inBehaviourFlagMask;
		}
	}
}

// 0x3946d0 AIFelonySystemFelonyManagerClass::GetFelonIsImmune
bool AIFelonySystemFelonyManagerClass::GetFelonIsImmune(struct CAutoPtr_const_ICharacter_int_ inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return true;
	}
	return SuspectOf(node).m_ChaseStatusArray[inPatrolCarType].m_bIsImmune;
}

// 0x394750 AIFelonySystemFelonyManagerClass::SetFelonIsImmune
void AIFelonySystemFelonyManagerClass::SetFelonIsImmune(struct CAutoPtr_const_ICharacter_int_ inCharacter, bool inIsImmune, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node != &m_FelonySuspectsMap.m_list.m_end) {
		SuspectOf(node).m_ChaseStatusArray[inPatrolCarType].m_bIsImmune = inIsImmune;
	}
}

// 0x3947d0 AIFelonySystemFelonyManagerClass::IsFelonBeingChased
bool AIFelonySystemFelonyManagerClass::IsFelonBeingChased(struct CAutoPtr_const_ICharacter_int_ inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	struct fixed_list_node_pointers *node = FindNodeOrEnd(m_FelonySuspectsMap, inCharacter);
	if (node == &m_FelonySuspectsMap.m_list.m_end) {
		return false;
	}
	return SuspectOf(node).m_ChaseStatusArray[inPatrolCarType].m_bIsBeingChased
		|| m_thePlayerFelonySuspectPtr->m_ChaseStatusArray[inPatrolCarType].m_ui16ChasersNotAwareTimer != 0;
}

// 0x394870 AIFelonySystemFelonyManagerClass::Notify_PlayerIsDead
void AIFelonySystemFelonyManagerClass::Notify_PlayerIsDead() {
	m_CopRadioSampleManager.m_bPlayerHasBeenDealtWith = true;
	m_CopRadioSampleManager.m_CopRadioEventStatusClassArray[6].m_ui32TimeOfLastEventOccurance = m_CopRadioSampleManager.m_ui32EventTimer;
}

// 0x394888 AIFelonySystemFelonyManagerClass::Notify_PlayerIsArrested
void AIFelonySystemFelonyManagerClass::Notify_PlayerIsArrested() {
	m_CopRadioSampleManager.m_bPlayerHasBeenDealtWith = true;
	m_CopRadioSampleManager.m_CopRadioEventStatusClassArray[5].m_ui32TimeOfLastEventOccurance = m_CopRadioSampleManager.m_ui32EventTimer;
}

// 0x3948a0 AIFelonySystemFelonyManagerClass::acquirableVehicleManagerNumberOfVehicles
unsigned int AIFelonySystemFelonyManagerClass::acquirableVehicleManagerNumberOfVehicles() {
	unsigned int totalAcquirableVehicles = 0;
	for (int32 i = 0; i < 2; i++) {
		// PS2 also walks m_PatrolVehicleList here with an empty body (no effect).
		totalAcquirableVehicles += m_PatrolDataArray[i].m_ui8NumFullVehicles;
	}
	return totalAcquirableVehicles;
}

// 0x394910 AIFelonySystemFelonyManagerClass::acquirableVehicleManagerVehicle
struct CAutoPtr_IVehicle_int_ AIFelonySystemFelonyManagerClass::acquirableVehicleManagerVehicle(unsigned int index) {
	struct CAutoPtr_IVehicle_int_ result;
	result.m_pPointer = 0;
	for (int32 i = 0; i < 2; i++) {
		uint32 numOfType = m_PatrolDataArray[i].m_ui8NumFullVehicles;
		if (index < numOfType) {
			struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ patrolVehicle = m_PatrolDataArray[i].GetFullFatPatrolVehicle(index);
			if (patrolVehicle.m_pPointer != 0) {
				result.m_pPointer = patrolVehicle.m_pPointer->m_piVehicle.m_pPointer;
				return result;
			}
		}
		index -= numOfType;
	}
	return result;
}

// 0x3949f8 AIFelonySystemFelonyManagerClass::acquirableVehicleManagerMaximumHeight
float AIFelonySystemFelonyManagerClass::acquirableVehicleManagerMaximumHeight() {
	return AcquirableVehicleManager__defaultMaximumHeight();
}

// 0x394a18 AIFelonySystemFelonyManagerClass::acquirableVehicleManagerMaximumDistance
float AIFelonySystemFelonyManagerClass::acquirableVehicleManagerMaximumDistance() {
	return AcquirableVehicleManager__defaultMaximumDistance();
}

// 0x394a38 AIFelonySystemFelonyManagerClass::acquirableVehicleManagerClosestVehicle
struct CAutoPtr_IVehicle_int_ AIFelonySystemFelonyManagerClass::acquirableVehicleManagerClosestVehicle(struct CAutoPtr_const_ICharacter_int_ piCharacter, float maximumDistance, float maximumSpeed) {
	float maximumHeight = acquirableVehicleManagerMaximumHeight();
	return AcquirableVehicleManager__closestVehicle(*this, piCharacter, maximumDistance, maximumSpeed, maximumHeight);
}

// 0x394aa8 AIFelonySystemFelonyManagerClass::acquirableVehicleManagerBorrowVehicle
void AIFelonySystemFelonyManagerClass::acquirableVehicleManagerBorrowVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr) {
	for (int32 i = 0; i < 2; i++) {
		struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ patrolVehicle = m_PatrolDataArray[i].GetPatrolVehicle(vehicleAutoPtr);
		if (patrolVehicle.m_pPointer != 0) {
			patrolVehicle.m_pPointer->m_bIsBorrowed = true;
			return;
		}
	}
}

// 0x394b18 AIFelonySystemFelonyManagerClass::acquirableVehicleManagerReturnVehicle
void AIFelonySystemFelonyManagerClass::acquirableVehicleManagerReturnVehicle(struct CAutoPtr_IVehicle_int_ &vehicleAutoPtr) {
	for (int32 i = 0; i < 2; i++) {
		struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ patrolVehicle = m_PatrolDataArray[i].GetPatrolVehicle(vehicleAutoPtr);
		if (patrolVehicle.m_pPointer != 0) {
			patrolVehicle.m_pPointer->m_bIsBorrowed = false;
			return;
		}
	}
}

// 0x394b80 AIFelonySystemFelonyManagerClass::GetChaseCarPatrolDensity
MAreal AIFelonySystemFelonyManagerClass::GetChaseCarPatrolDensity(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	return m_PatrolDataArray[inPatrolCarType].m_rChaseCarPatrolDensity;
}

// 0x394b98 AIFelonySystemFelonyManagerClass::SetChaseCarPatrolDensity
void AIFelonySystemFelonyManagerClass::SetChaseCarPatrolDensity(MAreal inChaseCarPatrolDensity, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass &patrolData = m_PatrolDataArray[inPatrolCarType];
	patrolData.m_rChaseCarPatrolDensity = inChaseCarPatrolDensity;
	if (inChaseCarPatrolDensity == 0.0f) {
		patrolData.m_i32DesiredTimeBetweenChaseCarPingIn = 1;
		return;
	}
	float time = 1440.0f / inChaseCarPatrolDensity;
	// PS2 FPU: cvt.w.s truncates toward zero and saturates.
	if (time >= 2147483648.0f) {
		patrolData.m_i32DesiredTimeBetweenChaseCarPingIn = 0x7fffffff;
	} else if (time <= -2147483648.0f) {
		patrolData.m_i32DesiredTimeBetweenChaseCarPingIn = -0x7fffffff - 1;
	} else {
		patrolData.m_i32DesiredTimeBetweenChaseCarPingIn = (int32)time;
	}
}

// 0x394bf0 AIFelonySystemFelonyManagerClass::GetChaseCarMaxChasers
uint8 AIFelonySystemFelonyManagerClass::GetChaseCarMaxChasers(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	return m_PatrolDataArray[inPatrolCarType].m_ui8ChaseCarMaxChasers;
}

// 0x394c08 AIFelonySystemFelonyManagerClass::SetChaseCarMaxChasers
void AIFelonySystemFelonyManagerClass::SetChaseCarMaxChasers(uint8 inChaseCarMaxChasers, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	m_PatrolDataArray[inPatrolCarType].m_ui8ChaseCarMaxChasers = inChaseCarMaxChasers;
	if (5 < inChaseCarMaxChasers) {
		m_PatrolDataArray[inPatrolCarType].m_ui8ChaseCarMaxChasers = 5;
	}
}

// 0x394c38 AIFelonySystemFelonyManagerClass::GetChaseCarArmourLevel
MAreal AIFelonySystemFelonyManagerClass::GetChaseCarArmourLevel(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	return m_PatrolDataArray[inPatrolCarType].m_rChaseCarArmourLevel;
}

// 0x394c50 AIFelonySystemFelonyManagerClass::SetChaseCarArmourLevel
void AIFelonySystemFelonyManagerClass::SetChaseCarArmourLevel(MAreal inChaseCarArmourLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	m_PatrolDataArray[inPatrolCarType].m_rChaseCarArmourLevel = inChaseCarArmourLevel;
}

// 0x394c68 AIFelonySystemFelonyManagerClass::AddChaseCarVehicleType
void AIFelonySystemFelonyManagerClass::AddChaseCarVehicleType(tVehicleModelUID inVehicleType, bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	m_PatrolDataArray[inPatrolCarType].AddChaseCarVehicleType(inVehicleType, inIsSecondaryVehicleType);
}

// 0x394c90 AIFelonySystemFelonyManagerClass::RemoveChaseCarVehicleType
void AIFelonySystemFelonyManagerClass::RemoveChaseCarVehicleType(tVehicleModelUID inVehicleType, bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	if (inIsSecondaryVehicleType) {
		m_PatrolDataArray[inPatrolCarType].m_CarSecondaryVehicleTypeList.remove(inVehicleType);
	} else {
		m_PatrolDataArray[inPatrolCarType].m_CarVehicleTypeList.remove(inVehicleType);
	}
}

// 0x394ce0 AIFelonySystemFelonyManagerClass::RemoveAllChaseCarVehicleTypes
void AIFelonySystemFelonyManagerClass::RemoveAllChaseCarVehicleTypes(bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	m_PatrolDataArray[inPatrolCarType].RemoveAllChaseCarVehicleTypes(inIsSecondaryVehicleType);
}

// 0x394d08 AIFelonySystemFelonyManagerClass::AddChaseCarCharacterType
void AIFelonySystemFelonyManagerClass::AddChaseCarCharacterType(ECharacterType inCharacterType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	m_PatrolDataArray[inPatrolCarType].AddChaseCarCharacterType(inCharacterType);
}

// 0x394d30 AIFelonySystemFelonyManagerClass::RemoveChaseCarCharacterType
void AIFelonySystemFelonyManagerClass::RemoveChaseCarCharacterType(ECharacterType inCharacterType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	m_PatrolDataArray[inPatrolCarType].m_CharacterTypeList.remove(inCharacterType);
}

// 0x394d60 AIFelonySystemFelonyManagerClass::RemoveAllChaseCarCharacterTypes
void AIFelonySystemFelonyManagerClass::RemoveAllChaseCarCharacterTypes(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	ClearList(m_PatrolDataArray[inPatrolCarType].m_CharacterTypeList);
}

// 0x394de0 AIFelonySystemFelonyManagerClass::AddChaseCarVehicleTint
void AIFelonySystemFelonyManagerClass::AddChaseCarVehicleTint(int32 inTint, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	m_PatrolDataArray[inPatrolCarType].AddChaseCarVehicleTint(inTint);
}

// 0x394e08 AIFelonySystemFelonyManagerClass::RemoveChaseCarVehicleTint
void AIFelonySystemFelonyManagerClass::RemoveChaseCarVehicleTint(int32 inTint, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	m_PatrolDataArray[inPatrolCarType].m_VehicleTintList.remove(inTint);
}

// 0x394e38 AIFelonySystemFelonyManagerClass::RemoveAllChaseCarVehicleTints
void AIFelonySystemFelonyManagerClass::RemoveAllChaseCarVehicleTints(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	ClearList(m_PatrolDataArray[inPatrolCarType].m_VehicleTintList);
}

// 0x394eb8 AIFelonySystemFelonyManagerClass::AddChaseCarWeaponType
void AIFelonySystemFelonyManagerClass::AddChaseCarWeaponType(EWeapons inWeapon, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	m_PatrolDataArray[inPatrolCarType].AddChaseCarWeaponType(inWeapon);
}

// 0x394ee0 AIFelonySystemFelonyManagerClass::RemoveChaseCarWeaponType
void AIFelonySystemFelonyManagerClass::RemoveChaseCarWeaponType(EWeapons inWeapon, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	m_PatrolDataArray[inPatrolCarType].m_WeaponTypeList.remove(inWeapon);
}

// 0x394f10 AIFelonySystemFelonyManagerClass::RemoveAllChaseCarWeaponTypes
void AIFelonySystemFelonyManagerClass::RemoveAllChaseCarWeaponTypes(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	ClearList(m_PatrolDataArray[inPatrolCarType].m_WeaponTypeList);
}

// 0x394f90 AIFelonySystemFelonyManagerClass::EnableCops
void AIFelonySystemFelonyManagerClass::EnableCops(bool cops) {
	m_bNoCops = !cops;
}
