// STATUS: PORTED untested: 0x2aa8a0(ctor: PS2 crashes on every random input) | untested asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Music/PS2/CMusicPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Music/PS2/CMusicPS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include "ps2_sdk.h"

// 0x2aa8a0 CMusic::CMusic
CMusic::CMusic() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  IFilePS2 *pIVar1;
  CRPCClient *this_00;
  XAHeader *pXVar2;
  XAStatus *pXVar3;
  fixed_list_node_pointers *pfVar4;
  
                    /* end of inlined section */
  pfVar4 = &(this->m_fileRequests)._M_c.m_end;
  (this->m_fileRequests)._M_c.m_allocator.m_num_freed = 0;
  (this->m_fileRequests)._M_c.m_allocator.m_size = 0;
  (this->m_fileRequests)._M_c.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_fileRequests;
  (this->m_fileRequests)._M_c.m_end.prev = pfVar4;
  (this->m_fileRequests)._M_c.m_end.next = pfVar4;
  this->m_next = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;
  this->m_prev = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;

  pIVar1 = (IFilePS2 *)(hamster__CreateObject(EFactoryType_File));
  hamster__GetFactoryName(EFactoryType_File);
  (this->m_piRealFile).m_pPointer = pIVar1;
  (this->m_piFile).m_pPointer = (IFilePS2 *)0x0;
  this_00 = ((CRPCManager *)(&g_cRPCManager))->CRPCManager::GetClient(0x27f81033);
  this->m_pRPCClient = this_00;
  ((CRPCClient *)(this_00))->CRPCClient::WaitForCompletion();
  ((CRPCClient *)(this_00))->CRPCClient::SendIt(eRPC_WAIT, 0x30000, 0, 0, 0, 0);
  pXVar2 = (XAHeader *)(memalign_dbg(0x40,0x800,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Music/PS2/CMusicPS2.cpp",0x2a));
  this->m_pXAHeader = pXVar2;
  pXVar3 = (XAStatus *)(memalign_dbg(0x40,sizeof(XAStatus) /* PS2 0x10 */,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Music/PS2/CMusicPS2.cpp",0x31));
  this->m_pInfo = pXVar3;
  this->Reset();
  ((CLoop *)(_7hamster_g_aSingletons[0xe]))->CLoop::AddTimeFrame((ITimeFrame *)this, 15.0f);
  this->SetVolume(1.0f);
}

// 0x2aa9c8 CMusic::~CMusic
CMusic::~CMusic() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CMusic__REQUEST_24_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  void_hamster__SHamsterDelete d;

  ((CLoop *)(_7hamster_g_aSingletons[0xe]))->CLoop::RemoveTimeFrame((ITimeFrame *)this);
  this->Stop();
  free_dbg(this->m_pXAHeader);
  free_dbg(this->m_pInfo);
  d = void_hamster__SHamsterDelete();
  (&d)->operator()((this->m_piRealFile).m_pPointer);
  pfVar1 = (this->m_fileRequests)._M_c.m_end.next;
  pfVar2 = &(this->m_fileRequests)._M_c.m_end;
                    /* inlined from Z:/SDK/fuz/fuz/container/memory_op.hpp */
  if (pfVar1 != pfVar2) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
  }

  // inlined ~ITimeFrame (chain unlink) at the end of the PS2 body: the ported base destructor does it after this body

  return;
}

// 0x2aaa98 CMusic::Reset
void CMusic::Reset() {
	this->m_bEmptyQueue = true;
	while (this->m_fileRequests._M_c.m_allocator.m_size != 0) {
		this->HandleRequests(false);
	}
	CRPCClient *client = this->m_pRPCClient;
	while (sceSifCheckStatRpc(client->m_pClientData) != 0) { // CRPCClient::WaitForCompletion inlined
	}
	this->m_mode = EMode__82_10348__eMode_Idle;
	this->m_flags = 0;
	this->m_bHaveFile = false;
	this->m_bGetMusicInfo = false;
	this->m_bEmptyQueue = false;
	this->m_bRandomOffset = false;
	this->m_bIssued = false;
	this->m_dataOffset = 0;
	this->m_dataSize = 0;
	this->m_currentOffset = 0;
	memset(this->m_pXAHeader, 0, 0x800);
	memset(this->m_pInfo, 0, sizeof(XAStatus)); // PS2 0x10: the whole struct
	this->QueueRequest(REQ_SENDIOP, 1, (uint32)(int)(this->m_fVolume * 16383.0f) & 0xffffffU | 0xa000000);
	this->QueueRequest(REQ_WAITIOP, 0, 0);
}

// 0x2aabc0 CMusic::Step
void CMusic::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// void *recvData;
	this->HandleRequests(false);
	if (this->m_flags == 0) {
		return;
	}
	if (this->m_bGetMusicInfo != false) {
		this->GetMusicInfo();
	}
	CRPCClient *client = this->m_pRPCClient;
	struct XAStatus *info = this->m_pInfo;
	client->WaitForCompletion();
	client->SendIt(eRPC_WAIT, 0x1000000, nullptr, 0, info, 0x10); // query the IOP stream status
	info = this->m_pInfo;
	uint32 status = info->status & 7;
	if (status == 1) {
		// the IOP wants more data
		if (info->pIOPBuffer != 0 && info->bufferSize != 0 && this->m_fileRequests._M_c.m_allocator.m_size == 0) {
			if (this->m_currentOffset < this->m_dataSize) {
				this->QueueRequest(REQ_SEEK, this->m_dataOffset + this->m_currentOffset, 0);
				this->QueueRequest(REQ_READIOP, this->m_pInfo->pIOPBuffer, this->m_pInfo->bufferSize);   // an IOP address (PS2 layout reply)
				this->QueueRequest(REQ_SENDIOP, 1, 0x2000000);
				this->QueueRequest(REQ_INCPTR, (uint32)(uintptr_t)&this->m_currentOffset, this->m_pInfo->bufferSize);
				this->QueueRequest(REQ_FUNC, 1, 0);
			} else {
				client = this->m_pRPCClient;
				client->WaitForCompletion();
				client->SendIt(eRPC_NOWAIT, 0x6000000, nullptr, 0, nullptr, 0);
			}
		}
	} else if (status == 2) {
		this->Stop();
	}
}

