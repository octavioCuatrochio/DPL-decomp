// STATUS: PORTED untested: 0x28bb00(DeleteBuffer: PS2 crashes on every random input; hand-reviewed twice vs asm)
// bucket: auto   PS2 file: Projects/Driver4/Spooling/CitySpoolLoader.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Spooling/CitySpoolLoader.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include <string.h>

// 0x28b5e0 CitySpoolLoader::Initialise
void CitySpoolLoader::Initialise(char *unused0, struct SSpoolDataHeader **ppSuperRegionIndexData) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 nSuperRegionIndexDataChunk;
	// uint32 nCityIndexChunkSize;
	// uint32 chunkCount;
	uint32 nCityIndexChunkSize = 0;
	uint32 nSuperRegionIndexDataChunk = 0;
	this->m_nSpooledVehicleBufferSize = 0;
	this->m_nExternalRoomBufferSize = 0;
	this->m_nGlobalRegionBufferSize = 0;
	this->m_nSuperRegionBufferSize = 0;
	this->m_nRegionBufferSize = 0;
	this->m_spoolDataFactory.m_pPointer = (SpoolDataFactory *)_7hamster_g_aSingletons[0x32];
	IInitialisationData *initData = (IInitialisationData *)_7hamster_g_aSingletons[0x4e];
	quick_fixed_string_64_ cityFilename = initData->GetCityFilename();
	this->m_cityFileChunker.OpenChunks(cityFilename.m_str);
	quick_fixed_string_64_ cityFilename2 = initData->GetCityFilename();
	g_buildInfo.CheckForBuildInfoChunk(cityFilename2.m_str, this->m_cityFileChunker);
	size_t chunkCount = this->m_cityFileChunker.GetChunkCount();
	while (nSuperRegionIndexDataChunk < chunkCount) {
		if (this->m_cityFileChunker.GetChunkContext(nSuperRegionIndexDataChunk) == 0x4c474547) {
			nCityIndexChunkSize = this->m_cityFileChunker.GetSectorChunkSize(nSuperRegionIndexDataChunk, 0);
			break;
		}
		nSuperRegionIndexDataChunk = nSuperRegionIndexDataChunk + 1;
	}
	if (this->m_cityFileChunker.GetChunkVersion(nSuperRegionIndexDataChunk) == 1) {
		this->m_cityIndexLookupChunk = (FILECHUNKIO *)NChunkMemoryManagement__myMalloc(nCityIndexChunkSize);
		this->m_cityFileChunker.GetChunkData(nSuperRegionIndexDataChunk, this->m_cityIndexLookupChunk, CCT_COPY);
		while (this->m_cityFileChunker.IsBusy()) {
		}
		this->ProcessIndexChunk(ppSuperRegionIndexData);
	} else {
		*ppSuperRegionIndexData = nullptr;
	}
}

// 0x28b760 CitySpoolLoader::AreYouDoneYet
bool CitySpoolLoader::AreYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// ptrdiff_t num_remove;
	// size_t size;
	// boost::mem_fn(&CitySpoolBuffer::AreYouDoneYet): the member function pointer {delta 0, index -1, pfn}.
	bool (CitySpoolBuffer::*pmf)() = &CitySpoolBuffer::AreYouDoneYet;
	dpl_anon_0 memberFn;
	memberFn.__delta = 0;
	memberFn.__index = -1;
	memcpy(&memberFn.__pfn_or_delta2.__pfn, &pmf, sizeof(memberFn.__pfn_or_delta2.__pfn));
	boost___mfi__mf0_bool__CitySpoolBuffer__boost__mem_fn_bool__CitySpoolBuffer_(memberFn);
	CitySpoolBuffer **first = this->m_vBusyBuffers.m_array;
	CitySpoolBuffer **last = first + this->m_vBusyBuffers.m_size;
	// boost::mem_fn(&CitySpoolBuffer::AreYouDoneYet) + std::remove_if, inlined (dpl.h declares neither the
	// remove_if instance at 0x3bebd8 nor the mf0 call operator).
	CitySpoolBuffer **result = first;
	while (result != last && !(*result)->AreYouDoneYet()) {
		++result;
	}
	if (result != last) {
		CitySpoolBuffer **out = result;
		for (CitySpoolBuffer **in = result + 1; in != last; ++in) {
			if (!(*in)->AreYouDoneYet()) {
				*out = *in;
				++out;
			}
		}
		result = out;
	}
	// erase(result, end()): end() is re-read here (lw 0x80 at 0x28b7ac). The predicate
	// (CitySpoolBuffer::AreYouDoneYet) erases each finished buffer from this vector itself, so the size has
	// already shrunk; the stale `last` would remove them twice (size underflow).
	CitySpoolBuffer **end = this->m_vBusyBuffers.m_array + this->m_vBusyBuffers.m_size;
	int numRemoved = (int)(end - result);
	int toMove = (int)this->m_vBusyBuffers.m_size - (int)(result - first) - numRemoved;
	for (int k = 0; k < toMove; k++) result[k] = end[k];
	this->m_vBusyBuffers.m_size = this->m_vBusyBuffers.m_size - numRemoved;
	return this->m_vBusyBuffers.m_size == 0;
}

