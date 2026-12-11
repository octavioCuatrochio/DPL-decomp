// STATUS: PORTED (Suspect::step: the 15 padding bytes of each satellite element are PS2 stack garbage, written as 0; 0x42cd40 initial min distance assumed FLT_MAX)
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/Cop/Felon/AICopFelon.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Cop/Felon/AICopFelon.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include "fuz_inline.h"
#include <string.h>

// 0x148438 AI::Cop::Felon::Anonymous::Class::addCharacter
void AI__Cop__Felon__Anonymous__Class::addCharacter(struct AI__Cop__Character__Class &character) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_const_AI__Cop__Character__Class___fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_const_AI__Cop__Character__Class___fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  if ((this->m_characterPtrList).m_allocator.m_size < 8) {
    pfVar1 = (this->m_characterPtrList).m_allocator.m_next_free;
    if ((this->m_characterPtrList).m_allocator.m_num_freed == 0) {
      pfVar1[1].prev = (fixed_list_node_pointers *)(&character);
      (this->m_characterPtrList).m_allocator.m_next_free =
           (fixed_list_node_pointers *)&pfVar1[1].next;
    }
    else {
      pfVar2 = ((this->m_characterPtrList).m_allocator.m_next_free)->prev;
      pfVar1[1].prev = (fixed_list_node_pointers *)(&character);
      (this->m_characterPtrList).m_allocator.m_next_free = pfVar2;
      (this->m_characterPtrList).m_allocator.m_num_freed =
           (this->m_characterPtrList).m_allocator.m_num_freed - 1;
    }
    pfVar2 = (this->m_characterPtrList).m_end.prev;
    (this->m_characterPtrList).m_allocator.m_size =
         (this->m_characterPtrList).m_allocator.m_size + 1;
    pfVar1->prev = pfVar2;
    pfVar1->next = &(this->m_characterPtrList).m_end;
    ((this->m_characterPtrList).m_end.prev)->next = pfVar1;
    (this->m_characterPtrList).m_end.prev = pfVar1;
  }
  return;
}

// 0x1484b0 AI::Cop::Felon::Suspect::CharacterData::Class::step
void AI__Cop__Felon__Suspect__CharacterData__Class::step(struct MAv4 &felonPosition, VectorClass &satelliteVector) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 cCharacterPosition;
	// struct Class__67_31526 *closestUnassignedSatelliteVectorIterator;
	// float closestUnassignedSatelliteDistanceSquared;
	// struct Class__67_31526 *endSatelliteVectorIterator;
	// size_t index;
	// struct Class__67_31526 *satelliteVectorIterator;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	struct CCharacter *cCharacter = this->m_characterPtr->m_cCharacterPtr;
	float health = cCharacter->GetHealth();
	float *out = AP_F4(this->m_satellitePosition.m_Vector);
	if (vu0_from_bits(0x3727c5acu) < health) {
		struct MAv4 cCharacterPosition = cCharacter->GetPosition();
		const float *cp = AP_F4(cCharacterPosition.m_Vector);
		uint8_t *base = (uint8_t *)&satelliteVector.m_array[0];
		uint8_t *end = base + (uint32)satelliteVector.m_size * 0x20;
		uint8_t *closest = end;
		float closestDistanceSquared = 0.0f;
		for (uint8_t *it = base; it != end; it += 0x20) {
			if (it[0x10] != 0) continue;
			const float *sp = (const float *)it;
			float d0 = vu0_sub(sp[0], cp[0]);
			float d1 = vu0_sub(sp[1], cp[1]);
			float d2 = vu0_sub(sp[2], cp[2]);
			float d3 = vu0_sub(sp[3], cp[3]);
			float dist = vu0_mul(d0, d0);
			dist = vu0_add(dist, vu0_mul(d1, d1));
			dist = vu0_add(dist, vu0_mul(d2, d2));
			dist = vu0_add(dist, vu0_mul(d3, d3));
			if (end == closest || dist < closestDistanceSquared) {
				closestDistanceSquared = dist;
				closest = it;
			}
		}
		// PS2: when no unassigned satellite is left, closest == end and the element past the last one is used
		const float *cs = (const float *)closest;
		float v0 = cs[0], v1 = cs[1], v2 = cs[2], v3 = cs[3];
		closest[0x10] = 1;
		out[0] = v0; out[1] = v1; out[2] = v2; out[3] = v3;
	} else {
		out[0] = 0.0f; out[1] = 0.0f; out[2] = 0.0f; out[3] = 1.0f;
	}
}

