// STATUS: PORTED intended: PC layout (ctor with __in_chrg=0: the virtual CChunkDataReceiver base's m_nChunkID sits elsewhere in the PC object; the tester reads a different slot on 4 trials; matches asm)
// note (regression 2026-12-11): StartLoading/Step port crash = real CFileChunker -> fileOpen -> hamster::CreateObject calls an unregistered factory leaf() (null on PC in the test; see ActionMaps.cpp note); ~SpoolLoader 11/40 port crash on garbage owned objects
// bucket: auto   PS2 file: Projects/Driver4/Spooling/SpoolLoader.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Spooling/SpoolLoader.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cstring>

// fuz::fixed_map<unsigned short, unsigned short, 16> / fixed_map<unsigned short, CAutoPtr<IChunkBuffer>, 16>
typedef fuz__fixed_map_unsigned_short__unsigned_short__16__less_unsigned_short___ri__fuz_container_failure_policy_ SL_IdMap;
typedef fuz__fixed_map_unsigned_short__hamster__CAutoPtr_IChunkBuffer__int___16__less_unsigned_short___ri__fuz_container_failure_policy_ SL_BufMap;
typedef fixed_node_pair_const_short_unsigned_int_short_unsigned_int__fuz__fixed_list_node_pointers_ SL_IdNode;
typedef fixed_node_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____fuz__fixed_list_node_pointers_ SL_BufNode;
typedef pair_const_short_unsigned_int_short_unsigned_int_ SL_IdPair;
typedef pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int___ SL_BufPair;
typedef fixed_vector_hamster__CAutoPtr_IChunkBuffer_int__16_ri__fuz_container_failure_policy_ SL_BufVector;

static SL_IdNode *SL_IdValue(fixed_list_node_pointers *node) {
	return static_cast<SL_IdNode *>(node);
}

static SL_BufNode *SL_BufValue(fixed_list_node_pointers *node) {
	return static_cast<SL_BufNode *>(node);
}

// Inlined fuz::fixed_list::erase(iterator) + fixed_node_allocator::free (one node).
// m_num_freed / m_size are 32-bit on the PS2.
template <class List>
static void SL_EraseNode(List &list, fixed_list_node_pointers *node) {
	fixed_list_node_pointers *prev = node->prev;
	fixed_list_node_pointers *next = node->next;
	prev->next = next;
	next->prev = prev;
	node->prev = list.m_allocator.m_next_free;
	list.m_allocator.m_next_free = node;
	list.m_allocator.m_num_freed = (uint32_t)(list.m_allocator.m_num_freed + 1);
	list.m_allocator.m_size = (uint32_t)(list.m_allocator.m_size - 1);
}

// Inlined fixed_map::erase(key) (non-const equal_range, then erase the first node of the range).
static void SL_EraseKey(SL_IdMap &map, SpooledEntryID &key) {
	auto er = map.equal_range(key);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		SL_EraseNode(map.m_list, er.first.debug.ptr);
	}
}

static void SL_EraseKey(SL_BufMap &map, SpooledEntryID &key) {
	auto er = map.equal_range(key);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		SL_EraseNode(map.m_list, er.first.debug.ptr);
	}
}

// Inlined fixed_vector::push_back (m_size is 32-bit on the PS2).
static void SL_PushBack(SL_BufVector &vec, IChunkBuffer *buffer) {
	vec.m_array[(int32_t)(uint32_t)vec.m_size].m_pPointer = buffer;
	vec.m_size = (uint32_t)(vec.m_size + 1);
}

