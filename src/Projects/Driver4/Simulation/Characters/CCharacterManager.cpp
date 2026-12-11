// STATUS: PORTED intended: PC sizes (remaining FAILs are only allocation sizes / raw bytes holding 8-byte pointers or vptrs; reviewed 2026-12-11)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Characters/CCharacterManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/CCharacterManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <new>
#include <string.h>

// ---- inlined container code (fuz::fixed_list / fixed_vector) ----
using SCharEECs = CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters;
using VehicleNode = fixed_node_pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__fuz__fixed_list_node_pointers_;
using DoorNode = fixed_node_pair_const_EVehicleDoor_hamster__CAutoPtr_ICharacter_int____fuz__fixed_list_node_pointers_;
using CreatedNode = fixed_node_CCharacterManager__SCreatedCharacters_fuz__fixed_list_node_pointers_;
using CreatedArrayNode = fixed_list_node_SCreatedCharacters_;
using VehicleList = fixed_list_pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__8_ri__fuz_container_failure_policy_;
using DoorList = fuz__fixed_list_pair_EVehicleDoor__hamster__CAutoPtr_ICharacter__int_____4__ri__fuz_container_failure_policy_;

static inline VehicleNode *AsVehicleNode(fixed_list_node_pointers *p) { return static_cast<VehicleNode *>(p); }
static inline DoorNode *AsDoorNode(fixed_list_node_pointers *p) { return static_cast<DoorNode *>(p); }
static inline CreatedNode *AsCreatedNode(fixed_list_node_pointers *p) { return static_cast<CreatedNode *>(p); }

// fixed_list<pair<const CAutoPtr<IVehicle>, SCharEnterExitCharacters>, 8>::clear() (inlined pop_back loop)
static void ClearVehicleList(VehicleList &list) {
	uint32_t s = (uint32_t)list.m_allocator.m_size;
	s--;
	while (s != 0xffffffffu) {
		fixed_list_node_pointers *p = list.m_end.prev;
		s--;
		fixed_list_node_pointers *new_back = p->prev;
		AsVehicleNode(p)->value.second.~SCharEECs();
		p->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = p;
		list.m_allocator.m_num_freed = (uint32_t)list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = (uint32_t)list.m_allocator.m_size - 1;
		new_back->next = &list.m_end;
		list.m_end.prev = new_back;
	}
}

// fixed_list<pair<const EVehicleDoor, CAutoPtr<ICharacter>>, 4>::erase(node) (inlined)
static void EraseDoorNode(DoorList &list, fixed_list_node_pointers *node) {
	fixed_list_node_pointers *prev = node->prev;
	fixed_list_node_pointers *next = node->next;
	prev->next = next;
	next->prev = prev;
	node->prev = list.m_allocator.m_next_free;
	list.m_allocator.m_next_free = node;
	list.m_allocator.m_num_freed = (uint32_t)list.m_allocator.m_num_freed + 1;
	list.m_allocator.m_size = (uint32_t)list.m_allocator.m_size - 1;
}

// find<CAutoPtr<ICharacter>*, CAutoPtr<const ICharacter>>(first, last, val, random_access_iterator_tag):
// out-of-line call to the template instance at PS2 0x3b4580.
static CAutoPtr_ICharacter_int_ *FindCharacter(CAutoPtr_ICharacter_int_ *first, CAutoPtr_ICharacter_int_ *last, CAutoPtr_const_ICharacter_int_ &val) {
	random_access_iterator_tag tag{};
	return find_hamster__CAutoPtr_ICharacter__int_____hamster__CAutoPtr_ICharacter__int___(first, last, val, tag);
}

// for_each<CAutoPtr<ICharacter>*, hamster::FDeleteFactoryObject>: out-of-line call to PS2 0x3b4ea0.
static void ForEachDeleteFactoryObject(CAutoPtr_ICharacter_int_ *first, CAutoPtr_ICharacter_int_ *last) {
	struct FDeleteFactoryObject f{};
	for_each_hamster__CAutoPtr_ICharacter__int_____hamster__FDeleteFactoryObject_(first, last, f);
}