// 0x1485f8 AI::Cop::Felon::Suspect::Class::addCharacter
void AI__Cop__Felon__Suspect__Class::addCharacter(struct AI__Cop__Character__Class &character, struct HamsterRandomClass &hamsterRandom) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct HamsterRandomClass &hamsterRandom;
	// struct AI__Cop__Character__Class &character;
	if (this->m_characterDataList.m_allocator.m_size < 10) {
		uint32 rnd = fuz_inline::hamster_uint32(hamsterRandom);   // inlined asUint32
		struct AI__Cop__Felon__Suspect__CharacterData__Class data;
		memset(&data, 0, sizeof(data));
		float *sp = AP_F4(data.m_satellitePosition.m_Vector);
		sp[0] = 0.0f; sp[1] = 0.0f; sp[2] = 0.0f; sp[3] = 1.0f;
		data.m_satelliteRadius = (float)rnd * vu0_from_bits(0x2f800000u) * 6.0f + 1.0f;
		data.m_characterPtr = &character;
		this->m_characterDataList.push_back(data);
	}
}

// 0x148710 AI::Cop::Felon::Suspect::Class::arrestOpportunity
bool AI__Cop__Felon__Suspect__Class::arrestOpportunity() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_CCharacter_int_ cCharacterPtr;
	struct CCharacter *cCharacter = this->m_felonySystemChaseStatusPtr->m_theChaseTarget.m_pPointer->m_piTargetCharacter.m_pPointer;
	bool opportunity = false;
	if (!cCharacter->IsWeaponDrawn() && !cCharacter->IsMeleeing() && !this->m_everMeleed) {
		if (cCharacter->GetVehicle__c().m_pPointer == nullptr) {
			if (cCharacter->GetEnteringVehicle__c().m_pPointer == nullptr && this->m_numberOfWarnSteps == 0) {
				opportunity = cCharacter->GetRole() == eCharacterRole_Player;
			}
		}
	}
	if (!opportunity) return false;
	float speed = cCharacter->GetSpeed();
	float dashSpeed = cCharacter->GetDashSpeed();
	return speed < dashSpeed * 0.8f;
}

