// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Ai/Cop/AICop.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Cop/AICop.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x144000 AI::Cop::Class::Class
AI__Cop__Class::AI__Cop__Class(struct time &someDifferentTime) {
	// the three fixed_lists start empty (inlined fixed_list ctors)
	m_characterList.m_allocator.m_num_freed = 0;
	m_characterList.m_allocator.m_size = 0;
	m_characterList.m_allocator.m_next_free = (struct fixed_list_node_pointers *)&m_characterList.m_allocator.m_array[0];
	m_felonAnonymousList.m_allocator.m_num_freed = 0;
	m_felonAnonymousList.m_allocator.m_size = 0;
	m_felonSuspectList.m_allocator.m_num_freed = 0;
	m_felonSuspectList.m_allocator.m_size = 0;
	m_characterList.m_end.prev = &m_characterList.m_end;
	m_felonAnonymousList.m_allocator.m_next_free = (struct fixed_list_node_pointers *)&m_felonAnonymousList.m_allocator.m_array[0];
	m_felonAnonymousList.m_end.prev = &m_felonAnonymousList.m_end;
	m_felonSuspectList.m_allocator.m_next_free = (struct fixed_list_node_pointers *)&m_felonSuspectList.m_allocator.m_array[0];
	m_felonSuspectList.m_end.prev = &m_felonSuspectList.m_end;
	m_characterList.m_end.next = &m_characterList.m_end;
	m_felonAnonymousList.m_end.next = &m_felonAnonymousList.m_end;
	m_felonSuspectList.m_end.next = &m_felonSuspectList.m_end;
	m_hamsterRandom.seed(0x1e22b);
	m_numberOfStepsUntilSound = 0;
	// inlined HamsterRandomClass::seed(int) from the time since someDifferentTime (COP0 Count, subu, cvt.s.w signed)
	int elapsed = (int)((uint32)AP_COP0_COUNT() - (uint32)someDifferentTime.time_);
	uint32 value = (uint32)(int)((float)elapsed * 3.390842e-09f * 12345.0f) | 1;
	m_hamsterRandom.m_index = 0;
	for (int i = 0; i < 17; i++) {
		m_hamsterRandom.m_state[i] = (int)value;
		value = value * 0x1e0f3 + 0x23ec4e;
	}
	for (int i = 0; i < 20; i++) {
		m_hamsterRandom.asInt32();
	}
	// inlined HamsterRandomClass::asUint32
	int index = m_hamsterRandom.m_index;
	index = index != 0 ? index - 1 : 16;
	m_hamsterRandom.m_index = index;
	m_hamsterRandom.m_state[index] += m_hamsterRandom.m_state[(index + 5) % 17];
	m_numberOfStepsUntilSound = (uint32)m_hamsterRandom.m_state[m_hamsterRandom.m_index] % 0x78u + 0xf;   // divu
}

// ---- inlined helpers (std::find_if with SameCCharacterClass, fixed_list<Character::Class,48>::push_front) ----
typedef struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ CopCharacterNode;
typedef struct fixed_node_AI__Cop__Felon__Suspect__Class_fuz__fixed_list_node_pointers_ CopSuspectNode;
typedef struct fixed_node_AI__Cop__Felon__Anonymous__Class_fuz__fixed_list_node_pointers_ CopAnonymousNode;
typedef struct fixed_node_AI__Cop__Felon__Suspect__CharacterData__Class_fuz__fixed_list_node_pointers_ CopCharacterDataNode;

static struct AI__Cop__Character__Class &CopNodeValue(struct fixed_list_node_pointers *node) {
	return static_cast<CopCharacterNode *>(node)->value;
}

// std::find_if(begin, end, SameCCharacterClass(cCharacter)): the node, or &m_end
static struct fixed_list_node_pointers *CopFindCharacter(struct AI__Cop__Class *cop, struct CCharacter &cCharacter) {
	struct AI__Cop__Character__SameCCharacterClass pred;
	pred.m_cCharacterPtr = &cCharacter;
	struct fixed_list_node_pointers *node = cop->m_characterList.m_end.next;
	while (node != &cop->m_characterList.m_end && !pred(CopNodeValue(node))) {
		node = node->next;
	}
	return node;
}