// 0x2aad60 CMusic::CheckFunc
void CMusic::CheckFunc() {
	// locals in the PS2 build (incl. inlined callees):
	// void *sendData;
	struct XAHeader *header = this->m_pXAHeader;
	if (header->id != 0x30334158) {
		return;
	}
	this->m_dataOffset = header->dataOffset;
	this->m_dataSize = header->dataSize;
	bool randomOk = false;
	if (this->m_bRandomOffset != false) {
		uint32 r = (uint32)rand();
		this->m_currentOffset = this->m_pXAHeader->packSize * (r & 0xf);
		randomOk = this->m_currentOffset < this->m_dataSize;
	}
	if (!randomOk) {
		this->m_currentOffset = 0;
	}
	CRPCClient *client = this->m_pRPCClient;
	if ((this->m_flags & 4) == 0) {
		header = this->m_pXAHeader;
		client->WaitForCompletion();
		client->SendIt(eRPC_NOWAIT, 0x8000000, header, 0x40, nullptr, 0);
		return;
	}
	header = this->m_pXAHeader;
	client->WaitForCompletion();
	client->SendIt(eRPC_NOWAIT, 0x7000000, header, 0x40, nullptr, 0);
	uint32 flags = this->m_flags;
	if ((flags & 8) != 0) {
		flags = flags | 8;
		this->m_flags = flags;
		if ((flags & 4) != 0) {
			client = this->m_pRPCClient;
			client->WaitForCompletion();
			client->SendIt(eRPC_NOWAIT, 0x4000000, nullptr, 0, nullptr, 0);
		}
	}
}

// 0x2aaeb0 CMusic::QueueRequest
void CMusic::QueueRequest(ECmd__669_9863 cmd, uint32 arg1, uint32 arg2) {
	// locals in the PS2 build (incl. inlined callees):
	// REQUEST req;
	// struct fixed_node_CMusic__REQUEST_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_CMusic__REQUEST_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// queue::push(req) -> fixed_list::push_back, inlined (cap 24, unsigned compare)
	fixed_list_CMusic__REQUEST_24_ri__fuz_container_failure_policy_ &list = this->m_fileRequests._M_c;
	if (!((uint32)list.m_allocator.m_size < 24)) {
		return;
	}
	REQUEST req;
	req.cmd = (uint32_t)cmd;
	req.arg1 = arg1;
	req.arg2 = arg2;
	req.bIssued = false;
	req.bDone = false;
	fixed_list_node_CMusic__REQUEST_ *node = (fixed_list_node_CMusic__REQUEST_ *)list.m_allocator.m_next_free;
	if ((uint32)list.m_allocator.m_num_freed != 0) {
		fixed_list_node_pointers *nextFree = node->pointers.prev;
		node->value = req;
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed - 1;
	} else {
		node->value = req;
		list.m_allocator.m_next_free = &(node + 1)->pointers;
	}
	list.m_allocator.m_size = (uint32)list.m_allocator.m_size + 1;
	node->pointers.prev = list.m_end.prev;
	node->pointers.next = &list.m_end;
	list.m_end.prev->next = &node->pointers;
	list.m_end.prev = &node->pointers;
}