// 0x148860 AI::Cop::Felon::Suspect::Class::step
void AI__Cop__Felon__Suspect__Class::step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 felonPosition;
	// unsigned int numberOfAliveCharacters;
	// VectorClass satelliteVector;
	// float minimumCharacterToFelonDistanceSquared;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__CharacterData__Class_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ characterDataListIterator;
	// size_t size;
	// float angle;
	// float angleIncrement;
	// MAreal result;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__CharacterData__Class_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ characterDataListIterator;
	struct CCharacter *cCharacter = this->m_felonySystemChaseStatusPtr->m_theChaseTarget.m_pPointer->m_piTargetCharacter.m_pPointer;
	struct MAv4 felonPosition = cCharacter->GetPosition();
	if (cCharacter->IsMeleeing()) this->m_everMeleed = true;
	if (cCharacter->IsShooting()) {
		this->m_numberOfWarnSteps = 0;
	} else if (cCharacter->IsMeleeing()) {
		this->m_numberOfWarnSteps = 0;
	}
	using Node = fuz_inline::node_t<ListClass>;
	struct fixed_list_node_pointers *endNode = &this->m_characterDataList.m_end;
	const float aliveThreshold = vu0_from_bits(0x3727c5acu);
	uint32 numberOfAliveCharacters = 0;
	for (struct fixed_list_node_pointers *n = this->m_characterDataList.m_end.next; n != endNode; n = n->next) {
		if (aliveThreshold < fuz_inline::value<Node>(n).m_characterPtr->m_cCharacterPtr->GetHealth()) numberOfAliveCharacters++;
	}
	VectorClass &satelliteVector = AI__Cop__Felon__Suspect__Class__step__satelliteVector;
	if (AI__Cop__Felon__Suspect__Class__step__satelliteVector__guard == 0) {
		AI__Cop__Felon__Suspect__Class__step__satelliteVector__guard = 1;
		satelliteVector.m_size = 0;
		atexit(__tcf_0);
	}
	satelliteVector.m_size = 0;   // clear() (the element destructors are empty)
	float minimumCharacterToFelonDistanceSquared = vu0_from_bits(0x7f7fffffu);   // DAT_0042cd40: large initial value
	if (numberOfAliveCharacters != 0) {
		float angleIncrement = vu0_from_bits(0x40c90fdbu) / (float)numberOfAliveCharacters;
		float angle = this->m_satelliteInitialAngle;
		for (struct fixed_list_node_pointers *n = this->m_characterDataList.m_end.next; n != endNode; n = n->next) {
			struct AI__Cop__Felon__Suspect__CharacterData__Class &data = fuz_inline::value<Node>(n);
			struct CCharacter *character = data.m_characterPtr->m_cCharacterPtr;
			if (!(aliveThreshold < character->GetHealth())) continue;
			struct MAv4 cp = character->GetPosition();
			const float *c = AP_F4(cp.m_Vector);
			const float *f = AP_F4(felonPosition.m_Vector);
			float d0 = vu0_sub(f[0], c[0]);
			float d1 = vu0_sub(f[1], c[1]);
			float d2 = vu0_sub(f[2], c[2]);
			float d3 = vu0_sub(f[3], c[3]);
			float dist = vu0_mul(d0, d0);
			dist = vu0_add(dist, vu0_mul(d1, d1));
			dist = vu0_add(dist, vu0_mul(d2, d2));
			dist = vu0_add(dist, vu0_mul(d3, d3));
			if (dist < minimumCharacterToFelonDistanceSquared) minimumCharacterToFelonDistanceSquared = dist;
			float sinAngle = vu0_sin(angle);
			float cosAngle = vu0_cos(angle);
			sinAngle = sinAngle * data.m_satelliteRadius;
			cosAngle = cosAngle * data.m_satelliteRadius;
			angle = angle + angleIncrement;
			uint8_t *element = (uint8_t *)&satelliteVector.m_array[0] + (uint32)satelliteVector.m_size * 0x20;
			memset(element + 0x10, 0, 16);   // flag "assigned" = false (rest of the 16 bytes: stack garbage on the PS2)
			float *ep = (float *)element;
			ep[0] = vu0_add(f[0], sinAngle);
			ep[1] = vu0_add(f[1], 0.0f);
			ep[2] = vu0_add(f[2], cosAngle);
			ep[3] = vu0_add(f[3], 0.0f);
			satelliteVector.m_size = satelliteVector.m_size + 1;
		}
	}
	if (minimumCharacterToFelonDistanceSquared < 256.0f) {
		if (this->m_numberOfWarnSteps != 0) this->m_numberOfWarnSteps = this->m_numberOfWarnSteps - 1;
	}
	for (struct fixed_list_node_pointers *n = this->m_characterDataList.m_end.next; n != endNode; n = n->next) {
		fuz_inline::value<Node>(n).step(felonPosition, satelliteVector);
	}
}