// 0x290f78 SpoolLoader::SpoolLoader
SpoolLoader::SpoolLoader(int unused0) {
	// unused0 is the compiler's "in charge" flag: it sets up the virtual CChunkDataReceiver base
	// (PS2: pointer at 0xc, base at 0x2538). The vtable pointers and the CFileChunker constructor are
	// done by the C++ compiler.
	// asm: the virtual base is set up when __in_chrg ($5) != 0; unused0 ($6) is never read. Built most-derived only (PC callers and the PS2 ones): always in charge.
	_vb18995 = static_cast<CChunkDataReceiver *>(this);
	_vb18995->m_nChunkID = 0x504c5353; // 'SSLP'
	m_buffers.m_size = 0;
	for (int i = 0; i < 2; i++) {
		m_availableBuffers[i].m_size = 0;
	}
	m_in_use_buffers.m_list.m_allocator.m_next_free = &m_in_use_buffers.m_list.m_allocator.m_array[0].pointers;
	m_in_use_buffers.m_list.m_end.prev = &m_in_use_buffers.m_list.m_end;
	m_pendingReleaseBuffers.m_list.m_allocator.m_next_free = &m_pendingReleaseBuffers.m_list.m_allocator.m_array[0].pointers;
	m_pendingReleaseBuffers.m_list.m_end.prev = &m_pendingReleaseBuffers.m_list.m_end;
	m_loading_entryIDs.m_list.m_allocator.m_next_free = &m_loading_entryIDs.m_list.m_allocator.m_array[0].pointers;
	m_loading_entryIDs.m_list.m_end.prev = &m_loading_entryIDs.m_list.m_end;
	m_loaded_entryIDs.m_list.m_allocator.m_next_free = &m_loaded_entryIDs.m_list.m_allocator.m_array[0].pointers;
	m_loaded_entryIDs.m_list.m_end.prev = &m_loaded_entryIDs.m_list.m_end;
	m_pending_replace_entryIDs.m_list.m_allocator.m_next_free = &m_pending_replace_entryIDs.m_list.m_allocator.m_array[0].pointers;
	m_pending_replace_entryIDs.m_list.m_end.prev = &m_pending_replace_entryIDs.m_list.m_end;
	m_pending_replace_refs.m_list.m_allocator.m_next_free = &m_pending_replace_refs.m_list.m_allocator.m_array[0].pointers;
	m_pending_replace_refs.m_list.m_end.prev = &m_pending_replace_refs.m_list.m_end;
	m_unregistering_refs.m_list.m_allocator.m_next_free = &m_unregistering_refs.m_list.m_allocator.m_array[0].pointers;
	m_in_use_buffers.m_list.m_end.next = &m_in_use_buffers.m_list.m_end;
	m_pendingReleaseBuffers.m_list.m_end.next = &m_pendingReleaseBuffers.m_list.m_end;
	m_loading_entryIDs.m_list.m_end.next = &m_loading_entryIDs.m_list.m_end;
	m_loaded_entryIDs.m_list.m_end.next = &m_loaded_entryIDs.m_list.m_end;
	m_pending_replace_entryIDs.m_list.m_end.next = &m_pending_replace_entryIDs.m_list.m_end;
	m_pending_replace_refs.m_list.m_end.next = &m_pending_replace_refs.m_list.m_end;
	m_in_use_buffers.m_list.m_allocator.m_num_freed = 0;
	m_in_use_buffers.m_list.m_allocator.m_size = 0;
	m_pendingReleaseBuffers.m_list.m_allocator.m_num_freed = 0;
	m_pendingReleaseBuffers.m_list.m_allocator.m_size = 0;
	m_loading_entryIDs.m_list.m_allocator.m_num_freed = 0;
	m_loading_entryIDs.m_list.m_allocator.m_size = 0;
	m_loaded_entryIDs.m_list.m_allocator.m_num_freed = 0;
	m_loaded_entryIDs.m_list.m_allocator.m_size = 0;
	m_pending_replace_entryIDs.m_list.m_allocator.m_num_freed = 0;
	m_pending_replace_entryIDs.m_list.m_allocator.m_size = 0;
	m_pending_replace_refs.m_list.m_allocator.m_num_freed = 0;
	m_pending_replace_refs.m_list.m_allocator.m_size = 0;
	m_unregistering_refs.m_list.m_allocator.m_num_freed = 0;
	m_unregistering_refs.m_list.m_allocator.m_size = 0;
	m_unregistering_refs.m_list.m_end.next = &m_unregistering_refs.m_list.m_end;
	m_unregistering_refs.m_list.m_end.prev = &m_unregistering_refs.m_list.m_end;
	m_fileopen = false;
	m_state = LoaderState_Uninitialised;
	m_sslp_header = nullptr;
	m_sslp_entries = nullptr;
	m_chunkDataCoordinator.m_pPointer = nullptr;
}

// 0x2910e0 SpoolLoader::~SpoolLoader
SpoolLoader::~SpoolLoader() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// size_t size;
	if (m_fileopen) {
		m_fileChunker.CloseChunks();
		m_fileopen = false;
	}
	// The PS2 then walks every list / vector with empty (trivial element destructor) loops and calls
	// ~CFileChunker: the C++ compiler destroys m_fileChunker after this body. The deleting-destructor
	// `__in_chrg & 1 -> delete` is done by C++ delete.
}

