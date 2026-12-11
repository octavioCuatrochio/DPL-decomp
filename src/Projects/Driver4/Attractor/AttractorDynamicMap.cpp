// STATUS: PORTED untested: 0x15b7a8(Delete: PS2 crashed on all random inputs; reviewed twice vs asm, shares dmErase with Update which PASSed 1 trial)
// bucket: manual   PS2 file: Projects/Driver4/Attractor/AttractorDynamicMap.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Attractor/AttractorDynamicMap.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"


typedef fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ DMIter;

static bool dmHandleIsInvalid(const Handle__79_12531 &h) {
	return h.m_element == INVALID_ATTRACTOR_HANDLE.m_element && h.m_issue == INVALID_ATTRACTOR_HANDLE.m_issue;
}

static uint32_t dmSegment(MAv4 &pos) {
	float p[4];
	memcpy(p, &pos, 16);
	int x = (int)p[0];
	int z = (int)p[2];
	return (uint32_t)((((z + 10000) >> 2) & 0xf0) + (((x + 10000) >> 6) & 0xf));
}

// segmented_list::erase as the PS2 inlines it in Delete/Update: node to the free list, segment starts fixed up.
static void dmErase(attractor__DynamicMap *self, uint32_t segment, fixed_list_node_pointers *at) {
	fixed_list_node_pointers *prev = at->prev;
	fixed_list_node_pointers *next = at->next;
	prev->next = next;
	next->prev = prev;
	auto &alloc = self->m_map.m_list.m_allocator;
	at->prev = alloc.m_next_free;
	alloc.m_next_free = at;
	alloc.m_num_freed = (uint32)alloc.m_num_freed + 1;
	alloc.m_size = (uint32)alloc.m_size - 1;
	int seg = (int)segment;
	if (seg >= 0) {
		if (self->m_map.m_iter[seg].debug.ptr != at) return;
		self->m_map.m_iter[seg].debug.ptr = next;
		seg--;
		while (seg >= 0 && self->m_map.m_iter[seg].debug.ptr == at) {
			self->m_map.m_iter[seg].debug.ptr = next;
			seg--;
		}
	}
}

// 0x15b3d0 attractor::DynamicMap::DynamicMap
attractor__DynamicMap::attractor__DynamicMap() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t s;
  fixed_list_node_pointers *pfVar1;
  fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___
  *pfVar2;
  uint s;
  
  pfVar1 = &(this->m_map).m_list.m_end;
  pfVar2 = (this->m_map).m_iter;
  (this->m_map).m_list.m_end.prev = pfVar1;
  s = 0;
  (this->m_map).m_list.m_allocator.m_num_freed = 0;
  (this->m_map).m_list.m_allocator.m_size = 0;
  (this->m_map).m_list.m_allocator.m_next_free = (fixed_list_node_pointers *)this;
  (this->m_map).m_list.m_end.next = pfVar1;
  do {
    (pfVar2->debug).ptr = pfVar1;
    s = s + 1;
    pfVar2 = pfVar2 + 1;
  } while (s < 0x101);
  this->m_issue = 0;

  pfVar1 = &(this->m_store_Collectable).m_store.m_end;

  (this->m_store_Collectable).m_store.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&(this->m_store_Collectable).m_store;
  (this->m_store_Collectable).m_store.m_end.prev = pfVar1;
  (this->m_store_Collectable).m_store.m_end.next = pfVar1;
  (this->m_store_Collectable).m_store.m_allocator.m_num_freed = 0;
  (this->m_store_Collectable).m_store.m_allocator.m_size = 0;

                    /* inlined from Z:/Toolchain/D4/Data/Attractors/TypesInclude.txt */
  this->m_storage[0] = (IStore *)&this->m_store_None;
  this->m_storage[1] = (IStore *)&this->m_store_ParkedVehicle;
  this->m_storage[2] = (IStore *)&this->m_store_AntiParking;
  this->m_storage[3] = (IStore *)&this->m_store_Tree;
  this->m_storage[4] = (IStore *)&this->m_store_StreetLight;
  this->m_storage[5] = (IStore *)&this->m_store_TrafficLight;
  this->m_storage[6] = (IStore *)&this->m_store_Sound;
  this->m_storage[7] = (IStore *)&this->m_store_ParticleEffect;
  this->m_storage[8] = (IStore *)&this->m_store_VolumeParticleEffect;
  this->m_storage[9] = (IStore *)&this->m_store_Collectable;
  this->m_storage[10] = (IStore *)&this->m_store_CharacterSnapToLocation;
  this->m_storage[0xb] = (IStore *)&this->m_store_GunEffect;
  this->m_storage[0xf] = (IStore *)&this->m_store_ParkedPed;
  this->m_storage[0xc] = (IStore *)&this->m_store_GarageDisplayPosition;
  this->m_storage[0xd] = (IStore *)&this->m_store_SoundVolume;
  this->m_storage[0xe] = (IStore *)&this->m_store_EnvironmentLight;
}