// 0x2aaf78 CMusic::HandleRequests
void CMusic::HandleRequests(bool bUrgent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_front;
	// struct fixed_list_node_pointers *p;
	// ERPCMode mode;
	// uint32 command;
	(void)bUrgent; // unused in the original
	fixed_list_CMusic__REQUEST_24_ri__fuz_container_failure_policy_ &list = this->m_fileRequests._M_c;
	if ((uint32)list.m_allocator.m_size == 0) {
		this->m_bEmptyQueue = false;
		return;
	}
	for (;;) {
		fixed_list_node_pointers *front = list.m_end.next;
		REQUEST &req = ((fixed_list_node_CMusic__REQUEST_ *)front)->value;
		if (req.bIssued || !this->m_bEmptyQueue) {
			switch (req.cmd) {
			case REQ_SEEK:
				if (!req.bIssued) {
					int32 pos = this->m_piFile.m_pPointer->Seek((int32)req.arg1, (SEEKMODE)req.arg2);
					req.bIssued = pos >= 0;
				}
				req.bDone = this->m_piFile.m_pPointer->HasIOCompleted();
				break;
			case REQ_READ:
				if (!req.bIssued) {
					req.bIssued = this->m_piFile.m_pPointer->Read((void *)(uintptr_t)req.arg1, req.arg2);
				}
				req.bDone = this->m_piFile.m_pPointer->HasIOCompleted();
				break;
			case REQ_READIOP:
				if (!req.bIssued) {
					req.bIssued = this->m_piFile.m_pPointer->ReadIOP((void *)(uintptr_t)req.arg1, req.arg2);
				}
				req.bDone = this->m_piFile.m_pPointer->HasIOCompleted();
				break;
			case REQ_SENDIOP: {
				CRPCClient *client = this->m_pRPCClient;
				uint32 mode = req.arg1;
				uint32 command = req.arg2;
				client->WaitForCompletion();
				client->SendIt((ERPCMode)mode, command, nullptr, 0, nullptr, 0);
				req.bDone = true;
				break;
			}
			case REQ_WAITIOP:
				req.bDone = this->m_pRPCClient->m_bBlocked ^ 1;
				break;
			case REQ_INCPTR: {
				uint32 *p = (uint32 *)(uintptr_t)req.arg1;
				*p = *p + req.arg2;
				req.bDone = true;
				break;
			}
			case REQ_FUNC:
				if (req.arg1 == 0) {
					this->CheckFunc();
				} else if (req.arg1 == 1 && !this->m_bIssued) {
					CAutoPtr_IUserCommand_int_ noSender;
					noSender.m_pPointer = nullptr;
					((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"music_started", noSender);
					this->m_bIssued = true;
				}
				req.bDone = true;
				break;
			default:
				break;
			}
			if (!req.bDone) {
				break;
			}
		}
		// pop_front (inlined fixed_list erase)
		front = list.m_end.next;
		fixed_list_node_pointers *next = front->next;
		front->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = front;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = (uint32)list.m_allocator.m_size - 1;
		next->prev = &list.m_end;
		list.m_end.next = next;
		if ((uint32)list.m_allocator.m_size == 0) {
			break;
		}
	}
	this->m_bEmptyQueue = false;
}

// 0x2afbd0 CMusic::SetVolume
void CMusic::SetVolume(float v) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal y;
  float y;
  
                    /* end of inlined section */
  if (this->m_fVolume != v) {
    y = BITCAST(float,BITCAST(int,v) * (uint)(0.0f < v));
    y = BITCAST(float,BITCAST(int,y) * (uint)(y < 1.0f) | (uint)(y >= 1.0f) * 0x3f800000);
    this->m_fVolume = y;
    this->QueueRequest(REQ_SENDIOP, 1, (int)(y * 16383.0f) & 0xffffffU | 0xa000000);
    this->QueueRequest(REQ_WAITIOP, 0, 0);
  }
  return;
}

// 0x2afc68 CMusic::Play
bool CMusic::Play(char *szFilename, bool bRandomOffset) {
  IFilePS2 *pIVar1;
  bool bVar3;
  
  this->Stop();
  this->Reset();
  pIVar1 = (this->m_piRealFile).m_pPointer;
  bVar3 = (bool)(pIVar1)->Open(szFilename, (OPENMODE)(0));
  this->m_bHaveFile = bVar3;
  if (bVar3 != false) {
    pIVar1 = (this->m_piRealFile).m_pPointer;
    this->m_bGetMusicInfo = true;
    this->m_bRandomOffset = bRandomOffset;
    this->m_flags = 1;
    (this->m_piFile).m_pPointer = pIVar1;
    (pIVar1)->SetHighPriority();
    this->Play();
  }
  return this->m_bHaveFile;
}

