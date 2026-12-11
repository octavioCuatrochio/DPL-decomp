// STATUS: PORTED untested: 0x139dd0 0x13a9c0 0x13bf08 0x13c0d0 0x13c610(PS2 null crash every trial; reviewed vs asm) fails(tester): 0x13a0e0 0x13a218 0x13a390 0x13a850 0x13a8d0 0x13abf0 (&AI::Cop::manager PS2 0x459f60 mapped to port 0x459a50) 0x13a428 0x13a4e0 0x13a548 0x13a6d8 0x13a850 0x13aad0 (hamster::CreateObject result is an untyped <bytes> object: PS2 vs PC layout)
// bucket: manual   PS2 file: Projects/Driver4/Ai/FelonySystem/AIFelonySystemPatrolData/AIFelonySystemPatrolData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/FelonySystem/AIFelonySystemPatrolData/AIFelonySystemPatrolData.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// ---- PC glue: inlined template code of the PS2 build -------------------------------------------

// Inlined HamsterRandomClass::asInt32 (lagged Fibonacci, 17 words).
static uint32 patrolRandom(HamsterRandomClass &random) {
	int index = random.m_index != 0 ? random.m_index - 1 : 16;
	random.m_index = index;
	int other = (index + 5) % 17;
	random.m_state[index] = (int)((uint32)random.m_state[index] + (uint32)random.m_state[other]);
	return (uint32)random.m_state[random.m_index];
}

// Inlined "pick a random element" of a fuz::fixed_list<T,5>: 0 if empty, the only element if one,
// else the (random % size)-th element.
template <class Node, class List>
static auto patrolRandomListElement(HamsterRandomClass &random, List &list) -> decltype(Node::value) {
	uint32 size = (uint32)list.m_allocator.m_size;
	if (size == 0) return (decltype(Node::value))0;
	if (size == 1) return static_cast<Node *>(list.m_end.next)->value;
	uint32 steps = patrolRandom(random) % size;
	fixed_list_node_pointers *node = list.m_end.next;
	for (uint32 n = steps - 1; n != 0xffffffffu; n--) node = node->next;
	return static_cast<Node *>(node)->value;
}

// Inlined fuz::fixed_list<T,N>::push_back (node from the free list or the next array slot).
template <class Node, class List, class Value>
static void patrolListPushBack(List &list, Value value) {
	fixed_list_node_pointers *node = list.m_allocator.m_next_free;
	if ((uint32)list.m_allocator.m_num_freed == 0) {
		static_cast<Node *>(node)->value = value;
		list.m_allocator.m_next_free = static_cast<Node *>(node) + 1;
	} else {
		fixed_list_node_pointers *nextFree = list.m_allocator.m_next_free->prev;
		static_cast<Node *>(node)->value = value;
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed - 1;
	}
	list.m_allocator.m_size = (uint32)list.m_allocator.m_size + 1;
	node->prev = list.m_end.prev;
	node->next = &list.m_end;
	list.m_end.prev->next = node;
	list.m_end.prev = node;
}

// Inlined GetPatrolVehicle(index) loop.
static AIFelonySystemPatrolVehicleClass *patrolVehicleAt(AIFelonySystemPatrolDataClass *self, uint32 index) {
	fixed_list_node_pointers *end = &self->m_PatrolVehicleList.m_end;
	for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
		if (index == 0)
			return static_cast<fixed_node_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__fuz__fixed_list_node_pointers_ *>(node)->value.m_pPointer;
		index--;
	}
	return nullptr;
}

// Inlined GetChaseHelicopter(0).
static AIHelicopterClass *patrolFirstHelicopter(AIFelonySystemPatrolDataClass *self) {
	fixed_list_node_pointers *node = self->m_ChaseHelicopterList.m_end.next;
	if (node == &self->m_ChaseHelicopterList.m_end) return nullptr;
	return static_cast<fixed_node_hamster__CAutoPtr_AIHelicopterClass_int__fuz__fixed_list_node_pointers_ *>(node)->value.m_pPointer;
}

static inline void patrolV4Get(const MAv4 &v, float out[4]) { memcpy(out, &v.m_Vector, 16); }
static inline MAv4 patrolV4Make(float x, float y, float z, float w) {
	MAv4 r;
	float f[4] = {x, y, z, w};
	memcpy(&r.m_Vector, f, 16);
	return r;
}

static inline ICopCarAIManager *patrolCopCarAIManager() {
	return (ICopCarAIManager *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager];
}

static inline MovingObjectManagerClass *patrolMovingObjectManager() {
	return (MovingObjectManagerClass *)_7hamster_g_aSingletons[ESingletonType_movingObjectManager];
}

// Inlined CAutoPtr<IVehicle> -> MAv4 position of a moving object (IGetPosition::GetPosition()).
static inline MAv4 patrolVehiclePos(IVehicle *vehicle) {
	return static_cast<IMovingObject *>(vehicle)->GetPosition();
}

// 0x1391c8 AIFelonySystemPatrolDataClass::AIFelonySystemPatrolDataClass
AIFelonySystemPatrolDataClass::AIFelonySystemPatrolDataClass() {
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  fixed_list_node_pointers *pfVar5;
  fixed_list_node_pointers *pfVar6;
  fixed_list_node_pointers *pfVar7;
  fixed_list_node_pointers *pfVar8;
  fixed_list_node_pointers *pfVar9;
  
  pfVar3 = &(this->m_PatrolCharacterList).m_end;
  pfVar4 = &(this->m_PatrolVehicleList).m_end;
  pfVar5 = &(this->m_ChaseVirtualVehicleList).m_end;
  pfVar6 = &(this->m_ChaseHelicopterList).m_end;
  pfVar7 = &(this->m_CharacterTypeList).m_end;
  pfVar8 = &(this->m_CarVehicleTypeList).m_end;

  (this->m_PatrolCharacterList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_PatrolCharacterList;
  (this->m_PatrolCharacterList).m_end.prev = pfVar3;
  pfVar9 = &(this->m_CarSecondaryVehicleTypeList).m_end;
  (this->m_PatrolVehicleList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_PatrolVehicleList;
  pfVar2 = &(this->m_VehicleTintList).m_end;
  (this->m_PatrolVehicleList).m_end.prev = pfVar4;
  pfVar1 = &(this->m_WeaponTypeList).m_end;
  (this->m_ChaseVirtualVehicleList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_ChaseVirtualVehicleList;
  (this->m_ChaseVirtualVehicleList).m_end.prev = pfVar5;
  (this->m_ChaseHelicopterList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_ChaseHelicopterList;
  (this->m_ChaseHelicopterList).m_end.prev = pfVar6;
  (this->m_CharacterTypeList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_CharacterTypeList;
  (this->m_CharacterTypeList).m_end.prev = pfVar7;
  (this->m_CarVehicleTypeList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_CarVehicleTypeList;
  (this->m_CarVehicleTypeList).m_end.prev = pfVar8;
  (this->m_PatrolCharacterList).m_end.next = pfVar3;
  (this->m_PatrolVehicleList).m_end.next = pfVar4;
  (this->m_ChaseVirtualVehicleList).m_end.next = pfVar5;
  (this->m_ChaseHelicopterList).m_end.next = pfVar6;
  (this->m_CharacterTypeList).m_end.next = pfVar7;
  (this->m_CarVehicleTypeList).m_end.next = pfVar8;
  (this->m_PatrolCharacterList).m_allocator.m_num_freed = 0;
  (this->m_PatrolCharacterList).m_allocator.m_size = 0;
  (this->m_PatrolVehicleList).m_allocator.m_num_freed = 0;
  (this->m_PatrolVehicleList).m_allocator.m_size = 0;
  (this->m_ChaseVirtualVehicleList).m_allocator.m_num_freed = 0;
  (this->m_ChaseVirtualVehicleList).m_allocator.m_size = 0;
  (this->m_ChaseHelicopterList).m_allocator.m_num_freed = 0;
  (this->m_ChaseHelicopterList).m_allocator.m_size = 0;
  (this->m_CharacterTypeList).m_allocator.m_num_freed = 0;
  (this->m_CharacterTypeList).m_allocator.m_size = 0;
  (this->m_CarVehicleTypeList).m_allocator.m_num_freed = 0;
  (this->m_CarVehicleTypeList).m_allocator.m_size = 0;
  (this->m_CarSecondaryVehicleTypeList).m_allocator.m_num_freed = 0;
  (this->m_CarSecondaryVehicleTypeList).m_allocator.m_size = 0;
  (this->m_CarSecondaryVehicleTypeList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_CarSecondaryVehicleTypeList;
  (this->m_VehicleTintList).m_allocator.m_num_freed = 0;
  (this->m_VehicleTintList).m_allocator.m_size = 0;
  (this->m_WeaponTypeList).m_allocator.m_num_freed = 0;
  (this->m_WeaponTypeList).m_allocator.m_size = 0;
  (this->m_CarSecondaryVehicleTypeList).m_end.prev = pfVar9;
  (this->m_VehicleTintList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_VehicleTintList;
  (this->m_VehicleTintList).m_end.prev = pfVar2;
  (this->m_WeaponTypeList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_WeaponTypeList;
  (this->m_WeaponTypeList).m_end.prev = pfVar1;
  (this->m_CarSecondaryVehicleTypeList).m_end.next = pfVar9;
  (this->m_VehicleTintList).m_end.next = pfVar2;
  (this->m_WeaponTypeList).m_end.next = pfVar1;
  ((HamsterRandomClass *)(&this->m_HamsterRandom))->seed(0x1e22b);
}

// 0x139328 AIFelonySystemPatrolDataClass::GetRandomChaseCarCharacterType
ECharacterType AIFelonySystemPatrolDataClass::GetRandomChaseCarCharacterType(bool inIsSecondaryVehicleType) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 random;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_d4__assets__character__type_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	if (this->m_ePatrolCarType == E_PATROLCARTYPE_COP) {
		CCharacterManager *characterManager = (CCharacterManager *)_7hamster_g_aSingletons[ESingletonType_CharacterManager];
		uint32 random = patrolRandom(this->m_HamsterRandom);
		uint32 includeCategories = inIsSecondaryVehicleType ? 0x4004u : 4u;
		uint32 excludeCategories = inIsSecondaryVehicleType ? 0u : 0x4000u;
		return characterManager->GetCharacterTypeFromCategory(random, includeCategories, excludeCategories, false, false);
	}
	return patrolRandomListElement<fixed_node_d4__assets__character__type_fuz__fixed_list_node_pointers_>(this->m_HamsterRandom, this->m_CharacterTypeList);
}

// 0x139498 AIFelonySystemPatrolDataClass::GetRandomChaseCarVehicleTint
int32 AIFelonySystemPatrolDataClass::GetRandomChaseCarVehicleTint() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 random;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_int_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	return patrolRandomListElement<fixed_node_int_fuz__fixed_list_node_pointers_>(this->m_HamsterRandom, this->m_VehicleTintList);
}

// 0x139560 AIFelonySystemPatrolDataClass::GetRandomChaseCarVehicleType
tVehicleModelUID AIFelonySystemPatrolDataClass::GetRandomChaseCarVehicleType(bool inUseSecondaryVehicleType) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 random;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_tVehicleModelUID_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	if (inUseSecondaryVehicleType)
		return patrolRandomListElement<fixed_node_tVehicleModelUID_fuz__fixed_list_node_pointers_>(this->m_HamsterRandom, this->m_CarSecondaryVehicleTypeList);
	return patrolRandomListElement<fixed_node_tVehicleModelUID_fuz__fixed_list_node_pointers_>(this->m_HamsterRandom, this->m_CarVehicleTypeList);
}

// 0x1396f0 AIFelonySystemPatrolDataClass::GetRandomChaseCarWeaponType
EWeapons AIFelonySystemPatrolDataClass::GetRandomChaseCarWeaponType() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 random;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_EWeapons_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	return patrolRandomListElement<fixed_node_EWeapons_fuz__fixed_list_node_pointers_>(this->m_HamsterRandom, this->m_WeaponTypeList);
}

// 0x1397c0 AIFelonySystemPatrolDataClass::DeleteChaseHelicopter
bool AIFelonySystemPatrolDataClass::DeleteChaseHelicopter(uint32 inChaseHelicopterIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 inChaseHelicopterIndex;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIHelicopterClass_int__1_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar3 = &(this->m_ChaseHelicopterList).m_end;
  pfVar1 = (this->m_ChaseHelicopterList).m_end.next;
  if (pfVar1 == pfVar3) {
    pfVar1 = (fixed_list_node_pointers *)0x0;
  }
  else {
    do {
      if (inChaseHelicopterIndex == 0) {
        pfVar1 = pfVar1[1].prev;
        goto LAB_001397f4;
      }
      pfVar1 = pfVar1->next;
      inChaseHelicopterIndex = inChaseHelicopterIndex - 1;
    } while (pfVar1 != pfVar3);
    pfVar1 = (fixed_list_node_pointers *)0x0;
  }
LAB_001397f4:
  if (pfVar1 != (fixed_list_node_pointers *)0x0) {
    pfVar3 = (this->m_PatrolVehicleList).m_end.next;
    pfVar4 = &(this->m_PatrolVehicleList).m_end;
    if (pfVar3 == pfVar4) {
      return false;
    }
    pfVar2 = pfVar3[1].prev;
    while( true ) {
      if (pfVar2->next == (fixed_list_node_pointers *)0x0) {
        pfVar3 = pfVar3->next;
      }
      else {
        pfVar2 = pfVar2->next->prev;
        if (pfVar2 == (fixed_list_node_pointers *)0x0) {
          pfVar3 = pfVar3->next;
        }
        else {
          if (pfVar1 == pfVar2[1].prev) {
            this->CompleteDeletePatrolVehicle(*((CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ *)(pfVar3 + 1)));
            return true;
          }
          pfVar3 = pfVar3->next;
        }
      }
      if (pfVar3 == pfVar4) break;
      pfVar2 = pfVar3[1].prev;
    }
  }
  return false;
}

// 0x139860 AIFelonySystemPatrolDataClass::GetPatrolVehicle
struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ AIFelonySystemPatrolDataClass::GetPatrolVehicle(struct CAutoPtr_IVehicle_int_ inVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  fixed_list_node_pointers *pfVar1;
  AIFelonySystemPatrolVehicleClass *pAVar2;
  fixed_list_node_pointers *pfVar3;
  
  pfVar1 = (this->m_PatrolVehicleList).m_end.next;
  pfVar3 = &(this->m_PatrolVehicleList).m_end;
  if (pfVar1 != pfVar3) {
    pAVar2 = (AIFelonySystemPatrolVehicleClass *)pfVar1[1].prev;
    while( true ) {
      if ((pAVar2->m_piVehicle).m_pPointer == inVehicle.m_pPointer) {
        return CAutoPtr_AIFelonySystemPatrolVehicleClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolVehicleClass_int_::m_pPointer))(pAVar2)};
      }
      pfVar1 = pfVar1->next;
      if (pfVar1 == pfVar3) break;
      pAVar2 = (AIFelonySystemPatrolVehicleClass *)pfVar1[1].prev;
    }
  }
  return CAutoPtr_AIFelonySystemPatrolVehicleClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolVehicleClass_int_::m_pPointer))((AIFelonySystemPatrolVehicleClass *)0x0)};
}

