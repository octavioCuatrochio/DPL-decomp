// STATUS: PORTED note: dtor 0x2b50a8 crashes natively on ~10% trials only when the tester builds the module manager as the abstract IChunkDataManager (pure-virtual DeleteModule trap; PS2 world has a concrete DataManagerBase); matches asm
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/FileChunker/CChunkBuffer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/FileChunker/CChunkBuffer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include <string.h>
#include <stdio.h>

// 0x2b4c90 CChunkBuffer::RegisterChunk
bool CChunkBuffer::RegisterChunk() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CFileChunker fileChunker;
	// int nChunkCount;
	// int n;
	// struct CChunk chunk;
	// uint32 chunkContext;
	// int nChunkIndex;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_unsigned_int_chunk_buffer__SManagerAndModule__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_unsigned_int_chunk_buffer__SManagerAndModule__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct optional_unsigned_int_ opt_container_id_in;
	// struct SManagerAndModule *pManagerAndModule;
	// TCompletionVector *are_you_done_yet;
	// TCompletionVector *are_you_done_yet_in;
	// struct SManagerAndModule *pManagerAndModuleIn;
	// size_t index;
	CFileChunker fileChunker;
	if (!fileChunker.ReadFileChunkData(this->m_pData, CCT_REFERENCE)) {
		this->m_eState = EState__671_9874__EState_Idle;
		return false;
	}
	size_t nChunkCount = fileChunker.GetChunkCount();
	for (int n = 0; n < (int)nChunkCount; ++n) {
		CChunk chunk;
		chunk.m_pFileChunker = &fileChunker;
		chunk.m_nChunkIndex = n;
		uint32 chunkContext = fileChunker.GetChunkContext(n);
		auto er = this->m_mModuleMap.equal_range(chunkContext);
		struct fixed_list_node_pointers *found = (er.first.debug.ptr != er.second.debug.ptr) ? er.first.debug.ptr : &this->m_mModuleMap.m_list.m_end;
		if (found == &this->m_mModuleMap.m_list.m_end) {
			continue;
		}
		using ModuleNode = fuz_inline::node_t<decltype(this->m_mModuleMap.m_list)>;
		struct optional_unsigned_int_ opt_container_id_in;
		opt_container_id_in.m_initialized = false;
		if (this->opt_container_id.m_initialized) {
			opt_container_id_in.m_initialized = true;
			opt_container_id_in.m_storage = this->opt_container_id.m_storage;
		}
		register_parameters params;
		params.pManagerAndModule = &fuz_inline::node_of<ModuleNode>(found)->value.second;
		params.are_you_done_yet = &this->m_vAreYouDoneYet;
		params.chunk = &chunk;
		params.opt_container_id.m_initialized = false;
		if (opt_container_id_in.m_initialized) {
			params.opt_container_id.m_initialized = true;
			params.opt_container_id.m_storage = opt_container_id_in.m_storage;
		}
		opt_container_id_in.m_initialized = false;
		size_t size = this->m_registrations.c_.m_size;
		registration reg = chunk_buffer__registration_chunk_buffer__registration_policy__pre_insert_set_facade__set_facade_chunk_buffer__registration__chunk_buffer__registration_policy__fuz__fixed_vector_chunk_buffer__registration__16__ri__fuz_container_failure_policy_____(params, this->m_registrations);
		this->m_registrations.c_.insert(&this->m_registrations.c_.m_array[size], reg);
		params.opt_container_id.m_initialized = false;
	}
	return true;
}

// 0x2b4e30 CChunkBuffer::AreModulesDoneYet
bool CChunkBuffer::AreModulesDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// ptrdiff_t num_remove;
	// size_t size;
	// std::remove_if(m_vAreYouDoneYet.begin(), end(), IsModuleDoneYet()) followed by the inlined fixed_vector::erase
	// (dpl.h declares neither the remove_if instance at 0x3c78a8 nor IsModuleDoneYet::operator(); the SGI remove_if is inlined here).
	CAutoPtr_IChunkDataModule_int_ *first = &this->m_vAreYouDoneYet.m_array[0];
	CAutoPtr_IChunkDataModule_int_ *last = first + this->m_vAreYouDoneYet.m_size;
	IsModuleDoneYet pred;
	CAutoPtr_IChunkDataModule_int_ *newEnd = remove_if_hamster__CAutoPtr_IChunkDataModule__int_____IsModuleDoneYet_(first, last, pred);
	ptrdiff_t num_remove = last - newEnd;
	this->m_vAreYouDoneYet.m_size = this->m_vAreYouDoneYet.m_size - num_remove;
	return this->m_vAreYouDoneYet.m_size == 0;
}