// m_characterList.push_front(Character::Class(cCharacter, m_hamsterRandom, true)); nullptr when the list is full.
// The temporary's destructor is inlined on the PS2 (it only resets the CWeapon vtable): it is built in raw storage.
static struct AI__Cop__Character__Class *CopPushFrontCharacter(struct AI__Cop__Class *cop, struct CCharacter &cCharacter) {
	CharacterListClass &list = cop->m_characterList;
	if (!((uint32)list.m_allocator.m_size < 0x30)) {
		return nullptr;
	}
	alignas(16) unsigned char tempBuf[sizeof(struct AI__Cop__Character__Class)];
	// the PS2 ctor never writes m_collisionResponse.m_failedCount: the temporary's stack bytes are copied into the node; zero them (deterministic)
	memset(tempBuf, 0, sizeof(tempBuf));
	struct AI__Cop__Character__Class *temp = new (tempBuf) AI__Cop__Character__Class(cCharacter, cop->m_hamsterRandom, true);
	CopCharacterNode *node = static_cast<CopCharacterNode *>(list.m_allocator.m_next_free);
	if (list.m_allocator.m_num_freed != 0) {
		struct fixed_list_node_pointers *nextFree = node->prev;
		new (&node->value) AI__Cop__Character__Class(*temp);
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed - 1;
	} else {
		new (&node->value) AI__Cop__Character__Class(*temp);
		list.m_allocator.m_next_free = node + 1;
	}
	list.m_allocator.m_size = (uint32)list.m_allocator.m_size + 1;
	node->prev = &list.m_end;
	node->next = list.m_end.next;
	list.m_end.next->prev = node;
	list.m_end.next = node;
	return &node->value;
}

// 0x1441b8 AI::Cop::Class::characterSetWeapon
void AI__Cop__Class::characterSetWeapon(struct CCharacter &cCharacter, EWeapons weapon) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __last;
	// struct AI__Cop__Character__SameCCharacterClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	struct fixed_list_node_pointers *node = CopFindCharacter(this, cCharacter);
	if (node == &m_characterList.m_end) {
		return;
	}
	struct AI__Cop__Character__Class &character = CopNodeValue(node);
	struct WeaponData *weaponData = &((IWeaponsStore *)_7hamster_g_aSingletons[ESingletonType_WeaponsStore])->weaponData(weapon);
	// character.m_weapon = CWeapon(weaponData, 999, true, 0): an inlined temporary, Initialise'd, copied member-wise
	// (m_weapon keeps its own vtable); the temporary's destructor is inlined
	alignas(16) unsigned char buf[sizeof(CWeapon)];
	memcpy(buf, (void *)&character.m_weapon, sizeof(CWeapon));   // PC vtable pointer of a CWeapon
	CWeapon *tmp = (CWeapon *)buf;
	tmp->m_weaponData = weaponData;
	tmp->m_totalAmmo = 0;
	tmp->m_ammo = 0;
	tmp->m_bInfiniteClips = true;
	tmp->m_fireCounter = 0;
	tmp->m_accuracyCounter = 0;
	tmp->CWeapon::Initialise(weaponData, 999, true, 0);
	character.m_weapon.m_weaponData = tmp->m_weaponData;
	character.m_weapon.m_totalAmmo = tmp->m_totalAmmo;
	character.m_weapon.m_ammo = tmp->m_ammo;
	character.m_weapon.m_bInfiniteClips = tmp->m_bInfiniteClips;
	character.m_weapon.m_fireCounter = tmp->m_fireCounter;
	character.m_weapon.m_accuracyCounter = tmp->m_accuracyCounter;
}

// 0x1442f0 AI::Cop::Class::characterClearShouldArrest
void AI__Cop__Class::characterClearShouldArrest(struct CCharacter &cCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter &cCharacter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __last;
	// struct AI__Cop__Character__SameCCharacterClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	struct fixed_list_node_pointers *node = CopFindCharacter(this, cCharacter);
	if (node != &m_characterList.m_end) {
		CopNodeValue(node).m_shouldArrest = false;
	}
}

// 0x144360 AI::Cop::Class::characterGetInToVehicle
void AI__Cop__Class::characterGetInToVehicle(struct CCharacter &cCharacter, struct CAutoPtr_IVehicle_int_ vehiclePtr, EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter &cCharacter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __last;
	// struct AI__Cop__Character__SameCCharacterClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	struct fixed_list_node_pointers *node = CopFindCharacter(this, cCharacter);
	if (node != &m_characterList.m_end) {
		CopNodeValue(node).getInToVehicle(vehiclePtr, vehicleDoor);
		return;
	}
	struct AI__Cop__Character__Class *character = CopPushFrontCharacter(this, cCharacter);
	if (character != nullptr) {
		character->getInToVehicle(vehiclePtr, vehicleDoor);
	}
}

