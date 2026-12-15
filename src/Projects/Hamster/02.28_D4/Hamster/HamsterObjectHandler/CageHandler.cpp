// STATUS: PORTED
// note (regression 2026-12-11): GetCageFreeSlotCount now binds the singleton by reference (was a 0x480-byte copy); get_registered_size_and_alignment / CreateCageObject 1 trial each = singleton first-use guard + raw typed_node storage (see singleton.hpp)
// note (retest 2026-12-14, classified): FreeCageSlot 0x2a4f68 1/400 = the free-list link written into a raw-bytes object is 8 bytes on PC, 4 on the PS2 (PC pointer size); random worlds now get an empty cage table (tester)
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CageHandler.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CageHandler.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_data.h"

// 0x2a4d20 hamster::cage_detail::get_registered_size_and_alignment
struct size_alignment_pair hamster__cage_detail__get_registered_size_and_alignment(ECageType eCage) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cage_object_registration_refcount reg;
	// struct pair_hamster__cage_detail__cage_object_registration_refcount___hamster__cage_detail__cage_object_registration_refcount___ er;
	// struct size_alignment_pair result;
	// size_t index;
	cage_object_registration_refcount reg;
	memset(&reg, 0, sizeof(reg));
	reg.registration.cage = eCage;
	cage_registration_container &vec = ri__singleton_fuz__fixed_vector_hamster__cage_detail__cage_object_registration_refcount__128__ri__fuz_container_failure_policy_____get();
	cage_object_registration_refcount *first = &vec.m_array[0];
	cage_object_registration_refcount *last = first + vec.m_size;
	cage_object_registration_cage_sort comp;
	pair_hamster__cage_detail__cage_object_registration_refcount___hamster__cage_detail__cage_object_registration_refcount___ er =
		__equal_range_hamster__cage_detail__cage_object_registration_refcount____hamster__cage_detail__cage_object_registration_refcount__hamster__cage_detail__cage_object_registration_cage_sort__int_(first, last, reg, comp, nullptr);
	// PS2: the default {size, alignment} is the constant at 0x443ee0 = {4, 4}
	uint32_t size = 4;
	uint32_t alignment = 4;
	for (cage_object_registration_refcount *e = er.first; e != er.second; e++) {
		if (size < (uint32_t)e->registration.size_alignment.size) size = (uint32_t)e->registration.size_alignment.size;
		if (alignment < (uint32_t)e->registration.size_alignment.alignment) alignment = (uint32_t)e->registration.size_alignment.alignment;
	}
	uint32_t padded = (size - 1) + alignment;   // 32-bit; alignment >= 4 so no divide by zero
	size_alignment_pair result;
	result.size = padded - padded % alignment;
	result.alignment = alignment;
	return result;
}

// 0x2a4e48 hamster::cage_detail::RegisterCagedType
void hamster__cage_detail__RegisterCagedType(ECageType eCage, size_t size, size_t alignment) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cage_object_registration_refcount reg;
	// struct pair_hamster__cage_detail__cage_object_registration_refcount___hamster__cage_detail__cage_object_registration_refcount___ er;
	// size_t index;
	cage_object_registration_refcount reg;
	memset(&reg, 0, sizeof(reg));
	reg.registration.size_alignment.size = size;
	reg.registration.size_alignment.alignment = alignment;
	reg.registration.cage = eCage;
	cage_registration_container &vec = ri__singleton_fuz__fixed_vector_hamster__cage_detail__cage_object_registration_refcount__128__ri__fuz_container_failure_policy_____get();
	cage_object_registration_refcount *first = &vec.m_array[0];
	cage_object_registration_refcount *last = first + vec.m_size;
	cage_object_registration_refcount_sort comp;
	pair_hamster__cage_detail__cage_object_registration_refcount___hamster__cage_detail__cage_object_registration_refcount___ er =
		__equal_range_hamster__cage_detail__cage_object_registration_refcount____hamster__cage_detail__cage_object_registration_refcount__hamster__cage_detail__cage_object_registration_refcount_sort__int_(first, last, reg, comp, nullptr);
	if (er.first == er.second) {
		vec.insert(er.first, reg);
	} else {
		er.first->count = er.first->count + 1;
	}
}

// 0x2a4ef8 hamster::cage_detail::AllocateCageSlot
void *hamster__cage_detail__AllocateCageSlot(ECageType eCage) {
	// locals in the PS2 build (incl. inlined callees):
	// void *result;
	// size_t nCage;
	// PS2 free-list links are 4-byte words in the object memory; PC links are pointer-sized
	cage_handler_data &handler = ri__singleton_hamster__cage_detail__cage_handler_data___get();
	cage_data &slot = handler.data[eCage];
	size_t nFreed = slot.m_num_freed;
	void *result = slot.m_next_free;
	if (nFreed == 0) {
		slot.m_next_free = (void *)((char *)result + slot.m_object_size);
	} else {
		void *link = dpl_load32<void>(result);
		slot.m_num_freed = nFreed - 1;
		slot.m_next_free = link;
	}
	slot.m_size = slot.m_size + 1;
	return result;
}