// 0x234fb8 CCharacterManager::~CCharacterManager
CCharacterManager::~CCharacterManager() {
	// m_enterExitVehicleManager.m_enterExitVehicles.clear()
	ClearVehicleList(m_enterExitVehicleManager.m_enterExitVehicles.m_list);

	// m_createdCharacters.clear()
	{
		fixed_list_CCharacterManager__SCreatedCharacters_48_ri__fuz_container_failure_policy_ &list = m_createdCharacters;
		uint32_t s = (uint32_t)list.m_allocator.m_size;
		s--;
		while (s != 0xffffffffu) {
			fixed_list_node_pointers *p = list.m_end.prev;
			s--;
			fixed_list_node_pointers *new_back = p->prev;
			p->prev = list.m_allocator.m_next_free;
			list.m_allocator.m_next_free = p;
			list.m_allocator.m_num_freed = (uint32_t)list.m_allocator.m_num_freed + 1;
			list.m_allocator.m_size = (uint32_t)list.m_allocator.m_size - 1;
			new_back->next = &list.m_end;
			list.m_end.prev = new_back;
		}
	}

	for (int i = 0; i < 6; i++) {
		fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &container = m_characterContainers[i];
		CAutoPtr_ICharacter_int_ *it = &container.m_array[0];
		CAutoPtr_ICharacter_int_ *end = it + (uint32_t)container.m_size;
		for (; it != end; ++it) {
			CCharacterCategoryManager *pCategoryManager = (CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager];
			pCategoryManager->InstanceDestroyed(it->m_pPointer->GetCharacterType());
			it->m_pPointer->Release(true);
		}
		CAutoPtr_ICharacter_int_ *first = &container.m_array[0];
		ForEachDeleteFactoryObject(first, first + (uint32_t)container.m_size);
	}
	{
		CAutoPtr_ICharacter_int_ *first = &m_freeCharacters.m_array[0];
		ForEachDeleteFactoryObject(first, first + (uint32_t)m_freeCharacters.m_size);
	}
	m_enterExitVehicleManager.Reset();

	// member destructor of m_enterExitVehicleManager (fixed_list dtor: destroy every node's value)
	{
		VehicleList &list = m_enterExitVehicleManager.m_enterExitVehicles.m_list;
		fixed_list_node_pointers *p = list.m_end.next;
		while (p != &list.m_end) {
			fixed_list_node_pointers *next = p->next;
			AsVehicleNode(p)->value.second.~SCharEECs();
			p = next;
		}
	}
	// The other inlined member destructors (m_createdCharacters, m_freeCharacters, m_characterContainers)
	// only walk their storage, without side effects. __in_chrg & 1 -> delete: done by C++ delete.
}

// 0x235348 CCharacterManager::Initialise
void CCharacterManager::Initialise() {
	m_tannerOnlyOverrideOn = false;
	for (uint32_t c = 0; c < 3; c++) {
		m_numCreated[c] = 0;
	}
	for (uint32_t i = 0; i < 48; i++) {
		creator_function_return_type p = hamster__CreateObject(EFactoryType_Character);
		hamster__GetFactoryName(EFactoryType_Character);
		uint32_t index = (uint32_t)m_freeCharacters.m_size;
		m_freeCharacters.m_array[index].m_pPointer = static_cast<ICharacter *>(p);
		m_freeCharacters.m_size = (uint32_t)m_freeCharacters.m_size + 1;
	}
	m_checkOptionsCounter = 0;
	m_PingStepCounter = 0;
	CCharacterCollisionManager::Get().Initialise();
	// m_enterExitVehicleManager.m_enterExitVehicles.clear()
	ClearVehicleList(m_enterExitVehicleManager.m_enterExitVehicles.m_list);
}

// 0x235480 CCharacterManager::Step
void CCharacterManager::Step() {
	CLifeSystem *pLifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	g_numWalkers = m_numCreated[0];
	unsigned int stepCounter = pLifeSystem->m_characterManagerStepCounter;
	if (m_PingStepCounter == 0) {
		m_PingStepCounter = 30;
		ClearUpDeadCharacters();
	}
	m_PingStepCounter = (uint8)(m_PingStepCounter - 1);

	if (stepCounter == 0) {
		for (int i = 0; i < 6; i++) {
			fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &container = m_characterContainers[i];
			CAutoPtr_ICharacter_int_ *it = &container.m_array[0];
			CAutoPtr_ICharacter_int_ *end = it + (uint32_t)container.m_size;
			for (; it != end; ++it) {
				if ((uint32_t)(i - 1) < 2u || i == 4 || i == 3) {
					continue;
				}
				it->m_pPointer->Step();
			}
		}
	} else {
		for (int i = 0; i < 6; i++) {
			if ((uint32_t)(i - 3) < 2u) {
				continue;
			}
			if (i != 0) {
				continue;
			}
			fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &container = m_characterContainers[0];
			CAutoPtr_ICharacter_int_ *it = &container.m_array[0];
			CAutoPtr_ICharacter_int_ *end = it + (uint32_t)container.m_size;
			for (; it != end; ++it) {
				it->m_pPointer->Annotate();
			}
		}
	}
}