// 0x1444d0 AI::Cop::Class::characterGetOutOfVehicle
void AI__Cop__Class::characterGetOutOfVehicle(struct CCharacter &cCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter &cCharacter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __last;
	// struct AI__Cop__Character__SameCCharacterClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	struct fixed_list_node_pointers *node = CopFindCharacter(this, cCharacter);
	if (node != &m_characterList.m_end) {
		if ((int)CopNodeValue(node).m_vehicleState != 1) {
			CopNodeValue(node).getOutOfVehicle();
		}
		return;
	}
	struct AI__Cop__Character__Class *character = CopPushFrontCharacter(this, cCharacter);
	if (character != nullptr) {
		character->getOutOfVehicle();
	}
}

// 0x144628 AI::Cop::Class::characterSetNoFelon
void AI__Cop__Class::characterSetNoFelon(struct CCharacter &cCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter &cCharacter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __last;
	// struct AI__Cop__Character__SameCCharacterClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	struct fixed_list_node_pointers *node = CopFindCharacter(this, cCharacter);
	if (node != &m_characterList.m_end) {
		if ((int)CopNodeValue(node).m_state != 0) {
			disassociateCharacter(CopNodeValue(node));
		}
		return;
	}
	CopPushFrontCharacter(this, cCharacter);
}

// std::find_if(first, last, FelonAnonymousPositionApproxEqualClass(position)) (0x396170, not in dpl.h: inlined here).
// Per lane: |a - b| - max(|a + b|, 1) * 5e-6 must be negative (sign bit set) in all four lanes.
static struct fixed_list_node_pointers *CopFindAnonymousAtPosition(struct fixed_list_node_pointers *first, struct fixed_list_node_pointers *last, struct MAv4 &position) {
	float b[4];
	memcpy(b, &position.m_Vector, 16);
	const uint32 epsBits = 0x36a7c5ac;   // 5e-6
	float eps;
	memcpy(&eps, &epsBits, 4);
	for (struct fixed_list_node_pointers *node = first; node != last; node = node->next) {
		float a[4];
		memcpy(a, &static_cast<CopAnonymousNode *>(node)->value.m_position.m_Vector, 16);
		bool allNegative = true;
		for (int lane = 0; lane < 4; lane++) {
			float sum = fabsf(a[lane] + b[lane]);
			float tol = (sum > 1.0f ? sum : 1.0f) * eps;   // vmaxw with vf0.w = 1
			float diff = fabsf(a[lane] - b[lane]) - tol;
			uint32 bits;
			memcpy(&bits, &diff, 4);
			if ((bits & 0x80000000u) == 0) {
				allNegative = false;
			}
		}
		if (allNegative) {
			return node;
		}
	}
	return last;
}

// m_felonAnonymousList.push_front(Felon::Anonymous::Class(position, character)) if there is room; the temporary's
// destructor is inlined (nothing to do)
static bool CopPushFrontAnonymous(struct AI__Cop__Class *cop, struct MAv4 &position, struct AI__Cop__Character__Class &character) {
	if (!((uint32)cop->m_felonAnonymousList.m_allocator.m_size < 4)) {
		return false;
	}
	alignas(16) unsigned char buf[sizeof(struct AI__Cop__Felon__Anonymous__Class)];
	struct AI__Cop__Felon__Anonymous__Class *tmp = new (buf) AI__Cop__Felon__Anonymous__Class(position, character);
	cop->m_felonAnonymousList.push_front(*tmp);
	return true;
}