// 0x148d28 AI::Cop::Felon::Anonymous::Class::Class
AI__Cop__Felon__Anonymous__Class::AI__Cop__Felon__Anonymous__Class(struct MAv4 &position, struct AI__Cop__Character__Class &character) {
	auto *position__p = &position;
	auto *character__p = &character;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  fixed_list_node_pointers *pfVar5;
  
                    /* end of inlined section */
  pfVar5 = &(this->m_characterPtrList).m_end;
  fVar1 = AP_F4(position__p->m_Vector)[0];
  fVar2 = AP_F4(position__p->m_Vector)[1];
  fVar3 = AP_F4(position__p->m_Vector)[2];
  fVar4 = AP_F4(position__p->m_Vector)[3];
  (this->m_characterPtrList).m_allocator.m_num_freed = 0;
  (this->m_characterPtrList).m_allocator.m_size = 0;
  AP_F4((this->m_position).m_Vector)[0] = fVar1;
  AP_F4((this->m_position).m_Vector)[1] = fVar2;
  AP_F4((this->m_position).m_Vector)[2] = fVar3;
  AP_F4((this->m_position).m_Vector)[3] = fVar4;
  (this->m_characterPtrList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_characterPtrList;
  (this->m_characterPtrList).m_end.prev = pfVar5;
  (this->m_characterPtrList).m_end.next = pfVar5;
  this->addCharacter(*(character__p));
}

// 0x148d78 AI::Cop::Felon::Anonymous::Class::removeCharacter
void AI__Cop__Felon__Anonymous__Class::removeCharacter(struct AI__Cop__Character__Class &character) {
	auto *character__p = &character;
  AI__Cop__Character__Class *apCStack_20 [4];
  
  apCStack_20[0] = character__p;
  ((fuz__fixed_list_AI__Cop__Character__Class____8__ri__fuz_container_failure_policy_ *)(&this->m_characterPtrList))->fuz__fixed_list_AI__Cop__Character__Class____8__ri__fuz_container_failure_policy_::remove((apCStack_20)[0]);
  return;
}

// 0x148da8 AI::Cop::Felon::Suspect::cCharacter
struct CCharacter &AI__Cop__Felon__Suspect__cCharacter(struct FelonySystemChaseStatusClass &felonySystemChaseStatus) {
	auto *felonySystemChaseStatus__p = &felonySystemChaseStatus;
  return *((((felonySystemChaseStatus__p->m_theChaseTarget).m_pPointer)->m_piTargetCharacter).m_pPointer);
}

// 0x148db8 AI::Cop::Felon::Suspect::relevantFelonLevel
float AI__Cop__Felon__Suspect__relevantFelonLevel(struct FelonySystemChaseStatusClass &felonySystemChaseStatus) {
  if (felonySystemChaseStatus.m_bRelevantFelonyLevelIsVehicles == false) {
    return felonySystemChaseStatus.m_rVehicleFelonyLevel +
           felonySystemChaseStatus.m_rWeaponFelonyLevel;
  }
  return felonySystemChaseStatus.m_rCurrentVehiclesFelonyLevel;
}

// 0x148dd8 AI::Cop::Felon::Suspect::Class::Class
AI__Cop__Felon__Suspect__Class::AI__Cop__Felon__Suspect__Class(struct HamsterRandomClass &hamsterRandom, struct FelonySystemChaseStatusClass &felonySystemChaseStatus, struct AI__Cop__Character__Class &character) {
	auto *hamsterRandom__p = &hamsterRandom;
	auto *felonySystemChaseStatus__p = &felonySystemChaseStatus;
	auto *character__p = &character;
  fixed_list_node_pointers *pfVar1;
  int iVar2;
  
  pfVar1 = &(this->m_characterDataList).m_end;
  this->m_felonySystemChaseStatusPtr = felonySystemChaseStatus__p;
  (this->m_characterDataList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_characterDataList;
  (this->m_characterDataList).m_end.prev = pfVar1;
  (this->m_characterDataList).m_end.next = pfVar1;
  (this->m_characterDataList).m_allocator.m_num_freed = 0;
  (this->m_characterDataList).m_allocator.m_size = 0;
  iVar2 = 0x10;
  if (hamsterRandom__p->m_index != 0) {
    iVar2 = hamsterRandom__p->m_index + -1;
  }
  hamsterRandom__p->m_index = iVar2;
  hamsterRandom__p->m_state[iVar2] =
       hamsterRandom__p->m_state[iVar2] + hamsterRandom__p->m_state[(iVar2 + 5) % 0x11];
  this->m_satelliteInitialAngle =
       (float)(uint)hamsterRandom__p->m_state[hamsterRandom__p->m_index] * 2.3283064e-10f * 6.2831855f;
  this->m_everMeleed = false;
  this->m_numberOfWarnSteps = 300;
  this->addCharacter(*(character__p), *(hamsterRandom__p));
}

// 0x148ef0 AI::Cop::Felon::Suspect::Class::removeCharacter
void AI__Cop__Felon__Suspect__Class::removeCharacter(struct AI__Cop__Character__Class &character) {
	struct SameCharacterClass pred;
	pred.m_characterPtr = &character;
	this->m_characterDataList.remove_if(pred);
}

// 0x148f10 AI::Cop::Felon::Suspect::Class::arrest
void AI__Cop__Felon__Suspect__Class::arrest() {
	// locals in the PS2 build (incl. inlined callees):
	// struct FelonySystemChaseStatusClass &felonySystemChaseStatus;
  CCharacter *pCVar1;
  
  pCVar1 = (((this->m_felonySystemChaseStatusPtr->m_theChaseTarget).m_pPointer)->m_piTargetCharacter ).m_pPointer;
  (pCVar1)->SetArrested();
  return;
}

// 0x148f48 __tcf_0
// same signature as 0x113370 (__tcf_0): GCC emits several copies of ctors/dtors; port it once there.