// 0x1398a0 AIFelonySystemPatrolDataClass::GetFullFatPatrolVehicle
struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ AIFelonySystemPatrolDataClass::GetFullFatPatrolVehicle(uint32 inPatrolVehicleIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  bool bVar1;
  fixed_list_node_pointers *pfVar2;
  AIFelonySystemPatrolVehicleClass *pAVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar2 = (this->m_PatrolVehicleList).m_end.next;
  pfVar4 = &(this->m_PatrolVehicleList).m_end;
  if (pfVar2 != pfVar4) {
    pAVar3 = (AIFelonySystemPatrolVehicleClass *)pfVar2[1].prev;
    while( true ) {
      if ((pAVar3->m_piVehicle).m_pPointer == (IVehicle *)0x0) {
        pfVar2 = pfVar2->next;
      }
      else {
        bVar1 = inPatrolVehicleIndex == 0;
        inPatrolVehicleIndex = inPatrolVehicleIndex - 1;
        if (bVar1) {
          return CAutoPtr_AIFelonySystemPatrolVehicleClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolVehicleClass_int_::m_pPointer))(pAVar3)};
        }
        pfVar2 = pfVar2->next;
      }
      if (pfVar2 == pfVar4) break;
      pAVar3 = (AIFelonySystemPatrolVehicleClass *)pfVar2[1].prev;
    }
  }
  return CAutoPtr_AIFelonySystemPatrolVehicleClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolVehicleClass_int_::m_pPointer))((AIFelonySystemPatrolVehicleClass *)0x0)};
}

// 0x1398e8 AIFelonySystemPatrolDataClass::GetPatrolCharacter
struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ AIFelonySystemPatrolDataClass::GetPatrolCharacter(uint32 inPatrolCharacterIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolCharacterClass_int__10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  fixed_list_node_pointers *pfVar1;
  
  if (inPatrolCharacterIndex < (this->m_PatrolCharacterList).m_allocator.m_size) {
    for (pfVar1 = (this->m_PatrolCharacterList).m_end.next; pfVar1 != &(this->m_PatrolCharacterList).m_end; pfVar1 = pfVar1->next) {
      if (inPatrolCharacterIndex == 0) {
        return CAutoPtr_AIFelonySystemPatrolCharacterClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolCharacterClass_int_::m_pPointer))((AIFelonySystemPatrolCharacterClass *)pfVar1[1].prev)};
      }
      inPatrolCharacterIndex = inPatrolCharacterIndex - 1;
    }
  }
  return CAutoPtr_AIFelonySystemPatrolCharacterClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolCharacterClass_int_::m_pPointer))((AIFelonySystemPatrolCharacterClass *)0x0)}
  ;
}

// 0x139928 AIFelonySystemPatrolDataClass::GetPatrolCharacter
struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ AIFelonySystemPatrolDataClass::GetPatrolCharacter(struct CAutoPtr_CCharacter_int_ inCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolCharacterClass_int__10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  fixed_list_node_pointers *pfVar1;
  AIFelonySystemPatrolCharacterClass *pAVar2;
  fixed_list_node_pointers *pfVar3;
  
  pfVar3 = &(this->m_PatrolCharacterList).m_end;
  pfVar1 = (this->m_PatrolCharacterList).m_end.next;
  if (pfVar1 != pfVar3) {
    pAVar2 = (AIFelonySystemPatrolCharacterClass *)pfVar1[1].prev;
    while( true ) {
      if ((((pAVar2->m_theChasePurser).m_pPointer)->m_piPursuerCharacter).m_pPointer == inCharacter.m_pPointer) {
        return CAutoPtr_AIFelonySystemPatrolCharacterClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolCharacterClass_int_::m_pPointer))(pAVar2)};
      }
      pfVar1 = pfVar1->next;
      if (pfVar1 == pfVar3) break;
      pAVar2 = (AIFelonySystemPatrolCharacterClass *)pfVar1[1].prev;
    }
  }
  return CAutoPtr_AIFelonySystemPatrolCharacterClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolCharacterClass_int_::m_pPointer))((AIFelonySystemPatrolCharacterClass *)0x0)}
  ;
}

// 0x139968 AIFelonySystemPatrolDataClass::GetNumPatrolCharactersInVolume
uint32 AIFelonySystemPatrolDataClass::GetNumPatrolCharactersInVolume(MAv4ref inPosition, MAreal inRadius, struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ *outPatrolCharacterList, uint8 patrolCharacterListSize) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ *currentPatrolCharacterAutoPtrPointer;
	// uint8 numCharactersInVolume;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolCharacterClass_int__10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// MAreal result;
  float inPosition_x;
  float inPosition_y;
  float inPosition_z;
  float inPosition_w;
  fixed_list_node_pointers *pfVar5;
  MAv4 pursuerPosition;
  fixed_list_node_pointers *pfVar7;
  CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ *currentPatrolCharacterAutoPtrPointer;
  uint32 uVar9;
  fixed_list_node_pointers *pfVar10;
  
  uVar9 = 0;
  pfVar10 = &(this->m_PatrolCharacterList).m_end;
  pfVar7 = (this->m_PatrolCharacterList).m_end.next;
  if (pfVar7 != pfVar10) {
    pfVar5 = pfVar7[1].prev;
    currentPatrolCharacterAutoPtrPointer = outPatrolCharacterList;
    while( true ) {
      pursuerPosition = (((AIChasePursuerClass *)pfVar5->prev))->AIChasePursuerClass::GetPursuerPosition();
      inPosition_x = AP_F4(pursuerPosition.m_Vector)[0] - AP_F4(inPosition.m_Vector)[0];
      inPosition_y = AP_F4(pursuerPosition.m_Vector)[1] - AP_F4(inPosition.m_Vector)[1];
      inPosition_z = AP_F4(pursuerPosition.m_Vector)[2] - AP_F4(inPosition.m_Vector)[2];
      inPosition_w = AP_F4(pursuerPosition.m_Vector)[3] - AP_F4(inPosition.m_Vector)[3];
      if (inPosition_x * inPosition_x + inPosition_y * inPosition_y + inPosition_z * inPosition_z + inPosition_w * inPosition_w < inRadius * inRadius) {
        if ((outPatrolCharacterList != nullptr) && (uVar9 < patrolCharacterListSize)) {
          outPatrolCharacterList = outPatrolCharacterList + 1;
          currentPatrolCharacterAutoPtrPointer->m_pPointer = (AIFelonySystemPatrolCharacterClass *)pfVar7[1].prev;
          currentPatrolCharacterAutoPtrPointer = currentPatrolCharacterAutoPtrPointer + 1;
        }
        uVar9 = uVar9 + 1 & 0xff;
        pfVar7 = pfVar7->next;
      }
      else {
        pfVar7 = pfVar7->next;
      }
      if (pfVar7 == pfVar10) break;
      pfVar5 = pfVar7[1].prev;
    }
  }
  return uVar9;
}

// 0x139a60 AIFelonySystemPatrolDataClass::GetNumPatrolVehiclesInVolume
uint32 AIFelonySystemPatrolDataClass::GetNumPatrolVehiclesInVolume(MAv4ref inPosition, MAreal inRadius, struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ *outPatrolVehicleList, uint8 patrolVehicleListSize) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ *currentPatrolVehicleAutoPtrPointer;
	// uint8 numVehiclesInVolume;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct MAv4 patrolVehiclePosition;
	// MAreal result;
	uint32 numVehiclesInVolume = 0;
	CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ *outCursor = outPatrolVehicleList;
	CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ *writePtr = outPatrolVehicleList;
	uint32 listSize = patrolVehicleListSize;
	float centre[4];
	patrolV4Get(inPosition, centre);
	fixed_list_node_pointers *end = &this->m_PatrolVehicleList.m_end;
	for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
		AIFelonySystemPatrolVehicleClass *patrolVehicle =
			static_cast<fixed_node_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__fuz__fixed_list_node_pointers_ *>(node)->value.m_pPointer;
		MAv4 patrolVehiclePosition;
		if (patrolVehicle->m_piVehicle.m_pPointer != nullptr)
			patrolVehiclePosition = patrolVehiclePos(patrolVehicle->m_piVehicle.m_pPointer);
		else
			patrolVehiclePosition = patrolVehicle->m_piVehicleDriver.m_pPointer->m_theChasePurser.m_pPointer->GetPursuerPosition();
		float p[4];
		patrolV4Get(patrolVehiclePosition, p);
		float radiusSquared = inRadius * inRadius;
		float dx = p[0] - centre[0], dy = p[1] - centre[1], dz = p[2] - centre[2], dw = p[3] - centre[3];
		float distanceSquared = ((dx * dx + dy * dy) + dz * dz) + dw * dw;
		if (distanceSquared < radiusSquared) {
			if (outCursor != nullptr && numVehiclesInVolume < listSize) {
				outCursor++;
				writePtr->m_pPointer = patrolVehicle;
				writePtr++;
			}
			numVehiclesInVolume = (numVehiclesInVolume + 1) & 0xff;
		}
	}
	return numVehiclesInVolume;
}

// 0x139b80 AIFelonySystemPatrolDataClass::CreateChaseVehicle
struct CAutoPtr_IVehicle_int_ AIFelonySystemPatrolDataClass::CreateChaseVehicle(MAv4ref inPosition, MAreal inHeading, MAv4ref inVelocity, bool inSnapToTerrain, bool inUseSecondaryVehicleType) {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID vehicleType;
	// struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr;
	// struct CAutoPtr_ICreateVehicle_int_ piVehicleManager;
	// struct CAutoPtr_IVehicle_int_ piChaseVehicle;
	// struct ICreateVehicle *result;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv3 mav3Velocity;
	// struct IMovingObject &movingObject;
	// struct IMovingObject *pToCopy;
	// struct IMovingObject *from;
	// struct IMovingObject *p;
	tVehicleModelUID vehicleType = this->GetRandomChaseCarVehicleType(inUseSecondaryVehicleType);
	IVehicleSpecificationManager *specificationManager =
		(IVehicleSpecificationManager *)_7hamster_g_aSingletons[ESingletonType_VehicleSpecificationManager];
	CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr = specificationManager->GetVehicleSpecification(vehicleType);
	CAutoPtr_IVehicle_int_ result;
	result.m_pPointer = nullptr;
	if (vehicleSpecificationAutoPtr.m_pPointer == nullptr) return result;
	ICreateVehicle *piVehicleManager =
		static_cast<ICreateVehicle *>((IVehicleManager *)_7hamster_g_aSingletons[ESingletonType_VehicleManager]);
	float zero = 0.0f;
	MAreal restHeight = ((CVehicleSpecification *)vehicleSpecificationAutoPtr.m_pPointer)->GetRestHeight(true);
	float pos[4];
	patrolV4Get(inPosition, pos);
	MAv4 position = patrolV4Make(pos[0] + zero, pos[1] + restHeight, pos[2] + zero, pos[3] + 1.0f);
	CAutoPtr_IVehicle_int_ piChaseVehicle =
		piVehicleManager->CreateVehicle(vehicleType, position, inHeading, inSnapToTerrain, inSnapToTerrain, true);
	if (piChaseVehicle.m_pPointer == nullptr) return result;
	IVehicle *vehicle = piChaseVehicle.m_pPointer;
	this->m_ui8NumFullVehicles = (uint8)(this->m_ui8NumFullVehicles + 1);
	IHandlingInternal *handling = static_cast<IHandlingInternal *>(vehicle->GetHandling().m_pPointer);
	PHobject *physicsObject = handling->GetPhysicsObject();
	float vel[4];
	patrolV4Get(inVelocity, vel);
	MAv3 mav3Velocity;
	{
		float v3[4] = {0.0f + vel[0], 0.0f + vel[1], 0.0f + vel[2], 0.0f}; // vadd.xyz vf0 + v; vsub.w = 0
		memcpy(&mav3Velocity.m_Vector, v3, 16);
	}
	phObjectVelocitySet(physicsObject, &mav3Velocity);
	IVehicleInstanceSettings *settings = static_cast<IVehicleInstanceSettings *>(vehicle);
	if (this->m_ePatrolCarType != E_PATROLCARTYPE_COP)
		settings->SetTint((uint32)this->GetRandomChaseCarVehicleTint());
	if (inUseSecondaryVehicleType) {
		IHandlingInternal *handling2 = static_cast<IHandlingInternal *>(vehicle->GetHandling().m_pPointer);
		static_cast<IAIHandlingOverride *>(handling2)->UseAIOverrideHandling((eCheatSettings)1);
	}
	settings->SetIValue(eDamageMultiplier, this->m_rChaseCarArmourLevel);
	settings->SetIValue(eWheelDamageMultiplier, zero);
	MovingObjectManagerElementClass element;
	element.m_type = MovingObjectManagerTypeVehicle;
	element.m_ptr.m_pPointer = static_cast<IMovingObject *>(vehicle);
	patrolMovingObjectManager()->addMovingObject(element);
	return piChaseVehicle;
}