// 0x144760 AI::Cop::Class::characterInvestigateAnonymousFelon
void AI__Cop__Class::characterInvestigateAnonymousFelon(struct CCharacter &cCharacter, struct MAv4 &position) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter &cCharacter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __last;
	// struct AI__Cop__Character__SameCCharacterClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct MAv4 &position;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	struct fixed_list_node_pointers *charNode = CopFindCharacter(this, cCharacter);
	struct fixed_list_node_pointers *anonEnd = &m_felonAnonymousList.m_end;
	struct fixed_list_node_pointers *anonNode = CopFindAnonymousAtPosition(m_felonAnonymousList.m_end.next, anonEnd, position);
	if (charNode == &m_characterList.m_end) {
		if (!((uint32)m_characterList.m_allocator.m_size < 0x30)) {
			return;
		}
		struct AI__Cop__Character__Class *character = CopPushFrontCharacter(this, cCharacter);
		if (anonNode != anonEnd) {
			struct AI__Cop__Felon__Anonymous__Class &anonymous = static_cast<CopAnonymousNode *>(anonNode)->value;
			if (!((uint32)anonymous.m_characterPtrList.m_allocator.m_size < 8)) {
				return;
			}
			anonymous.addCharacter(*character);
			CopNodeValue(m_characterList.m_end.next).investigateAnonymousFelon(anonymous, m_hamsterRandom);
			return;
		}
		if (CopPushFrontAnonymous(this, position, *character)) {
			CopNodeValue(m_characterList.m_end.next).investigateAnonymousFelon(
				static_cast<CopAnonymousNode *>(m_felonAnonymousList.m_end.next)->value, m_hamsterRandom);
		}
		return;
	}
	struct AI__Cop__Character__Class &character = CopNodeValue(charNode);
	if (anonNode == anonEnd) {
		disassociateCharacter(character);
		if (CopPushFrontAnonymous(this, position, character)) {
			character.investigateAnonymousFelon(static_cast<CopAnonymousNode *>(m_felonAnonymousList.m_end.next)->value, m_hamsterRandom);
		}
		return;
	}
	struct AI__Cop__Felon__Anonymous__Class &anonymous = static_cast<CopAnonymousNode *>(anonNode)->value;
	if ((int)character.m_state == 1) {
		if (&character.m_stateInvestigateAnonymousFelon.felonAnonymous() == &anonymous) {
			return;   // already investigating this felon
		}
	}
	disassociateCharacter(character);
	if (!((uint32)anonymous.m_characterPtrList.m_allocator.m_size < 8)) {
		return;
	}
	anonymous.addCharacter(character);
	character.investigateAnonymousFelon(anonymous, m_hamsterRandom);
}

// std::find_if(m_felonSuspectList, suspect.m_felonySystemChaseStatusPtr == &status)
static struct fixed_list_node_pointers *CopFindSuspect(struct AI__Cop__Class *cop, struct FelonySystemChaseStatusClass &status) {
	struct fixed_list_node_pointers *node = cop->m_felonSuspectList.m_end.next;
	while (node != &cop->m_felonSuspectList.m_end &&
	       static_cast<CopSuspectNode *>(node)->value.m_felonySystemChaseStatusPtr != &status) {
		node = node->next;
	}
	return node;
}

// inlined m_felonSuspectList.push_front(Felon::Suspect::Class(hamsterRandom, status, character)), when there is room;
// the temporary's destructor is inlined (its list walk has no effect)
static bool CopPushFrontSuspect(struct AI__Cop__Class *cop, struct FelonySystemChaseStatusClass &status, struct AI__Cop__Character__Class &character) {
	FelonSuspectListClass &list = cop->m_felonSuspectList;
	if (!((uint32)list.m_allocator.m_size < 5)) {
		return false;
	}
	alignas(16) unsigned char buf[sizeof(struct AI__Cop__Felon__Suspect__Class)];
	struct AI__Cop__Felon__Suspect__Class *tmp = new (buf) AI__Cop__Felon__Suspect__Class(cop->m_hamsterRandom, status, character);
	CopSuspectNode *node = static_cast<CopSuspectNode *>(list.m_allocator.m_next_free);
	if (list.m_allocator.m_num_freed != 0) {
		struct fixed_list_node_pointers *nextFree = list.m_allocator.m_next_free->prev;
		new (&node->value) AI__Cop__Felon__Suspect__Class(*tmp);
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed - 1;
	} else {
		new (&node->value) AI__Cop__Felon__Suspect__Class(*tmp);
		list.m_allocator.m_next_free = node + 1;
	}
	list.m_allocator.m_size = (uint32)list.m_allocator.m_size + 1;
	node->prev = &list.m_end;
	node->next = list.m_end.next;
	list.m_end.next->prev = node;
	list.m_end.next = node;
	return true;
}