// 0x291398 SpoolLoader::Initialise
void SpoolLoader::Initialise(char *filename, SpooledPackageType package) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t numChunks;
	// size_t ssic_chunker_index;
	// struct SpoolLoader *pToCopy;
	// struct SpoolLoader *from;
	// struct SpoolLoader *p;
	// struct IChunkDataManager *from;
	// size_t loop;
	m_package_type = package;
	SpoolDataFactory *factory = (SpoolDataFactory *)_7hamster_g_aSingletons[0x32];
	m_fileChunker.OpenChunks(filename);
	m_fileopen = true;
	m_permanentBuffer = factory->CreateChunkerSpoolBuffer(package, CAutoPtr_IChunkDataManager_int_{static_cast<IChunkDataManager *>(this)}, 0);
	size_t numChunks = m_fileChunker.GetChunkCount();
	size_t ssic_chunker_index = 0;
	for (size_t loop = 0; loop != numChunks; loop++) {
		if (m_fileChunker.GetChunkContext(loop) == 0x43495353) { // 'SSIC'
			ssic_chunker_index = loop;
			break;
		}
	}
	m_permanentBufferSize = m_fileChunker.GetSectorChunkSize(ssic_chunker_index, 0);
	m_permanentBuffer.m_pPointer->RegisterData(m_fileChunker, ssic_chunker_index);
	m_state = LoaderState_PackageLoading;
}

// 0x2914a8 SpoolLoader::InitialiseBuffers
void SpoolLoader::InitialiseBuffers() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
	// size_t slot;
	// size_t index;
	// (two empty validation loops over 4 and 2 elements come first in the PS2 code)
	SpoolDataFactory *factory = (SpoolDataFactory *)_7hamster_g_aSingletons[0x32];
	for (size_t slot = 0; slot != 2; slot++) {
		if (m_sslp_header->m_numBuffers[slot] == 0) {
			continue;
		}
		uint32_t i = 0;
		do {
			i++;
			CAutoPtr_IChunkBuffer_int_ buffer = factory->CreateChunkerSpoolBuffer(m_package_type, CAutoPtr_IChunkDataManager_int_{nullptr}, m_sslp_header->m_bufferSizes[slot]);
			m_buffers.m_array[(int32_t)(uint32_t)m_buffers.m_size] = buffer;
			m_buffers.m_size = (uint32_t)(m_buffers.m_size + 1);
			SL_BufVector &available = m_availableBuffers[slot];
			available.m_array[(int32_t)(uint32_t)available.m_size] = m_buffers.m_array[(int32_t)(uint32_t)(m_buffers.m_size - 1)];
			available.m_size = (uint32_t)(available.m_size + 1);
		} while (i != m_sslp_header->m_numBuffers[slot]);
	}
}

// 0x291630 SpoolLoader::Step
void SpoolLoader::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// struct CAutoPtr_IChunkBuffer_int_ *buffer;
	// size_t index;
	// struct CAutoPtr_IChunkBuffer_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_IChunkBuffer_int_ &r;
	switch (m_state) {
	case LoaderState_PackageLoading:
		if (m_permanentBuffer.m_pPointer->AreYouDoneYet()) {
			m_state = LoaderState_RegistrationInProgress;
		}
		break;
	case LoaderState_RegistrationInProgress:
		if (m_sslp_header == nullptr || m_sslp_entries == nullptr) {
			return;
		}
		InitialiseBuffers();
		m_state = LoaderState_ReadyForRequests;
		break;
	case LoaderState_ReadyForRequests:
		if (m_pendingReleaseBuffers.m_list.m_allocator.m_size != 0) {
			ReleasePending();
		}
		break;
	case LoaderState_UnregisteringPending:
		if (ReleasePending()) {
			m_state = LoaderState_ShuttingDownBuffers;
			m_permanentBuffer.m_pPointer->Deactivate();
			m_permanentBuffer.m_pPointer->UnregisterData();
		}
		break;
	case LoaderState_ShuttingDownBuffers: {
		// fixed_vector::clear of both available lists (trivial element destructors)
		m_availableBuffers[0].m_size = 0;
		m_availableBuffers[1].m_size = 0;
		CAutoPtr_IChunkBuffer_int_ *begin = &m_buffers.m_array[0];
		CAutoPtr_IChunkBuffer_int_ *it = begin;
		if (it != begin + (uint32_t)m_buffers.m_size) {
			do {
				IChunkBuffer *p = it->m_pPointer;
				void_hamster__SHamsterDelete d;
				it++;
				d(p);
			} while (it != begin + (uint32_t)m_buffers.m_size);
		}
		m_buffers.m_size = 0;
		m_state = LoaderState_ShuttingDownPermanents;
		break;
	}
	case LoaderState_ShuttingDownPermanents:
		if (!m_permanentBuffer.m_pPointer->AreYouDoneYet()) {
			return;
		}
		{
			void_hamster__SHamsterDelete d;
			d(m_permanentBuffer.m_pPointer);
		}
		m_state = LoaderState_ClosingPackage;
		break;
	case LoaderState_ClosingPackage:
		m_fileChunker.CloseChunks();
		m_state = LoaderState_Uninitialised;
		m_fileopen = false;
		break;
	default:
		break;
	}
}

