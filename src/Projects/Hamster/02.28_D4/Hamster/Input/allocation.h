// STATUS: PORTED intended: PC layout (empty singleton base: table16_ at +0 not +4; block arrays' element stride differs; Deallocate range test on PC addresses). Ported per asm
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Input/allocation.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// Free-list links live in the first 32-bit word of each fixed-size block (PS2 type__60_2358 is 4 bytes).
static inline unsigned int *alloc_block(void *table, unsigned int idx, unsigned int block_size) {
	return (unsigned int *)((unsigned char *)table + idx * block_size);
}

// in_range(test, begin, end): begin <= test < end (inlined on PS2)
static inline bool alloc_in_range(void *test, void *begin, void *end) {
	return (uintptr_t)test >= (uintptr_t)begin && (uintptr_t)test < (uintptr_t)end;
}

#ifdef DPL_PC_BUILD
// PC: the input wrappers are larger (8-byte vtable / pointers): some exceed the PS2's largest 64-byte block, so the PC
// build adds a 128-byte bucket (as many blocks as the 64-byte table) used only by those sizes
alignas(16) static unsigned char s_pcTable128[0x40][128];
static unsigned int s_pcNext128[0x40];
static unsigned int s_pcIndex128 = 0;
static bool s_pcInit128 = false;
static void *pc_alloc128() {
	if (!s_pcInit128) {
		for (unsigned int i = 0; i < 0x40; i++) s_pcNext128[i] = i + 1;
		s_pcInit128 = true;
	}
	if (s_pcIndex128 == 0x40) return nullptr;
	unsigned int idx = s_pcIndex128;
	s_pcIndex128 = s_pcNext128[idx];
	return s_pcTable128[idx];
}
static bool pc_free128(void *address) {
	if (!alloc_in_range(address, s_pcTable128, s_pcTable128 + 0x40)) return false;
	unsigned int idx = (unsigned int)(((uintptr_t)address - (uintptr_t)s_pcTable128) >> 7);
	s_pcNext128[idx] = s_pcIndex128;
	s_pcIndex128 = idx;
	return true;
}
#endif

// 0x3c3790 NHamsterInput::CAllocation::CAllocation
NHamsterInput__CAllocation::NHamsterInput__CAllocation() {
	for (unsigned int i = 0; i < 0x50; i++) *alloc_block(&table16_, i, 16) = i + 1;
	block_index16_.n = 0;
	for (unsigned int i = 0; i < 0x20; i++) *alloc_block(&table32_, i, 32) = i + 1;
	block_index32_.n = 0;
	for (unsigned int i = 0; i < 0x40; i++) *alloc_block(&table64_, i, 64) = i + 1;
	block_index64_.n = 0;
}

// 0x3c4200 NHamsterInput::CAllocation::Allocate
void *NHamsterInput__CAllocation::Allocate(unsigned int n) {
	unsigned int *p = nullptr;
	if (n < 0x11) {
		unsigned int idx = block_index16_.n;
		if (idx == 0x50) {
			p = nullptr;
		} else {
			p = alloc_block(&table16_, idx, 16);
			block_index16_.n = *p;
		}
	}
	if (p == nullptr) {
		if (n < 0x21) {
			unsigned int idx = block_index32_.n;
			if (idx == 0x20) {
				p = nullptr;
			} else {
				p = alloc_block(&table32_, idx, 32);
				block_index32_.n = *p;
			}
		}
		if (p == nullptr && n < 0x41) {
			unsigned int idx = block_index64_.n;
			if (idx == 0x40) {
				p = nullptr;
			} else {
				p = alloc_block(&table64_, idx, 64);
				block_index64_.n = *p;
			}
		}
	}
#ifdef DPL_PC_BUILD
	if (p == nullptr && n > 0x40 && n <= 0x80) return pc_alloc128();
#endif
	return p;
}

// 0x3c4598 NHamsterInput::CAllocation::Deallocate
void NHamsterInput__CAllocation::Deallocate(void *address) {
	bool deallocated;
#ifdef DPL_PC_BUILD
	if (address != nullptr && pc_free128(address)) return;
#endif
	if (address != nullptr && alloc_in_range(address, &table16_, &block_index16_)) {
		unsigned int idx = (unsigned int)((uintptr_t)address - (uintptr_t)&table16_) >> 4;
		deallocated = true;
		*alloc_block(&table16_, idx, 16) = block_index16_.n;
		block_index16_.n = idx;
	} else {
		deallocated = false;
	}
	if (deallocated) return;
	if (address != nullptr && alloc_in_range(address, &table32_, &block_index32_)) {
		unsigned int idx = (unsigned int)((uintptr_t)address - (uintptr_t)&table32_) >> 5;
		deallocated = true;
		*alloc_block(&table32_, idx, 32) = block_index32_.n;
		block_index32_.n = idx;
	} else {
		deallocated = false;
	}
	if (!deallocated && address != nullptr) {
		if (alloc_in_range(address, &table64_, &block_index64_)) {
			unsigned int idx = (unsigned int)((uintptr_t)address - (uintptr_t)&table64_) >> 6;
			*alloc_block(&table64_, idx, 64) = block_index64_.n;
			block_index64_.n = idx;
		}
	}
}