// 0x235648 CCharacterManager::ClearUpDeadCharacters
void CCharacterManager::ClearUpDeadCharacters() {
	fixed_list_node_pointers *end = &m_createdCharacters.m_end;
	fixed_list_node_pointers *node = m_createdCharacters.m_end.next;
	while (node != end) {
		SCreatedCharacters &created = AsCreatedNode(node)->value;
		if (created.pCharacter->IsDead()) {
			if (created.pCharacter->GetEmbarkationState() == EDriverEmbarkationState_OutOfVehicle) {
				created.deadTimer = created.deadTimer + 1;
				if (created.deadTimer == 60) {
					created.pCharacter->StartDecomposing();
				}
			}
		}
		node = node->next;
	}
}

// 0x235720 CCharacterManager::Draw
void CCharacterManager::Draw(struct CAutoPtr_IViewport_Draw_int_ piDraw) {
	CheapRenderSpeedup speedupStruct;   // 7 x SBonedInstanceWrapper::SBonedInstanceWrapper()
	for (int i = 6; i >= 0; i--) {
		speedupStruct.a_bDataValid[i] = false;
	}
	_19CCharacterRendering_Static_p_Speedup.m_pPointer = &speedupStruct;
	for (int i = 0; i < 6; i++) {
		fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &container = m_characterContainers[i];
		CAutoPtr_ICharacter_int_ *it = &container.m_array[0];
		CAutoPtr_ICharacter_int_ *end = it + (uint32_t)container.m_size;
		for (; it != end; ++it) {
			// Both outcomes of this test compute the same step fraction on the PS2.
			it->m_pPointer->GetAttached();
			CLifeSystem *pLifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
			unsigned int stepCounter = pLifeSystem->m_characterManagerStepCounter;
			if (stepCounter == 0) {
				stepCounter = 3;
			} else {
				stepCounter = stepCounter - 1;
			}
			MAreal sf = ((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_fStepFraction;
			if (sf < 0.0f) {
				sf = 0.0f;
			}
			if (1.0f < sf) {
				sf = 1.0f;
			}
			MAreal rsf = sf * 0.25f + (float)stepCounter * 0.25f;
			if (rsf < 0.0f) {
				rsf = 0.0f;
			}
			if (1.0f < rsf) {
				rsf = 1.0f;
			}
			it->m_pPointer->Draw(piDraw, rsf);
		}
	}
	_19CCharacterRendering_Static_p_Speedup.m_pPointer = nullptr;
}

// 0x2359b0 CCharacterManager::FreeCharacter
void CCharacterManager::FreeCharacter(struct CAutoPtr_const_ICharacter_int_ &piCharacter) {
	// erase every tracked entry of this character
	{
		fixed_list_node_pointers *end = &m_createdCharacters.m_end;
		fixed_list_node_pointers *node = m_createdCharacters.m_end.next;
		while (node != end) {
			if (piCharacter.m_pPointer == AsCreatedNode(node)->value.pCharacter) {
				m_numCreated[AsCreatedNode(node)->value.creationReason]--;
				fixed_list_node_pointers *prev = node->prev;
				fixed_list_node_pointers *next = node->next;
				fixed_list_node_pointers *following = node->next;
				prev->next = next;
				next->prev = prev;
				node->prev = m_createdCharacters.m_allocator.m_next_free;
				m_createdCharacters.m_allocator.m_next_free = node;
				m_createdCharacters.m_allocator.m_num_freed = (uint32_t)m_createdCharacters.m_allocator.m_num_freed + 1;
				m_createdCharacters.m_allocator.m_size = (uint32_t)m_createdCharacters.m_allocator.m_size - 1;
				node = following;
			} else {
				node = node->next;
			}
		}
	}

	for (int i = 0; i < 6; i++) {
		fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &container = m_characterContainers[i];
		CAutoPtr_ICharacter_int_ *begin = &container.m_array[0];
		CAutoPtr_ICharacter_int_ *it = FindCharacter(begin, begin + (uint32_t)container.m_size, piCharacter);
		if (it == begin + (uint32_t)container.m_size) {
			continue;
		}
		// m_freeCharacters.push_back(*it)
		uint32_t freeIndex = (uint32_t)m_freeCharacters.m_size;
		m_freeCharacters.m_array[freeIndex].m_pPointer = it->m_pPointer;
		m_freeCharacters.m_size = (uint32_t)m_freeCharacters.m_size + 1;

		CCharacterCategoryManager *pCategoryManager = (CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager];
		pCategoryManager->InstanceDestroyed(piCharacter.m_pPointer->GetCharacterType());
		it->m_pPointer->Release(true);

		// container.erase(it)
		uint32_t size = (uint32_t)container.m_size;
		if (it != begin + size) {
			uint32_t count = size - (uint32_t)(it - begin) - 2;
			CAutoPtr_ICharacter_int_ *dst = it;
			CAutoPtr_ICharacter_int_ *src = it + 1;
			while (count != 0xffffffffu) {
				dst->m_pPointer = src->m_pPointer;
				count--;
				src++;
				dst++;
			}
		}
		container.m_size = (uint32_t)container.m_size - 1;
	}
}

// 0x235bf0 CCharacterManager::CreatePingedCharacter
struct CAutoPtr_ICharacter_int_ CCharacterManager::CreatePingedCharacter(MAv4ref position, MAreal heading, ECharacterRoles role, ECreationReason reason, ECharacterType eCharacterType) {
	float pos[4];
	memcpy(pos, &position.m_Vector, sizeof pos);
	// VU0: vf21.x = heading; vcallms cos, then vcallms sin
	const float c = vu0_cos(heading);
	const float s = vu0_sin(heading);
	const float dir[4] = {c, 0.0f, -s, 0.0f};
	float target[4];
	for (int k = 0; k < 4; k++) {
		target[k] = vu0_add(pos[k], vu0_mul(dir[k], 10.0f));   // vmulx vf1 = dir * 10; vadd vf2 = pos + vf1
	}

	MAv4 v4Position;
	memcpy(&v4Position.m_Vector, pos, sizeof pos);
	CAutoPtr_ICharacter_int_ pCharacter;
	pCharacter.m_pPointer = nullptr;
	if (CreateUninitialisedCharacter(eCharacterType, role, pCharacter)) {
		MAv4 tempVelocity;
		memset(&tempVelocity.m_Vector, 0, sizeof tempVelocity.m_Vector);
		MAv4 tempTargetPosition;
		memcpy(&tempTargetPosition.m_Vector, target, sizeof target);
		CAutoPtr_IWeapon_int_ noWeapon;
		noWeapon.m_pPointer = nullptr;
		CAutoPtr_ICharacter_int_ noTarget;
		noTarget.m_pPointer = nullptr;
		pCharacter.m_pPointer->Initialise(v4Position, heading, eCharacterType, eACond_Default, role, &tempVelocity, false,
		                                  noWeapon, &tempTargetPosition, noTarget, false, 1.0f, true, false);
		fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &container = m_characterContainers[role];
		container.m_array[(uint32_t)container.m_size].m_pPointer = pCharacter.m_pPointer;
		container.m_size = (uint32_t)container.m_size + 1;
		pCharacter.m_pPointer->SetNetworkHandle(0);
	}
	if (pCharacter.m_pPointer != nullptr) {
		AddCharacterToTrack(pCharacter, reason);
	}
	return pCharacter;
}

// 0x235db0 CCharacterManager::AddCharacterToTrack
void CCharacterManager::AddCharacterToTrack(struct CAutoPtr_ICharacter_int_ piCharacter, ECreationReason reason) {
	m_numCreated[reason]++;
	SCreatedCharacters scc;
	scc.deadTimer = 0;
	scc.creationReason = reason;
	scc.pCharacter = piCharacter.m_pPointer;

	fixed_node_allocator_CCharacterManager__SCreatedCharacters_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_ &alloc = m_createdCharacters.m_allocator;
	fixed_list_node_pointers *node = alloc.m_next_free;
	if ((uint32_t)alloc.m_num_freed != 0) {
		fixed_list_node_pointers *next_next_free = alloc.m_next_free->prev;
		AsCreatedNode(node)->value = scc;
		alloc.m_next_free = next_next_free;
		alloc.m_num_freed = (uint32_t)alloc.m_num_freed - 1;
	} else {
		AsCreatedNode(node)->value = scc;
		alloc.m_next_free = &(reinterpret_cast<CreatedArrayNode *>(node) + 1)->pointers;
	}
	// push_back(node)
	alloc.m_size = (uint32_t)alloc.m_size + 1;
	node->prev = m_createdCharacters.m_end.prev;
	node->next = &m_createdCharacters.m_end;
	m_createdCharacters.m_end.prev->next = node;
	m_createdCharacters.m_end.prev = node;
}

// 0x235e78 CCharacterManager::CCharEnterExitManager::Add
bool CCharacterManager__CCharEnterExitManager::Add(struct CAutoPtr_IVehicle_int_ piVehicle, struct CAutoPtr_ICharacter_int_ piCharacter, EVehicleDoor enterExitDoor) {
	if (piVehicle.m_pPointer == nullptr || piCharacter.m_pPointer == nullptr) {
		return false;
	}
	CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters *enterExitCharacters = nullptr;
	if (Find(enterExitCharacters, piVehicle)) {
		if (enterExitCharacters->Find(piCharacter) < 0) {
			return enterExitCharacters->Add(piCharacter, enterExitDoor);
		}
		return false;
	}
	if ((uint32_t)m_enterExitVehicles.m_list.m_allocator.m_size == 8) {
		return false;
	}
	// Local SCharEnterExitCharacters: constructor and destructor inlined on the PS2 (destructor = Reset()
	// then a side-effect-free walk of the list), so build it in raw storage and never destroy it.
	alignas(SCharEECs) unsigned char storage[sizeof(SCharEECs)];
	SCharEECs *firstEnterExitCharacter = reinterpret_cast<SCharEECs *>(storage);
	DoorList &firstList = firstEnterExitCharacter->m_enterExitCharacters.m_list;
	firstList.m_allocator.m_num_freed = 0;
	firstList.m_allocator.m_size = 0;
	firstList.m_allocator.m_next_free = &firstList.m_allocator.m_array[0].pointers;
	firstList.m_end.next = &firstList.m_end;
	firstList.m_end.prev = &firstList.m_end;
	firstEnterExitCharacter->Reset();
	if (firstEnterExitCharacter->Add(piCharacter, enterExitDoor) == true) {
		SCharEECs &dst = m_enterExitVehicles.operator[](piVehicle);
		dst.m_enterExitCharacters.m_list = firstList;
		memcpy(&dst.m_enterExitCharacters.m_compare, &firstEnterExitCharacter->m_enterExitCharacters.m_compare, 1);
		firstEnterExitCharacter->Reset();
		return true;
	}
	firstEnterExitCharacter->Reset();
	return false;
}

// 0x235ff8 CCharacterManager::CCharEnterExitManager::Remove
bool CCharacterManager__CCharEnterExitManager::Remove(struct CAutoPtr_IVehicle_int_ piVehicle) {
	if (piVehicle.m_pPointer == nullptr) {
		return false;
	}
	auto er = m_enterExitVehicles.equal_range(piVehicle);
	fixed_list_node_pointers *node = er.first.debug.ptr;
	if (node == er.second.debug.ptr) {
		return false;
	}
	VehicleList &list = m_enterExitVehicles.m_list;
	fixed_list_node_pointers *prev = node->prev;
	fixed_list_node_pointers *next = node->next;
	prev->next = next;
	next->prev = prev;
	AsVehicleNode(node)->value.second.~SCharEECs();
	node->prev = list.m_allocator.m_next_free;
	list.m_allocator.m_next_free = node;
	list.m_allocator.m_num_freed = (uint32_t)list.m_allocator.m_num_freed + 1;
	list.m_allocator.m_size = (uint32_t)list.m_allocator.m_size - 1;
	return true;
}

// 0x2360a0 CCharacterManager::CCharEnterExitManager::Find
EVehicleDoor CCharacterManager__CCharEnterExitManager::Find(struct CAutoPtr_IVehicle_int_ piVehicle, struct CAutoPtr_ICharacter_int_ piCharacter) {
	if (piVehicle.m_pPointer == nullptr || piCharacter.m_pPointer == nullptr) {
		return EVehicleDoor_Undef;
	}
	auto er = m_enterExitVehicles.equal_range__c(piVehicle);
	fixed_list_node_pointers *end = &m_enterExitVehicles.m_list.m_end;
	fixed_list_node_pointers *it = (er.first.debug.ptr != er.second.debug.ptr) ? er.first.debug.ptr : end;
	if (it == end) {
		return EVehicleDoor_None;
	}
	return AsVehicleNode(it)->value.second.Find(piCharacter);
}

// 0x236128 CCharacterManager::CCharEnterExitManager::Find
struct CAutoPtr_ICharacter_int_ CCharacterManager__CCharEnterExitManager::Find(struct CAutoPtr_IVehicle_int_ piVehicle, EVehicleDoor door) {
	CAutoPtr_ICharacter_int_ none;
	none.m_pPointer = nullptr;
	if (piVehicle.m_pPointer == nullptr || door < 0) {
		return none;
	}
	auto er = m_enterExitVehicles.equal_range__c(piVehicle);
	fixed_list_node_pointers *end = &m_enterExitVehicles.m_list.m_end;
	fixed_list_node_pointers *it = (er.first.debug.ptr != er.second.debug.ptr) ? er.first.debug.ptr : end;
	if (it == end) {
		return none;
	}
	return AsVehicleNode(it)->value.second.Find(door);
}

// 0x2361b8 CCharacterManager::CCharEnterExitManager::Find
bool CCharacterManager__CCharEnterExitManager::Find(struct CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters *&enterExitCharacters, struct CAutoPtr_IVehicle_int_ piVehicle) {
	if (piVehicle.m_pPointer == nullptr) {
		return false;
	}
	auto er = m_enterExitVehicles.equal_range(piVehicle);
	fixed_list_node_pointers *end = &m_enterExitVehicles.m_list.m_end;
	fixed_list_node_pointers *it = (er.first.debug.ptr != er.second.debug.ptr) ? er.first.debug.ptr : end;
	if (it == end) {
		enterExitCharacters = nullptr;
		return false;
	}
	enterExitCharacters = &AsVehicleNode(it)->value.second;
	return true;
}

// 0x236238 CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::Add
bool CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters::Add(struct CAutoPtr_ICharacter_int_ piCharacter, EVehicleDoor enterExitDoor) {
	if (piCharacter.m_pPointer == nullptr) {
		return false;
	}
	EVehicleDoor door = enterExitDoor;
	if (door == EVehicleDoor_Undef) {
		door = piCharacter.m_pPointer->GetVehicleDoor();
	}
	if (door < 0) {
		return false;
	}
	auto er = m_enterExitCharacters.equal_range(door);
	fixed_list_node_pointers *end = &m_enterExitCharacters.m_list.m_end;
	fixed_list_node_pointers *it = (er.first.debug.ptr != er.second.debug.ptr) ? er.first.debug.ptr : end;
	if (it != end) {
		return false;
	}
	if ((uint32_t)m_enterExitCharacters.m_list.m_allocator.m_size == 4) {
		return false;
	}
	m_enterExitCharacters.operator[](door).m_pPointer = piCharacter.m_pPointer;
	return true;
}

// 0x236300 CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::Remove
bool CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters::Remove(struct CAutoPtr_ICharacter_int_ piCharacter) {
	if (piCharacter.m_pPointer == nullptr) {
		return false;
	}
	bool ret = false;
	DoorList &list = m_enterExitCharacters.m_list;
	fixed_list_node_pointers *end = &list.m_end;
	EVehicleDoor door = piCharacter.m_pPointer->GetVehicleDoor();
	if (-1 < door) {
		auto er = m_enterExitCharacters.equal_range(door);
		fixed_list_node_pointers *it = (er.first.debug.ptr != er.second.debug.ptr) ? er.first.debug.ptr : end;
		if (it != end && AsDoorNode(it)->value.second.m_pPointer == piCharacter.m_pPointer) {
			ret = true;
			EraseDoorNode(list, it);
		}
	}
	if (ret) {
		return ret;
	}
	// not found under its door: search the whole map (the last match wins)
	fixed_list_node_pointers *found = end;
	for (fixed_list_node_pointers *it = list.m_end.next; it != end; it = it->next) {
		if (AsDoorNode(it)->value.second.m_pPointer == piCharacter.m_pPointer) {
			found = it;
		}
	}
	if (found == end) {
		return ret;
	}
	ret = true;
	EraseDoorNode(list, found);
	return ret;
}

// 0x236478 CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::Find
EVehicleDoor CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters::Find(struct CAutoPtr_ICharacter_int_ piCharacter) {
	if (piCharacter.m_pPointer == nullptr) {
		return EVehicleDoor_Undef;
	}
	bool bFound = false;
	ICharacter *ret = nullptr;
	EVehicleDoor retDoor = EVehicleDoor_Undef;
	fixed_list_node_pointers *end = &m_enterExitCharacters.m_list.m_end;
	if (-1 < piCharacter.m_pPointer->GetVehicleDoor()) {
		EVehicleDoor key = piCharacter.m_pPointer->GetVehicleDoor();
		auto er = m_enterExitCharacters.equal_range__c(key);
		fixed_list_node_pointers *it = (er.first.debug.ptr != er.second.debug.ptr) ? er.first.debug.ptr : end;
		ret = (it != end) ? AsDoorNode(it)->value.second.m_pPointer : nullptr;
		if (ret != piCharacter.m_pPointer) {
			ret = nullptr;
		}
		retDoor = EVehicleDoor_Undef;
		if (ret != nullptr) {
			retDoor = piCharacter.m_pPointer->GetVehicleDoor();
		}
	} else {
		fixed_list_node_pointers *cit = m_enterExitCharacters.m_list.m_end.next;
		while (cit != end && !bFound) {
			if (AsDoorNode(cit)->value.second.m_pPointer == piCharacter.m_pPointer) {
				retDoor = AsDoorNode(cit)->value.first;
				ret = piCharacter.m_pPointer;
				bFound = true;
			}
			cit = cit->next;
		}
	}
	return (ret != nullptr) ? retDoor : EVehicleDoor_None;
}

// 0x2365d0 CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::Find
struct CAutoPtr_ICharacter_int_ CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters::Find(EVehicleDoor door) {
	CAutoPtr_ICharacter_int_ ret;
	ret.m_pPointer = nullptr;
	if (door < 0) {
		return ret;
	}
	auto er = m_enterExitCharacters.equal_range__c(door);
	fixed_list_node_pointers *end = &m_enterExitCharacters.m_list.m_end;
	fixed_list_node_pointers *it = (er.first.debug.ptr != er.second.debug.ptr) ? er.first.debug.ptr : end;
	if (it == end) {
		return ret;
	}
	ret.m_pPointer = AsDoorNode(it)->value.second.m_pPointer;
	return ret;
}

// 0x236768 CCharacterManager::GetMaxCharacterType
uint32 CCharacterManager::GetMaxCharacterType(ECreationReason reason) {
	return _17CCharacterManager_m_maxCharacterType[reason];
}

// 0x236780 CCharacterManager::GetNumberCreated
uint32 CCharacterManager::GetNumberCreated(ECreationReason reason) {
	return m_numCreated[reason];
}

// 0x236790 CCharacterManager::GetCharacters
struct fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &CCharacterManager::GetCharacters(ECharacterRoles eRole) {
	return m_characterContainers[eRole];
}

// 0x2367a8 CCharacterManager::CreateCharacter
struct CAutoPtr_ICharacter_int_ CCharacterManager::CreateCharacter(ECharacterType eType, struct MAv4 &v4Position, MAreal fHeading, EnumAnimCondition eAnimCondition, ECharacterRoles eRole, struct MAv4 &velocity, bool strafe, struct CAutoPtr_IWeapon_int_ weaponPtr, struct MAv4 &targetPosition, bool crouch, float health) {
	CAutoPtr_ICharacter_int_ pCharacter;
	pCharacter.m_pPointer = nullptr;
	if (CreateUninitialisedCharacter(eType, eRole, pCharacter)) {
		MAv4 tempVelocity;
		memcpy(&tempVelocity.m_Vector, &velocity.m_Vector, sizeof tempVelocity.m_Vector);
		MAv4 tempTargetPosition;
		memcpy(&tempTargetPosition.m_Vector, &targetPosition.m_Vector, sizeof tempTargetPosition.m_Vector);
		CAutoPtr_ICharacter_int_ noTarget;
		noTarget.m_pPointer = nullptr;
		pCharacter.m_pPointer->Initialise(v4Position, fHeading, eType, eAnimCondition, eRole, &tempVelocity, strafe,
		                                  weaponPtr, &tempTargetPosition, noTarget, crouch, health, true, false);
		fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &container = m_characterContainers[eRole];
		container.m_array[(uint32_t)container.m_size].m_pPointer = pCharacter.m_pPointer;
		container.m_size = (uint32_t)container.m_size + 1;
		pCharacter.m_pPointer->SetNetworkHandle(0);
	}
	return pCharacter;
}

// 0x236910 CCharacterManager::CreateCharacter
struct CAutoPtr_ICharacter_int_ CCharacterManager::CreateCharacter(ECharacterType eType, struct CAutoPtr_IVehicle_int_ piVehicle, struct MAv4 &v4Offset, ECharacterRoles eRole, EVehicleDoor eDoor, eAnimCondition eCondition, eAnimState eState, struct CAutoPtr_IWeapon_int_ weapon, eWeaponAnimType eHanded, float health) {
	CAutoPtr_ICharacter_int_ pCharacter;
	pCharacter.m_pPointer = nullptr;
	if (CreateUninitialisedCharacter(eType, eRole, pCharacter)) {
		pCharacter.m_pPointer->Initialise(piVehicle, v4Offset, eType, eRole, eDoor, eCondition, eState, weapon, eHanded, health, true);
		if (eRole == eCharacterRole_Civilian) {
			AddCharacterToTrack(pCharacter, eCreationReason_CivDriver);
		}
		pCharacter.m_pPointer->SetNetworkHandle(0);
		fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &container = m_characterContainers[eRole];
		container.m_array[(uint32_t)container.m_size].m_pPointer = pCharacter.m_pPointer;
		container.m_size = (uint32_t)container.m_size + 1;
	}
	return pCharacter;
}

// 0x236a60 CCharacterManager::GetCharacterAnimationType
eCharAnimType CCharacterManager::GetCharacterAnimationType(ECharacterType eType) {
	return ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->GetCharacterAnimationType(eType);
}

// 0x236a88 CCharacterManager::GetSkinGenericAnimationType
eCharAnimType CCharacterManager::GetSkinGenericAnimationType(ECharacterType eType) {
	return ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->GetSkinGenericAnimationType(eType);
}

// 0x236ab0 CCharacterManager::GetCharacterIdleFlags
uint16 CCharacterManager::GetCharacterIdleFlags(ECharacterType eType) {
	return ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->GetCharacterIdleFlags(eType);
}

// 0x236ad8 CCharacterManager::GetCharacterTypeFromCategory
ECharacterType CCharacterManager::GetCharacterTypeFromCategory(uint32 uiSelectionSeed, uint32 uiIncludeCategories, uint32 uiExcludeCategories, bool bAllowNullReturn, bool bIgnoreProbabilities) {
	return ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->GetCharacterFromCategories(uiSelectionSeed, uiIncludeCategories, uiExcludeCategories, bAllowNullReturn, bIgnoreProbabilities);
}

// 0x236b00 CCharacterManager::DeleteObject
void CCharacterManager::DeleteObject(struct CAutoPtr_const_ICharacter_int_ &piCharacter) {
	FreeCharacter(piCharacter);
}

// 0x236b20 CCharacterManager::CreateUninitialisedCharacter
bool CCharacterManager::CreateUninitialisedCharacter(ECharacterType eType, ECharacterRoles eRole, struct CAutoPtr_ICharacter_int_ &pC) {
	if ((uint32_t)m_characterContainers[eRole].m_size != 32) {
		CAutoPtr_ICharacter_int_ freeCharacter = GetFreeCharacter();
		pC.m_pPointer = freeCharacter.m_pPointer;
		if (freeCharacter.m_pPointer != nullptr) {
			((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->InstanceCreated(eType);
		}
	}
	return pC.m_pPointer != nullptr;
}

// 0x236b90 CCharacterManager::GetFreeCharacter
struct CAutoPtr_ICharacter_int_ CCharacterManager::GetFreeCharacter() {
	CAutoPtr_ICharacter_int_ pCharacter;
	pCharacter.m_pPointer = nullptr;
	uint32_t size = (uint32_t)m_freeCharacters.m_size;
	if (size != 0) {
		pCharacter.m_pPointer = m_freeCharacters.m_array[(uint32_t)m_freeCharacters.m_size - 1].m_pPointer;
		m_freeCharacters.m_size = size - 1;
	}
	return pCharacter;
}

// 0x236bd0 CCharacterManager::FindEnterExitCharacterInVehicle
EVehicleDoor CCharacterManager::FindEnterExitCharacterInVehicle(struct CAutoPtr_IVehicle_int_ piVehicle, struct CAutoPtr_ICharacter_int_ piCharacter) {
	return m_enterExitVehicleManager.Find(piVehicle, piCharacter);
}

// 0x236bf0 CCharacterManager::FindEnterExitCharacterInVehicle
struct CAutoPtr_ICharacter_int_ CCharacterManager::FindEnterExitCharacterInVehicle(struct CAutoPtr_IVehicle_int_ piVehicle, EVehicleDoor door) {
	return m_enterExitVehicleManager.Find(piVehicle, door);
}

// 0x236c10 CCharacterManager::AddEnterExitCharacterToVehicle
bool CCharacterManager::AddEnterExitCharacterToVehicle(struct CAutoPtr_IVehicle_int_ piVehicle, struct CAutoPtr_ICharacter_int_ piCharacter, EVehicleDoor enterExitDoor) {
	return m_enterExitVehicleManager.Add(piVehicle, piCharacter, enterExitDoor);
}

// 0x236c30 CCharacterManager::RemoveEnterExitCharacterFromVehicle
bool CCharacterManager::RemoveEnterExitCharacterFromVehicle(struct CAutoPtr_IVehicle_int_ piVehicle, struct CAutoPtr_ICharacter_int_ piCharacter) {
	return m_enterExitVehicleManager.Remove(piVehicle, piCharacter);
}

// 0x236c50 CCharacterManager::GetRandomFloat01
float CCharacterManager::GetRandomFloat01() {
	// HamsterRandomClass::asInt32 inlined
	HamsterRandomClass &rng = m_piRandomNumberGenerator;
	int index = (rng.m_index != 0) ? rng.m_index - 1 : 16;
	rng.m_index = index;
	rng.m_state[index] = (int)((uint32_t)rng.m_state[index] + (uint32_t)rng.m_state[(index + 5) % 17]);
	return (float)(uint32_t)rng.m_state[rng.m_index] * 2.3283064e-10f;
}

// 0x236cf0 CCharacterManager::CCharEnterExitManager::Remove
bool CCharacterManager__CCharEnterExitManager::Remove(struct CAutoPtr_IVehicle_int_ piVehicle, struct CAutoPtr_ICharacter_int_ piCharacter) {
	if (piVehicle.m_pPointer == nullptr || piCharacter.m_pPointer == nullptr) {
		return false;
	}
	CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters *enterExitCharacters = nullptr;
	if (!Find(enterExitCharacters, piVehicle)) {
		return false;
	}
	bool ret = enterExitCharacters->Remove(piCharacter);
	if (ret != true) {
		return ret;
	}
	if ((uint32_t)enterExitCharacters->m_enterExitCharacters.m_list.m_allocator.m_size != 0) {
		return ret;
	}
	return Remove(piVehicle);
}