// 0x139dd0 AIFelonySystemPatrolDataClass::DeleteChaseVehicle
void AIFelonySystemPatrolDataClass::DeleteChaseVehicle(struct CAutoPtr_IVehicle_int_ &piChaseVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ICreateVehicle_int_ piCreateVehicle;
	// struct CAutoPtr_IVehicle_int_ &rcpToCopy;
	// struct CAutoPtr_IVehicle_int_ &from;
	// struct CAutoPtr_IVehicle_int_ &rPointer;
	// struct IMovingObject &movingObject;
	// struct IMovingObject *pToCopy;
	// struct IMovingObject *from;
	// struct IMovingObject *p;
	// struct ICreateVehicle *result;
	// struct CAutoPtr_IVehicle_int_ &piToDelete2;
	// struct CAutoPtr_const_IVehicle_int_ piToDelete1;
	// struct IVehicle *p;
	// struct IVehicle *from;
	CAutoPtr_const_IVehicle_int_ aboutToBeDeleted;
	aboutToBeDeleted.m_pPointer = piChaseVehicle.m_pPointer;
	_Q22AI3Cop_manager.vehicleAboutToBeDeleted(aboutToBeDeleted);
	AIManagerAICivilianCarManagerRemoveVehicle(piChaseVehicle);
	MovingObjectManagerElementClass element;
	element.m_type = MovingObjectManagerTypeVehicle;
	element.m_ptr.m_pPointer = static_cast<IMovingObject *>(piChaseVehicle.m_pPointer);
	patrolMovingObjectManager()->removeMovingObject(element);
	CAutoPtr_const_IVehicle_int_ pingOut;
	pingOut.m_pPointer = piChaseVehicle.m_pPointer;
	((IFelonyManager *)_7hamster_g_aSingletons[ESingletonType_FelonyManager])->Notify_VehiclePingOut(pingOut);
	ICreateVehicle *piCreateVehicle =
		static_cast<ICreateVehicle *>((IVehicleManager *)_7hamster_g_aSingletons[ESingletonType_VehicleManager]);
	CAutoPtr_const_IVehicle_int_ piToDelete1;
	piToDelete1.m_pPointer = piChaseVehicle.m_pPointer;
	piChaseVehicle.m_pPointer = nullptr;
	static_cast<IDelete_const_IVehicle_ *>(piCreateVehicle)->DeleteObject(piToDelete1);
	this->m_ui8NumFullVehicles = (uint8)(this->m_ui8NumFullVehicles - 1);
	piChaseVehicle.m_pPointer = nullptr;
}

// 0x139ea8 AIFelonySystemPatrolDataClass::CreateChaseVirtualVehicle
struct CAutoPtr_IVirtualVehicle_int_ AIFelonySystemPatrolDataClass::CreateChaseVirtualVehicle(struct MAv4 &inVirtualVehiclePosition, struct MAv4 &inVirtualVehicleVelocity, MAreal inVirtualVehicleHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// struct fixed_node_hamster__CAutoPtr_IVirtualVehicle_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_IVirtualVehicle_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
	if ((uint32)this->m_ChaseVirtualVehicleList.m_allocator.m_size >= 10) {
		CAutoPtr_IVirtualVehicle_int_ none;
		none.m_pPointer = nullptr;
		return none;
	}
	IVirtualVehicle *virtualVehicle = (IVirtualVehicle *)hamster__CreateObject(EFactoryType_FelonyVirtualVehicle);
	hamster__GetFactoryName(EFactoryType_FelonyVirtualVehicle); // inlined hamster::CreateObject<> template
	virtualVehicle->SetPosition(inVirtualVehiclePosition);
	virtualVehicle->SetVelocity(inVirtualVehicleVelocity);
	virtualVehicle->SetHeading(inVirtualVehicleHeading);
	CAutoPtr_IVirtualVehicle_int_ result;
	result.m_pPointer = virtualVehicle;
	patrolListPushBack<fixed_node_hamster__CAutoPtr_IVirtualVehicle_int__fuz__fixed_list_node_pointers_>(this->m_ChaseVirtualVehicleList, result);
	return result;
}

// 0x139fd8 AIFelonySystemPatrolDataClass::CreateChaseHelicopter
struct CAutoPtr_AIHelicopterClass_int_ AIFelonySystemPatrolDataClass::CreateChaseHelicopter(struct MAv4 &inHelicopterPosition, struct MAv4 &inHelicopterVelocity, MAreal inHelicopterHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// struct fixed_node_hamster__CAutoPtr_AIHelicopterClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_AIHelicopterClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
	auto *inHelicopterPosition__p = &inHelicopterPosition;
	auto *inHelicopterVelocity__p = &inHelicopterVelocity;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  AIHelicopterClass *this_00;
  
  if ((this->m_ChaseHelicopterList).m_allocator.m_size == 0) {
    this_00 = (AIHelicopterClass *)(hamster__CreateObject(EFactoryType_Helicopter));
    hamster__GetFactoryName(EFactoryType_Helicopter);
    ((AIHelicopterClass *)(this_00))->AIHelicopterClass::AIHelicopterInitialise(AP_VEC<MAv4ref>(*&inHelicopterPosition__p->m_Vector), AP_VEC<MAv4ref>(*&inHelicopterVelocity__p->m_Vector), inHelicopterHeading, false, false, false, true)
    ;
    pfVar1 = (this->m_ChaseHelicopterList).m_allocator.m_next_free;
    if ((this->m_ChaseHelicopterList).m_allocator.m_num_freed == 0) {
      pfVar1[1].prev = (fixed_list_node_pointers *)this_00;
      (this->m_ChaseHelicopterList).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar1[1].next;
    }
    else {
      pfVar2 = ((this->m_ChaseHelicopterList).m_allocator.m_next_free)->prev;
      pfVar1[1].prev = (fixed_list_node_pointers *)this_00;
      (this->m_ChaseHelicopterList).m_allocator.m_next_free = pfVar2;
      (this->m_ChaseHelicopterList).m_allocator.m_num_freed =
           (this->m_ChaseHelicopterList).m_allocator.m_num_freed - 1;
    }
    pfVar2 = (this->m_ChaseHelicopterList).m_end.prev;
    (this->m_ChaseHelicopterList).m_allocator.m_size =
         (this->m_ChaseHelicopterList).m_allocator.m_size + 1;
    pfVar1->prev = pfVar2;
    pfVar1->next = &(this->m_ChaseHelicopterList).m_end;
    ((this->m_ChaseHelicopterList).m_end.prev)->next = pfVar1;
    (this->m_ChaseHelicopterList).m_end.prev = pfVar1;
  }
  else {
    this_00 = (AIHelicopterClass *)0x0;
  }
  return CAutoPtr_AIHelicopterClass_int_{(decltype(CAutoPtr_AIHelicopterClass_int_::m_pPointer))(this_00)};
}

// 0x13a0e0 AIFelonySystemPatrolDataClass::CreateChaseCharacter
struct CAutoPtr_ICharacter_int_ AIFelonySystemPatrolDataClass::CreateChaseCharacter(struct MAv4 &inPosition, MAreal inHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// MAreal dummy;
	CCharacterManager *characterManager = (CCharacterManager *)_7hamster_g_aSingletons[ESingletonType_CharacterManager];
	ECharacterType eType = this->GetRandomChaseCarCharacterType(false);
	MAv4 velocity = patrolV4Make(0.0f, 0.0f, 0.0f, 0.0f);
	float cosHeading = vu0_cos(inHeading);
	float sinHeading = vu0_sin(inHeading);
	float direction[4] = {cosHeading, 0.0f, -sinHeading, 0.0f};
	float pos[4];
	patrolV4Get(inPosition, pos);
	MAv4 targetPosition = patrolV4Make(pos[0] + direction[0] * 10.0f, pos[1] + direction[1] * 10.0f,
		pos[2] + direction[2] * 10.0f, pos[3] + direction[3] * 10.0f);
	CAutoPtr_IWeapon_int_ noWeapon;
	noWeapon.m_pPointer = nullptr;
	CAutoPtr_ICharacter_int_ cCharacter = characterManager->CreateCharacter(eType, inPosition, inHeading, (EnumAnimCondition)1,
		this->m_eChaseCarCharacterRole, velocity, false, noWeapon, targetPosition, false, 1.0f);
	if (cCharacter.m_pPointer == nullptr) {
		cCharacter.m_pPointer = nullptr;
		return cCharacter;
	}
	_Q22AI3Cop_manager.characterSetNoFelon(*(CCharacter *)cCharacter.m_pPointer);
	if (this->m_ePatrolCarType != E_PATROLCARTYPE_COP)
		_Q22AI3Cop_manager.characterClearShouldArrest(*(CCharacter *)cCharacter.m_pPointer);
	return cCharacter;
}

// 0x13a218 AIFelonySystemPatrolDataClass::CreateChaseCharacter
struct CAutoPtr_ICharacter_int_ AIFelonySystemPatrolDataClass::CreateChaseCharacter(struct CAutoPtr_IVehicle_int_ piChaseVehicle, bool inIsPassenger, bool inIsSecondaryVehicleType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4;
	// EVehicleDoor eSeatingDoor;
	// eAnimState eState;
	// struct AIFelonySystemPatrolDataClass *pToCopy;
	// struct AIFelonySystemPatrolDataClass *from;
	// struct AIFelonySystemPatrolDataClass *p;
	// struct ICharacterObserver *from;
  void *this_00;
  CAutoPtr_const_IVehicleSpecification_int_ CVar1;
  ECharacterType eType;
  CAutoPtr_ICharacter_int_ cCharacter;
  eAnimState eState;
  MAv4 v4;
  
  this_00 = _7hamster_g_aSingletons[0x71];
  AP_F4(v4.m_Vector)[0] = 0.0f;
  AP_F4(v4.m_Vector)[1] = 0.0f;
  AP_F4(v4.m_Vector)[2] = 0.0f;
  AP_F4(v4.m_Vector)[3] = 0.0f;
  if (!inIsPassenger) {
    eState = eAState_Drive;
    CVar1 = ((piChaseVehicle.m_pPointer))->GetSpecification();
    ((CVehicleSpecification *)((CVehicleSpecification *)CVar1.m_pPointer))->CVehicleSpecification::GetMarkerPosition(v4, PT_COSMETIC, PST_BRAKELIGHT);
  }
  else {
    eState = eAState_Default;
    CVar1 = ((piChaseVehicle.m_pPointer))->GetSpecification();
    ((CVehicleSpecification *)((CVehicleSpecification *)CVar1.m_pPointer))->CVehicleSpecification::GetMarkerPosition(v4, PT_COSMETIC, PST_REVERSE);
  }
  eType = this->GetRandomChaseCarCharacterType(inIsSecondaryVehicleType);
  cCharacter = ((CCharacterManager *)(this_00))->CCharacterManager::CreateCharacter(eType, piChaseVehicle, v4, this->m_eChaseCarCharacterRole, (EVehicleDoor)((uint)inIsPassenger), eACond_Sitting, eState, CAutoPtr_IWeapon_int_{(decltype(CAutoPtr_IWeapon_int_::m_pPointer))(0x0)}, eWeaponAnimType_Bad, 1.0f);
  if (cCharacter.m_pPointer == (ICharacter *)0x0) {
    cCharacter.m_pPointer = (ICharacter *)0x0;
  }
  else {
    ((AI__Cop__Class *)(&_Q22AI3Cop_manager))->AI__Cop__Class::characterSetNoFelon(*((CCharacter *)cCharacter.m_pPointer));
    if (this->m_ePatrolCarType != E_PATROLCARTYPE_COP) {
      ((AI__Cop__Class *)(&_Q22AI3Cop_manager))->AI__Cop__Class::characterClearShouldArrest(*((CCharacter *)cCharacter.m_pPointer));
    }
    ((cCharacter.m_pPointer))->RegisterObserver(CAutoPtr_ICharacterObserver_int_{(decltype(CAutoPtr_ICharacterObserver_int_::m_pPointer))(this)});
  }
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(cCharacter.m_pPointer)};
}

// 0x13a390 AIFelonySystemPatrolDataClass::DeleteChaseCharacter
void AIFelonySystemPatrolDataClass::DeleteChaseCharacter(struct CAutoPtr_CCharacter_int_ &piChaseCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CCharacter_int_ &rPointer;
	// struct CAutoPtr_CCharacter_int_ &piToDelete2;
	// struct CAutoPtr_const_ICharacter_int_ piToDelete1;
	// struct CAutoPtr_CCharacter_int_ &rcpToCopy;
	// struct CAutoPtr_CCharacter_int_ &from;
	// struct CCharacter *p;
	// struct ICharacter *from;
	auto *piChaseCharacter__p = &piChaseCharacter;
  int iVar1;
  void *pvVar2;
  MovingObjectManagerElementClass aMStack_40 [2];
  CAutoPtr_const_ICharacter_int_ piToDelete1;
  
  ((AI__Cop__Class *)(&_Q22AI3Cop_manager))->AI__Cop__Class::removeCharacter(*(piChaseCharacter__p->m_pPointer));
  ((AIPedestrianManager *)(_7hamster_g_aSingletons[0x26]))->AIPedestrianManager::unregisterCharacter(*(piChaseCharacter__p));
  aMStack_40[0].m_ptr.m_pPointer = (IMovingObject *)piChaseCharacter__p->m_pPointer;
  aMStack_40[0].m_type = MovingObjectManagerTypeCharacter;
  ((MovingObjectManagerClass *)(_7hamster_g_aSingletons[0x6f]))->MovingObjectManagerClass::removeMovingObject((aMStack_40)[0]);
  pvVar2 = _7hamster_g_aSingletons[0x71];
  piToDelete1.m_pPointer = (ICharacter *)piChaseCharacter__p->m_pPointer;
  piChaseCharacter__p->m_pPointer = (CCharacter *)0x0;
  iVar1 = *(int *)pvVar2;
  ((CCharacterManager *)(pvVar2))->DeleteObject(piToDelete1);
  piChaseCharacter__p->m_pPointer = (CCharacter *)0x0;
  return;
}

// 0x13a428 AIFelonySystemPatrolDataClass::CreateChaseCharacterPursuer
struct CAutoPtr_AIChasePursuerClass_int_ AIFelonySystemPatrolDataClass::CreateChaseCharacterPursuer(struct CAutoPtr_CCharacter_int_ pCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// AIFelonySystemChaseCarTypeEnum inChaseCarType;
  PursuerTypeEnum PVar1;
  AIFelonySystemPatrolCarTypeEnum AVar2;
  AIChasePursuerClass *pAVar3;
  
  pAVar3 = (AIChasePursuerClass *)(hamster__CreateObject(EFactoryType_ChasePursuer));
  hamster__GetFactoryName(EFactoryType_ChasePursuer);
  if (pAVar3 == (AIChasePursuerClass *)0x0) {
    pAVar3 = (AIChasePursuerClass *)0x0;
  }
  else {
    PVar1 = pAVar3->ePursuerType;
    (pAVar3->m_piPursuerCharacter).m_pPointer = pCharacter.m_pPointer;
    if (PVar1 == E_PURSUERTYPE_VIRTUAL_VEHICLE) {
      ((AICopCarAIManagerClass *)(_7hamster_g_aSingletons[0x2a]))->Notify_PursuerBecomingCharacter(CAutoPtr_AIChasePursuerClass_int_{(decltype(CAutoPtr_AIChasePursuerClass_int_::m_pPointer))(pAVar3)}, pAVar3->eChaseCarType);
      (pAVar3->m_piPursuerVirtualVehicle).m_pPointer = (IVirtualVehicle *)0x0;
    }
    pAVar3->m_ui8StepsSinceDevirtualisationCountdown = 'x';
    pAVar3->ePursuerType = E_PURSUERTYPE_CHARACTER;
    AVar2 = this->m_ePatrolCarType;
    pAVar3->m_ui8PermittedRoadTypeFlags = pAVar3->m_ui8PermittedRoadTypeFlags & 0xf8 | 0x18;
    pAVar3->eChaseCarType = (AIFelonySystemChaseCarTypeEnum)(AVar2);
  }
  return CAutoPtr_AIChasePursuerClass_int_{(decltype(CAutoPtr_AIChasePursuerClass_int_::m_pPointer))(pAVar3)};
}