// 0x2afd10 CMusic::Open
bool CMusic::Open(struct CIOPFile *pFile, struct XAVHeader *pHeader) {
	// locals in the PS2 build (incl. inlined callees):
	// void *sendData;
	// struct CIOPFile *rhs;
	// struct CIOPFile *from;
	// struct CIOPFile *p;
	// struct IFilePS2 *from;
	if (pFile == nullptr || pHeader == nullptr) {
		return false;
	}
	this->Stop();
	this->Reset();
	this->m_pXAHeader->id = 0x30334158;
	this->m_pXAHeader->sampleRate = pHeader->audioSampleRate;
	this->m_pXAHeader->packSize = pHeader->audioPackSize;
	this->m_pXAHeader->dataOffset = 0x800;
	this->m_pXAHeader->dataSize = pHeader->audioDataSize;
	this->m_pXAHeader->stereo = pHeader->audioStereo;
	CRPCClient *client = this->m_pRPCClient;
	struct XAHeader *header = this->m_pXAHeader;
	client->WaitForCompletion();
	if (client->SendIt(eRPC_WAIT, 0x8000000, header, 0x40, nullptr, 0) <= 0) {
		return false;
	}
	this->m_piFile.m_pPointer = (IFilePS2 *)pFile;
	this->m_bHaveFile = true;
	this->m_dataSize = 0xffffffff;
	this->m_currentOffset = 0;
	this->m_flags = 1;
	this->m_dataOffset = 0;
	return true;
}

// 0x2afe20 CMusic::Play
void CMusic::Play() {
  CRPCClient *this_00;
  uint uVar1;
  int sendIt;
  
  if ((this->m_flags != 0) && ((this->m_flags & 4) == 0)) {
    this_00 = this->m_pRPCClient;
    this_00->WaitForCompletion();
    sendIt = this_00->SendIt(eRPC_NOWAIT, 0x9000000, 0, 0, 0, 0);
    if ((-1 < sendIt) && (uVar1 = this->m_flags, this->m_flags = uVar1 | 4, (uVar1 & 8) != 0)) {
      this->Pause();
    }
  }
  return;
}

// 0x2afeb0 CMusic::Stop
void CMusic::Stop() {
  CRPCClient *this_00;
  IFilePS2 *pIVar1;
  
  if (this->m_bHaveFile != false) {
    this_00 = this->m_pRPCClient;
    this_00->WaitForCompletion();
    this_00->SendIt(eRPC_WAIT, 0x3000000, 0, 0, 0, 0);
    this->Reset();
    pIVar1 = (this->m_piFile).m_pPointer;
    (pIVar1)->Close();
    (this->m_piFile).m_pPointer = nullptr;
  }
  return;
}

// 0x2aff38 CMusic::Pause
void CMusic::Pause() {
  uint flags2;
  CRPCClient *this_00;
  
  flags2 = this->m_flags;
  if ((flags2 != 0) && (this->m_flags = flags2 | 8, (flags2 & 4) != 0)) {
    this_00 = this->m_pRPCClient;
    this_00->WaitForCompletion();
    this_00->SendIt(eRPC_NOWAIT, 0x4000000, 0, 0, 0, 0);
  }
  return;
}

// 0x2aff98 CMusic::UnPause
void CMusic::UnPause() {
  uint flags2;
  CRPCClient *this_00;
  
  flags2 = this->m_flags;
  if ((flags2 != 0) && (this->m_flags = flags2 & 0xfffffff7, (flags2 & 4) != 0)) {
    this_00 = this->m_pRPCClient;
    this_00->WaitForCompletion();
    this_00->SendIt(eRPC_NOWAIT, 0x5000000, 0, 0, 0, 0);
  }
  return;
}

// 0x2b0000 CMusic::GetMusicInfo
void CMusic::GetMusicInfo() {
	if (this->m_fileRequests._M_c.m_allocator.m_size == 0) {
		this->QueueRequest(REQ_SEEK, 0, 0);
		this->QueueRequest(REQ_READ, (uint32)(uintptr_t)this->m_pXAHeader, 0x800);
		this->QueueRequest(REQ_FUNC, 0, 0);
		this->m_bGetMusicInfo = false;
	}
}

