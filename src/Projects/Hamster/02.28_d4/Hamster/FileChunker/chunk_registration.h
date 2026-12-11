// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/FileChunker/chunk_registration.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/FileChunker/chunk_registration.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c7490 chunk_buffer::registration chunk_buffer::registration_policy::pre_insert<set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> > >
struct registration chunk_buffer__registration_chunk_buffer__registration_policy__pre_insert_set_facade__set_facade_chunk_buffer__registration__chunk_buffer__registration_policy__fuz__fixed_vector_chunk_buffer__registration__16__ri__fuz_container_failure_policy_____(struct register_parameters &r, struct void_set_facade__set_facade_chunk_buffer__registration__chunk_buffer__registration_policy__fuz__fixed_vector_chunk_buffer__registration__16__ri__fuz_container_failure_policy___ &unused1) {
	(void)unused1;
	IChunkDataModule *module = r.pManagerAndModule->piModule.m_pPointer;
	// the PS2 builds a temporary from r.opt_container_id (an 8-byte constant from .rodata 0x44a830 when set,
	// zeroes otherwise) and tests its halfword at +2: non-zero exactly when the optional is initialised
	if (r.opt_container_id.m_initialized) {
		unsigned int containerId;
		memcpy(&containerId, r.opt_container_id.m_storage.dummy_.data, 4);
		module->RegisterData(containerId, r.chunk->m_pFileChunker, (unsigned int)r.chunk->m_nChunkIndex);   // vtable[2]
	} else {
		module->RegisterData(r.chunk->m_pFileChunker, (unsigned int)r.chunk->m_nChunkIndex);   // vtable[1]
	}
	// r.are_you_done_yet->push_back(module) (inlined, no capacity check)
	TCompletionVector *pending = r.are_you_done_yet;
	pending->m_array[(uint32_t)pending->m_size].m_pPointer = module;
	pending->m_size = (uint32_t)pending->m_size + 1;
	struct registration result;
	result.pManagerAndModule = r.pManagerAndModule;
	result.are_you_done_yet = r.are_you_done_yet;
	return result;
}