// 0x2918c8 SpoolLoader::GetSpoolSwapBuffer
struct CAutoPtr_IChunkBuffer_int_ SpoolLoader::GetSpoolSwapBuffer(SpooledEntryID pendingLoadEntryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ ref;
	// SpooledEntryID beingReleasedEntryID;
	// struct fixed_list_node_pointers *ptrs;
	SpooledEntryID key = pendingLoadEntryID;
	auto er = m_pending_replace_refs.equal_range__c(key);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return CAutoPtr_IChunkBuffer_int_{nullptr};
	}
	fixed_list_node_pointers *end = &m_pending_replace_refs.m_list.m_end;
	for (fixed_list_node_pointers *ref = m_pending_replace_refs.m_list.m_end.next; ref != end; ref = ref->next) {
		if (SL_IdValue(ref)->value.first == key) {
			SpooledEntryID beingReleasedEntryID = m_pending_replace_entryIDs[key];
			SL_IdValue(ref)->value.second = (SpooledEntryID)(SL_IdValue(ref)->value.second + 1);
			return CAutoPtr_IChunkBuffer_int_{m_in_use_buffers[beingReleasedEntryID].m_pPointer};
		}
	}
	return CAutoPtr_IChunkBuffer_int_{nullptr};
}

// 0x291978 SpoolLoader::GetNominatedSwapBuffer
struct CAutoPtr_IChunkBuffer_int_ SpoolLoader::GetNominatedSwapBuffer(uint16_t entryID, uint16_t beingReleasedEntryID, uint8_t slot_type) {
	// locals in the PS2 build (incl. inlined callees):
	// bool ref_error;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ buffer;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ replace;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ ref;
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	SpooledEntryID released = beingReleasedEntryID;
	if (slot_type != GetSlotType(released)) {
		return CAutoPtr_IChunkBuffer_int_{nullptr};
	}
	if (!IsEntityLoaded(released)) {
		// empty debug walk over m_in_use_buffers in the PS2 code (no side effects)
		return CAutoPtr_IChunkBuffer_int_{nullptr};
	}
	fixed_list_node_pointers *replaceEnd = &m_pending_replace_entryIDs.m_list.m_end;
	for (fixed_list_node_pointers *replace = m_pending_replace_entryIDs.m_list.m_end.next; replace != replaceEnd; replace = replace->next) {
		if (SL_IdValue(replace)->value.second == released) {
			return CAutoPtr_IChunkBuffer_int_{nullptr};
		}
	}
	bool ref_error = false;
	fixed_list_node_pointers *refEnd = &m_pending_replace_refs.m_list.m_end;
	for (fixed_list_node_pointers *ref = m_pending_replace_refs.m_list.m_end.next; ref != refEnd; ref = ref->next) {
		if (SL_IdValue(ref)->value.first == entryID) {
			ref_error = true;
		}
	}
	if (ref_error) {
		return CAutoPtr_IChunkBuffer_int_{nullptr};
	}
	auto er = m_in_use_buffers.equal_range__c(released);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return CAutoPtr_IChunkBuffer_int_{nullptr};
	}
	SL_IdPair replacePair = {entryID, released};
	m_pending_replace_entryIDs.insert(replacePair);
	SL_IdPair refPair = {entryID, 1};
	m_pending_replace_refs.insert(refPair);
	return CAutoPtr_IChunkBuffer_int_{m_in_use_buffers[released].m_pPointer};
}

// 0x291b28 SpoolLoader::RemoveAnySwapBufferLock
void SpoolLoader::RemoveAnySwapBufferLock(SpooledEntryID pendingLoadEntryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	SpooledEntryID key = pendingLoadEntryID;
	auto er = m_unregistering_refs.equal_range__c(key);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		SL_EraseKey(m_unregistering_refs, key);
	}
}

