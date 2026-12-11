// STATUS: PARTIAL 0x28b230 RegisterSuperRegion FAIL (found case, 2 of ~600 trials): optional<CChunk> 8-byte storage holds a 32-bit-truncated PC pointer (dpl.h storage too small for PC CChunk), tester compares raw bytes (PS2 0x01000830 vs host ptr low32); RegisterRegion/RegisterInterior same encoding; 0x28ae38 UNTESTED (PS2 crashes on random input), reviewed by hand
// bucket: broken   PS2 file: Projects/Driver4/Spooling/CitySpoolBuffer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Spooling/CitySpoolBuffer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <stdint.h>


// optional<file_chunker::CChunk>: the PS2 storage is 8 bytes {CFileChunker *, chunk index}; the pointer is
// held as its low 32 bits (the PC CChunk would not fit the 8-byte storage of dpl.h).
static inline void cs_chunk_set_none(struct optional_file_chunker__CChunk_ &r) { memset(&r, 0, sizeof(r)); }
static inline void cs_chunk_set(struct optional_file_chunker__CChunk_ &r, CitySpoolLoader *loader, int chunkIndex) {
	r.m_initialized = false;
	uint32_t p = (uint32_t)(uintptr_t)&loader->m_cityFileChunker;
	memcpy(&r.m_storage.dummy_.data[0], &p, 4);
	memcpy(&r.m_storage.dummy_.data[4], &chunkIndex, 4);
	r.m_initialized = true;
}

// 0x28abb8 CitySpoolBuffer::RegisterData
bool CitySpoolBuffer::RegisterData(int nIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// ESpoolType actualSpoolType;
	// struct optional_file_chunker__CChunk_ chunk;
	Busy(Register);
	ESpoolType type = this->m_eSpoolType;
	if (type == ESpoolType_SuperRegion) type = (nIndex < 0x79) ? ESpoolType_SuperRegion : ESpoolType_Interior;
	struct optional_file_chunker__CChunk_ chunk;
	chunk.m_initialized = false;
	if (type == ESpoolType_Region) chunk = RegisterRegion(nIndex);
	else if (type == ESpoolType_SuperRegion) chunk = RegisterSuperRegion(nIndex);
	else if (type == ESpoolType_Interior) chunk = RegisterInterior(nIndex);
	if (!chunk.m_initialized) return false;
	uint32_t p;
	int chunkIndex;
	memcpy(&p, &chunk.m_storage.dummy_.data[0], 4);
	memcpy(&chunkIndex, &chunk.m_storage.dummy_.data[4], 4);
	struct CFileChunker *fileChunker = (struct CFileChunker *)(uintptr_t)p;
	if (this->m_nContainerID == 0xabcdef0) {
		this->m_piChunkBuffer.m_pPointer->RegisterData(*fileChunker, (uint32)chunkIndex);
	} else {
		this->m_piChunkBuffer.m_pPointer->RegisterData(this->m_nContainerID, *fileChunker, (uint32)chunkIndex);
	}
	return true;
}

// 0x28ae38 CitySpoolBuffer::RegisterRegion
struct optional_file_chunker__CChunk_ CitySpoolBuffer::RegisterRegion(int nIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SRegionIndex_ChunkIndexLookup *pResult;
	// uint32 nNumberOfRegions;
	// struct SRegionIndex_ChunkIndexLookup *pLookup;
	// uint32 i;
	struct optional_file_chunker__CChunk_ ret;
	cs_chunk_set_none(ret);
	CitySpoolLoader *loader = this->m_pCitySpoolLoader.m_pPointer;
	uint32 nNumberOfRegions = loader->m_pIndexLookupHeader->nNumRegionsPresent_m;
	struct SRegionIndex_ChunkIndexLookup *pLookup = loader->m_pRegionIndexLookup;
	struct SRegionIndex_ChunkIndexLookup *pResult = 0;
	for (uint32 i = 0; i < nNumberOfRegions; i++) {
		if (pLookup[i].nIndex_m == (uint32)nIndex) { pResult = &pLookup[i]; break; }
	}
	if (pResult != 0 && pResult->nChunkIndex_m != -1) cs_chunk_set(ret, loader, pResult->nChunkIndex_m);
	return ret;
}