// 0x28b838 CitySpoolLoader::ProcessIndexChunk
void CitySpoolLoader::ProcessIndexChunk(struct SSpoolDataHeader **ppSpoolDataHeader) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CFileChunker filechunker;
	// size_t chunkCount;
	// uint32 i;
	CFileChunker filechunker;
	if (!filechunker.ReadFileChunkData(this->m_cityIndexLookupChunk, CCT_REFERENCE)) {
		*ppSpoolDataHeader = nullptr;
		return;
	}
	this->m_pSuperRegionIndexLookup = nullptr;
	this->m_pRegionIndexLookup = nullptr;
	this->m_pInteriorIndexLookup = nullptr;
	this->m_pIndexLookupHeader = nullptr;
	*ppSpoolDataHeader = nullptr;
	size_t chunkCount = filechunker.GetChunkCount();
	for (size_t iChunk = 0; iChunk != chunkCount; ++iChunk) {
		uint32 context = filechunker.GetChunkContext(iChunk);
		if (context == 0x4c495247) {
			this->m_pRegionIndexLookup = (SRegionIndex_ChunkIndexLookup *)filechunker.GetChunkData(iChunk);
		} else if (context < 0x4c495248) {
			if (context == 0x484c4947) {
				this->m_pIndexLookupHeader = (SChunkIndexLookupHeader *)filechunker.GetChunkData(iChunk);
			} else if (context == 0x49534547) {
				SSpoolDataHeader *header = (SSpoolDataHeader *)filechunker.GetChunkData(iChunk);
				*ppSpoolDataHeader = header;
				header->_anon12.pRegionData = dpl_reloc32(header, header->_anon12.nDataOffset);   // PS2 in-place 32-bit pointers
				header = *ppSpoolDataHeader;
				if (header->nHeaderVersion == 2) {
					header->_anon24.pInteriorsMap = dpl_reloc32(header, header->_anon24.nInteriorsMapOffset);
				}
			}
		} else if (context == 0x4c495347) {
			this->m_pSuperRegionIndexLookup = (SSuperRegionIndex_ChunkIndexLookup *)filechunker.GetChunkData(iChunk);
		} else if (context == 0x554c5249) {
			this->m_pInteriorIndexLookup = (SInteriorIndex_ChunkIndexLookup *)filechunker.GetChunkData(iChunk);
		}
	}
}

// 0x28ba48 CitySpoolLoader::Release
void CitySpoolLoader::Release(struct SSpoolDataHeader **ppSuperRegionIndexData) {
  ((CFileChunker *)(&this->m_cityFileChunker))->CloseChunks();
  *ppSuperRegionIndexData = nullptr;
  NChunkMemoryManagement__myFree(this->m_cityIndexLookupChunk);
  this->m_cityIndexLookupChunk = nullptr;
  return;
}