// 0x13a4e0 AIFelonySystemPatrolDataClass::CreateChaseHelicopterPursuer
struct CAutoPtr_AIChasePursuerClass_int_ AIFelonySystemPatrolDataClass::CreateChaseHelicopterPursuer(struct CAutoPtr_AIHelicopterClass_int_ pChaseHelicopter) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// AIFelonySystemChaseCarTypeEnum inChaseCarType;
  AIChasePursuerClass *pAVar1;
  AIChasePursuerClass *pAVar2;
  
  pAVar1 = (AIChasePursuerClass *)(hamster__CreateObject(EFactoryType_ChasePursuer));
  hamster__GetFactoryName(EFactoryType_ChasePursuer);
                    /* end of inlined section */
  pAVar2 = (AIChasePursuerClass *)0x0;
  if (pAVar1 != (AIChasePursuerClass *)0x0) {
    (pAVar1->m_piPursuerHelicopter).m_pPointer = pChaseHelicopter.m_pPointer;
    pAVar1->ePursuerType = E_PURSUERTYPE_HELICOPTER;
    pAVar1->eChaseCarType = (AIFelonySystemChaseCarTypeEnum)(this->m_ePatrolCarType);
    pAVar2 = pAVar1;
  }
  return CAutoPtr_AIChasePursuerClass_int_{(decltype(CAutoPtr_AIChasePursuerClass_int_::m_pPointer))(pAVar2)};
}

// 0x13a548 AIFelonySystemPatrolDataClass::CreatePatrolCharacter
struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ AIFelonySystemPatrolDataClass::CreatePatrolCharacter(struct CAutoPtr_AIChasePursuerClass_int_ piChasePursuer) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// struct fixed_node_hamster__CAutoPtr_AIFelonySystemPatrolCharacterClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_AIFelonySystemPatrolCharacterClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  AIFelonySystemPatrolCharacterClass *pAVar3;
  
  if ((this->m_PatrolCharacterList).m_allocator.m_size < 10) {
    pAVar3 = (AIFelonySystemPatrolCharacterClass *)(hamster__CreateObject(EFactoryType_PatrolCharacter));
    hamster__GetFactoryName(EFactoryType_PatrolCharacter);
    if (pAVar3 != (AIFelonySystemPatrolCharacterClass *)0x0) {
      (pAVar3->m_theChasePurser).m_pPointer = piChasePursuer.m_pPointer;
      pAVar3->m_eStatus = E_PCS_ON_FOOT;
      pAVar3->m_bIsStillCiv = true;
      (pAVar3->m_piPatrolVehicle).m_pPointer = (AIFelonySystemPatrolVehicleClass *)0x0;
      pAVar3->m_bIsEnteringVehicle = false;
      pAVar3->m_bIsExitingVehicle = false;
      pAVar3->m_bStealthModeOn = false;
      pfVar1 = (this->m_PatrolCharacterList).m_allocator.m_next_free;
      if ((this->m_PatrolCharacterList).m_allocator.m_num_freed == 0) {
        pfVar1[1].prev = (fixed_list_node_pointers *)pAVar3;
        (this->m_PatrolCharacterList).m_allocator.m_next_free =
             (fixed_list_node_pointers *)&pfVar1[1].next;
      }
      else {
        pfVar2 = ((this->m_PatrolCharacterList).m_allocator.m_next_free)->prev;
        pfVar1[1].prev = (fixed_list_node_pointers *)pAVar3;
        (this->m_PatrolCharacterList).m_allocator.m_next_free = pfVar2;
        (this->m_PatrolCharacterList).m_allocator.m_num_freed =
             (this->m_PatrolCharacterList).m_allocator.m_num_freed - 1;
      }
      pfVar2 = (this->m_PatrolCharacterList).m_end.prev;
      (this->m_PatrolCharacterList).m_allocator.m_size =
           (this->m_PatrolCharacterList).m_allocator.m_size + 1;
      pfVar1->prev = pfVar2;
      pfVar1->next = &(this->m_PatrolCharacterList).m_end;
      ((this->m_PatrolCharacterList).m_end.prev)->next = pfVar1;
      (this->m_PatrolCharacterList).m_end.prev = pfVar1;
      return CAutoPtr_AIFelonySystemPatrolCharacterClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolCharacterClass_int_::m_pPointer))(pAVar3)};
    }
  }
  return CAutoPtr_AIFelonySystemPatrolCharacterClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolCharacterClass_int_::m_pPointer))((AIFelonySystemPatrolCharacterClass *)0x0)}
  ;
}

// 0x13a640 AIFelonySystemPatrolDataClass::DeletePatrolCharacter
void AIFelonySystemPatrolDataClass::DeletePatrolCharacter(struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ &inPatrolCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ &lhs;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ &r;
	auto *inPatrolCharacter__p = &inPatrolCharacter;
  AIFelonySystemPatrolCharacterClass *pAVar1;
  AIFelonySystemPatrolVehicleClass *pAVar2;
  void_hamster__SHamsterDelete d;
  
  pAVar1 = inPatrolCharacter__p->m_pPointer;
  pAVar2 = (pAVar1->m_piPatrolVehicle).m_pPointer;
  if (pAVar2 != (AIFelonySystemPatrolVehicleClass *)0x0) {
    if (pAVar1 == (pAVar2->m_piVehicleDriver).m_pPointer) {
      if (pAVar1->m_eStatus == E_PCS_DRIVING) {
        this->UnregisterChasePursuer(CAutoPtr_AIChasePursuerClass_int_{(decltype(CAutoPtr_AIChasePursuerClass_int_::m_pPointer))((pAVar1->m_theChasePurser).m_pPointer)});
        (pAVar2->m_piVehicleDriver).m_pPointer = (AIFelonySystemPatrolCharacterClass *)0x0;
      }
      else {
        (pAVar2->m_piVehicleDriver).m_pPointer = (AIFelonySystemPatrolCharacterClass *)0x0;
      }
    }
    else if (pAVar1 == (pAVar2->m_piVehiclePassenger).m_pPointer) {
      (pAVar2->m_piVehiclePassenger).m_pPointer = (AIFelonySystemPatrolCharacterClass *)0x0;
    }
  }
  ((fuz__fixed_list_hamster__CAutoPtr_AIFelonySystemPatrolCharacterClass__int___10__ri__fuz_container_failure_policy_ *)(&this->m_PatrolCharacterList))->fuz__fixed_list_hamster__CAutoPtr_AIFelonySystemPatrolCharacterClass__int___10__ri__fuz_container_failure_policy_::remove(*(inPatrolCharacter__p));
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(inPatrolCharacter__p->m_pPointer);
  inPatrolCharacter__p->m_pPointer = (AIFelonySystemPatrolCharacterClass *)0x0;
  return;
}

// 0x13a6d8 AIFelonySystemPatrolDataClass::CreatePatrolVehicle
struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ AIFelonySystemPatrolDataClass::CreatePatrolVehicle(struct CAutoPtr_IVehicle_int_ piChaseVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// struct fixed_node_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  AIFelonySystemPatrolVehicleClass *pAVar3;
  
  if ((this->m_PatrolVehicleList).m_allocator.m_size < 5) {
    pAVar3 = (AIFelonySystemPatrolVehicleClass *)(hamster__CreateObject(EFactoryType_PatrolVehicle));
    hamster__GetFactoryName(EFactoryType_PatrolVehicle);
    (pAVar3->m_piVehicle).m_pPointer = piChaseVehicle.m_pPointer;
    pAVar3->m_bIsStillCiv = true;
    (pAVar3->m_piVehicleDriver).m_pPointer = (AIFelonySystemPatrolCharacterClass *)0x0;
    (pAVar3->m_piVehiclePassenger).m_pPointer = (AIFelonySystemPatrolCharacterClass *)0x0;
    pAVar3->m_bIsBorrowed = false;
    pAVar3->m_bIsSecondaryVehicleType = false;
    pAVar3->m_bIsWaitingForPassenger = false;
    pfVar1 = (this->m_PatrolVehicleList).m_allocator.m_next_free;
    if ((this->m_PatrolVehicleList).m_allocator.m_num_freed == 0) {
      pfVar1[1].prev = (fixed_list_node_pointers *)pAVar3;
      (this->m_PatrolVehicleList).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar1[1].next;
    }
    else {
      pfVar2 = ((this->m_PatrolVehicleList).m_allocator.m_next_free)->prev;
      pfVar1[1].prev = (fixed_list_node_pointers *)pAVar3;
      (this->m_PatrolVehicleList).m_allocator.m_next_free = pfVar2;
      (this->m_PatrolVehicleList).m_allocator.m_num_freed =
           (this->m_PatrolVehicleList).m_allocator.m_num_freed - 1;
    }
    pfVar2 = (this->m_PatrolVehicleList).m_end.prev;
    (this->m_PatrolVehicleList).m_allocator.m_size =
         (this->m_PatrolVehicleList).m_allocator.m_size + 1;
    pfVar1->prev = pfVar2;
    pfVar1->next = &(this->m_PatrolVehicleList).m_end;
    ((this->m_PatrolVehicleList).m_end.prev)->next = pfVar1;
    (this->m_PatrolVehicleList).m_end.prev = pfVar1;
  }
  else {
    pAVar3 = (AIFelonySystemPatrolVehicleClass *)0x0;
  }
  return CAutoPtr_AIFelonySystemPatrolVehicleClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolVehicleClass_int_::m_pPointer))(pAVar3)};
}

// 0x13a7c8 AIFelonySystemPatrolDataClass::DeletePatrolVehicle
void AIFelonySystemPatrolDataClass::DeletePatrolVehicle(struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ &piPatrolVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ &r;
	auto *piPatrolVehicle__p = &piPatrolVehicle;
  AIFelonySystemPatrolCharacterClass *pAVar1;
  AIFelonySystemPatrolVehicleClass *pPointer;
  void_hamster__SHamsterDelete d;
  
  pAVar1 = (piPatrolVehicle__p->m_pPointer->m_piVehicleDriver).m_pPointer;
  if (pAVar1 != (AIFelonySystemPatrolCharacterClass *)0x0) {
    (pAVar1->m_piPatrolVehicle).m_pPointer = (AIFelonySystemPatrolVehicleClass *)0x0;
  }
  pAVar1 = (piPatrolVehicle__p->m_pPointer->m_piVehiclePassenger).m_pPointer;
  if (pAVar1 != (AIFelonySystemPatrolCharacterClass *)0x0) {
    (pAVar1->m_piPatrolVehicle).m_pPointer = (AIFelonySystemPatrolVehicleClass *)0x0;
  }
  ((fuz__fixed_list_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass__int___5__ri__fuz_container_failure_policy_ *)(&this->m_PatrolVehicleList))->fuz__fixed_list_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass__int___5__ri__fuz_container_failure_policy_::remove(*(piPatrolVehicle__p));
  if (piPatrolVehicle__p->m_pPointer->m_bIsSecondaryVehicleType == false) {
    pPointer = piPatrolVehicle__p->m_pPointer;
  }
  else {
    this->m_ui8NumSecondaryVehicles = this->m_ui8NumSecondaryVehicles + 0xff;
    pPointer = piPatrolVehicle__p->m_pPointer;
  }
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(pPointer);
  piPatrolVehicle__p->m_pPointer = (AIFelonySystemPatrolVehicleClass *)0x0;
  return;
}

// 0x13a850 AIFelonySystemPatrolDataClass::CreatePatrolCharacterOnFoot
struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ AIFelonySystemPatrolDataClass::CreatePatrolCharacterOnFoot(struct MAv4 &inPosition, MAreal inHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CCharacter_int_ piChaseCharacter;
	// struct CAutoPtr_AIChasePursuerClass_int_ piChasePursuer;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piPatrolCharacter;
	// struct void_hamster__SHamsterDelete d;
	CAutoPtr_ICharacter_int_ created = this->CreateChaseCharacter(inPosition, inHeading);
	CAutoPtr_CCharacter_int_ piChaseCharacter;
	piChaseCharacter.m_pPointer = (CCharacter *)created.m_pPointer;
	CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ none;
	none.m_pPointer = nullptr;
	if (piChaseCharacter.m_pPointer == nullptr) return none;
	CAutoPtr_AIChasePursuerClass_int_ piChasePursuer = this->CreateChaseCharacterPursuer(piChaseCharacter);
	if (piChasePursuer.m_pPointer != nullptr) {
		CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piPatrolCharacter = this->CreatePatrolCharacter(piChasePursuer);
		if (piPatrolCharacter.m_pPointer != nullptr) return piPatrolCharacter;
		void_hamster__SHamsterDelete d;
		d(piChasePursuer.m_pPointer);
	}
	this->DeleteChaseCharacter(piChaseCharacter);
	return none;
}