// 0x28aed8 CitySpoolBuffer::RegisterInterior
struct optional_file_chunker__CChunk_ CitySpoolBuffer::RegisterInterior(int nIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SInteriorIndex_ChunkIndexLookup *pResult;
	// uint32 nNumberOfInteriors;
	// struct SInteriorIndex_ChunkIndexLookup *pLookup;
	// uint32 i;
	struct optional_file_chunker__CChunk_ ret;
	cs_chunk_set_none(ret);
	CitySpoolLoader *loader = this->m_pCitySpoolLoader.m_pPointer;
	struct SInteriorIndex_ChunkIndexLookup *pLookup = loader->m_pInteriorIndexLookup;
	struct SInteriorIndex_ChunkIndexLookup *pResult = 0;
	if (pLookup != 0) {
		uint32 nNumberOfInteriors = loader->m_pIndexLookupHeader->nNumInteriorsPresent_m;
		if (nIndex >= 0x80) pLookup = pLookup + nNumberOfInteriors;
		for (uint32 i = 0; i < nNumberOfInteriors; i++) {
			if (pLookup[i].nIndex_m == (uint32)nIndex) { pResult = &pLookup[i]; break; }
		}
	}
	if (pResult != 0 && pResult->nChunkIndex_m != -1) cs_chunk_set(ret, loader, pResult->nChunkIndex_m);
	return ret;
}

// 0x28af90 CitySpoolBuffer::AreYouDoneYet_Implementation
bool CitySpoolBuffer::AreYouDoneYet_Implementation(bool bRemove) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bDone;
	// size_t index;
	// struct CitySpoolBuffer **from;
	// size_t size;
	if (this->m_eBusy == Idle) return true;
	bool bDone = this->m_piChunkBuffer.m_pPointer->AreYouDoneYet();
	if (!bDone) return bDone;
	this->m_eBusy = Idle;
	if (!bRemove) return bDone;
	CitySpoolLoader *loader = this->m_pCitySpoolLoader.m_pPointer;
	size_t size = loader->m_vBusyBuffers.m_size;
	size_t index = 0;
	while (index < size && loader->m_vBusyBuffers.m_array[index] != this) index++;   // find()
	if (index != loader->m_vBusyBuffers.m_size) {   // erase
		for (size_t j = index; j + 1 < loader->m_vBusyBuffers.m_size; j++)
			loader->m_vBusyBuffers.m_array[j] = loader->m_vBusyBuffers.m_array[j + 1];
	}
	loader->m_vBusyBuffers.m_size = loader->m_vBusyBuffers.m_size - 1;
	return bDone;
}

// 0x28b0a0 CitySpoolBuffer::CitySpoolBuffer
CitySpoolBuffer::CitySpoolBuffer(ESpoolType eSpoolType, struct CAutoPtr_IChunkBuffer_int_ piChunkBuffer, struct CAutoPtr_CitySpoolLoader_int_ pCitySpoolLoader, uint32 nContainerID, bool lockedBuffer) {
  (this->m_piChunkBuffer).m_pPointer = piChunkBuffer.m_pPointer;
  this->m_eSpoolType = eSpoolType;
  (this->m_pCitySpoolLoader).m_pPointer = pCitySpoolLoader.m_pPointer;
  this->m_nContainerID = nContainerID;
  this->m_lockedBuffer = lockedBuffer;
  this->m_eBusy = Idle;
}

// 0x28b0c0 CitySpoolBuffer::AreYouDoneYet_CityLoaderOnlyFunction
bool CitySpoolBuffer::AreYouDoneYet_CityLoaderOnlyFunction() {
  bool areYouDoneYet_Implementation;
  
  areYouDoneYet_Implementation = this->AreYouDoneYet_Implementation(false);
  return areYouDoneYet_Implementation;
}