// 0x144a28 AI::Cop::Class::characterRespondToFelonSuspect
void AI__Cop__Class::characterRespondToFelonSuspect(struct CCharacter &cCharacter, struct FelonySystemChaseStatusClass &felonySystemChaseStatus) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter &cCharacter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __last;
	// struct AI__Cop__Character__SameCCharacterClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct FelonySystemChaseStatusClass &felonySystemChaseStatus;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct fixed_node_AI__Cop__Felon__Suspect__Class_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_AI__Cop__Felon__Suspect__Class_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__CharacterData__Class_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *to;
	struct fixed_list_node_pointers *charNode = CopFindCharacter(this, cCharacter);
	struct fixed_list_node_pointers *suspectNode = CopFindSuspect(this, felonySystemChaseStatus);
	struct fixed_list_node_pointers *suspectEnd = &m_felonSuspectList.m_end;
	if (charNode == &m_characterList.m_end) {
		struct AI__Cop__Character__Class *character = CopPushFrontCharacter(this, cCharacter);
		if (character == nullptr) {
			return;
		}
		if (suspectNode != suspectEnd) {
			struct AI__Cop__Felon__Suspect__Class &suspect = static_cast<CopSuspectNode *>(suspectNode)->value;
			if (!((uint32)suspect.m_characterDataList.m_allocator.m_size < 10)) {
				return;
			}
			suspect.addCharacter(*character, m_hamsterRandom);
			CopNodeValue(m_characterList.m_end.next).respondToFelonSuspect(suspect, m_hamsterRandom);
			return;
		}
		if (CopPushFrontSuspect(this, felonySystemChaseStatus, *character)) {
			CopNodeValue(m_characterList.m_end.next).respondToFelonSuspect(
				static_cast<CopSuspectNode *>(m_felonSuspectList.m_end.next)->value, m_hamsterRandom);
		}
		return;
	}
	struct AI__Cop__Character__Class &character = CopNodeValue(charNode);
	if (suspectNode == suspectEnd) {
		disassociateCharacter(character);
		if (CopPushFrontSuspect(this, felonySystemChaseStatus, character)) {
			character.respondToFelonSuspect(static_cast<CopSuspectNode *>(m_felonSuspectList.m_end.next)->value, m_hamsterRandom);
		}
		return;
	}
	struct AI__Cop__Felon__Suspect__Class &suspect = static_cast<CopSuspectNode *>(suspectNode)->value;
	if ((int)character.m_state == 2) {
		if (&character.m_stateRespondToFelonSuspect.felonSuspect() == &suspect) {
			return;   // already responding to this suspect
		}
	}
	disassociateCharacter(character);
	if (!((uint32)suspect.m_characterDataList.m_allocator.m_size < 10)) {
		return;
	}
	suspect.addCharacter(character, m_hamsterRandom);
	character.respondToFelonSuspect(suspect, m_hamsterRandom);
}

// 0x144e58 AI::Cop::Class::removeFelonSuspect
void AI__Cop__Class::removeFelonSuspect(struct FelonySystemChaseStatusClass &felonySystemChaseStatus) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FelonySystemChaseStatusClass &felonySystemChaseStatus;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __last;
	// struct AI__Cop__Character__SameCCharacterClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// std::find_if(m_felonSuspectList, suspect.m_felonySystemChaseStatusPtr == &felonySystemChaseStatus)
	struct fixed_list_node_pointers *node = m_felonSuspectList.m_end.next;
	while (node != &m_felonSuspectList.m_end &&
	       static_cast<CopSuspectNode *>(node)->value.m_felonySystemChaseStatusPtr != &felonySystemChaseStatus) {
		node = node->next;
	}
	if (node == &m_felonSuspectList.m_end) {
		return;
	}
	ListClass &characterDataList = static_cast<CopSuspectNode *>(node)->value.m_characterDataList;
	while ((uint32)characterDataList.m_allocator.m_size != 0) {
		struct AI__Cop__Character__Class *front =
			static_cast<CopCharacterDataNode *>(characterDataList.m_end.next)->value.m_characterPtr;
		struct fixed_list_node_pointers *found = CopFindCharacter(this, *front->m_cCharacterPtr);
		// not found: the PS2 passes the list sentinel's (garbage) value
		disassociateCharacter(CopNodeValue(found));
	}
}

// 0x144f38 AI::Cop::Class::disassociateCharacter
void AI__Cop__Class::disassociateCharacter(struct AI__Cop__Character__Class &character) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Anonymous__Class_4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ felonAnonymousListIterator;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ felonSuspectListIterator;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	for (struct fixed_list_node_pointers *node = m_felonAnonymousList.m_end.next; node != &m_felonAnonymousList.m_end; node = node->next) {
		static_cast<CopAnonymousNode *>(node)->value.removeCharacter(character);
	}
	m_felonAnonymousList.remove_if(AI__Cop__felonAnonymousCharacterPtrListEmpty);
	for (struct fixed_list_node_pointers *node = m_felonSuspectList.m_end.next; node != &m_felonSuspectList.m_end; node = node->next) {
		static_cast<CopSuspectNode *>(node)->value.removeCharacter(character);
	}
	// inlined m_felonSuspectList.remove_if(felonSuspectCharacterDataListEmpty)
	struct fixed_list_node_pointers *node = m_felonSuspectList.m_end.next;
	while (node != &m_felonSuspectList.m_end) {
		if (AI__Cop__felonSuspectCharacterDataListEmpty(static_cast<CopSuspectNode *>(node)->value)) {
			struct fixed_list_node_pointers *prev = node->prev;
			struct fixed_list_node_pointers *next = node->next;
			struct fixed_list_node_pointers *erased = node;
			node = next;
			prev->next = next;
			next->prev = prev;
			m_felonSuspectList.m_allocator.deallocate(erased);
		} else {
			node = node->next;
		}
	}
	character.setNoFelon(m_hamsterRandom);
}