// 0x15b600 attractor::DynamicMap::Add
struct Handle__79_12531 attractor__DynamicMap::Add(struct attractor__Base *attractor) {
	// locals in the PS2 build (incl. inlined callees):
	// EAttractorType type;
	// struct MAv4 pos;
	// StorageHandle storage_handle;
	// float pos_x;
	// float pos_z;
	// float pos;
	// uint32_t issue;
	EAttractorType type = (EAttractorType)(attractor->m_flags >> 10);
	MAv4 pos = attractor->GetPosition();
	uint32_t seg = dmSegment(pos);
	float p[4];
	memcpy(p, &pos, 16);
	if ((uint32)m_map.m_list.m_allocator.m_size != 1000) {
		StorageHandle sh = m_storage[(uint32_t)type]->Add(attractor);
		if (sh != nullptr) {
			DMIter first; first.debug.ptr = m_map.m_iter[seg].debug.ptr;
			DMIter last; last.debug.ptr = m_map.m_iter[seg + 1].debug.ptr;
			DMIter at = __lower_bound_fuz__fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element__1000__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____EAttractorType__int_(first, last, type, nullptr);
			Element tmp;
			memset(&tmp, 0, sizeof(tmp));
			DMIter it = m_map.insert(seg, at, tmp);
			Element &e = it.debug.data->value;
			e.m_segment = seg;
			e.m_type = (uint32_t)type;
			e.m_issue = m_issue;
			m_issue = m_issue + 1;
			e.m_position[0] = p[0];
			e.m_storage_handle = sh;
			e.m_position[1] = p[2];
			e.m_iter.x[0] = it.debug.ptr;
			Handle__79_12531 h;
			h.m_element = &e;
			h.m_issue = e.m_issue;
			return h;
		}
	}
	return INVALID_ATTRACTOR_HANDLE;
}

// 0x15b7a8 attractor::DynamicMap::Delete
void attractor__DynamicMap::Delete(struct Handle__79_12531 handle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle__79_12531 &lhs;
	// size_t seg;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ at;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ new_iter;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &new_iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &old_iter;
	// ptrdiff_t s;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &lhs;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &rhs;
	if (dmHandleIsInvalid(handle)) return;
	Element *elem = handle.m_element;
	m_storage[elem->m_type]->Delete(elem->m_storage_handle);
	elem = handle.m_element;
	dmErase(this, elem->m_segment, (fixed_list_node_pointers *)elem->m_iter.x[0]);
	handle.m_element->m_issue = handle.m_element->m_issue - 1;
}

// 0x15b908 attractor::DynamicMap::Update
void attractor__DynamicMap::Update(struct Handle__79_12531 &handle, struct attractor__Base *attractor) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t type;
	// struct MAv4 pos;
	// struct Handle__79_12531 &lhs;
	// float pos_x;
	// float pos_z;
	// float pos;
	// StorageHandle storage_handle;
	// size_t seg;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ at;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ new_iter;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &new_iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &old_iter;
	// ptrdiff_t s;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &lhs;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &rhs;
	if (dmHandleIsInvalid(handle)) return;
	uint32_t type = (uint32_t)attractor->m_flags >> 10;
	MAv4 pos = attractor->GetPosition();
	float p[4];
	memcpy(p, &pos, 16);
	uint32_t seg = dmSegment(pos);
	Element *elem = handle.m_element;
	if (elem->m_type != type) {
		StorageHandle sh = m_storage[type]->Add(attractor);
		if (sh == nullptr) {
			Handle__79_12531 copy = handle;
			Delete(copy);
			handle = INVALID_ATTRACTOR_HANDLE;
			return;
		}
		m_storage[handle.m_element->m_type]->Delete(handle.m_element->m_storage_handle);
		handle.m_element->m_type = type;
		handle.m_element->m_storage_handle = sh;
		handle.m_element->m_position[0] = p[0];
		handle.m_element->m_position[1] = p[2];
	}
	elem = handle.m_element;
	if (elem->m_segment == seg) {
		attractor__Base &base = m_storage[type]->Get(elem->m_storage_handle);
		uint32_t size = attractor__GetSize((uint32_t)base.GetType());
		memcpy(&base, attractor, size);
		handle.m_element->m_position[0] = p[0];
		handle.m_element->m_position[1] = p[2];
		return;
	}
	DMIter first; first.debug.ptr = m_map.m_iter[seg].debug.ptr;
	DMIter last; last.debug.ptr = m_map.m_iter[seg + 1].debug.ptr;
	DMIter at = __lower_bound_fuz__fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element__1000__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____unsigned_int__int_(first, last, type, nullptr);
	Element tmp;
	memset(&tmp, 0, sizeof(tmp));
	DMIter it = m_map.insert(seg, at, tmp);
	Element &e = it.debug.data->value;
	e.m_segment = seg;
	e.m_type = type;
	e.m_issue = handle.m_element->m_issue;
	e.m_position[0] = p[0];
	e.m_position[1] = p[2];
	e.m_storage_handle = handle.m_element->m_storage_handle;
	e.m_iter.x[0] = it.debug.ptr;
	Element *old = handle.m_element;
	dmErase(this, old->m_segment, (fixed_list_node_pointers *)old->m_iter.x[0]);
	handle.m_element->m_issue = handle.m_element->m_issue - 1;
	handle.m_element = &e;
}

