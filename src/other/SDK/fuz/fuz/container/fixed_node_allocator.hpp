// STATUS: PORTED untested: all 15 (PS2 crashes on every random input: m_next_free is a garbage pointer) 0x38d710 0x38da90 0x38ef60 0x38f6d8 0x390168 0x390478 0x390638 0x396370 0x39f0b0 0x3a1110 0x3ac2d0 0x3b5068 0x3b6158 0x3d9ad0 0x3d9c58 | asm-reviewed 2026-12-12: deallocate 0x390638/0x396370 rewritten with named fields (raw PS2 node-index offsets were wrong on PC)
// bucket: manual   PS2 file: other/SDK/fuz/fuz/container/fixed_node_allocator.hpp
// Bodies: python3 -I tools/agent.py body other/SDK/fuz/fuz/container/fixed_node_allocator.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <type_traits>
#include <new>
#include <string.h>

// fuz::fixed_node_allocator<T,N,...>::allocate, with the copy-construction step supplied by the caller:
// take the head of the free list if nodes were freed, else the next never-used node.
template <class A, class Construct>
static struct fixed_list_node_pointers *fna_allocate(A *a, Construct construct) {
	typedef typename std::remove_reference<decltype(a->m_array[0])>::type Node;
	Node *node = reinterpret_cast<Node *>(a->m_next_free);
	if (a->m_num_freed != 0) {
		struct fixed_list_node_pointers *next_next_free = reinterpret_cast<struct fixed_list_node_pointers *>(node)->prev;
		construct(node);
		a->m_next_free = next_next_free;
		a->m_num_freed = a->m_num_freed - 1;
	} else {
		construct(node);
		a->m_next_free = reinterpret_cast<struct fixed_list_node_pointers *>(node + 1);
	}
	a->m_size = a->m_size + 1;
	return reinterpret_cast<struct fixed_list_node_pointers *>(node);
}
#define FNA_COPY(T) fna_allocate(this, [&](auto *node) { new (&node->value) T(val); })

// 0x38d710 fuz::fixed_node_allocator<fragment::StaticNonPhysical, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_fragment__StaticNonPhysical__20__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct fragment__StaticNonPhysical &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_fragment__StaticNonPhysical_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_fragment__StaticNonPhysical_fuz__fixed_list_node_pointers_ *to;
	// struct fragment__StaticNonPhysical &from;
	// void *place;
	// struct fragment__StaticNonPhysical &val;
	// struct fragment__StaticNonPhysical &_ctor_arg;
	// struct fixed_vector_ParticleEffectData__EffectRef_2_ri__fuz_container_failure_policy_ &rhs;
	// size_t size;
	// Hand-written from the asm (0x38d710): inlined copy ctor copies only the m_size used particle effects.
	return fna_allocate(this, [&](auto *node) {
		struct fragment__StaticNonPhysical &to = node->value;
		to.m_instance_to_world = val.m_instance_to_world;
		to.m_model_handle = val.m_model_handle;
		to.m_bounding_radius = val.m_bounding_radius;
		to.m_visible = val.m_visible;
		to.m_region_id = val.m_region_id;
		to.m_active = val.m_active;
		size_t size = val.m_effects.m_size;
		to.m_effects.m_size = size;
		for (size_t i = 0; i < size; i++) to.m_effects.m_array[i] = val.m_effects.m_array[i];
	});
}

// 0x38da90 fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_fragment__VehiclePanel__20__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct fragment__VehiclePanel &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_fragment__VehiclePanel_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_fragment__VehiclePanel_fuz__fixed_list_node_pointers_ *to;
	// struct fragment__VehiclePanel &from;
	// void *place;
	// struct fragment__VehiclePanel &val;
	// struct fragment__VehiclePanel &_ctor_arg;
	// Hand-written from the asm (0x38da90): copy-construct the value into the node.
	return FNA_COPY(struct fragment__VehiclePanel);
}

// 0x38ef60 fuz::fixed_node_allocator<AIManagerCharacterClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_AIManagerCharacterClass__32__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct AIManagerCharacterClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *to;
	// struct AIManagerCharacterClass &from;
	// void *place;
	// struct AIManagerCharacterClass &val;
	// struct AIManagerCharacterClass &_ctor_arg;
	// struct ResidentAreaDependantInterface &_ctor_arg;
	// struct IInterface &_ctor_arg;
	// Hand-written from the asm (0x38ef60): copy-construct the value into the node.
	return FNA_COPY(struct AIManagerCharacterClass);
}