// 0x2a4f68 hamster::cage_detail::FreeCageSlot
void hamster__cage_detail__FreeCageSlot(ECageType eCage, void *ptr) {
	// locals in the PS2 build (incl. inlined callees):
	// void *slot_ptr;
	// size_t nCage;
	// PS2 int division (signed) of the byte offset; link stored pointer-sized on PC
	cage_handler_data &handler = ri__singleton_hamster__cage_detail__cage_handler_data___get();
	cage_data &slot = handler.data[eCage];
	// PS2: 32-bit unsigned (divu) offset/size, all wrapping at 32 bits
	uint32_t base = dpl_word32(slot.m_cage_ptr);
	uint32_t osz = (uint32_t)slot.m_object_size;
	uint32_t off = dpl_word32(ptr) - base;
	uint32_t slot_addr = (off / osz) * osz + base;
	void *slot_ptr = dpl_ptr32<void>(slot_addr);
	dpl_store32(slot_ptr, slot.m_next_free);
	slot.m_next_free = slot_ptr;
	slot.m_num_freed = slot.m_num_freed + 1;
	slot.m_size = slot.m_size - 1;
}

// 0x2a4fe8 hamster::CreateCageObject
void hamster__CreateCageObject(ECageType eCage, size_t capacity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct size_alignment_pair pair;
	// struct memory_tracker hamster_mem_tracker_object;
	// size_t nCage;
	// unsigned int nAlignment;
	cage_handler_data &handler = ri__singleton_hamster__cage_detail__cage_handler_data___get();
	cage_data *pcVar5 = &handler.data[eCage];
	size_alignment_pair pair = hamster__cage_detail__get_registered_size_and_alignment(eCage);
	pcVar5->m_capacity = capacity;
	char *name = hamster__GetCageName(eCage);
	memorylogging_opentag(char___ri__temp_string_c_hamster__memory_tracker_((char *)"Hamster cage - %s", name));
	void *mem = memalign_dbg(pair.alignment, (uint32_t)pair.size * (uint32_t)capacity, const_cast<char *>("z:/Projects/Shared-All/Include/AllocateAligned.h"), 0x11);
	pcVar5->m_next_free = mem;
	pcVar5->m_cage_ptr = mem;
	pcVar5->m_size = 0;
	pcVar5->m_num_freed = 0;
	pcVar5->m_object_size = pair.size;
	memorylogging_closetag();
}

// 0x2a50b8 hamster::DeleteCageObject
void hamster__DeleteCageObject(ECageType eCage) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t nCage;
  cage_handler_data *pcVar1;
  
  cage_handler_data &__rv = ri__singleton_hamster__cage_detail__cage_handler_data___get();
  pcVar1 = &__rv;
  free_dbg(pcVar1->data[eCage].m_cage_ptr);
  memset(pcVar1->data + eCage,0,sizeof(pcVar1->data[0]));
  return;
}

// 0x2a5108 hamster::FindCageSlot
ECageType hamster__FindCageSlot(void *ptr) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t n;
	// PS2 asm: scan the 48 cage_data slots in order; a slot matches when cage_ptr != 0 and
	// cage_ptr <= ptr < cage_ptr + object_size * capacity. Not found: returns 48 (ECageType_End).
	cage_handler_data &handler = ri__singleton_hamster__cage_detail__cage_handler_data___get();
	uintptr_t target = (uintptr_t)ptr;
	for (int i = 0; i < 48; i++) {
		cage_data &slot = handler.data[i];
		uintptr_t base = (uintptr_t)slot.m_cage_ptr;
		if (base == 0 || target < base) {
			continue;
		}
		// asm 0x2a5144 mult/addu: the span is a 32-bit product (wraps like the PS2's)
		uintptr_t end = base + (uint32_t)(slot.m_object_size * slot.m_capacity);
		if (target < end) {
			return (ECageType)i;
		}
	}
	return ECageType_End;
}

// 0x2a5180 hamster::GetCageFreeSlotCount
size_t hamster__GetCageFreeSlotCount(ECageType eCage) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t nCage;
  cage_handler_data *pcVar1;
  
  cage_handler_data &__rv5d30c6 = (ri__singleton_hamster__cage_detail__cage_handler_data___get());
  pcVar1 = &__rv5d30c6;
  return pcVar1->data[eCage].m_capacity - pcVar1->data[eCage].m_size;
}