// 0x28b0e0 CitySpoolBuffer::GetChunkBuffer
struct CAutoPtr_const_IChunkBuffer_int_ CitySpoolBuffer::GetChunkBuffer() {
  return CAutoPtr_const_IChunkBuffer_int_{(decltype(CAutoPtr_const_IChunkBuffer_int_::m_pPointer))((this->m_piChunkBuffer).m_pPointer)};
}

// 0x28b0e8 CitySpoolBuffer::Activate
void CitySpoolBuffer::Activate() {
  IChunkBuffer *pIVar1;
  
  pIVar1 = (this->m_piChunkBuffer).m_pPointer;
                    /* end of inlined section */
  (pIVar1)->Activate();
  return;
}

// 0x28b118 CitySpoolBuffer::Deactivate
void CitySpoolBuffer::Deactivate() {
  IChunkBuffer *pIVar1;
  
  pIVar1 = (this->m_piChunkBuffer).m_pPointer;
  (pIVar1)->Deactivate();
  return;
}

// 0x28b148 CitySpoolBuffer::UnregisterData
void CitySpoolBuffer::UnregisterData() {
  IChunkBuffer *pIVar1;
  
  this->Busy(Unregister);
  pIVar1 = (this->m_piChunkBuffer).m_pPointer;
  (pIVar1)->UnregisterData();
  return;
}

// 0x28b188 CitySpoolBuffer::AreYouDoneYet
bool CitySpoolBuffer::AreYouDoneYet() {
  bool areYouDoneYet_Implementation;
  
  areYouDoneYet_Implementation = this->AreYouDoneYet_Implementation(true);
  return areYouDoneYet_Implementation;
}

// 0x28b1a8 CitySpoolBuffer::LockBuffer
int CitySpoolBuffer::LockBuffer() {
  if (this->m_lockedBuffer == false) {
    this->m_lockedBuffer = true;
    return 0;
  }
  return 1;
}

// 0x28b1c8 CitySpoolBuffer::UnlockBuffer
int CitySpoolBuffer::UnlockBuffer() {
  if (this->m_lockedBuffer == false) {
    return 1;
  }
  this->m_lockedBuffer = false;
  return 0;
}

// 0x28b1e8 CitySpoolBuffer::IsBufferLocked
bool CitySpoolBuffer::IsBufferLocked() {
  return this->m_lockedBuffer;
}

// 0x28b1f0 CitySpoolBuffer::GetData
void *CitySpoolBuffer::GetData() {
  IChunkBuffer *pIVar1;
  void *pvVar3;
  
  pvVar3 = 0;
  if (this->m_lockedBuffer != false) {
    pIVar1 = (this->m_piChunkBuffer).m_pPointer;
    pvVar3 = (pIVar1)->GetDataBuffer();
  }
  return pvVar3;
}

// 0x28b230 CitySpoolBuffer::RegisterSuperRegion
struct optional_file_chunker__CChunk_ CitySpoolBuffer::RegisterSuperRegion(int nIndex) {
	struct optional_file_chunker__CChunk_ ret;
	cs_chunk_set_none(ret);
	CitySpoolLoader *loader = this->m_pCitySpoolLoader.m_pPointer;
	int chunkIndex = loader->m_pSuperRegionIndexLookup[nIndex].nChunkIndex_m;
	if (chunkIndex != -1) cs_chunk_set(ret, loader, chunkIndex);
	return ret;
}

// 0x28b288 CitySpoolBuffer::Busy
void CitySpoolBuffer::Busy(EBusy eBusy) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	CitySpoolLoader *loader = this->m_pCitySpoolLoader.m_pPointer;
	loader->m_vBusyBuffers.m_array[loader->m_vBusyBuffers.m_size] = this;
	loader->m_vBusyBuffers.m_size = loader->m_vBusyBuffers.m_size + 1;
	this->m_eBusy = eBusy;
}