// 0x38f6d8 fuz::fixed_node_allocator<AISearchPathFinderStateClass, 200, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_AISearchPathFinderStateClass__200__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct AISearchPathFinderStateClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_AISearchPathFinderStateClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AISearchPathFinderStateClass_fuz__fixed_list_node_pointers_ *to;
	// struct AISearchPathFinderStateClass &from;
	// void *place;
	// struct AISearchPathFinderStateClass &val;
	// struct AISearchPathFinderStateClass &rhs;
	// Hand-written from the asm (0x38f6d8): the inlined copy ctor reads every field through its getter.
	return fna_allocate(this, [&](auto *node) {
		struct AISearchPathFinderStateClass &to = node->value;
		struct AIVector2FloatClass &position = val.GetPositionVector();
		to.m_PositionVector.m_s = position.m_s;
		to.m_PositionVector.m_t = position.m_t;
		to.m_CellMapCoords = val.GetCellMapCoords();
		to.m_uiRegionIndex = val.GetRegionIndex();
		to.m_uiHeightLevel = val.GetHeightLevel();
		to.m_uiHeadingDirection = val.GetHeadingDirection();
		to.m_iParentTurning = val.GetParentTurning();
		to.m_ui8PortalIndex = val.GetPortalIndex();
	});
}

// 0x390168 fuz::fixed_node_allocator<AISearchPathFinderStateClass, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_AISearchPathFinderStateClass__8__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct AISearchPathFinderStateClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_AISearchPathFinderStateClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AISearchPathFinderStateClass_fuz__fixed_list_node_pointers_ *to;
	// struct AISearchPathFinderStateClass &from;
	// void *place;
	// struct AISearchPathFinderStateClass &val;
	// struct AISearchPathFinderStateClass &rhs;
	// Hand-written from the asm (0x390168): the inlined copy ctor reads every field through its getter.
	return fna_allocate(this, [&](auto *node) {
		struct AISearchPathFinderStateClass &to = node->value;
		struct AIVector2FloatClass &position = val.GetPositionVector();
		to.m_PositionVector.m_s = position.m_s;
		to.m_PositionVector.m_t = position.m_t;
		to.m_CellMapCoords = val.GetCellMapCoords();
		to.m_uiRegionIndex = val.GetRegionIndex();
		to.m_uiHeightLevel = val.GetHeightLevel();
		to.m_uiHeadingDirection = val.GetHeadingDirection();
		to.m_iParentTurning = val.GetParentTurning();
		to.m_ui8PortalIndex = val.GetPortalIndex();
	});
}

// 0x390478 fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass, 3, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_AICopCarCoordinatorCopStatusClass__3__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct AICopCarCoordinatorCopStatusClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_AICopCarCoordinatorCopStatusClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AICopCarCoordinatorCopStatusClass_fuz__fixed_list_node_pointers_ *to;
	// struct AICopCarCoordinatorCopStatusClass &from;
	// void *place;
	// struct AICopCarCoordinatorCopStatusClass &val;
	// struct AICopCarCoordinatorCopStatusClass &_ctor_arg;
	// Hand-written from the asm (0x390478): copy-construct the value into the node.
	return FNA_COPY(struct AICopCarCoordinatorCopStatusClass);
}

// 0x390638 fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::deallocate
void fuz__fixed_node_allocator_AISearchPathFinderCellMapPortalClass__16__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::deallocate(struct fixed_list_node_pointers *ptr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderStateClass_8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_node_pointers *ptr;
	// inlined ~AISearchPathFinderCellMapPortalClass: walks value.m_PortalStateList (PS2 node+0x114 = m_end),
	// whose elements are trivially destructible: the walk has no effect but is kept as in the asm.
	auto &portalStateList = static_cast<fixed_node_AISearchPathFinderCellMapPortalClass_fuz__fixed_list_node_pointers_ *>(ptr)->value.m_PortalStateList;
	for (fixed_list_node_pointers *node = portalStateList.m_end.next; node != &portalStateList.m_end; node = node->next) {
	}
	ptr->prev = this->m_next_free;
	this->m_next_free = ptr;
  this->m_num_freed = this->m_num_freed + 1;
  this->m_size = this->m_size - 1;
  return;
}

// 0x396370 fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::deallocate
void fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class__5__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::deallocate(struct fixed_list_node_pointers *ptr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__CharacterData__Class_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_node_pointers *ptr;
	// inlined ~AI::Cop::Felon::Suspect::Class: walks value.m_characterDataList (PS2 node+0x2b0 = m_end),
	// whose elements are trivially destructible: the walk has no effect but is kept as in the asm.
	auto &characterDataList = static_cast<fixed_node_AI__Cop__Felon__Suspect__Class_fuz__fixed_list_node_pointers_ *>(ptr)->value.m_characterDataList;
	for (fixed_list_node_pointers *node = characterDataList.m_end.next; node != &characterDataList.m_end; node = node->next) {
	}
	ptr->prev = this->m_next_free;
	this->m_next_free = ptr;
  this->m_num_freed = this->m_num_freed + 1;
  this->m_size = this->m_size - 1;
  return;
}

