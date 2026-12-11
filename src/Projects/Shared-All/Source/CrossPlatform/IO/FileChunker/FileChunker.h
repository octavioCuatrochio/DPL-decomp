// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Shared-All/Source/CrossPlatform/IO/FileChunker/FileChunker.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-All/Source/CrossPlatform/IO/FileChunker/FileChunker.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3abc08 CFileChunker::CFileChunker
CFileChunker::CFileChunker(struct CFileChunker &_ctor_arg) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_vector_CHUNKHEADER_380_ri__fuz_container_failure_policy_ &rhs;
	// size_t size;
	// struct fixed_vector_void___380_ri__fuz_container_failure_policy_ &rhs;
	// PS2: this->__vtable = CFileChunker_virtual_table (no PC equivalent)
	m_achChunks.m_size = _ctor_arg.m_achChunks.m_size;
	for (uint32_t i = 0; i < (uint32_t)_ctor_arg.m_achChunks.m_size; i++) m_achChunks.m_array[i] = _ctor_arg.m_achChunks.m_array[i];
	m_apChunkData.m_size = _ctor_arg.m_apChunkData.m_size;
	for (uint32_t i = 0; i < (uint32_t)_ctor_arg.m_apChunkData.m_size; i++) m_apChunkData.m_array[i] = _ctor_arg.m_apChunkData.m_array[i];
	
	m_iFile = _ctor_arg.m_iFile;
	m_bCompressed = _ctor_arg.m_bCompressed;
	m_AsyncLoader.m_uiStage = _ctor_arg.m_AsyncLoader.m_uiStage;
	m_AsyncLoader.m_iFileHandle = _ctor_arg.m_AsyncLoader.m_iFileHandle;
	m_AsyncLoader.m_uiReadSize = _ctor_arg.m_AsyncLoader.m_uiReadSize;
	m_AsyncLoader.m_pDestData = _ctor_arg.m_AsyncLoader.m_pDestData;
}

// 0x3ac120 CFileChunker::operator=
struct CFileChunker &CFileChunker::operator=(struct CFileChunker &_ctor_arg) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_vector_CHUNKHEADER_380_ri__fuz_container_failure_policy_ &rhs;
	// size_t size;
	// PS2: this->__vtable = CFileChunker_virtual_table (no PC equivalent)
	m_achChunks.m_size = 0;
	for (uint32_t i = 0; i < (uint32_t)_ctor_arg.m_achChunks.m_size; i++) m_achChunks.m_array[i] = _ctor_arg.m_achChunks.m_array[i];
	m_apChunkData.m_size = 0;
	m_achChunks.m_size = _ctor_arg.m_achChunks.m_size;
	for (uint32_t i = 0; i < (uint32_t)_ctor_arg.m_apChunkData.m_size; i++) m_apChunkData.m_array[i] = _ctor_arg.m_apChunkData.m_array[i];
	m_apChunkData.m_size = _ctor_arg.m_apChunkData.m_size;
	m_iFile = _ctor_arg.m_iFile;
	m_bCompressed = _ctor_arg.m_bCompressed;
	m_AsyncLoader.m_uiStage = _ctor_arg.m_AsyncLoader.m_uiStage;
	m_AsyncLoader.m_iFileHandle = _ctor_arg.m_AsyncLoader.m_iFileHandle;
	m_AsyncLoader.m_uiReadSize = _ctor_arg.m_AsyncLoader.m_uiReadSize;
	m_AsyncLoader.m_pDestData = _ctor_arg.m_AsyncLoader.m_pDestData;
	return *this;
}

// 0x3c7a08 CAsyncChunkLoader::Reset
void CAsyncChunkLoader::Reset() {
  this->m_iFileHandle = -1;
  this->m_uiStage = 2;
  this->m_uiReadSize = 0;
  this->m_pDestData = 0;
  return;
}