// 0x28ba88 CitySpoolLoader::CreateBuffer
struct CAutoPtr_CitySpoolBuffer_int_ CitySpoolLoader::CreateBuffer(ESpoolType eSpoolType, uint32 nSize) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CitySpoolLoader *pToCopy;
	// struct CitySpoolLoader *from;
	// struct CitySpoolLoader *p;
	CAutoPtr_IChunkBuffer_int_ piChunkBuffer = this->m_spoolDataFactory.m_pPointer->CreateChunkBuffer(eSpoolType, nSize);
	CAutoPtr_CitySpoolLoader_int_ loaderPtr;
	loaderPtr.m_pPointer = this;
	CitySpoolBuffer temp(eSpoolType, piChunkBuffer, loaderPtr, 0xabcdef0, false);
	this->m_buffers.insert(temp);
	CAutoPtr_CitySpoolBuffer_int_ result;
	result.m_pPointer = &fuz_inline::value<fuz_inline::node_t<decltype(this->m_buffers.c_)>>(this->m_buffers.c_.m_end.prev);
	return result;
}

// 0x28bb00 CitySpoolLoader::DeleteBuffer
void CitySpoolLoader::DeleteBuffer(struct CAutoPtr_CitySpoolBuffer_int_ &rpiBuffer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CitySpoolBuffer_int_ pBuffer;
	// struct CAutoPtr_const_IChunkBuffer_int_ piChunkBuffer;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CitySpoolBuffer_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	CAutoPtr_CitySpoolBuffer_int_ pBuffer;
	pBuffer.m_pPointer = rpiBuffer.m_pPointer;
	CAutoPtr_const_IChunkBuffer_int_ piChunkBuffer = pBuffer.m_pPointer->GetChunkBuffer();
	pBuffer.m_pPointer->LockBuffer();
	auto it = set_facade__set_facade_CitySpoolBuffer__CitySpoolBuffer__policy__fuz__fixed_list_CitySpoolBuffer__32__ri__fuz_container_failure_policy_____iterator_set_facade__find_set_facade__set_facade_CitySpoolBuffer__CitySpoolBuffer__policy__fuz__fixed_list_CitySpoolBuffer__32__ri__fuz_container_failure_policy_____hamster__CAutoPtr_CitySpoolBuffer__int___(this->m_buffers, pBuffer);
	fixed_list_node_pointers *node = it.debug.ptr;
	node->prev->next = node->next;
	node->next->prev = node->prev;
	node->prev = this->m_buffers.c_.m_allocator.m_next_free;
	this->m_buffers.c_.m_allocator.m_next_free = node;
	this->m_buffers.c_.m_allocator.m_num_freed = this->m_buffers.c_.m_allocator.m_num_freed + 1;
	this->m_buffers.c_.m_allocator.m_size = this->m_buffers.c_.m_allocator.m_size - 1;
	this->m_spoolDataFactory.m_pPointer->DeleteObject(piChunkBuffer);
}

// 0x28bb88 CitySpoolLoader::GetRegionSize
uint CitySpoolLoader::GetRegionSize() {
	// locals in the PS2 build (incl. inlined callees):
	// uint nNumChunks;
	// uint i;
	// uint32 nChunkSize;
  size_t chunkCount;
  uintptr sectorChunkSize;
  uint32 chunkContext;
  uint uVar4;
  size_t iChunk;
  
  uVar4 = this->m_nRegionBufferSize;
  if (uVar4 == 0) {
    iChunk = 1;
    chunkCount = ((CFileChunker *)(&this->m_cityFileChunker))->GetChunkCount();
    if (1 < chunkCount) {
      do {
        sectorChunkSize = ((CFileChunker *)(&this->m_cityFileChunker))->GetSectorChunkSize(iChunk, 0);
        chunkContext = ((CFileChunker *)(&this->m_cityFileChunker))->GetChunkContext(iChunk);
        if ((chunkContext == 0x52494547) && (this->m_nRegionBufferSize < sectorChunkSize)) {
          this->m_nRegionBufferSize = sectorChunkSize;
        }
        iChunk = iChunk + 1;
      } while (iChunk < chunkCount);
    }
    uVar4 = this->m_nRegionBufferSize;
  }
  return uVar4;
}