// 0x39f0b0 fuz::fixed_node_allocator<CBuildInfo::SBuildInfo, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_CBuildInfo__SBuildInfo__12__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct SBuildInfo &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_CBuildInfo__SBuildInfo_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_CBuildInfo__SBuildInfo_fuz__fixed_list_node_pointers_ *to;
	// struct SBuildInfo &from;
	// void *place;
	// struct SBuildInfo &val;
	// Hand-written from the asm (0x39f0b0): copy-construct the value into the node.
	return FNA_COPY(struct SBuildInfo);
}

// 0x3a1110 fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_CLifeSystemCommentLog__MissionComment__5__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct MissionComment &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_CLifeSystemCommentLog__MissionComment_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_CLifeSystemCommentLog__MissionComment_fuz__fixed_list_node_pointers_ *to;
	// struct MissionComment &from;
	// void *place;
	// struct MissionComment &val;
	// struct MissionComment &_ctor_arg;
	// Hand-written from the asm (0x3a1110): copy-construct the value into the node.
	return FNA_COPY(struct MissionComment);
}

// 0x3ac2d0 fuz::fixed_node_allocator<pair<EMenu, CMenuManager::SMenuHelper>, 6, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_pair_EMenu__CMenuManager__SMenuHelper___6__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct pair_const_EMenu_CMenuManager__SMenuHelper_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_pair_const_EMenu_CMenuManager__SMenuHelper__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_pair_const_EMenu_CMenuManager__SMenuHelper__fuz__fixed_list_node_pointers_ *to;
	// struct pair_const_EMenu_CMenuManager__SMenuHelper_ &from;
	// void *place;
	// struct pair_const_EMenu_CMenuManager__SMenuHelper_ &val;
	// struct pair_const_EMenu_CMenuManager__SMenuHelper_ &_ctor_arg;
	// Hand-written from the asm (0x3ac2d0): copy-construct the value into the node.
	return FNA_COPY(struct pair_const_EMenu_CMenuManager__SMenuHelper_);
}

// 0x3b5068 fuz::fixed_node_allocator<pair<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_pair_hamster__CAutoPtr_IVehicle__int___CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters___8__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__fuz__fixed_list_node_pointers_ *to;
	// struct pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters_ &from;
	// void *place;
	// struct pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters_ &val;
	// struct pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters_ &_ctor_arg;
	// Hand-written from the asm (0x3b5068): copy-construct the value into the node.
	return FNA_COPY(struct pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters_);
}

// 0x3b6158 fuz::fixed_node_allocator<static_inst::Region, 11, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_static_inst__Region__11__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct static_inst__Region &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_static_inst__Region_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_static_inst__Region_fuz__fixed_list_node_pointers_ *to;
	// struct static_inst__Region &from;
	// void *place;
	// struct static_inst__Region &val;
	// Hand-written from the asm (0x3b6158): copy-construct the value into the node.
	return FNA_COPY(struct static_inst__Region);
}

// 0x3d9ad0 fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneSegmentClass__16__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct AI__Civilian__Journey__RoadNormalLaneSegmentClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_AI__Civilian__Journey__RoadNormalLaneSegmentClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AI__Civilian__Journey__RoadNormalLaneSegmentClass_fuz__fixed_list_node_pointers_ *to;
	// struct AI__Civilian__Journey__RoadNormalLaneSegmentClass &from;
	// void *place;
	// struct AI__Civilian__Journey__RoadNormalLaneSegmentClass &val;
	// struct AI__Civilian__Journey__RoadNormalLaneSegmentClass &_ctor_arg;
	// struct SegmentClass &_ctor_arg;
	// Hand-written from the asm (0x3d9ad0): full (16 nodes) -> the PS2 halts in a break 0,1 loop; else copy-construct.
	if (this->m_size == 16) {
		do {
			__builtin_trap() /* break 1 */;
		} while (true);
	}
	return FNA_COPY(struct AI__Civilian__Journey__RoadNormalLaneSegmentClass);
}

// 0x3d9c58 fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate
struct fixed_list_node_pointers *fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass__16__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(struct AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass_fuz__fixed_list_node_pointers_ *to;
	// struct AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass &from;
	// void *place;
	// struct AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass &val;
	// struct AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass &_ctor_arg;
	// struct SegmentClass &_ctor_arg;
	// Hand-written from the asm (0x3d9c58): full (16 nodes) -> the PS2 halts in a break 0,1 loop; else copy-construct.
	if (this->m_size == 16) {
		do {
			__builtin_trap() /* break 1 */;
		} while (true);
	}
	return FNA_COPY(struct AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass);
}