// 0x15bca8 attractor::DynamicMap::FindAttractors
void attractor__DynamicMap::FindAttractors(struct Search &search, struct AccessorObjectBase &accessor) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t seg_min_x;
	// uint32_t seg_max_x;
	// uint32_t seg_max_z;
	// float radiusSq;
	// MAreal result;
	// uint32_t seg_z;
	// uint32_t seg_x;
	// TCIter attr;
	// uint32_t unclamped_grid_coord_x;
	// uint32_t unclamped_grid_coord_z;
	// float diff_x;
	// float diff_z;
	// float distSq;
	float where_x = AP_F4(search.m_where.m_Vector)[0];
	float where_z = AP_F4(search.m_where.m_Vector)[2];
	float radius = search.m_radius;
	float radiusSq = radius * radius;
	// PS2: cvt.w.s truncates toward zero
	uint32_t seg_max_z = (uint32_t)(((int)(where_z + radius) + 10000) >> 6) + 1;
	uint32_t seg_min_z = (uint32_t)(((int)(where_z - radius) + 10000) >> 6);
	uint32_t seg_min_x = (uint32_t)(((int)(where_x - radius) + 10000) >> 6);
	uint32_t seg_max_x = (uint32_t)(((int)(where_x + radius) + 10000) >> 6) + 1;
	for (uint32_t seg_z = seg_min_z; seg_z < seg_max_z; seg_z++) {
		for (uint32_t seg_x = seg_min_x; seg_x < seg_max_x; seg_x++) {
			uint32_t idx = (seg_z & 0xf) * 0x10 + (seg_x & 0xf);
			fixed_list_const_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ first;
			first.debug.ptr = m_map.m_iter[idx].debug.ptr;
			fixed_list_const_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ last;
			last.debug.ptr = m_map.m_iter[idx + 1].debug.ptr;
			EAttractorType type = search.m_type;
			auto attr = __lower_bound_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element__1000__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____EAttractorType__int_(first, last, type, nullptr);
			for (; attr.debug.ptr != last.debug.ptr && attr.debug.data->value.m_type == (uint32_t)search.m_type; attr.debug.ptr = attr.debug.ptr->next) {
				Element &elem = attr.debug.data->value;
				float diff_z = elem.m_position[1] - where_z;
				float diff_x = elem.m_position[0] - where_x;
				float distSq = diff_x * diff_x + diff_z * diff_z;
				if (distSq <= radiusSq) {
					attractor__Base &base = m_storage[elem.m_type]->Get(elem.m_storage_handle);
					accessor.AddResult(base, distSq);
				}
			}
		}
	}
}

// 0x15bf40 attractor::DynamicMap::Initialise
void attractor__DynamicMap::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t i;
  IStore *pIVar1;
  IStore **ppIVar2;
  int i;
  
  ppIVar2 = this->m_storage;
  i = 0;
  pIVar1 = *ppIVar2;
  while( true ) {
    i = i + 1;
    ppIVar2 = ppIVar2 + 1;
    (pIVar1)->Clear();
    if (i == 0x10) break;
    pIVar1 = *ppIVar2;
  }
  ((ri__segmented_list_256__fuz__fixed_list_attractor__dynamic_map__Element__1000__ri__fuz_container_failure_policy___ *)(&this->m_map))->clear();
  return;
}

// 0x15bfb8 attractor::DynamicMap::Get
struct attractor__Base &attractor__DynamicMap::Get(struct Handle__79_12531 handle) {
	return m_storage[handle.m_element->m_type]->Get(handle.m_element->m_storage_handle);
}