// 0x145068 AI::Cop::Class::removeCharacter
void AI__Cop__Class::removeCharacter(struct CCharacter &cCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter &cCharacter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __last;
	// struct AI__Cop__Character__SameCCharacterClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	struct fixed_list_node_pointers *node = CopFindCharacter(this, cCharacter);
	if (node == &m_characterList.m_end) {
		return;
	}
	disassociateCharacter(CopNodeValue(node));
	// inlined erase: unlink, (inlined) ~Character::Class resets the CWeapon vtable, push the node on the free list
	struct fixed_list_node_pointers *prev = node->prev;
	struct fixed_list_node_pointers *next = node->next;
	prev->next = next;
	next->prev = prev;
	// (the PS2 also stores the IInterface vtable 0x413fd8 into the dead m_weapon: a vtable pointer, no PC equivalent)
	node->prev = m_characterList.m_allocator.m_next_free;
	m_characterList.m_allocator.m_next_free = node;
	m_characterList.m_allocator.m_num_freed = (uint32)m_characterList.m_allocator.m_num_freed + 1;
	m_characterList.m_allocator.m_size = (uint32)m_characterList.m_allocator.m_size - 1;
}

// 0x145120 AI::Cop::Class::vehicleAboutToBeDeleted
void AI__Cop__Class::vehicleAboutToBeDeleted(struct CAutoPtr_const_IVehicle_int_ vehiclePtr) {
	// locals in the PS2 build (incl. inlined callees):
	// bool finished;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __last;
	// struct CharacterGettingInToThisVehicleClass __pred;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// repeat: std::find_if(m_characterList, CharacterGettingInToThisVehicleClass(vehiclePtr)) -> getOutOfVehicle()
	bool finished = false;
	do {
		struct fixed_list_node_pointers *node = m_characterList.m_end.next;
		while (node != &m_characterList.m_end) {
			struct AI__Cop__Character__Class &character = CopNodeValue(node);
			if ((int)character.m_vehicleState == 0 &&
			    (const void *)vehiclePtr.m_pPointer == (const void *)character.m_vehicleStateGetIn.m_vehiclePtr.m_pPointer) {
				break;
			}
			node = node->next;
		}
		if (node == &m_characterList.m_end) {
			finished = true;
		} else {
			CopNodeValue(node).getOutOfVehicle();
		}
	} while (!finished);
}

// colliderVector.push_back(Collider::Class(MAv2(p.x, p.z), p.y, p.y + 1.8, 0.35)): built in a temporary, then
// copied bitwise into the next element (the temporary's destructor is inlined: nothing)
static void CopPushCollider(ColliderVectorClass &colliderVector, struct MAv4 &position) {
	float p[4];
	memcpy(p, &position.m_Vector, 16);
	struct MAv2 position2;
	position2.m_Vector.v[0] = p[0];
	position2.m_Vector.v[1] = p[2];
	alignas(16) unsigned char tmp[sizeof(struct AI__Collider__Class)];
	new (tmp) AI__Collider__Class(position2, p[1], p[1] + 1.8f, 0.35f);
	memcpy((void *)&colliderVector.m_array[(uint32)colliderVector.m_size], tmp, sizeof(struct AI__Collider__Class));
	colliderVector.m_size = (uint32)colliderVector.m_size + 1;
}

// inlined HamsterRandomClass::asUint32 on m_hamsterRandom
static uint32 CopRandom(struct HamsterRandomClass &random) {
	int index = random.m_index;
	index = (index != 0) ? index - 1 : 16;
	random.m_index = index;
	random.m_state[index] = random.m_state[index] + random.m_state[(index + 5) % 17];
	return (uint32)random.m_state[random.m_index];
}