// 0x291bc8 SpoolLoader::ReleaseSwapBuffer
bool SpoolLoader::ReleaseSwapBuffer(struct CAutoPtr_IChunkBuffer_int_ buffer, SpooledEntryID pendingLoadEntryID, SpooledEntryID pendingReplaceEntryID) {
	// locals in the PS2 build (incl. inlined callees):
	// bool final_release;
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ ref;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	SpooledEntryID loadKey = pendingLoadEntryID;
	SpooledEntryID replaceKey = pendingReplaceEntryID;
	auto er = m_pending_replace_refs.equal_range__c(loadKey);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return false;
	}
	m_pending_replace_entryIDs.equal_range__c(loadKey); // result unused in the PS2 code
	bool final_release = false;
	fixed_list_node_pointers *end = &m_pending_replace_refs.m_list.m_end;
	for (fixed_list_node_pointers *ref = m_pending_replace_refs.m_list.m_end.next; ref != end; ref = ref->next) {
		if (SL_IdValue(ref)->value.first != loadKey) {
			continue;
		}
		if (SL_IdValue(ref)->value.second == 1) {
			SL_EraseKey(m_pending_replace_entryIDs, loadKey);
			// the erased node keeps its next pointer: the walk continues through it
			SL_EraseKey(m_pending_replace_refs, loadKey);
			final_release = true;
		} else {
			SL_IdValue(ref)->value.second = (SpooledEntryID)(SL_IdValue(ref)->value.second - 1);
		}
	}
	if (final_release != true) {
		return final_release;
	}
	if (buffer.m_pPointer->IsInUse()) {
		if (buffer.m_pPointer->IsUnregistering()) {
			TakeOverBufferRelease(buffer, replaceKey);
		}
		return true;
	}
	uint8_t slot = GetSlotType(loadKey);
	SL_PushBack(m_availableBuffers[slot], buffer.m_pPointer);
	SL_EraseKey(m_loaded_entryIDs, replaceKey);
	SL_EraseKey(m_in_use_buffers, replaceKey);
	return true;
}

// 0x291e88 SpoolLoader::UpdateAllocatedSpoolBuffer
void SpoolLoader::UpdateAllocatedSpoolBuffer(struct CAutoPtr_IChunkBuffer_int_ buffer, SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// SpooledEntryID oldEntryID;
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	SpooledEntryID key = entryID;
	auto er = m_pending_replace_entryIDs.equal_range__c(key);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return;
	}
	SpooledEntryID oldEntryID = m_pending_replace_entryIDs[key];
	m_in_use_buffers.equal_range__c(oldEntryID); // result unused in the PS2 code
	SL_EraseKey(m_pending_replace_entryIDs, key);
	SL_EraseKey(m_pending_replace_refs, key);
	SL_EraseKey(m_loaded_entryIDs, oldEntryID);
	SL_EraseKey(m_in_use_buffers, oldEntryID);
	SL_BufPair val = {key, buffer};
	m_in_use_buffers.insert(val);
}

// 0x292090 SpoolLoader::RegistrationCompleted
void SpoolLoader::RegistrationCompleted(struct CAutoPtr_IChunkBuffer_int_ buffer, SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	SpooledEntryID key = entryID;
	SL_EraseKey(m_loading_entryIDs, key);
	if ((uint32_t)m_loaded_entryIDs.m_list.m_allocator.m_size != 0x10) {
		SL_IdPair loaded = {key, 0};
		m_loaded_entryIDs.insert(loaded);
	}
	SL_BufPair val = {key, buffer};
	m_in_use_buffers.insert(val);
}

// 0x292178 SpoolLoader::ReleaseBuffer
int SpoolLoader::ReleaseBuffer(SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	SpooledEntryID key = entryID;
	auto er = m_in_use_buffers.equal_range__c(key);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return -1;
	}
	IChunkBuffer *buffer = m_in_use_buffers[key].m_pPointer;
	if (buffer == nullptr) {
		return -1;
	}
	buffer->UnregisterData();
	if (!buffer->AreYouDoneYet()) {
		SL_BufPair pending = {key, m_in_use_buffers[key]};
		m_pendingReleaseBuffers.insert(pending);
		return 1;
	}
	uint8_t slot = GetSlotType(key);
	SL_PushBack(m_availableBuffers[slot], buffer);
	SL_EraseKey(m_in_use_buffers, key);
	SL_EraseKey(m_loaded_entryIDs, key);
	return 0;
}

// 0x292340 SpoolLoader::ReleaseAllEntities
void SpoolLoader::ReleaseAllEntities() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ allocated;
	// struct fixed_list_node_pointers *ptrs;
	if (m_in_use_buffers.m_list.m_allocator.m_size == 0) {
		return;
	}
	fixed_list_node_pointers *end = &m_in_use_buffers.m_list.m_end;
	for (fixed_list_node_pointers *allocated = m_in_use_buffers.m_list.m_end.next; allocated != end; allocated = allocated->next) {
		IChunkDataCoordinator *coordinator = m_chunkDataCoordinator.m_pPointer;
		if (coordinator != nullptr) {
			coordinator->NowUnregisteringData((uint16_t)SL_BufValue(allocated)->value.first);
		}
		ReleaseBuffer(SL_BufValue(allocated)->value.first);
	}
}