// 0x13a8d0 AIFelonySystemPatrolDataClass::CreatePatrolCharacterInCar
struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ AIFelonySystemPatrolDataClass::CreatePatrolCharacterInCar(struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ inPatrolVehicle, bool inIsPassenger, bool inIsSecondaryVehicleType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CCharacter_int_ piChaseCharacter;
	// struct CAutoPtr_AIChasePursuerClass_int_ piChasePursuer;
	// bool regSuccess;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piPatrolCharacter;
	// struct void_hamster__SHamsterDelete d;
	CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ none;
	none.m_pPointer = nullptr;
	CAutoPtr_ICharacter_int_ created =
		this->CreateChaseCharacter(inPatrolVehicle.m_pPointer->m_piVehicle, inIsPassenger, inIsSecondaryVehicleType);
	CAutoPtr_CCharacter_int_ piChaseCharacter;
	piChaseCharacter.m_pPointer = (CCharacter *)created.m_pPointer;
	if (piChaseCharacter.m_pPointer == nullptr) return none;
	CAutoPtr_AIChasePursuerClass_int_ piChasePursuer = this->CreateChaseCharacterPursuer(piChaseCharacter);
	if (piChasePursuer.m_pPointer == nullptr) {
		this->DeleteChaseCharacter(piChaseCharacter);
		return none;
	}
	bool regSuccess = true;
	if (!inIsPassenger) regSuccess = this->RegisterChasePursuer(piChasePursuer);
	if (regSuccess) {
		CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piPatrolCharacter = this->CreatePatrolCharacter(piChasePursuer);
		AIFelonySystemPatrolCharacterClass *patrolCharacter = piPatrolCharacter.m_pPointer;
		if (patrolCharacter != nullptr) {
			if (inIsPassenger) {
				patrolCharacter->m_piPatrolVehicle.m_pPointer = inPatrolVehicle.m_pPointer;
				patrolCharacter->m_eStatus = E_PCS_PASSENGER;
				inPatrolVehicle.m_pPointer->m_piVehiclePassenger.m_pPointer = patrolCharacter;
			} else {
				patrolCharacter->m_eStatus = E_PCS_DRIVING;
				patrolCharacter->m_piPatrolVehicle.m_pPointer = inPatrolVehicle.m_pPointer;
				inPatrolVehicle.m_pPointer->m_piVehicleDriver.m_pPointer = patrolCharacter;
			}
			return piPatrolCharacter;
		}
		this->UnregisterChasePursuer(piChasePursuer);
	}
	void_hamster__SHamsterDelete d;
	d(piChasePursuer.m_pPointer);
	this->DeleteChaseCharacter(piChaseCharacter);
	return none;
}

// 0x13a9c0 AIFelonySystemPatrolDataClass::CreatePatrolVehicleUnit
struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ AIFelonySystemPatrolDataClass::CreatePatrolVehicleUnit(struct MAv4 &inPosition, MAreal inHeading, bool inSnapToTerrain, bool inUseSecondaryVehicleType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ piPatrolVehicle;
	// bool inSnapToTerrain;
	// bool inUseSecondaryVehicleType;
	// struct CAutoPtr_IVehicle_int_ piChaseVehicle;
	// uint128_t t2;
	// uint128_t t1;
	// bool inIsSecondaryVehicleType;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ none;
	none.m_pPointer = nullptr;
	// inlined CreateEmptyPatrolVehicle
	CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ piPatrolVehicle;
	piPatrolVehicle.m_pPointer = nullptr;
	{
		CAutoPtr_IVehicle_int_ piChaseVehicle = this->CreateChaseVehicle(inPosition, inHeading,
			patrolV4Make(0.0f, 0.0f, 0.0f, 1.0f), inSnapToTerrain, inUseSecondaryVehicleType);
		if (piChaseVehicle.m_pPointer != nullptr) {
			CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ created = this->CreatePatrolVehicle(piChaseVehicle);
			if (created.m_pPointer != nullptr) {
				created.m_pPointer->m_bIsSecondaryVehicleType = inUseSecondaryVehicleType;
				if (inUseSecondaryVehicleType)
					this->m_ui8NumSecondaryVehicles = (uint8)(this->m_ui8NumSecondaryVehicles + 1);
				piPatrolVehicle.m_pPointer = created.m_pPointer;
			} else {
				this->DeleteChaseVehicle(piChaseVehicle);
			}
		}
	}
	if (piPatrolVehicle.m_pPointer == nullptr) return none;
	if (this->CreatePatrolCharacterInCar(piPatrolVehicle, false, inUseSecondaryVehicleType).m_pPointer != nullptr) {
		this->CreatePatrolCharacterInCar(piPatrolVehicle, true, inUseSecondaryVehicleType);
		return piPatrolVehicle;
	}
	CAutoPtr_IVehicle_int_ piVehicle;
	piVehicle.m_pPointer = piPatrolVehicle.m_pPointer->m_piVehicle.m_pPointer;
	this->DeletePatrolVehicle(piPatrolVehicle);
	this->DeleteChaseVehicle(piVehicle);
	return none;
}

// 0x13aad0 AIFelonySystemPatrolDataClass::CreatePatrolHelicopterUnit
struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ AIFelonySystemPatrolDataClass::CreatePatrolHelicopterUnit(struct MAv4 &inPosition, MAreal inHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vel;
	// struct CAutoPtr_AIHelicopterClass_int_ pHelicopter;
	// uint128_t t1;
	// uint128_t t2;
	// struct CAutoPtr_AIChasePursuerClass_int_ pPursuer;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ pPilotPatrolCharacter;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ pHelicopterPatrolVehicle;
	// struct void_hamster__SHamsterDelete d;
	CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ none;
	none.m_pPointer = nullptr;
	MAv4 vel = patrolV4Make(0.0f, 0.0f, 0.0f, 0.0f);
	CAutoPtr_AIHelicopterClass_int_ pHelicopter = this->CreateChaseHelicopter(inPosition, vel, inHeading);
	if (pHelicopter.m_pPointer == nullptr) return none;
	CAutoPtr_AIChasePursuerClass_int_ pPursuer = this->CreateChaseHelicopterPursuer(pHelicopter);
	if (pPursuer.m_pPointer != nullptr) {
		CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ pPilotPatrolCharacter = this->CreatePatrolCharacter(pPursuer);
		if (pPilotPatrolCharacter.m_pPointer != nullptr) {
			CAutoPtr_IVehicle_int_ noVehicle;
			noVehicle.m_pPointer = nullptr;
			CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ pHelicopterPatrolVehicle = this->CreatePatrolVehicle(noVehicle);
			if (pHelicopterPatrolVehicle.m_pPointer != nullptr) {
				if (this->RegisterChasePursuer(pPursuer)) {
					pPilotPatrolCharacter.m_pPointer->m_eStatus = E_PCS_DRIVING;
					pPilotPatrolCharacter.m_pPointer->m_piPatrolVehicle.m_pPointer = pHelicopterPatrolVehicle.m_pPointer;
					pHelicopterPatrolVehicle.m_pPointer->m_piVehicleDriver.m_pPointer = pPilotPatrolCharacter.m_pPointer;
					return pHelicopterPatrolVehicle;
				}
				this->DeletePatrolVehicle(pHelicopterPatrolVehicle);
			}
			this->DeletePatrolCharacter(pPilotPatrolCharacter);
		}
		void_hamster__SHamsterDelete d;
		d(pPursuer.m_pPointer);
	}
	this->m_ChaseHelicopterList.remove(pHelicopter);
	void_hamster__SHamsterDelete d2;
	d2(pHelicopter.m_pPointer);
	pHelicopter.m_pPointer = nullptr;
	return none;
}

// 0x13abf0 AIFelonySystemPatrolDataClass::DeletePatrolCharacterOnFoot
void AIFelonySystemPatrolDataClass::DeletePatrolCharacterOnFoot(struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ &inPatrolCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIChasePursuerClass_int_ piChasePursuer;
	// struct CAutoPtr_CCharacter_int_ piChaseCharacter;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_AIHelicopterClass_int_ pHelicopter;
	// struct CAutoPtr_IVirtualVehicle_int_ piVirtualVehicle;
	AIChasePursuerClass *piChasePursuer = inPatrolCharacter.m_pPointer->m_theChasePurser.m_pPointer;
	PursuerTypeEnum pursuerType = piChasePursuer->ePursuerType;
	if (pursuerType == E_PURSUERTYPE_CHARACTER) {
		CAutoPtr_CCharacter_int_ piChaseCharacter;
		piChaseCharacter.m_pPointer = piChasePursuer->m_piPursuerCharacter.m_pPointer;
		this->DeletePatrolCharacter(inPatrolCharacter);
		inPatrolCharacter.m_pPointer = nullptr;
		void_hamster__SHamsterDelete d;
		d(piChasePursuer);
		this->DeleteChaseCharacter(piChaseCharacter);
	} else if (pursuerType == E_PURSUERTYPE_HELICOPTER) {
		CAutoPtr_AIHelicopterClass_int_ pHelicopter;
		pHelicopter.m_pPointer = piChasePursuer->m_piPursuerHelicopter.m_pPointer;
		this->DeletePatrolCharacter(inPatrolCharacter);
		inPatrolCharacter.m_pPointer = nullptr;
		void_hamster__SHamsterDelete d;
		d(piChasePursuer);
		this->m_ChaseHelicopterList.remove(pHelicopter);
		void_hamster__SHamsterDelete d2;
		d2(pHelicopter.m_pPointer);
		pHelicopter.m_pPointer = nullptr;
	} else {
		CAutoPtr_IVirtualVehicle_int_ piVirtualVehicle;
		piVirtualVehicle.m_pPointer = piChasePursuer->m_piPursuerVirtualVehicle.m_pPointer;
		this->DeletePatrolCharacter(inPatrolCharacter);
		inPatrolCharacter.m_pPointer = nullptr;
		void_hamster__SHamsterDelete d;
		d(piChasePursuer);
		this->m_ChaseVirtualVehicleList.remove(piVirtualVehicle);
		void_hamster__SHamsterDelete d2;
		d2(piVirtualVehicle.m_pPointer);
		piVirtualVehicle.m_pPointer = nullptr;
	}
}

// 0x13ad10 AIFelonySystemPatrolDataClass::CompleteDeletePatrolVehicle
void AIFelonySystemPatrolDataClass::CompleteDeletePatrolVehicle(struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ &piPatrolVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piPatrolCharacterDriving;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piPatrolCharacterPassenger;
	auto *piPatrolVehicle__p = &piPatrolVehicle;
  AIFelonySystemPatrolVehicleClass *pAVar1;
  CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piPatrolCharacterDriving;
  CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piPatrolCharacterPassenger;
  CAutoPtr_IVehicle_int_ piVehicle;
  
  pAVar1 = piPatrolVehicle__p->m_pPointer;
  piVehicle.m_pPointer = (pAVar1->m_piVehicle).m_pPointer;
  piPatrolCharacterDriving.m_pPointer = (pAVar1->m_piVehicleDriver).m_pPointer;
  piPatrolCharacterPassenger.m_pPointer = (pAVar1->m_piVehiclePassenger).m_pPointer;
  if (piPatrolCharacterDriving.m_pPointer != (AIFelonySystemPatrolCharacterClass *)0x0) {
    this->UnregisterChasePursuer(CAutoPtr_AIChasePursuerClass_int_{(decltype(CAutoPtr_AIChasePursuerClass_int_::m_pPointer))(((piPatrolCharacterDriving.m_pPointer)->m_theChasePurser).m_pPointer)});
    ((piPatrolCharacterDriving.m_pPointer)->m_piPatrolVehicle).m_pPointer =
         (AIFelonySystemPatrolVehicleClass *)0x0;
    (piPatrolVehicle__p->m_pPointer->m_piVehicleDriver).m_pPointer =
         (AIFelonySystemPatrolCharacterClass *)0x0;
    this->DeletePatrolCharacterOnFoot(piPatrolCharacterDriving);
  }
  if (piPatrolCharacterPassenger.m_pPointer != (AIFelonySystemPatrolCharacterClass *)0x0) {
    ((piPatrolCharacterPassenger.m_pPointer)->m_piPatrolVehicle).m_pPointer =
         (AIFelonySystemPatrolVehicleClass *)0x0;
    (piPatrolVehicle__p->m_pPointer->m_piVehiclePassenger).m_pPointer =
         (AIFelonySystemPatrolCharacterClass *)0x0;
    this->DeletePatrolCharacterOnFoot(piPatrolCharacterPassenger);
  }
  this->DeletePatrolVehicle(*(piPatrolVehicle__p));
  if (piVehicle.m_pPointer != (IVehicle *)0x0) {
    this->DeleteChaseVehicle(piVehicle);
  }
  return;
}

// 0x13adc0 AIFelonySystemPatrolDataClass::DeleteAllPatrolHelicopters
void AIFelonySystemPatrolDataClass::DeleteAllPatrolHelicopters() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIHelicopterClass_int_ piCurrentChaseHelicopter;
	// uint32 inChaseHelicopterIndex;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIHelicopterClass_int__1_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct void_hamster__SHamsterDelete d;
	CAutoPtr_AIHelicopterClass_int_ piCurrentChaseHelicopter;
	piCurrentChaseHelicopter.m_pPointer = patrolFirstHelicopter(this);
	while ((uint32)this->m_ChaseHelicopterList.m_allocator.m_size != 0) {
		this->m_ChaseHelicopterList.remove(piCurrentChaseHelicopter);
		void_hamster__SHamsterDelete d;
		d(piCurrentChaseHelicopter.m_pPointer);
		piCurrentChaseHelicopter.m_pPointer = nullptr;
		piCurrentChaseHelicopter.m_pPointer = patrolFirstHelicopter(this);
	}
}

// 0x13ae90 AIFelonySystemPatrolDataClass::DeleteAllPatrolVehicles
void AIFelonySystemPatrolDataClass::DeleteAllPatrolVehicles() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 currentPatrolVehicleIndexToDelete;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ piCurrentPatrolVehicle;
	// uint32 inPatrolVehicleIndex;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  fixed_list_node_pointers *pfVar1;
  int iVar2;
  fixed_list_node_pointers *pfVar3;
  int iVar4;
  CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ piCurrentPatrolVehicle;
  
  iVar2 = 0;
  pfVar3 = &(this->m_PatrolVehicleList).m_end;
  pfVar1 = (this->m_PatrolVehicleList).m_end.next;
  iVar4 = 0;
  if (pfVar1 == pfVar3) goto LAB_0013af20;
  do {
    if (iVar2 == 0) {
      piCurrentPatrolVehicle.m_pPointer = (AIFelonySystemPatrolVehicleClass *)pfVar1[1].prev;
      goto LAB_0013af24;
    }
    pfVar1 = pfVar1->next;
    iVar2 = iVar2 + -1;
  } while (pfVar1 != pfVar3);
  piCurrentPatrolVehicle.m_pPointer = (AIFelonySystemPatrolVehicleClass *)0x0;