// 0x1451d8 AI::Cop::Class::step
void AI__Cop__Class::step(unsigned int characterManagerDrawStepCounter, bool shootFromVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// ColliderVectorClass colliderVector;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ playSoundCharacterListIterator;
	// bool anyCharacterPlayingSound;
	// size_t size;
	// struct CAutoPtr_const_CCharacter_int_ playerCCharacterPtr;
	// struct MAv4 playerCCharacterPosition;
	// MAreal result;
	// struct MAv2 result;
	// struct CAutoPtr_PedestrianClass_int_ *pedestrianListIterator;
	// size_t index;
	// struct CAutoPtr_PedestrianClass_int_ &rcpToCopy;
	// struct CAutoPtr_PedestrianClass_int_ &from;
	// struct PedestrianClass *p;
	// struct PedestrianClass *from;
	// struct MAv4 pedestrianCCharacterPosition;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Anonymous__Class_4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ felonAnonymousListIterator;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ felonSuspectListIterator;
	// struct CAutoPtr_const_IVehicle_int_ felonSuspectCCharacterVehiclePtr;
	// struct CAutoPtr_const_IVehicle_int_ felonSuspectCCharacterEnteringVehiclePtr;
	// struct MAv4 felonSuspectCCharacterPosition;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ characterListIterator;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// unsigned int __n;
	// struct MAv4 felonSuspectSatellitePosition;
	// ptrdiff_t num_remove;
	// struct AI__Collider__Class *begin_ptr;
	// struct AI__Collider__Class *to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ innerCharacterListIterator;
	// struct CAutoPtr_const_IVehicle_int_ cCharacterVehiclePtr;
	// struct CAutoPtr_const_IVehicle_int_ cCharacterEnteringVehiclePtr;
	// struct MAv4 position;
	// uint128_t t1;
	// uint128_t t2;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__CharacterData__Class_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ felonSuspectCharacterDataListIterator;
	if (characterManagerDrawStepCounter != 0) {
		return;
	}
	ColliderVectorClass &colliderVector = AI__Cop__Class__step__colliderVector;
	if (AI__Cop__Class__step__colliderVector__guard == 0) {
		AI__Cop__Class__step__colliderVector__guard = 1;
		colliderVector.m_size = 0;
		atexit(__tcf_0);
	}
	colliderVector.m_size = 0;   // clear() (the element destructors are empty)

	// the player, when on foot
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	if (lifeSystem != nullptr) {
		struct IPlayer *player = lifeSystem->GetPlayer(EPlayer1);
		if (player != nullptr) {
			struct CCharacter *playerCharacter = (struct CCharacter *)player->GetCharacter__c().m_pPointer;
			if (playerCharacter != nullptr) {
				bool onFoot = false;
				if (playerCharacter->GetVehicle__c().m_pPointer == nullptr) {
					onFoot = playerCharacter->GetEnteringVehicle__c().m_pPointer == nullptr;
				}
				if (onFoot) {
					struct MAv4 position = playerCharacter->GetPosition();
					if ((uint32)colliderVector.m_size < 0x30) {
						CopPushCollider(colliderVector, position);
					}
				}
			}
		}
	}

	// pedestrians on foot
	AIPedestrianManager *pedestrians = (AIPedestrianManager *)_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager];
	for (struct CAutoPtr_PedestrianClass_int_ *it = &pedestrians->m_tPedestrian.m_array[0];
	     it != &pedestrians->m_tPedestrian.m_array[0] + (uint32)pedestrians->m_tPedestrian.m_size; it++) {
		if (it->m_pPointer == nullptr) {
			continue;
		}
		struct CCharacter *pedestrian = it->m_pPointer->m_pCCharacter.m_pPointer;
		if (pedestrian == nullptr) {
			continue;
		}
		if (pedestrian->GetVehicle__c().m_pPointer != nullptr) {
			continue;
		}
		if (!((uint32)colliderVector.m_size < 0x30)) {
			continue;
		}
		struct MAv4 position = pedestrian->GetPosition();
		CopPushCollider(colliderVector, position);
	}
	// (an inlined walk over m_felonAnonymousList with no effect)

	// felon suspects on foot
	for (struct fixed_list_node_pointers *node = m_felonSuspectList.m_end.next; node != &m_felonSuspectList.m_end; node = node->next) {
		struct AI__Cop__Felon__Suspect__Class &suspect = static_cast<CopSuspectNode *>(node)->value;
		suspect.step();
		struct CCharacter &suspectCharacter = AI__Cop__Felon__Suspect__cCharacter(*suspect.m_felonySystemChaseStatusPtr);
		struct CAutoPtr_const_IVehicle_int_ vehicle = suspectCharacter.GetVehicle__c();
		struct CAutoPtr_const_IVehicle_int_ enteringVehicle = suspectCharacter.GetEnteringVehicle__c();
		if (vehicle.m_pPointer != nullptr || enteringVehicle.m_pPointer != nullptr) {
			continue;
		}
		if (!((uint32)colliderVector.m_size < 0x30)) {
			continue;
		}
		struct MAv4 position = suspectCharacter.GetPosition();
		CopPushCollider(colliderVector, position);
	}

	// pick a cop to play a sound, unless one already is
	struct fixed_list_node_pointers *characterEnd = &m_characterList.m_end;
	CCharacterSoundManager *soundManager = (CCharacterSoundManager *)_7hamster_g_aSingletons[ESingletonType_CharacterSoundManager];
	bool playingSound = false;
	for (struct fixed_list_node_pointers *node = m_characterList.m_end.next; node != characterEnd && !playingSound; node = node->next) {
		struct CAutoPtr_const_IMovingObject_int_ movingObject;
		movingObject.m_pPointer = static_cast<struct IMovingObject *>(CopNodeValue(node).m_cCharacterPtr);
		if (soundManager->IsCharacterPlayingSound(movingObject)) {
			playingSound = true;
		}
	}
	struct fixed_list_node_pointers *playSoundNode = characterEnd;
	if (!playingSound) {
		if (m_numberOfStepsUntilSound == 0) {
			uint32 size = (uint32)m_characterList.m_allocator.m_size;
			if (size != 0) {
				uint32 steps = CopRandom(m_hamsterRandom) % size;
				for (; steps != 0; steps--) {
					playSoundNode = playSoundNode->next;
				}
			}
			m_numberOfStepsUntilSound = CopRandom(m_hamsterRandom) % 0x78 + 0xf;
		} else {
			m_numberOfStepsUntilSound = m_numberOfStepsUntilSound - 1;
		}
	}

	uint32 numberOfNonCopColliders = (uint32)colliderVector.m_size;
	for (struct fixed_list_node_pointers *node = m_characterList.m_end.next; node != characterEnd; node = node->next) {
		// colliderVector.erase(begin() + numberOfNonCopColliders, end())
		colliderVector.m_size = numberOfNonCopColliders;
		// the other cops on foot
		for (struct fixed_list_node_pointers *other = m_characterList.m_end.next; other != characterEnd; other = other->next) {
			if (other == node) {
				continue;
			}
			struct CCharacter *otherCharacter = CopNodeValue(other).m_cCharacterPtr;
			struct CAutoPtr_const_IVehicle_int_ vehicle = otherCharacter->GetVehicle__c();
			struct CAutoPtr_const_IVehicle_int_ enteringVehicle = otherCharacter->GetEnteringVehicle__c();
			if (vehicle.m_pPointer != nullptr || enteringVehicle.m_pPointer != nullptr) {
				continue;
			}
			if (!((uint32)colliderVector.m_size < 0x30)) {
				continue;
			}
			struct MAv4 position = otherCharacter->GetPosition();
			CopPushCollider(colliderVector, position);
		}
		struct AI__Cop__Character__Class &character = CopNodeValue(node);
		struct MAv4 felonSuspectSatellitePosition;
		AP_SET4(felonSuspectSatellitePosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		if ((int)character.m_state == 2) {
			struct AI__Cop__Felon__Suspect__Class &suspect = character.m_stateRespondToFelonSuspect.felonSuspect();
			ListClass &characterDataList = suspect.m_characterDataList;
			for (struct fixed_list_node_pointers *data = characterDataList.m_end.next; data != &characterDataList.m_end; data = data->next) {
				struct AI__Cop__Felon__Suspect__CharacterData__Class &characterData = static_cast<CopCharacterDataNode *>(data)->value;
				if (characterData.m_characterPtr == &character) {
					AP_COPY4(felonSuspectSatellitePosition.m_Vector, characterData.m_satellitePosition.m_Vector);
				}
			}
		}
		character.step(m_hamsterRandom, felonSuspectSatellitePosition, colliderVector, numberOfNonCopColliders,
		               shootFromVehicle, m_characterList, playSoundNode == node);
	}
}

// 0x145c80 AI::Cop::felonAnonymousCharacterPtrListEmpty
bool AI__Cop__felonAnonymousCharacterPtrListEmpty(struct AI__Cop__Felon__Anonymous__Class &felonAnonymous) {
                    /* end of inlined section */
  return (felonAnonymous.m_characterPtrList).m_allocator.m_size == 0;
}

// 0x145c90 AI::Cop::felonSuspectCharacterDataListEmpty
bool AI__Cop__felonSuspectCharacterDataListEmpty(struct AI__Cop__Felon__Suspect__Class &felonSuspect) {
  return (felonSuspect.m_characterDataList).m_allocator.m_size == 0;
}

// 0x145ca0 __tcf_0
// same signature as 0x113370 (__tcf_0): GCC emits several copies of ctors/dtors; port it once there.