// 0x2923d0 SpoolLoader::ReleasePending
bool SpoolLoader::ReleasePending() {
	// locals in the PS2 build (incl. inlined callees):
	// bool all_done;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ buffer;
	// SpooledEntryID entryID;
	// size_t slotType;
	// struct fixed_list_node_pointers *ptrs;
	// size_t i;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	if (m_pendingReleaseBuffers.m_list.m_allocator.m_size == 0) {
		return true;
	}
	bool all_done = true;
	fixed_list_node_pointers *end = &m_pendingReleaseBuffers.m_list.m_end;
	for (fixed_list_node_pointers *buffer = m_pendingReleaseBuffers.m_list.m_end.next; buffer != end; buffer = buffer->next) {
		if (!SL_BufValue(buffer)->value.second.m_pPointer->AreYouDoneYet()) {
			all_done = false;
			continue;
		}
		SpooledEntryID entryID = SL_BufValue(buffer)->value.first;
		// inlined GetSlotType(entryID)
		uint32_t slotType = 0;
		uint32_t numEntries = m_sslp_header->m_numEntries;
		if (numEntries != 0) {
			SSLP_Entry *entries = m_sslp_entries;
			for (uint32_t i = 0; i != numEntries; i++) {
				if (entries[i].m_entryID == entryID) {
					slotType = (uint8_t)entries[i].m_slotType;
					break;
				}
			}
		}
		IChunkBuffer *released = m_pendingReleaseBuffers[entryID].m_pPointer;
		SL_PushBack(m_availableBuffers[slotType], released);
		SL_EraseKey(m_loaded_entryIDs, entryID);
		SL_EraseKey(m_in_use_buffers, entryID);
		SL_EraseKey(m_pendingReleaseBuffers, entryID);
	}
	return all_done;
}

// 0x292650 SpoolLoader::Release
void SpoolLoader::Release() {
	if (m_state == LoaderState_ReadyForRequests) {
		m_state = LoaderState_UnregisteringPending;
	}
}

// 0x292670 SpoolLoader::DoneYet
bool SpoolLoader::DoneYet() {
	if (m_state == LoaderState_Uninitialised) {
		return true;
	}
	if (m_state == LoaderState_ReadyForRequests) {
		return m_sslp_header != nullptr;
	}
	return false;
}

// 0x2926a0 SpoolLoader::StartLoading
void SpoolLoader::StartLoading(SpooledEntryID entryID, struct CAutoPtr_IChunkBuffer_int_ buffer, ESpoolPriority priority, float ttn) {
	(void)priority;
	(void)ttn;
	SL_IdPair loading = {entryID, 0};
	m_loading_entryIDs.insert(loading);
	size_t nIndex = GetChunkIndex(entryID);
	buffer.m_pPointer->RegisterData(m_fileChunker, (uint32)nIndex);
}

// 0x292720 SpoolLoader::CheckNoOtherSwapInInProgress
void SpoolLoader::CheckNoOtherSwapInInProgress(SpooledEntryID entryID, SpooledEntryID beingReleasedEntryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ replace;
	(void)entryID;
	// Only a debug walk over m_pending_replace_entryIDs (stops at value.second == beingReleasedEntryID);
	// the assert that used the result is compiled out: no side effects.
	fixed_list_node_pointers *end = &m_pending_replace_entryIDs.m_list.m_end;
	fixed_list_node_pointers *replace = m_pending_replace_entryIDs.m_list.m_end.next;
	while (replace != end && SL_IdValue(replace)->value.second != beingReleasedEntryID) {
		replace = replace->next;
	}
}

// 0x292760 SpoolLoader::GetFreshBuffer
struct CAutoPtr_IChunkBuffer_int_ SpoolLoader::GetFreshBuffer(SpooledEntryID pendingLoadEntryID, uint8_t slot_type) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	(void)pendingLoadEntryID;
	SL_BufVector &available = m_availableBuffers[slot_type];
	if ((uint32_t)available.m_size == 0) {
		return CAutoPtr_IChunkBuffer_int_{nullptr};
	}
	IChunkBuffer *buffer = available.m_array[(int32_t)(uint32_t)(available.m_size - 1)].m_pPointer;
	available.m_size = (uint32_t)(available.m_size - 1);
	if (buffer == nullptr) {
		return CAutoPtr_IChunkBuffer_int_{nullptr};
	}
	return CAutoPtr_IChunkBuffer_int_{buffer};
}