LAB_0013af24:
  do {
    if (piCurrentPatrolVehicle.m_pPointer == (AIFelonySystemPatrolVehicleClass *)0x0) {
      return;
    }
    if ((piCurrentPatrolVehicle.m_pPointer)->m_bIsBorrowed == false) {
      this->CompleteDeletePatrolVehicle(piCurrentPatrolVehicle);
    }
    else {
      iVar4 = iVar4 + 1;
    }
    iVar2 = iVar4;
    for (pfVar1 = (this->m_PatrolVehicleList).m_end.next; pfVar1 != &(this->m_PatrolVehicleList).m_end; pfVar1 = pfVar1->next) {
      if (iVar2 == 0) {
        piCurrentPatrolVehicle.m_pPointer = (AIFelonySystemPatrolVehicleClass *)pfVar1[1].prev;
        goto LAB_0013af24;
      }
      iVar2 = iVar2 + -1;
    }
LAB_0013af20:
    piCurrentPatrolVehicle.m_pPointer = (AIFelonySystemPatrolVehicleClass *)0x0;
  } while( true );
}

// 0x13af40 AIFelonySystemPatrolDataClass::DeleteDistantPatrolCharacters
void AIFelonySystemPatrolDataClass::DeleteDistantPatrolCharacters() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 currentPatrolCharacterIndex;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piCurrentPatrolCharacter;
	// struct MAv4 mav4PatrolCharacterPosition;
	// struct MAv2 mav2PatrolCharacterPosition;
	// MAreal result;
	uint32 currentPatrolCharacterIndex = 0;
	CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piCurrentPatrolCharacter = this->GetPatrolCharacter(0u);
	while (piCurrentPatrolCharacter.m_pPointer != nullptr) {
		if (piCurrentPatrolCharacter.m_pPointer->m_piPatrolVehicle.m_pPointer != nullptr) {
			currentPatrolCharacterIndex++;
		} else {
			MAv4 mav4PatrolCharacterPosition = piCurrentPatrolCharacter.m_pPointer->m_theChasePurser.m_pPointer->GetPursuerPosition();
			float p[4];
			patrolV4Get(mav4PatrolCharacterPosition, p);
			MAv2 mav2PatrolCharacterPosition;
			mav2PatrolCharacterPosition.m_Vector.v[0] = p[0];
			mav2PatrolCharacterPosition.m_Vector.v[1] = p[2];
			if (this->IsPositionWithinDistance(mav2PatrolCharacterPosition, 0.0f, this->m_rChasePopulationSpoolOutRadius))
				currentPatrolCharacterIndex++;
			else
				this->DeletePatrolCharacterOnFoot(piCurrentPatrolCharacter);
		}
		piCurrentPatrolCharacter = this->GetPatrolCharacter(currentPatrolCharacterIndex);
	}
}

// 0x13b030 AIFelonySystemPatrolDataClass::DeleteTimedOutDeadCharacters
void AIFelonySystemPatrolDataClass::DeleteTimedOutDeadCharacters() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 currentPatrolCharacterIndex;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piCurrentPatrolCharacter;
  AIFelonySystemPatrolVehicleClass *pAVar1;
  CCharacter *pCVar2;
  bool bVar4;
  uint32 inPatrolCharacterIndex;
  CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piCurrentPatrolCharacter;
  
  inPatrolCharacterIndex = 0;
  piCurrentPatrolCharacter = this->GetPatrolCharacter(0);
  do {
    if (piCurrentPatrolCharacter.m_pPointer == (AIFelonySystemPatrolCharacterClass *)0x0) {
      return;
    }
    if ((piCurrentPatrolCharacter.m_pPointer)->m_eStatus == E_PCS_DEAD) {
      if ((piCurrentPatrolCharacter.m_pPointer)->m_ui16DeathTimer != 0) {
        (piCurrentPatrolCharacter.m_pPointer)->m_ui16DeathTimer =
             (piCurrentPatrolCharacter.m_pPointer)->m_ui16DeathTimer + -1;
        goto LAB_0013b090;
      }
      bVar4 = true;
    }
    else {
LAB_0013b090:
      bVar4 = false;
    }
    if (bVar4) {
      pAVar1 = ((piCurrentPatrolCharacter.m_pPointer)->m_piPatrolVehicle).m_pPointer;
      if (pAVar1 != (AIFelonySystemPatrolVehicleClass *)0x0) {
        if (piCurrentPatrolCharacter.m_pPointer == (pAVar1->m_piVehicleDriver).m_pPointer) {
          (pAVar1->m_piVehicleDriver).m_pPointer = (AIFelonySystemPatrolCharacterClass *)0x0;
        }
        else {
          (pAVar1->m_piVehiclePassenger).m_pPointer = (AIFelonySystemPatrolCharacterClass *)0x0;
        }
      }
      ((piCurrentPatrolCharacter.m_pPointer)->m_piPatrolVehicle).m_pPointer =
           (AIFelonySystemPatrolVehicleClass *)0x0;
      this->DeletePatrolCharacterOnFoot(piCurrentPatrolCharacter);
    }
    else {
      inPatrolCharacterIndex = inPatrolCharacterIndex + 1;
      if ((piCurrentPatrolCharacter.m_pPointer)->m_ui16DeathTimer == 0x3c) {
        pCVar2 = ((((piCurrentPatrolCharacter.m_pPointer)->m_theChasePurser).m_pPointer)-> m_piPursuerCharacter).m_pPointer;
        (pCVar2)->StartDecomposing();
      }
    }
    piCurrentPatrolCharacter = this->GetPatrolCharacter(inPatrolCharacterIndex);
  } while( true );
}

// 0x13b130 AIFelonySystemPatrolDataClass::SwitchPatrolCharacterToFullCharacter
bool AIFelonySystemPatrolDataClass::SwitchPatrolCharacterToFullCharacter(struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ inPatrolCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVirtualVehicle_int_ piVirtualVehicle;
	// struct CAutoPtr_ICharacter_int_ piChaseCharacter;
	// uint8 failureCount;
	// struct void_hamster__SHamsterDelete d;
	AIFelonySystemPatrolCharacterClass *patrolCharacter = inPatrolCharacter.m_pPointer;
	AIChasePursuerClass *pursuer = patrolCharacter->m_theChasePurser.m_pPointer;
	if (pursuer->ePursuerType != E_PURSUERTYPE_VIRTUAL_VEHICLE) return true;
	CAutoPtr_IVirtualVehicle_int_ piVirtualVehicle;
	piVirtualVehicle.m_pPointer = pursuer->m_piPursuerVirtualVehicle.m_pPointer;
	uint8 failureCount = 5;
	CAutoPtr_IVehicle_int_ piVehicle;
	piVehicle.m_pPointer = patrolCharacter->m_piPatrolVehicle.m_pPointer->m_piVehicle.m_pPointer;
	CAutoPtr_ICharacter_int_ piChaseCharacter = this->CreateChaseCharacter(piVehicle,
		patrolCharacter->m_eStatus == E_PCS_PASSENGER, patrolCharacter->m_piPatrolVehicle.m_pPointer->m_bIsSecondaryVehicleType);
	while (piChaseCharacter.m_pPointer == nullptr) {
		((AIPedestrianManager *)_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager])->deleteLeastSignificantPedestrian();
		piChaseCharacter = this->CreateChaseCharacter(piVehicle,
			patrolCharacter->m_eStatus == E_PCS_PASSENGER, patrolCharacter->m_piPatrolVehicle.m_pPointer->m_bIsSecondaryVehicleType);
		failureCount = (uint8)(failureCount - 1);
		if (piChaseCharacter.m_pPointer != nullptr) break;
		if (failureCount == 0) break;
	}
	if (piChaseCharacter.m_pPointer == nullptr) return false;
	// inlined AIChasePursuerClass "become character"
	pursuer = patrolCharacter->m_theChasePurser.m_pPointer;
	PursuerTypeEnum previousType = pursuer->ePursuerType;
	pursuer->m_piPursuerCharacter.m_pPointer = (CCharacter *)piChaseCharacter.m_pPointer;
	if (previousType == E_PURSUERTYPE_VIRTUAL_VEHICLE) {
		CAutoPtr_AIChasePursuerClass_int_ pursuerPtr;
		pursuerPtr.m_pPointer = pursuer;
		patrolCopCarAIManager()->Notify_PursuerBecomingCharacter(pursuerPtr, pursuer->eChaseCarType);
		pursuer->m_piPursuerVirtualVehicle.m_pPointer = nullptr;
	}
	pursuer->ePursuerType = E_PURSUERTYPE_CHARACTER;
	pursuer->m_ui8StepsSinceDevirtualisationCountdown = 0x78;
	this->m_ChaseVirtualVehicleList.remove(piVirtualVehicle);
	void_hamster__SHamsterDelete d;
	d(piVirtualVehicle.m_pPointer);
	piVirtualVehicle.m_pPointer = nullptr;
	return true;
}

// 0x13b290 AIFelonySystemPatrolDataClass::SwitchPatrolCharacterToVirtualCharacter
bool AIFelonySystemPatrolDataClass::SwitchPatrolCharacterToVirtualCharacter(struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ inPatrolCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVirtualVehicle_int_ piVirtualVehicle;
	// struct SSizeAndAlignment size;
	// struct CAutoPtr_CCharacter_int_ piCharacter;
	AIChasePursuerClass *pursuer = inPatrolCharacter.m_pPointer->m_theChasePurser.m_pPointer;
	if (pursuer->ePursuerType != E_PURSUERTYPE_CHARACTER) return true;
	IVehicle *vehicle = inPatrolCharacter.m_pPointer->m_piPatrolVehicle.m_pPointer->m_piVehicle.m_pPointer;
	IMovingObject *movingObject = static_cast<IMovingObject *>(vehicle);
	MAv4 position = movingObject->GetPosition();
	MAv4 velocity = movingObject->GetVelocity();
	MAreal heading = movingObject->GetHeading();
	CAutoPtr_IVirtualVehicle_int_ piVirtualVehicle = this->CreateChaseVirtualVehicle(position, velocity, heading);
	if (piVirtualVehicle.m_pPointer == nullptr) return false;
	ISaveCreationData *creationData = static_cast<ISaveCreationData *>(vehicle);
	SSizeAndAlignment size = creationData->GetCreationDataSizeAndAlignment(1);
	void *damageBuffer = piVirtualVehicle.m_pPointer->GetDamageBufferPtr();
	creationData->SaveCreationData(damageBuffer, size.nSize, 1);
	CAutoPtr_CCharacter_int_ piCharacter;
	piCharacter.m_pPointer = pursuer->m_piPursuerCharacter.m_pPointer;
	pursuer->m_piPursuerVirtualVehicle.m_pPointer = piVirtualVehicle.m_pPointer;
	if (pursuer->ePursuerType == E_PURSUERTYPE_CHARACTER) {
		CAutoPtr_AIChasePursuerClass_int_ pursuerPtr;
		pursuerPtr.m_pPointer = pursuer;
		patrolCopCarAIManager()->Notify_PursuerBecomingVirtualVehicle(pursuerPtr, pursuer->eChaseCarType);
		pursuer->m_piPursuerCharacter.m_pPointer = nullptr;
	}
	pursuer->ePursuerType = E_PURSUERTYPE_VIRTUAL_VEHICLE;
	this->DeleteChaseCharacter(piCharacter);
	return true;
}

// 0x13b418 AIFelonySystemPatrolDataClass::DeleteDistantPatrolVehicles
void AIFelonySystemPatrolDataClass::DeleteDistantPatrolVehicles() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 currentPatrolVehicleIndex;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ piCurrentPatrolVehicle;
	// uint32 inPatrolVehicleIndex;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct MAv4 mav4PatrolVehiclePosition;
	// struct MAv2 mav2PatrolVehiclePosition;
	// MAreal result;
	// bool isHelicopter;
	// bool isDestroyedHelicopter;
	uint32 currentPatrolVehicleIndex = 0;
	CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ piCurrentPatrolVehicle;
	piCurrentPatrolVehicle.m_pPointer = patrolVehicleAt(this, 0);
	while (piCurrentPatrolVehicle.m_pPointer != nullptr) {
		AIFelonySystemPatrolVehicleClass *patrolVehicle = piCurrentPatrolVehicle.m_pPointer;
		MAv4 mav4PatrolVehiclePosition;
		if (patrolVehicle->m_piVehicle.m_pPointer != nullptr)
			mav4PatrolVehiclePosition = patrolVehiclePos(patrolVehicle->m_piVehicle.m_pPointer);
		else
			mav4PatrolVehiclePosition = patrolVehicle->m_piVehicleDriver.m_pPointer->m_theChasePurser.m_pPointer->GetPursuerPosition();
		float p[4];
		patrolV4Get(mav4PatrolVehiclePosition, p);
		MAv2 mav2PatrolVehiclePosition;
		mav2PatrolVehiclePosition.m_Vector.v[0] = p[0];
		mav2PatrolVehiclePosition.m_Vector.v[1] = p[2];
		bool deleteVehicle = false;
		if (patrolVehicle->m_bIsStillCiv) {
			if (this->IsPositionWithinDistance(mav2PatrolVehiclePosition, 0.0f, this->m_rChasePopulationPingOutRadius))
				currentPatrolVehicleIndex++;
			else
				deleteVehicle = true;
		} else {
			bool isHelicopter = false;
			bool isDestroyedHelicopter = false;
			AIFelonySystemPatrolCharacterClass *driver = patrolVehicle->m_piVehicleDriver.m_pPointer;
			if (driver != nullptr) {
				AIChasePursuerClass *pursuer = driver->m_theChasePurser.m_pPointer;
				if (pursuer != nullptr && pursuer->ePursuerType == E_PURSUERTYPE_HELICOPTER) {
					isHelicopter = true;
					isDestroyedHelicopter = pursuer->m_piPursuerHelicopter.m_pPointer->m_bDestroyed;
				}
			}
			bool isSunk = false;
			IVehicle *vehicle = patrolVehicle->m_piVehicle.m_pPointer;
			if (vehicle != nullptr && !patrolVehicle->m_bIsBorrowed)
				isSunk = vehicle->GetHandling().m_pPointer->IsSunk();
			if (isSunk || (isHelicopter && isDestroyedHelicopter)) {
				deleteVehicle = true;
			} else if (!this->IsPositionWithinDistance(mav2PatrolVehiclePosition, 0.0f, this->m_rChasePopulationPingOutRadius)) {
				deleteVehicle = true;
			} else if (!this->IsPositionWithinDistance(mav2PatrolVehiclePosition, 0.0f, this->m_rChasePopulationSpoolOutRadius)) {
				AIFelonySystemPatrolCharacterClass *currentDriver = piCurrentPatrolVehicle.m_pPointer->m_piVehicleDriver.m_pPointer;
				bool driverAlive = false;
				if (currentDriver != nullptr) driverAlive = currentDriver->m_eStatus != E_PCS_DEAD;
				if (driverAlive) {
					this->SwitchPatrolVehicleToVirtualVehicle(piCurrentPatrolVehicle);
					currentPatrolVehicleIndex++;
				} else {
					deleteVehicle = true;
				}
			} else if (!this->IsPositionWithinDistance(mav2PatrolVehiclePosition, 0.0f, this->m_rChasePopulationSpoolInRadius)) {
				currentPatrolVehicleIndex++;
			} else {
				if (!isHelicopter) this->SwitchPatrolVehicleToFullVehicle(piCurrentPatrolVehicle);
				IVehicle *fullVehicle = piCurrentPatrolVehicle.m_pPointer->m_piVehicle.m_pPointer;
				if (fullVehicle != nullptr) {
					IVehicleInstanceSettings *settings = static_cast<IVehicleInstanceSettings *>(fullVehicle);
					if (this->IsPositionWithinDistance(mav2PatrolVehiclePosition, 0.0f, 100.0f))
						settings->SetIValue(eDamageMultiplier, this->m_rChaseCarArmourLevel);
					else
						settings->SetIValue(eDamageMultiplier, 0.0f);
				}
				currentPatrolVehicleIndex++;
			}
		}
		if (deleteVehicle) this->CompleteDeletePatrolVehicle(piCurrentPatrolVehicle);
		piCurrentPatrolVehicle.m_pPointer = patrolVehicleAt(this, currentPatrolVehicleIndex);
	}
}