// 0x28bc40 CitySpoolLoader::GetSuperRegionSize
uint CitySpoolLoader::GetSuperRegionSize() {
	// locals in the PS2 build (incl. inlined callees):
	// uint nNumChunks;
	// uint i;
	// uint32 nChunkSize;
  size_t chunkCount;
  uintptr sectorChunkSize;
  uint32 chunkContext;
  uint uVar4;
  size_t iChunk;
  
  uVar4 = this->m_nSuperRegionBufferSize;
  if (uVar4 == 0) {
    iChunk = 0;
    chunkCount = ((CFileChunker *)(&this->m_cityFileChunker))->GetChunkCount();
    if (chunkCount != 0) {
      do {
        sectorChunkSize = ((CFileChunker *)(&this->m_cityFileChunker))->GetSectorChunkSize(iChunk, 0);
        chunkContext = ((CFileChunker *)(&this->m_cityFileChunker))->GetChunkContext(iChunk);
        if ((chunkContext == 0x52534547) && (this->m_nSuperRegionBufferSize < sectorChunkSize)) {
          this->m_nSuperRegionBufferSize = sectorChunkSize;
        }
        iChunk = iChunk + 1;
      } while (iChunk < chunkCount);
    }
    uVar4 = this->m_nSuperRegionBufferSize;
  }
  return uVar4;
}

// 0x28bcf0 CitySpoolLoader::GetGlobalRegionSize
uint CitySpoolLoader::GetGlobalRegionSize() {
	// locals in the PS2 build (incl. inlined callees):
	// uint nNumChunks;
	// bool found;
	// uint i;
	// uint32 nChunkSize;
  bool found;
  size_t chunkCount;
  uintptr sectorChunkSize;
  uint32 chunkContext;
  uint uVar5;
  size_t iChunk;
  
  uVar5 = this->m_nGlobalRegionBufferSize;
  if (uVar5 == 0) {
    chunkCount = ((CFileChunker *)(&this->m_cityFileChunker))->GetChunkCount();
    iChunk = 0;
    if ((chunkCount != 0) && (found = false, chunkCount != 0)) {
      do {
        sectorChunkSize = ((CFileChunker *)(&this->m_cityFileChunker))->GetSectorChunkSize(iChunk, 0);
        chunkContext = ((CFileChunker *)(&this->m_cityFileChunker))->GetChunkContext(iChunk);
        iChunk = iChunk + 1;
        if ((chunkContext == 0x52474547) && (this->m_nGlobalRegionBufferSize < sectorChunkSize)) {
          this->m_nGlobalRegionBufferSize = sectorChunkSize;
          found = true;
        }
        if (chunkCount <= iChunk) {
          return this->m_nGlobalRegionBufferSize;
        }
      } while (!found);
    }
    uVar5 = this->m_nGlobalRegionBufferSize;
  }
  return uVar5;
}

// 0x28bdc0 CitySpoolLoader::GetExternalRoomSize
uint CitySpoolLoader::GetExternalRoomSize() {
	// locals in the PS2 build (incl. inlined callees):
	// uint nNumChunks;
	// uint i;
	// uint32 nChunkSize;
  size_t chunkCount;
  uintptr sectorChunkSize;
  uint32 chunkContext;
  uint uVar4;
  size_t iChunk;
  
  uVar4 = this->m_nExternalRoomBufferSize;
  if (uVar4 == 0) {
    iChunk = 1;
    chunkCount = ((CFileChunker *)(&this->m_cityFileChunker))->GetChunkCount();
    if (1 < chunkCount) {
      do {
        sectorChunkSize = ((CFileChunker *)(&this->m_cityFileChunker))->GetSectorChunkSize(iChunk, 0);
        chunkContext = ((CFileChunker *)(&this->m_cityFileChunker))->GetChunkContext(iChunk);
        if ((chunkContext == 0x54435249) && (this->m_nExternalRoomBufferSize < sectorChunkSize)) {
          this->m_nExternalRoomBufferSize = sectorChunkSize;
        }
        iChunk = iChunk + 1;
      } while (iChunk < chunkCount);
    }
    uVar4 = this->m_nExternalRoomBufferSize;
  }
  return uVar4;
}