// 0x2b4f20 CChunkBuffer::RegisterData_Implementation
void CChunkBuffer::RegisterData_Implementation(struct CFileChunker &rFileChunker, uint32 nIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// char temp[5];
	// char message[96];
	// size_t allocChunkSize;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_unsigned_int_chunk_buffer__SManagerAndModule__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iModule;
	// struct fixed_list_node_pointers *ptrs;
	// uint32 nAlloc;
	if (this->m_pData == nullptr) {
		char temp[5];
		char message[96];
		temp[4] = '\0';
		uint32 context = rFileChunker.GetChunkContext(nIndex);
		memcpy(temp, &context, 4);
		sprintf(message, "Chunk Buffer RegisterData, allocating for: %s expected contents:", temp);
		using ModuleNode = fuz_inline::node_t<decltype(this->m_mModuleMap.m_list)>;
		struct fixed_list_node_pointers *iModule = this->m_mModuleMap.m_list.m_end.next;
		while (iModule != &this->m_mModuleMap.m_list.m_end && strlen(message) < 0x5a) {
			uint32 key = fuz_inline::node_of<ModuleNode>(iModule)->value.first;
			memcpy(temp, &key, 4);
			strcat(message, temp);
			strcat(message, " ");   // data 0x4528e8 (separator string; not readable from the tools)
			iModule = iModule->next;
		}
		memorylogging_opentag(message);
		uintptr allocChunkSize = rFileChunker.GetSectorChunkSize(nIndex, 0);
		IChunkMemoryPool *heap = this->m_piHeap.m_pPointer;
		if (heap == nullptr) {
			this->m_pData = (FILECHUNKIO *)memalign_dbg(0x80, (unsigned int)allocChunkSize, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/FileChunker/CChunkBuffer.cpp", 0x5e);
		} else {
			this->m_pData = (FILECHUNKIO *)heap->mymalloc(allocChunkSize, 0x80);
		}
		this->m_buffer_size = allocChunkSize;
		memorylogging_closetag();
		if (this->m_pData == nullptr) {
			return;
		}
		this->m_allocatedByCChunkBuffer = true;
	}
	rFileChunker.GetChunkData(nIndex, this->m_pData, CCT_COPY);
	this->m_nReplaySafeOrderIndex = nIndex;
	this->m_eState = EState_GettingChunk;
	this->m_pFileChunker = &rFileChunker;
}

// 0x2b50a8 CChunkBuffer::~CChunkBuffer
CChunkBuffer::~CChunkBuffer() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_unsigned_int_chunk_buffer__SManagerAndModule__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// size_t size;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_unsigned_int_chunk_buffer__SManagerAndModule__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
	// PS2: the vtable pointer stores (CChunkBuffer_virtual_table / IInterface_virtual_table) have no PC equivalent.
	using ModuleNode = fuz_inline::node_t<decltype(this->m_mModuleMap.m_list)>;
	for (struct fixed_list_node_pointers *i = this->m_mModuleMap.m_list.m_end.next; i != &this->m_mModuleMap.m_list.m_end; i = i->next) {
		SManagerAndModule &entry = fuz_inline::node_of<ModuleNode>(i)->value.second;
		entry.piManager.m_pPointer->DeleteModule(entry.piModule);
	}
	if (this->m_pData != nullptr) {
		IChunkMemoryPool *heap = this->m_piHeap.m_pPointer;
		if (heap == nullptr) {
			free_dbg(this->m_pData);
			this->m_pData = nullptr;
		} else {
			heap->myfree(this->m_pData);
			this->m_pData = nullptr;
		}
		this->m_allocatedByCChunkBuffer = false;
	}
	if (this->opt_container_id.m_initialized) {
		this->opt_container_id.m_initialized = false;
	}
}