// 0x13b778 AIFelonySystemPatrolDataClass::SwitchPatrolVehicleToFullVehicle
struct CAutoPtr_IVehicle_int_ AIFelonySystemPatrolDataClass::SwitchPatrolVehicleToFullVehicle(struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ inPatrolVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// uint8 failureCount;
	AIFelonySystemPatrolVehicleClass *patrolVehicle = inPatrolVehicle.m_pPointer;
	CAutoPtr_IVehicle_int_ piVehicle;
	piVehicle.m_pPointer = patrolVehicle->m_piVehicle.m_pPointer;
	if (piVehicle.m_pPointer != nullptr) return piVehicle;
	IVirtualVehicle *virtualVehicle =
		patrolVehicle->m_piVehicleDriver.m_pPointer->m_theChasePurser.m_pPointer->m_piPursuerVirtualVehicle.m_pPointer;
	if (!virtualVehicle->GetIsSafeToDevirtualise2()) return piVehicle;
	if (!virtualVehicle->GetIsSafeToDevirtualise3()) return piVehicle;
	if (!virtualVehicle->GetIsSafeToDevirtualise4()) return piVehicle;
	uint8 failureCount = 5;
	{
		MAv4 position = virtualVehicle->GetPosition();
		MAreal heading = virtualVehicle->GetHeading();
		MAv4 velocity = virtualVehicle->GetVelocity();
		piVehicle = this->CreateChaseVehicle(position, heading, velocity, false, patrolVehicle->m_bIsSecondaryVehicleType);
	}
	while (piVehicle.m_pPointer == nullptr) {
		AIManagerDeleteLeastSignificantVehicle(true);
		MAv4 position = virtualVehicle->GetPosition();
		MAreal heading = virtualVehicle->GetHeading();
		MAv4 velocity = virtualVehicle->GetVelocity();
		piVehicle = this->CreateChaseVehicle(position, heading, velocity, false, patrolVehicle->m_bIsSecondaryVehicleType);
		failureCount = (uint8)(failureCount - 1);
		if (piVehicle.m_pPointer != nullptr) break;
		if (failureCount == 0) break;
	}
	if (piVehicle.m_pPointer == nullptr) return piVehicle;
	piVehicle.m_pPointer->RestoreDamage(virtualVehicle->GetDamageBufferPtr());
	patrolVehicle->m_piVehicle.m_pPointer = piVehicle.m_pPointer;
	if (patrolVehicle->m_piVehicleDriver.m_pPointer != nullptr)
		this->SwitchPatrolCharacterToFullCharacter(patrolVehicle->m_piVehicleDriver);
	if (patrolVehicle->m_piVehiclePassenger.m_pPointer != nullptr)
		this->SwitchPatrolCharacterToFullCharacter(patrolVehicle->m_piVehiclePassenger);
	return piVehicle;
}

// 0x13b990 AIFelonySystemPatrolDataClass::SwitchPatrolVehicleToVirtualVehicle
bool AIFelonySystemPatrolDataClass::SwitchPatrolVehicleToVirtualVehicle(struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ inPatrolVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piVehicle;
  CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ CVar1;
  CAutoPtr_IVehicle_int_ piVehicle;
  
  piVehicle.m_pPointer = ((inPatrolVehicle.m_pPointer)->m_piVehicle).m_pPointer;
  if (piVehicle.m_pPointer != (IVehicle *)0x0) {
    CVar1.m_pPointer = ((inPatrolVehicle.m_pPointer)->m_piVehicleDriver).m_pPointer;
    if (CVar1.m_pPointer == (AIFelonySystemPatrolCharacterClass *)0x0) {
      CVar1.m_pPointer = ((inPatrolVehicle.m_pPointer)->m_piVehiclePassenger).m_pPointer;
    }
    else {
      this->SwitchPatrolCharacterToVirtualCharacter(CVar1);
      this->RegisterChasePursuer(CAutoPtr_AIChasePursuerClass_int_{(decltype(CAutoPtr_AIChasePursuerClass_int_::m_pPointer))(((CVar1.m_pPointer)->m_theChasePurser).m_pPointer)});
      (CVar1.m_pPointer)->m_eStatus = E_PCS_DRIVING;
      CVar1.m_pPointer = ((inPatrolVehicle.m_pPointer)->m_piVehiclePassenger).m_pPointer;
    }
    if (CVar1.m_pPointer != (AIFelonySystemPatrolCharacterClass *)0x0) {
      this->SwitchPatrolCharacterToVirtualCharacter(CVar1);
      (CVar1.m_pPointer)->m_eStatus = E_PCS_PASSENGER;
    }
    ((inPatrolVehicle.m_pPointer)->m_piVehicle).m_pPointer = (IVehicle *)0x0;
    this->DeleteChaseVehicle(piVehicle);
  }
  return true;
}

// 0x13ba28 AIFelonySystemPatrolDataClass::IsPositionWithinDistance
bool AIFelonySystemPatrolDataClass::IsPositionWithinDistance(MAv2ref position, MAreal objectRadius, MAreal maxDistance) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 spoolManagerNumberOfSpoolCentres;
	// uint32 spoolManagerSpoolCentreIndex;
	// struct CAutoPtr_SpoolCentre_int_ spoolCentreAutoPtr;
	// MAreal maximumDistance;
	// struct MAv2 spoolCentrePosition;
	// struct MAv2 spoolCentrePositionToPosition;
	// struct MAv2 result;
	SpoolManager *spoolManager = (SpoolManager *)_7hamster_g_aSingletons[ESingletonType_SpoolManager];
	unsigned int spoolManagerNumberOfSpoolCentres = spoolManager->spoolManagerNumberOfSpoolCentres();
	for (unsigned int spoolManagerSpoolCentreIndex = 0; spoolManagerSpoolCentreIndex < spoolManagerNumberOfSpoolCentres;
		 spoolManagerSpoolCentreIndex++) {
		MAreal maximumDistance = maxDistance - objectRadius;
		CAutoPtr_SpoolCentre_int_ spoolCentreAutoPtr = spoolManager->spoolManagerSpoolCentre(spoolManagerSpoolCentreIndex);
		if (0.0f < maximumDistance) {
			MAv2 spoolCentrePosition = spoolCentreAutoPtr.m_pPointer->GetSpoolCentre();
			float dy = position.m_Vector.v[1] - spoolCentrePosition.m_Vector.v[1];
			float dx = position.m_Vector.v[0] - spoolCentrePosition.m_Vector.v[0];
			if (dx * dx + dy * dy < maximumDistance * maximumDistance) return true;
		}
	}
	return false;
}

// 0x13bb40 AIFelonySystemPatrolDataClass::AddPatrolCharactersToMinimap
void AIFelonySystemPatrolDataClass::AddPatrolCharactersToMinimap() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 copStatus;
	// int32 copStatus2;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolCharacterClass_int__10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct SMapItem item;
	CGameOverlayManager *gameOverlayManager = (CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager];
	// the PS2 calls COverheadMap::AddItem on the IOverheadMapSetup pointer as is
	COverheadMap *overheadMap = reinterpret_cast<COverheadMap *>(gameOverlayManager->m_piOHMap.m_pPointer);
	uint32 copStatus = 0;
	if (this->m_ePatrolCarType == E_PATROLCARTYPE_COP)
		copStatus = ((IFelonyManager *)_7hamster_g_aSingletons[ESingletonType_FelonyManager])->GetCopAlertStatus() == 1;
	fixed_list_node_pointers *end = &this->m_PatrolCharacterList.m_end;
	for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
		AIFelonySystemPatrolCharacterClass *patrolCharacter =
			static_cast<fixed_node_hamster__CAutoPtr_AIFelonySystemPatrolCharacterClass_int__fuz__fixed_list_node_pointers_ *>(node)->value.m_pPointer;
		if (patrolCharacter->m_bStealthModeOn) continue;
		patrolCharacterStatusEnum status = patrolCharacter->m_eStatus;
		if (status != E_PCS_DRIVING && status != E_PCS_ON_FOOT) continue;
		uint32 copStatus2 = copStatus;
		SMapItem item;
		memset(&item, 0, sizeof(item));
		item.type = EMapItem_Uninitialised;
		item.utfDescription = nullptr;
		if (status != E_PCS_DRIVING) copStatus2 |= 2;
		AIChasePursuerClass *pursuer = patrolCharacter->m_theChasePurser.m_pPointer;
		item.position = pursuer->GetPursuerPosition();
		item.orientation = pursuer->GetPursuerHeading();
		if (this->m_ePatrolCarType == E_PATROLCARTYPE_COP) {
			item.subItem.cop_goon.status = copStatus2;
			item.type = EMapItem_CopCar;
		} else {
			item.type = EMapItem_GoonCar;
			item.subItem.cop_goon.status = copStatus2 | 1;
		}
		overheadMap->AddItem(item);
	}
}

// 0x13bc88 AIFelonySystemPatrolDataClass::Notify
void AIFelonySystemPatrolDataClass::Notify(ENotification eNotification, EDetails eDetails, struct CAutoPtr_ICharacter_int_ pCharacter, EVehicleDoor eDoor) {
  switch(eNotification) {
  case ENotification_StartedAttemptingToGetIn:
    this->Notify_StartedAttemptingToGetIn(CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))(pCharacter.m_pPointer)}, eDoor, eDetails);
    break;
  case ENotification_StartedGettingIn:
    this->Notify_StartedGettingIn(CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))(pCharacter.m_pPointer)}, eDoor, eDetails);
    break;
  case ENotification_StartedGettingOut:
    this->Notify_StartedGettingOut(CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))(pCharacter.m_pPointer)}, eDoor, eDetails);
    break;
  case ENotification_InVehicle:
    this->Notify_InVehicle(CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))(pCharacter.m_pPointer)}, eDoor, eDetails);
    break;
  case ENotification_OutOfVehicle:
    this->Notify_OutOfVehicle(CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))(pCharacter.m_pPointer)}, eDoor, eDetails);
  default:
  }
  return;
}

// 0x13bd30 AIFelonySystemPatrolDataClass::Notify_InVehicle
void AIFelonySystemPatrolDataClass::Notify_InVehicle(struct CAutoPtr_CCharacter_int_ pCharacter, EVehicleDoor eDoor, EDetails eDetails) {
	// locals in the PS2 build (incl. inlined callees):
	// EDetails e;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ thePatrolCharacter;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ thePatrolVehicle;
	if (eDetails != 0 && eDetails != 1) return;
	CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ thePatrolCharacter = this->GetPatrolCharacter(pCharacter);
	CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ thePatrolVehicle = this->GetPatrolVehicle(pCharacter.m_pPointer->GetVehicle());
	AIFelonySystemPatrolCharacterClass *patrolCharacter = thePatrolCharacter.m_pPointer;
	AIFelonySystemPatrolVehicleClass *patrolVehicle = thePatrolVehicle.m_pPointer;
	patrolCharacter->m_piPatrolVehicle.m_pPointer = patrolVehicle;
	if (eDoor == 0)
		patrolVehicle->m_piVehicleDriver.m_pPointer = patrolCharacter;
	else
		patrolVehicle->m_piVehiclePassenger.m_pPointer = patrolCharacter;
	if (eDetails == 0) {
		// inlined AIChasePursuerClass "become character"
		AIChasePursuerClass *pursuer = patrolCharacter->m_theChasePurser.m_pPointer;
		PursuerTypeEnum previousType = pursuer->ePursuerType;
		pursuer->m_piPursuerCharacter.m_pPointer = pCharacter.m_pPointer;
		if (previousType == E_PURSUERTYPE_VIRTUAL_VEHICLE) {
			CAutoPtr_AIChasePursuerClass_int_ pursuerPtr;
			pursuerPtr.m_pPointer = pursuer;
			patrolCopCarAIManager()->Notify_PursuerBecomingCharacter(pursuerPtr, pursuer->eChaseCarType);
			pursuer->m_piPursuerVirtualVehicle.m_pPointer = nullptr;
		}
		pursuer->ePursuerType = E_PURSUERTYPE_CHARACTER;
		pursuer->m_ui8StepsSinceDevirtualisationCountdown = 0x78;
		CAutoPtr_AIChasePursuerClass_int_ registerPursuer;
		registerPursuer.m_pPointer = patrolCharacter->m_theChasePurser.m_pPointer;
		patrolCopCarAIManager()->RegisterChasePursuer(registerPursuer, (AIFelonySystemChaseCarTypeEnum)this->m_ePatrolCarType);
		static_cast<IVehicleInteractions *>(pCharacter.m_pPointer->GetVehicle().m_pPointer)->SetPhysicsPriority((eVehiclePriority)eVehicleControlCivAICruising);
		static_cast<IVehicleInteractions *>(pCharacter.m_pPointer->GetVehicle().m_pPointer)->SetRenderingPriority((eVehiclePriority)eVehicleControlCivAICruising);
		CAutoPtr_IVehicle_int_ vehicle;
		vehicle.m_pPointer = patrolVehicle->m_piVehicle.m_pPointer;
		Driver4__Class *driver4 = AI__Game__driver4Ptr();
		AIManagerAICivilianCarManagerAddVehicle(vehicle, 0x1e22b, false, true, driver4->m_AIAtlas);
		patrolCharacter->m_eStatus = E_PCS_DRIVING;
	} else {
		patrolCharacter->m_eStatus = E_PCS_PASSENGER;
	}
	MovingObjectManagerElementClass element;
	element.m_type = MovingObjectManagerTypeCharacter;
	element.m_ptr.m_pPointer = (IMovingObject *)pCharacter.m_pPointer;
	patrolMovingObjectManager()->removeMovingObject(element);
	patrolCharacter->m_bIsEnteringVehicle = false;
}