// 0x2927c8 SpoolLoader::GetSwapBufferLock
bool SpoolLoader::GetSwapBufferLock(SpooledEntryID pendingLoadEntryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	SpooledEntryID key = pendingLoadEntryID;
	auto er = m_unregistering_refs.equal_range__c(key);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		return false;
	}
	SL_IdPair lock = {key, 1};
	m_unregistering_refs.insert(lock);
	return true;
}

// 0x292840 SpoolLoader::GetSwapBufferNominatedEntryID
SpooledEntryID SpoolLoader::GetSwapBufferNominatedEntryID(SpooledEntryID pendingLoadEntryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	SpooledEntryID key = pendingLoadEntryID;
	auto er = m_pending_replace_refs.equal_range__c(key);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return 0xffff;
	}
	return m_pending_replace_entryIDs[key];
}

// 0x292898 SpoolLoader::ReleaseFreshBuffer
void SpoolLoader::ReleaseFreshBuffer(struct CAutoPtr_IChunkBuffer_int_ buffer, SpooledEntryID entryID) {
	uint8_t slot = GetSlotType(entryID);
	SL_PushBack(m_availableBuffers[slot], buffer.m_pPointer);
}

// 0x2928f8 SpoolLoader::IsSwapReferenced
bool SpoolLoader::IsSwapReferenced(SpooledEntryID pendingLoadEntryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	SpooledEntryID key = pendingLoadEntryID;
	auto er = m_pending_replace_refs.equal_range__c(key);
	return er.first.debug.ptr != er.second.debug.ptr;
}

// 0x292930 SpoolLoader::IsUnregistering
bool SpoolLoader::IsUnregistering(SpooledEntryID pendingLoadEntryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	SpooledEntryID key = pendingLoadEntryID;
	auto er = m_unregistering_refs.equal_range__c(key);
	return er.first.debug.ptr != er.second.debug.ptr;
}

// 0x292968 SpoolLoader::IsSlotUnregistering
bool SpoolLoader::IsSlotUnregistering(SpooledEntryID unloadingEntryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ rep;
	fixed_list_node_pointers *end = &m_pending_replace_entryIDs.m_list.m_end;
	for (fixed_list_node_pointers *rep = m_pending_replace_entryIDs.m_list.m_end.next; rep != end; rep = rep->next) {
		if (SL_IdValue(rep)->value.second == unloadingEntryID) {
			return true;
		}
	}
	return false;
}

// 0x2929b0 SpoolLoader::SetChunkDataCoordinator
void SpoolLoader::SetChunkDataCoordinator(struct CAutoPtr_IChunkDataCoordinator_int_ coordinator) {
	m_chunkDataCoordinator.m_pPointer = coordinator.m_pPointer;
}

// 0x2929b8 SpoolLoader::GetChunkDataCoordinator
struct CAutoPtr_IChunkDataCoordinator_int_ SpoolLoader::GetChunkDataCoordinator() {
	return CAutoPtr_IChunkDataCoordinator_int_{m_chunkDataCoordinator.m_pPointer};
}

// 0x2929c0 SpoolLoader::TakeOverBufferRelease
void SpoolLoader::TakeOverBufferRelease(struct CAutoPtr_IChunkBuffer_int_ buffer, SpooledEntryID pendingReleaseEntryID) {
	if (pendingReleaseEntryID != 0xffff && buffer.m_pPointer != nullptr) {
		SL_BufPair pending = {pendingReleaseEntryID, buffer};
		m_pendingReleaseBuffers.insert(pending);
	}
}

// 0x292a10 SpoolLoader::IsValidEntryID
bool SpoolLoader::IsValidEntryID(SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
	if (m_sslp_header == nullptr || m_sslp_entries == nullptr) {
		return false;
	}
	uint32_t numEntries = m_sslp_header->m_numEntries;
	SSLP_Entry *entries = m_sslp_entries;
	for (uint32_t i = 0; i != numEntries; i++) {
		if (entries[i].m_entryID == entryID) {
			return true;
		}
	}
	return false;
}

// 0x292a70 SpoolLoader::IsReadyForRequests
bool SpoolLoader::IsReadyForRequests() {
	return m_state == LoaderState_ReadyForRequests;
}

// 0x292a80 SpoolLoader::IsInitialised
bool SpoolLoader::IsInitialised() {
	return m_state != LoaderState_Uninitialised;
}