// 0x2b5250 CChunkBuffer::Initialise
struct IChunkBuffer *CChunkBuffer::Initialise(struct CAutoPtr_IChunkDataManager_int_ *pDataManager, struct CAutoPtr_IChunkDataManager_int_ *pDataManagersEnd, size_t buffer_size, struct CAutoPtr_IChunkMemoryPool_int_ piHeap) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 nAlloc;
	// struct SManagerAndModule managerAndModule;
	// uint32 nContext;
  CAutoPtr_IChunkDataManager_int_ CVar1;
  CAutoPtr_IChunkDataManager_int_ *pCVar2;
  SManagerAndModule SVar3;
  FILECHUNKIO *pFVar4;
  CAutoPtr_IChunkDataModule_int_ CVar5;
  uint32 nContext;
  
                    /* end of inlined section */
  this->m_eState = (EState__671_9874)(EState_Idle);
  this->m_pFileChunker = (CFileChunker *)0x0;
  this->m_pData = (FILECHUNKIO *)0x0;
  (this->m_piHeap).m_pPointer = piHeap.m_pPointer;
  this->m_buffer_size = 0;
  pCVar2 = pDataManager;
  if (buffer_size != 0) {
    if (piHeap.m_pPointer == (IChunkMemoryPool *)0x0) {
      pFVar4 = (FILECHUNKIO *)(memalign_dbg(0x80,buffer_size,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/FileChunker/CChunkBuffer.cpp",0x5e));
      this->m_pData = pFVar4;
      this->m_buffer_size = buffer_size;
      this->m_allocatedByCChunkBuffer = true;
      goto joined_r0x002b52e8;
    }
    pFVar4 = (FILECHUNKIO *)(((piHeap.m_pPointer))->mymalloc(buffer_size, 0x80));
    this->m_pData = pFVar4;
    this->m_buffer_size = buffer_size;
  }
  this->m_allocatedByCChunkBuffer = false;
joined_r0x002b52e8:
  for (; pDataManager != pDataManagersEnd; pDataManager = pDataManager + 1) {
    CVar1.m_pPointer = pCVar2->m_pPointer;
    CVar5 = ((CVar1.m_pPointer))->CreateModule();
    nContext = ((CVar5.m_pPointer))->GetChunkID();
    SManagerAndModule &slot = this->m_mModuleMap.operator[](nContext);
    SVar3.piModule.m_pPointer = CVar5.m_pPointer;
    SVar3.piManager.m_pPointer = CVar1.m_pPointer;
    slot = SVar3;
    pCVar2 = pCVar2 + 1;
  }
  return (IChunkBuffer *)this;
}

// 0x2b69a0 NChunkMemoryManagement::myMalloc
void *NChunkMemoryManagement__myMalloc(uint32 nAlloc) {
  void *memalign_dbg2;
  
  memalign_dbg2 = memalign_dbg(0x80,nAlloc,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/FileChunker/CChunkBuffer.cpp",0x5e);
  return memalign_dbg2;
}

// 0x2b69d0 NChunkMemoryManagement::myFree
void NChunkMemoryManagement__myFree(void *pData) {
  free_dbg(pData);
  return;
}

// 0x2b69f0 CChunkBuffer::IsIdle
bool CChunkBuffer::IsIdle() {
  bool bVar1;
  
                    /* end of inlined section */
  bVar1 = false;
  if (((this->m_eState == EState_Idle) && (bVar1 = false, this->m_pFileChunker == nullptr)) && (bVar1 = true, (this->m_vAreYouDoneYet).m_size != 0)) {
    bVar1 = false;
  }
  return bVar1;
}

// 0x2b6a20 CChunkBuffer::IsUnregistering
bool CChunkBuffer::IsUnregistering() {
  return this->m_eState == EState_UnregisteringChunk;
}

// 0x2b6a30 CChunkBuffer::IsInUse
bool CChunkBuffer::IsInUse() {
  bool bVar1;
  
  bVar1 = true;
  if ((this->m_eState == EState_Idle) && (((this->m_registrations).c_.m_size != 0 || ((bVar1 = true, this->m_pFileChunker == nullptr && (bVar1 = false, (this->m_vAreYouDoneYet).m_size != 0)))))) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x2b6a68 CChunkBuffer::AreYouDoneYet
bool CChunkBuffer::AreYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bDone;
  EState__671_9874 EVar1;
  bool bVar2;
  bool bVar3;
  
                    /* end of inlined section */
  EVar1 = this->m_eState;
  if (EVar1 == EState_GettingChunk) {
    bVar3 = false;
    bVar2 = ((CFileChunker *)(this->m_pFileChunker))->CFileChunker::IsBusy();
    if (bVar2) goto LAB_002b6ae0;
    this->m_pFileChunker = (CFileChunker *)0x0;
    this->m_eState = EState_RegisteringChunk;
    bVar2 = this->RegisterChunk();
    if (!bVar2) goto LAB_002b6ae0;
  }
  else {
    bVar3 = true;
    if (((int)EVar1 < 2) || (3 < (int)EVar1)) goto LAB_002b6ae0;
  }
  bVar3 = this->AreModulesDoneYet();
LAB_002b6ae0:
  if (bVar3 != false) {
    this->m_eState = (EState__671_9874)(EState_Idle);
  }
  return bVar3;
}

// 0x2b6b00 CChunkBuffer::RegisterData
void CChunkBuffer::RegisterData(struct CFileChunker &rFileChunker, uint32 nIndex) {
	auto *rFileChunker__p = &rFileChunker;
  this->RegisterData_Implementation(*(rFileChunker__p), nIndex);
  return;
}

// 0x2b6b20 CChunkBuffer::RegisterData
void CChunkBuffer::RegisterData(uint32 nContainerId, struct CFileChunker &rFileChunker, uint32 nIndex) {
	this->RegisterData_Implementation(rFileChunker, nIndex);
	if (this->opt_container_id.m_initialized) {
		this->opt_container_id.m_initialized = false;
	}
	memcpy(&this->opt_container_id.m_storage, &nContainerId, sizeof(nContainerId));
	this->opt_container_id.m_initialized = true;
}

// 0x2b6b70 CChunkBuffer::UnregisterData
void CChunkBuffer::UnregisterData() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	while (this->m_registrations.c_.m_size != 0) {
		this->m_registrations.erase(this->m_registrations.c_.m_array[this->m_registrations.c_.m_size - 1]);
	}
	this->m_eState = EState_UnregisteringChunk;
}

// 0x2b6bd8 CChunkBuffer::Activate
void CChunkBuffer::Activate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct registration *i;
	// size_t index;
	registration *begin = &this->m_registrations.c_.m_array[0];
	if (begin != begin + this->m_registrations.c_.m_size) {
		registration *i = begin;
		do {
			SManagerAndModule *pManagerAndModule = i->pManagerAndModule;
			++i;
			pManagerAndModule->piManager.m_pPointer->ModuleActive(pManagerAndModule->piModule, this->m_nReplaySafeOrderIndex);
		} while (i != begin + this->m_registrations.c_.m_size);
	}
}

// 0x2b6c70 CChunkBuffer::Deactivate
void CChunkBuffer::Deactivate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct registration *i;
	// size_t index;
	registration *begin = &this->m_registrations.c_.m_array[0];
	if (begin != begin + this->m_registrations.c_.m_size) {
		registration *i = begin;
		do {
			SManagerAndModule *pManagerAndModule = i->pManagerAndModule;
			++i;
			pManagerAndModule->piManager.m_pPointer->ModuleInactive(pManagerAndModule->piModule);
		} while (i != begin + this->m_registrations.c_.m_size);
	}
}

// 0x2b6cf8 CChunkBuffer::GetDataBuffer
void *CChunkBuffer::GetDataBuffer() {
  return this->m_pData;
}