// 0x13bf08 AIFelonySystemPatrolDataClass::Notify_StartedGettingOut
void AIFelonySystemPatrolDataClass::Notify_StartedGettingOut(struct CAutoPtr_CCharacter_int_ pCharacter, EVehicleDoor unused1, EDetails unused2) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ thePatrolCharacter;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ thePatrolVehicle;
	// AIFelonySystemChaseCarTypeEnum chaseCarType;
	CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ thePatrolCharacter = this->GetPatrolCharacter(pCharacter);
	CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ thePatrolVehicle = this->GetPatrolVehicle(pCharacter.m_pPointer->GetVehicle());
	AIFelonySystemPatrolCharacterClass *patrolCharacter = thePatrolCharacter.m_pPointer;
	AIFelonySystemPatrolVehicleClass *patrolVehicle = thePatrolVehicle.m_pPointer;
	if (patrolCharacter->m_eStatus == E_PCS_DRIVING) {
		AIFelonySystemChaseCarTypeEnum chaseCarType = (AIFelonySystemChaseCarTypeEnum)this->m_ePatrolCarType;
		CAutoPtr_AIChasePursuerClass_int_ pursuer;
		pursuer.m_pPointer = patrolCharacter->m_theChasePurser.m_pPointer;
		ICopCarAIManager *copCarAIManager = patrolCopCarAIManager();
		copCarAIManager->RemoveVehicleFromPursuit(pursuer, chaseCarType);
		copCarAIManager->UnregisterChasePursuer(pursuer, chaseCarType);
		AIManagerAICivilianCarManagerRemoveVehicle(patrolVehicle->m_piVehicle);
		static_cast<IVehicleInteractions *>(patrolVehicle->m_piVehicle.m_pPointer)->SetPhysicsPriority((eVehiclePriority)8);
		static_cast<IVehicleInteractions *>(patrolVehicle->m_piVehicle.m_pPointer)->SetRenderingPriority((eVehiclePriority)8);
		AIFelonySystemPatrolCharacterClass *passenger = patrolVehicle->m_piVehiclePassenger.m_pPointer;
		bool passengerGetsOut = false;
		if (passenger != nullptr) {
			if (!passenger->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer->IsDead())
				passengerGetsOut = !passenger->m_bIsExitingVehicle;
		}
		if (passengerGetsOut) {
			passenger->m_bIsExitingVehicle = true;
			CCharacter *passengerCharacter = passenger->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
			MovingObjectManagerElementClass element;
			element.m_type = MovingObjectManagerTypeCharacter;
			element.m_ptr.m_pPointer = (IMovingObject *)passengerCharacter;
			patrolMovingObjectManager()->addMovingObject(element);
			_Q22AI3Cop_manager.characterGetOutOfVehicle(*passengerCharacter);
			_Q22AI3Cop_manager.characterSetNoFelon(*passengerCharacter);
		}
	}
	patrolCharacter->m_bIsExitingVehicle = true;
	patrolCharacter->m_eStatus = E_PCS_ON_FOOT;
}

// 0x13c0d0 AIFelonySystemPatrolDataClass::Notify_OutOfVehicle
void AIFelonySystemPatrolDataClass::Notify_OutOfVehicle(struct CAutoPtr_CCharacter_int_ pCharacter, EVehicleDoor unused1, EDetails eDetails) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ thePatrolCharacter;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ thePatrolVehicle;
  CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ patrolCharacter;
  CAutoPtr_IVehicle_int_ inVehicle;
  CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ patrolVehicle;
  
  patrolCharacter = this->GetPatrolCharacter(pCharacter);
  if (eDetails == 1) {
    (patrolCharacter.m_pPointer)->m_bIsEnteringVehicle = false;
  }
  else {
    inVehicle = ((pCharacter.m_pPointer))->GetVehicle();
    patrolVehicle = this->GetPatrolVehicle(inVehicle);
    if (patrolCharacter.m_pPointer == ((patrolVehicle.m_pPointer)->m_piVehicleDriver).m_pPointer) {
      ((patrolVehicle.m_pPointer)->m_piVehicleDriver).m_pPointer = (AIFelonySystemPatrolCharacterClass *)0x0
      ;
    }
    else {
      if (patrolCharacter.m_pPointer != ((patrolVehicle.m_pPointer)->m_piVehiclePassenger).m_pPointer) {
        (patrolCharacter.m_pPointer)->m_bIsExitingVehicle = false;
        return;
      }
      ((patrolVehicle.m_pPointer)->m_piVehiclePassenger).m_pPointer =
           (AIFelonySystemPatrolCharacterClass *)0x0;
    }
    ((patrolCharacter.m_pPointer)->m_piPatrolVehicle).m_pPointer = nullptr;
    (patrolCharacter.m_pPointer)->m_bIsExitingVehicle = false;
  }
  return;
}

// 0x13c2c0 AIFelonySystemPatrolDataClass::Initialise
void AIFelonySystemPatrolDataClass::Initialise(ECharacterRoles inChaseCarCharacterRole, MAreal inChaseCarPatrolDensity, uint8 inChaseCarMaxChasers, MAreal inChaseCarArmourLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal inChaseCarPatrolDensity;
	// uint8 inChaseCarMaxChasers;
                    /* end of inlined section */
  this->m_eChaseCarCharacterRole = inChaseCarCharacterRole;
  this->m_rChaseCarArmourLevel = inChaseCarArmourLevel;
  this->m_ui8NumFullVehicles = '\0';
  this->m_ui8NumSecondaryVehicles = '\0';
  this->m_rChaseCarPatrolDensity = inChaseCarPatrolDensity;
  if (inChaseCarPatrolDensity == 0.0f) {
    this->m_i32DesiredTimeBetweenChaseCarPingIn = 1;
  }
  else {
    this->m_i32DesiredTimeBetweenChaseCarPingIn = (int)(1440.0f / inChaseCarPatrolDensity);
  }
  this->m_ui8ChaseCarMaxChasers = inChaseCarMaxChasers;
  this->m_i32TimeTillNextChaseCarPingIn = this->m_i32DesiredTimeBetweenChaseCarPingIn;
  if (5 < inChaseCarMaxChasers) {
    this->m_ui8ChaseCarMaxChasers = '\x05';
  }
  this->m_ePatrolCarType = inPatrolCarType;
  this->m_rChasePopulationSpoolOutRadiusReciprocal = 0.004761905f;
  this->m_rChasePopulationPingInRadius = 400.0f;
  this->m_rChasePopulationPingInRadiusSquared = 160000.0f;
  this->m_rChasePopulationPingInRadiusReciprocal = 0.0025f;
  this->m_rChasePopulationPingOutRadius = 430.0f;
  this->m_rChasePopulationPingOutRadiusSquared = 184900.0f;
  this->m_rChasePopulationPingOutRadiusReciprocal = 0.0023255814f;
  this->m_rChasePopulationSpoolInRadius = 200.0f;
  this->m_rChasePopulationSpoolInRadiusSquared = 40000.0f;
  this->m_rChasePopulationSpoolInRadiusReciprocal = 0.005f;
  this->m_rChasePopulationSpoolOutRadius = 210.0f;
  this->m_rChasePopulationSpoolOutRadiusSquared = 44100.0f;
  return;
}

// 0x13c3e8 AIFelonySystemPatrolDataClass::GetPatrolVehicle
struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ AIFelonySystemPatrolDataClass::GetPatrolVehicle(uint32 inPatrolVehicleIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  fixed_list_node_pointers *pfVar1;
  
  pfVar1 = (this->m_PatrolVehicleList).m_end.next;
  while( true ) {
    if (pfVar1 == &(this->m_PatrolVehicleList).m_end) {
      return CAutoPtr_AIFelonySystemPatrolVehicleClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolVehicleClass_int_::m_pPointer))((AIFelonySystemPatrolVehicleClass *)0x0)}
      ;
    }
    if (inPatrolVehicleIndex == 0) break;
    pfVar1 = pfVar1->next;
    inPatrolVehicleIndex = inPatrolVehicleIndex - 1;
  }
  return CAutoPtr_AIFelonySystemPatrolVehicleClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolVehicleClass_int_::m_pPointer))((AIFelonySystemPatrolVehicleClass *)pfVar1[1].prev)};
}

// 0x13c418 AIFelonySystemPatrolDataClass::GetChaseHelicopter
struct CAutoPtr_AIHelicopterClass_int_ AIFelonySystemPatrolDataClass::GetChaseHelicopter(uint32 inChaseHelicopterIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIHelicopterClass_int__1_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
  fixed_list_node_pointers *pfVar1;
  
  pfVar1 = (this->m_ChaseHelicopterList).m_end.next;
  while( true ) {
    if (pfVar1 == &(this->m_ChaseHelicopterList).m_end) {
      return CAutoPtr_AIHelicopterClass_int_{(decltype(CAutoPtr_AIHelicopterClass_int_::m_pPointer))((AIHelicopterClass *)0x0)};
    }
    if (inChaseHelicopterIndex == 0) break;
    pfVar1 = pfVar1->next;
    inChaseHelicopterIndex = inChaseHelicopterIndex - 1;
  }
  return CAutoPtr_AIHelicopterClass_int_{(decltype(CAutoPtr_AIHelicopterClass_int_::m_pPointer))((AIHelicopterClass *)pfVar1[1].prev)};
}

// 0x13c460 AIFelonySystemPatrolDataClass::CreateEmptyPatrolVehicle
struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ AIFelonySystemPatrolDataClass::CreateEmptyPatrolVehicle(struct MAv4 &inPosition, MAreal inHeading, bool inSnapToTerrain, bool inUseSecondaryVehicleType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piChaseVehicle;
	// uint128_t t1;
	// uint128_t t2;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ piPatrolVehicle;
	// bool inIsSecondaryVehicleType;
	auto *inPosition__p = &inPosition;
  unsigned __int128 auVar1;
  CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ CVar2;
  CAutoPtr_IVehicle_int_ piChaseVehicle;
  
                    /* end of inlined section */
  AP_LNSET<8,8>(auVar1, 0);
  AP_LNSET<0,8>(auVar1, SUB168(ZEXT416(0x3f800000),0) << 0x20);
  piChaseVehicle =
       this->CreateChaseVehicle(AP_VEC<MAv4ref>(*&inPosition__p->m_Vector), inHeading, AP_VEC<MAv4ref>((auVar1 << 0x40)), inSnapToTerrain, inUseSecondaryVehicleType);
  if (piChaseVehicle.m_pPointer != (IVehicle *)0x0) {
    CVar2 = this->CreatePatrolVehicle(piChaseVehicle);
    if (CVar2.m_pPointer != (AIFelonySystemPatrolVehicleClass *)0x0) {
      (CVar2.m_pPointer)->m_bIsSecondaryVehicleType = inUseSecondaryVehicleType;
      if (inUseSecondaryVehicleType) {
        this->m_ui8NumSecondaryVehicles = this->m_ui8NumSecondaryVehicles + '\x01';
      }
      return CAutoPtr_AIFelonySystemPatrolVehicleClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolVehicleClass_int_::m_pPointer))(CVar2.m_pPointer)};
    }
    this->DeleteChaseVehicle(piChaseVehicle);
  }
  return CAutoPtr_AIFelonySystemPatrolVehicleClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolVehicleClass_int_::m_pPointer))((AIFelonySystemPatrolVehicleClass *)0x0)};
}

// 0x13c508 AIFelonySystemPatrolDataClass::DeleteAllPatrolCharacters
void AIFelonySystemPatrolDataClass::DeleteAllPatrolCharacters() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piCurrentPatrolCharacter;
  CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piCurrentPatrolCharacter;
  
                    /* end of inlined section */
  while( true ) {
    piCurrentPatrolCharacter = this->GetPatrolCharacter(0);
    if ((this->m_PatrolCharacterList).m_allocator.m_size == 0) break;
    this->DeletePatrolCharacterOnFoot(piCurrentPatrolCharacter);
  }
  return;
}

// 0x13c560 AIFelonySystemPatrolDataClass::RegisterChasePursuer
bool AIFelonySystemPatrolDataClass::RegisterChasePursuer(struct CAutoPtr_AIChasePursuerClass_int_ inChasePursuer) {
	// locals in the PS2 build (incl. inlined callees):
	// AIFelonySystemChaseCarTypeEnum chaseCarType;
	return patrolCopCarAIManager()->RegisterChasePursuer(inChasePursuer, (AIFelonySystemChaseCarTypeEnum)this->m_ePatrolCarType);
}

// 0x13c598 AIFelonySystemPatrolDataClass::UnregisterChasePursuer
void AIFelonySystemPatrolDataClass::UnregisterChasePursuer(struct CAutoPtr_AIChasePursuerClass_int_ inChasePursuer) {
	// locals in the PS2 build (incl. inlined callees):
	// AIFelonySystemChaseCarTypeEnum chaseCarType;
	ICopCarAIManager *copCarAIManager = patrolCopCarAIManager();
	AIFelonySystemChaseCarTypeEnum chaseCarType = (AIFelonySystemChaseCarTypeEnum)this->m_ePatrolCarType;
	copCarAIManager->RemoveVehicleFromPursuit(inChasePursuer, chaseCarType);
	copCarAIManager->UnregisterChasePursuer(inChasePursuer, chaseCarType);
}

// 0x13c608 AIFelonySystemPatrolDataClass::Notify_StartedAttemptingToGetIn
void AIFelonySystemPatrolDataClass::Notify_StartedAttemptingToGetIn(struct CAutoPtr_CCharacter_int_ unused0, EVehicleDoor unused1, EDetails eDetails) {
	// empty in original
	(void)unused0; (void)unused1; (void)eDetails;
}

// 0x13c610 AIFelonySystemPatrolDataClass::Notify_StartedGettingIn
void AIFelonySystemPatrolDataClass::Notify_StartedGettingIn(struct CAutoPtr_CCharacter_int_ pCharacter, EVehicleDoor eDoor, EDetails eDetails) {
  CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ patrolCharacter;
  
  patrolCharacter = this->GetPatrolCharacter(pCharacter);
  (patrolCharacter.m_pPointer)->m_bIsEnteringVehicle = true;
  return;
}