// 0x292a90 SpoolLoader::GetNumSlots
size_t SpoolLoader::GetNumSlots(size_t slotType) {
	return (size_t)m_sslp_header->m_numBuffers[(int32_t)(uint32_t)slotType];
}

// 0x292aa0 SpoolLoader::GetNumAvailableSlots
size_t SpoolLoader::GetNumAvailableSlots(size_t slotType) {
	return (uint32_t)m_availableBuffers[(int32_t)(uint32_t)slotType].m_size;
}

// 0x292ab8 SpoolLoader::GetTTL
float SpoolLoader::GetTTL(uint8_t num_loads, size_t slotType) {
	// locals in the PS2 build (incl. inlined callees):
	// float size;
	if (m_sslp_header == nullptr) {
		return 0.0f;
	}
	uint32_t bytes = (uint32_t)(m_sslp_header->m_bufferSizes[(int32_t)(uint32_t)slotType] * (uint32_t)num_loads);
	float size = (float)bytes;
	const uint32_t kSecondsPerByteBits = 0x34ffa71f; // 4.7619048e-07f = 1 / (2.1 MB/s)
	float secondsPerByte;
	memcpy(&secondsPerByte, &kSecondsPerByteBits, sizeof secondsPerByte);
	return size * secondsPerByte + (float)(int32_t)num_loads * 0.5f;
}

// 0x292b48 SpoolLoader::IsEntityLoading
bool SpoolLoader::IsEntityLoading(SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	SpooledEntryID key = entryID;
	auto er = m_loading_entryIDs.equal_range__c(key);
	return er.first.debug.ptr != er.second.debug.ptr;
}

// 0x292b80 SpoolLoader::IsEntityLoaded
bool SpoolLoader::IsEntityLoaded(SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	SpooledEntryID key = entryID;
	auto er = m_loaded_entryIDs.equal_range__c(key);
	return er.first.debug.ptr != er.second.debug.ptr;
}

// 0x292bb8 SpoolLoader::IsEntityPendingRelease
bool SpoolLoader::IsEntityPendingRelease(SpooledEntryID pendingReleaseEntryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ id;
	fixed_list_node_pointers *end = &m_pending_replace_entryIDs.m_list.m_end;
	for (fixed_list_node_pointers *id = m_pending_replace_entryIDs.m_list.m_end.next; id != end; id = id->next) {
		if (SL_IdValue(id)->value.second == pendingReleaseEntryID) {
			return true;
		}
	}
	return false;
}

// 0x292c00 SpoolLoader::CreateModule
struct CAutoPtr_IChunkDataModule_int_ SpoolLoader::CreateModule() {
	// PS2: this + 4 (the IChunkDataModule base), or null when this is null
	return CAutoPtr_IChunkDataModule_int_{static_cast<IChunkDataModule *>(this)};
}

// 0x292c10 SpoolLoader::DeleteModule
void SpoolLoader::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &unused0) {
	// empty in original
	(void)unused0;
}

// 0x292c18 SpoolLoader::RegisterData
void SpoolLoader::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8_t *data;
	uint8_t *data = (uint8_t *)pFileChunker->GetChunkData(nChunk);
	m_sslp_header = (SSLP_Header *)data;
	m_sslp_entries = (SSLP_Entry *)(m_sslp_header + 1); // header is 0x1c bytes, entries follow
}

// 0x292c50 SpoolLoader::UnRegisterData
void SpoolLoader::UnRegisterData() {
	m_sslp_entries = nullptr;
	m_sslp_header = nullptr;
}

// 0x292c60 SpoolLoader::GetChunkIndex
size_t SpoolLoader::GetChunkIndex(SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
	uint32_t numEntries = m_sslp_header->m_numEntries;
	if (numEntries != 0) {
		SSLP_Entry *entries = m_sslp_entries;
		for (uint32_t i = 0; i != numEntries; i++) {
			if (entries[i].m_entryID == entryID) {
				return (size_t)entries[i].m_chunkIndex;
			}
		}
	}
	return 0;
}

// 0x292ca8 SpoolLoader::GetSlotType
uint8_t SpoolLoader::GetSlotType(SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
	uint32_t numEntries = m_sslp_header->m_numEntries;
	if (numEntries != 0) {
		SSLP_Entry *entries = m_sslp_entries;
		for (uint32_t i = 0; i != numEntries; i++) {
			if (entries[i].m_entryID == entryID) {
				return (uint8_t)entries[i].m_slotType;
			}
		}
	}
	return 0;
}
