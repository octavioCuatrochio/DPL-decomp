// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Movie/PS2/CMoviePS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Movie/PS2/CMoviePS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"

// PS2 divu remainder (division by zero leaves HI = dividend)

static uint32 divuRem(uint32 a, uint32 b) {
	return (b == 0) ? a : a % b;
}

// IOP spool buffer helpers (inlined CIOPBuffer code)
static uint32 iopAddress(struct CIOPBuffer &buf) {
	// IOP RAM address of the read position, uncached segment
	return (((uint32)(uintptr_t)buf.m_pIOPBuffer + buf.m_offset) & 0xffffff) | 0x20000000;
}
static bool iopSkip(struct CIOPBuffer &buf, uint32 size) {
	uint32 newOffset = buf.m_offset + size;
	if (buf.m_bufferSize < newOffset) {
		return false;
	}
	buf.m_offset = newOffset;
	return true;
}
static bool iopRead(struct CIOPBuffer &buf, void *pDest, uint32 size) {
	if (buf.m_pIOPBuffer == nullptr || pDest == nullptr || size == 0) {
		return false;
	}
	if (buf.m_bufferSize < buf.m_offset + size) {
		return false;
	}
	if (buf.m_pRPCClient->Send(eRPC_WAIT, iopAddress(buf), nullptr, 0, pDest, size) == 0) {
		return false;
	}
	buf.m_offset = buf.m_offset + size;
	return true;
}

// 0x2a97d0 CMovie::CMovie
CMovie::CMovie() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  CRPCClient *pCVar1;
  RPCMemCopyInfo *pRVar2;
  IFilePS2 *pIVar3;
  XAVHeader *pXVar4;
  XAVChunk *pXVar5;
  CBuffer *pCVar6;
  CIOPBuffer *pCVar7;
  int iVar8;
  
                    /* end of inlined section */

  iVar8 = 3;

  (this->m_materialHandle).handle_m = 0xcccccccc;
  pCVar7 = this->m_IOPSpoolBuffers;
  do {
    iVar8 = iVar8 + -1;
    pCVar1 = ((CRPCManager *)(&g_cRPCManager))->CRPCManager::GetClient(0x27f81033);
    pCVar7->m_pRPCClient = pCVar1;
    pCVar7->m_pIOPBuffer = 0;
    pCVar7->m_bufferSize = 0;
    pCVar7->m_offset = 0;
    pCVar7 = pCVar7 + 1;
  } while (iVar8 != -1);
  iVar8 = 2;
  pCVar6 = this->m_videoBuffers;
  do {

    iVar8 = iVar8 + -1;
    pCVar6->m_pBuffer = (char *)0x0;
    pCVar6->m_bufferSize = 0;
    pCVar6->m_offset = 0;
    pCVar6 = pCVar6 + 1;
  } while (iVar8 != -1);
  (this->m_audioFileWrapper).m_pAddr = (char *)0x0;
  (this->m_audioFileWrapper).m_bytesRemaining = 0;

  pCVar1 = ((CRPCManager *)(&g_cRPCManager))->CRPCManager::GetClient(0x27f81033);
  (this->m_audioFileWrapper).m_pRPCClient = pCVar1;
  pRVar2 = (RPCMemCopyInfo *)(memalign_dbg(0x40,0x40,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/CIOPFile.cpp",0x16));
  this->m_bInitialised = false;
  this->m_bPlaying = false;
  (this->m_audioFileWrapper).m_pCopyInfo = pRVar2;
  pIVar3 = (IFilePS2 *)(hamster__CreateObject(EFactoryType_File));
  hamster__GetFactoryName(EFactoryType_File);
  (this->m_piFile).m_pPointer = pIVar3;
  (this->m_piMusic).m_pPointer = (struct CMusic *)(_7hamster_g_aSingletons[0x1e]);
  pXVar4 = (XAVHeader *)(memalign_dbg(0x40,0x800,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Movie/PS2/CMoviePS2.cpp",0x1b));
  this->m_pXAVHeader = pXVar4;
  pXVar5 = (XAVChunk *)(memalign_dbg(0x40,0x40,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Movie/PS2/CMoviePS2.cpp",0x1f));
  this->m_pChunkHeader = pXVar5;
}

// 0x2a9958 CMovie::Open
bool CMovie::Open(char *szFilename) {
	if (this->m_bInitialised == false) return false;
	if (this->m_bFileOpen != false) return false;
	this->Reset();
	if (!this->m_piFile.m_pPointer->Open(szFilename, (OPENMODE)0)) return false; // vtable[2]
	if (this->m_piFile.m_pPointer->Read(this->m_pXAVHeader, 0x800)) { // vtable[4]
		while (!this->m_piFile.m_pPointer->HasIOCompleted()) { // vtable[7]
		}
		XAVHeader *pHeader = this->m_pXAVHeader;
		if (pHeader->id == 0x56415852) { // "RXAV"
			this->m_nIOPSpoolBuffers = pHeader->numSpoolBuffers;
			this->m_IOPSpoolBufferSize = pHeader->spoolBufferSize;
			((CMusic *)this->m_piMusic.m_pPointer)->Stop();
			if (this->m_pXAVHeader->hasAudio != 0) {
				if (!((CMusic *)this->m_piMusic.m_pPointer)->Open(&this->m_audioFileWrapper, this->m_pXAVHeader)) {
					this->Close();
					return false;
				}
			}
			for (uint32 i = 0; i < this->m_nIOPSpoolBuffers; i++) {
				// CIOPBuffer::Allocate inlined: fails if already allocated or size 0
				CIOPBuffer &buf = this->m_IOPSpoolBuffers[i];
				bool bAllocated = false;
				if (buf.m_pIOPBuffer == nullptr && this->m_IOPSpoolBufferSize != 0) {
					buf.m_pIOPBuffer = (void *)(intptr_t)sceSifAllocIopHeap(this->m_IOPSpoolBufferSize);
					if (buf.m_pIOPBuffer != nullptr) {
						buf.m_bufferSize = 0;
						buf.m_offset = 0;
						bAllocated = true;
					}
				}
				if (!bAllocated) {
					this->Close();
					return false;
				}
			}
			if (this->m_piFile.m_pPointer->ReadIOP(this->m_IOPSpoolBuffers[0].m_pIOPBuffer, this->m_IOPSpoolBufferSize)) { // vtable[8]
				this->m_bNeedHeader = true;
				this->m_materialHandle.handle_m = 0xffff0000;
				this->m_bFileOpen = true;
				this->m_bPlaying = false;
				this->m_bSpooling = true;
				this->m_spoolBufferID = 0;
				this->m_dataBufferID = 0;
				this->m_currentVideoFrame = 0;
				this->m_audioOffset = 0;
				this->m_bAudioPlaying = false;
				this->m_videoWriteBufferID = 0;
				for (int i = 0; i < 3; i++) {
					this->m_videoBuffers[i].SetBufferPointer(nullptr); // vtable[1]
				}
				for (int i = 0; i < 4; i++) {
					if (this->m_IOPSpoolBuffers[i].m_pIOPBuffer != nullptr) {
						this->m_IOPSpoolBuffers[i].m_bufferSize = 0;
						this->m_IOPSpoolBuffers[i].m_offset = 0;
					}
				}
				return true;
			}
		}
	}
	this->Close();
	return false;
}

// 0x2a9bb0 CMovie::Step
bool CMovie::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 bufferSize;
	// uint32 size;
	// char *pIOPData;
	// void *addr;
	// uint32 length;
	if (this->m_bInitialised == false || this->m_bFileOpen == false) {
		return false;
	}
	if (this->m_pXAVHeader->hasAudio != 0) {
		((CMusic *)_7hamster_g_aSingletons[0x1e])->Step(); // vtable[2]
	}
	if (!(this->m_currentVideoFrame < this->m_pXAVHeader->nFrames) && this->m_bLooping == false) {
		// end of the movie
		if (this->m_bHalted != false) {
			return true;
		}
		this->m_bPlaying = false;
		return false;
	}

	// ---- file spooling state ----
	bool skipFileOps = false;
	if (this->m_bSpooling != false) {
		bool completed = this->m_piFile.m_pPointer->HasIOCompleted(); // vtable[7]
		this->m_bSpooling = !completed;
		if (this->m_bSpooling != false) {
			skipFileOps = true;
		} else {
			// a spool buffer finished loading
			struct CIOPBuffer &buf = this->m_IOPSpoolBuffers[this->m_spoolBufferID];
			if (buf.m_pIOPBuffer != nullptr) {
				buf.m_bufferSize = this->m_IOPSpoolBufferSize;
				buf.m_offset = 0;
			}
			this->m_spoolBufferID = divuRem(this->m_spoolBufferID + 1, this->m_nIOPSpoolBuffers);
			if (this->m_bSpooling != false) {
				skipFileOps = true;
			}
		}
	}
	if (!skipFileOps) {
		if (this->m_bSeeking != false) {
			if (this->m_piFile.m_pPointer->HasIOCompleted()) {
				this->m_bSeeking = false;
			}
		}
		if (this->m_bSeekToStart != false) {
			this->m_bSeekToStart = false;
			this->m_bSeeking = true;
			this->m_piFile.m_pPointer->Seek(0x800, (SEEKMODE)0); // vtable[5]
		} else if (this->m_piFile.m_pPointer->EndOfFile() == false) { // vtable[9]
			struct CIOPBuffer &buf = this->m_IOPSpoolBuffers[this->m_spoolBufferID];
			if (buf.m_bufferSize == buf.m_offset) {
				this->m_bSpooling = this->m_piFile.m_pPointer->ReadIOP(buf.m_pIOPBuffer, this->m_IOPSpoolBufferSize); // vtable[8]
			}
		}
	}

	// ---- chunk processing ----
	for (;;) {
		if (this->m_bPlaying == false && this->m_bSpooling == false) {
			return this->m_bPlaying;
		}
		if (this->m_bNeedHeader != false) {
			if (!this->GetSpoolData(this->m_pChunkHeader, 0x40)) {
				this->m_haltReason = (eHaltReason)0;
				return this->m_bPlaying;
			}
			this->m_bNeedHeader = false;
		}
		struct XAVChunk *chunk = this->m_pChunkHeader;
		uint32 chunkID = chunk->chunkID;
		if (chunkID == 0x56766178) {
			// video frame
			struct CBuffer *vb = &this->m_videoBuffers[this->m_videoWriteBufferID];
			if (vb->GetBufferPointer() == nullptr) {
				this->m_haltReason = (eHaltReason)1;
				return this->m_bPlaying;
			}
			vb = &this->m_videoBuffers[this->m_videoWriteBufferID];
			if (vb->GetBufferBytesRemaining() != 0) {
				this->m_haltReason = (eHaltReason)2;
				return this->m_bPlaying;
			}
			vb = &this->m_videoBuffers[this->m_videoWriteBufferID];
			void *dest = vb->GetBufferPointer();
			if (!this->GetSpoolData(dest, this->m_pChunkHeader->chunkSize)) {
				this->m_haltReason = (eHaltReason)3;
				return this->m_bPlaying;
			}
			if (this->m_bAudioPlaying == false) {
				this->m_bAudioPlaying = true;
				this->StartMusic();
			}
			vb = &this->m_videoBuffers[this->m_videoWriteBufferID];
			vb->SetBufferRefreshed(this->m_pChunkHeader->dataSize);
			this->m_videoBufferSizes[this->m_videoWriteBufferID] = this->m_pChunkHeader->dataSize;
			this->m_bNeedHeader = true;
			this->m_currentVideoFrame = this->m_currentVideoFrame + 1;
			continue;
		}
		if (chunkID == 0x41766178) {
			// audio
			if (chunk->streamID != -1 && chunk->streamID != this->m_audioStreamID) {
				// another language's stream: skip it
				if (!this->GetSpoolData(nullptr, chunk->chunkSize)) {
					this->m_haltReason = (eHaltReason)5;
					return this->m_bPlaying;
				}
				this->m_bNeedHeader = true;
				continue;
			}
			struct CIOPFile &audio = this->m_audioFileWrapper;
			uint32 size = audio.m_bytesRemaining;
			if (size == 0) {
				this->m_haltReason = (eHaltReason)4;
				return this->m_bPlaying;
			}
			uint32 chunkLeft = chunk->chunkSize - this->m_audioOffset;
			if (chunkLeft < size) {
				size = chunkLeft;
			}
			void *pSrc = this->GetIOPSpoolDataPointer(size);
			if (pSrc == nullptr) {
				this->m_haltReason = (eHaltReason)5;
				return this->m_bPlaying;
			}
			// inlined IOP -> IOP copy into the audio stream
			if (audio.m_pAddr == nullptr || audio.m_bytesRemaining < size) {
				this->m_haltReason = (eHaltReason)6;
				return this->m_bPlaying;
			}
			// IOP addresses, sent to the IOP in its 32-bit layout
			audio.m_pCopyInfo->pSrc = (uint32_t)(uintptr_t)pSrc;
			audio.m_pCopyInfo->pDest = (uint32_t)(uintptr_t)audio.m_pAddr;
			audio.m_pRPCClient->Send(eRPC_WAIT, (size & 0xffffff) | 0x21000000, audio.m_pCopyInfo, 0x40, nullptr, 0);
			audio.m_pAddr = audio.m_pAddr + size;
			audio.m_bytesRemaining = audio.m_bytesRemaining - size;
			if (audio.m_bytesRemaining == 0) {
				audio.m_pAddr = nullptr;
			}
			this->GetSpoolData(nullptr, size);
			this->m_audioOffset = this->m_audioOffset + size;
			if (this->m_audioOffset != this->m_pChunkHeader->chunkSize) {
				return this->m_bPlaying;
			}
			this->m_audioOffset = 0;
			this->m_bNeedHeader = true;
			continue;
		}
		if (chunkID == 0x44766178) {
			// user data
			if (!this->GetSpoolData(this->m_pData, chunk->chunkSize)) {
				this->m_haltReason = (eHaltReason)7;
				return this->m_bPlaying;
			}
			if (this->m_pData != nullptr && this->m_pUserCallback != nullptr) {
				((void (*)(char *, uint32))this->m_pUserCallback)(this->m_pData, this->m_pChunkHeader->dataSize);
				this->m_pData = this->m_pData + this->m_pChunkHeader->dataSize;
			}
			this->m_bNeedHeader = true;
			continue;
		}
		if (chunkID == 0x43766178) {
			// control
			uint8 control = chunk->controlID;
			if (control == 0x50) {
				if (!this->GetSpoolData(nullptr, chunk->chunkSize)) {
					this->m_haltReason = (eHaltReason)5;
				}
			} else if (control == 0x45) {
				// end marker
				if (this->m_bLooping != false) {
					this->m_bSeekToStart = true;
				} else if (this->m_bHoldLastFrame != false) {
					this->m_bHalted = true;
				} else {
					this->m_bPlaying = false;
					this->StopMusic();
				}
			}
			this->m_bNeedHeader = true;
			continue;
		}
		// unknown chunk: stop
		this->m_bPlaying = false;
		if (this->m_pXAVHeader->hasAudio != 0) {
			this->StopMusic();
		}
		return this->m_bPlaying;
	}
}

// 0x2aa1e8 CMovie::NextMovieFrame
void CMovie::NextMovieFrame(struct CAutoPtr_IMovieDecoder_int_ piDecoder) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 size;
	// struct SMovieInfo mi;
	// char *buf;
	// int i;
	if (this->m_bInitialised == false || this->m_bFileOpen == false || this->m_bPlaying == false) {
		return;
	}
	IMovieDecoder *decoder = piDecoder.m_pPointer;
	struct CBuffer *buffers = this->m_videoBuffers;
	if (buffers[0].GetBufferPointer() == nullptr) {
		// first frame: ask the decoder for the video buffer memory, split it into 3 buffers
		struct SMovieInfo mi;
		mi.videoWidth = this->m_pXAVHeader->width;
		mi.videoHeight = this->m_pXAVHeader->height;
		mi.videoDepth = 0x20;
		mi.numBuffers = 3;
		mi.allocationSize = 0x1e000;
		char *buf = (char *)decoder->GetMovieBufferMemory(&mi); // vtable[2]
		if (buf == nullptr) {
			return;
		}
		for (int i = 0; i < 3; i++) {
			struct CBuffer *b = &buffers[i];
			b->SetBufferPointer(buf);
			buf = buf + 0xa000;
		}
	}
	struct CBuffer *writeBuf = &buffers[this->m_videoWriteBufferID];
	uint32 size = writeBuf->GetBufferBytesRemaining();
	if (size == 0) {
		this->PauseMusic();
		return;
	}
	this->UnPauseMusic();
	writeBuf = &buffers[this->m_videoWriteBufferID];
	void *data = writeBuf->GetBufferPointer();
	this->m_materialHandle.handle_m = decoder->DecodeMovieFrame(data, size).handle_m; // vtable[3]
	if (this->m_bHalted == false) {
		uint32 next = (this->m_videoWriteBufferID + 1) % 3;
		this->m_videoWriteBufferID = next;
		struct CBuffer *nextBuf = &buffers[next];
		nextBuf->SetBufferRefreshed(0);
	}
}

// 0x2aa3e8 CMovie::Reset
void CMovie::Reset() {
	for (int i = 0; i < 4; i++) {
		CIOPBuffer &buf = this->m_IOPSpoolBuffers[i];
		if (buf.m_pIOPBuffer != nullptr) {
			sceSifFreeIopHeap(buf.m_pIOPBuffer);
			buf.m_pIOPBuffer = nullptr;
		}
		buf.m_bufferSize = 0;
		buf.m_offset = 0;
	}
	for (int i = 0; i < 3; i++) {
		this->m_videoBuffers[i].SetBufferPointer(nullptr); // vtable[1]
	}
	this->m_IOPSpoolBufferSize = 0;
	this->m_materialHandle.handle_m = 0xffff0000;
	this->m_nIOPSpoolBuffers = 0;
	this->m_dataBufferID = 0;
	this->m_spoolBufferID = 0;
	this->m_videoWriteBufferID = 0;
	this->m_currentVideoFrame = 0;
	this->m_pUserCallback = nullptr;
	this->m_pData = nullptr;
	this->m_bFileOpen = false;
	this->m_bPlaying = false;
	this->m_bLooping = false;
	this->m_bSpooling = false;
	this->m_bSeeking = false;
	this->m_bSeekToStart = false;
	this->m_audioOffset = 0;
	this->m_bAudioPlaying = false;
	this->m_bAudioPaused = false;
	this->m_bHalted = false;
	uint32 language = (uint32)((CSystemConfig *)_7hamster_g_aSingletons[8])->GetAudioLanguage(); // vtable[25]
	if (this->m_bInitialised == false) return;
	if (language >= 0xe) return;
	switch (language) {
	case 1: this->m_audioStreamID = 1; break;
	case 2: this->m_audioStreamID = 2; break;
	case 3: this->m_audioStreamID = 3; break;
	case 4: this->m_audioStreamID = 4; break;
	default: this->m_audioStreamID = 0; break;
	}
}

// 0x2aa558 CMovie::GetSpoolData
bool CMovie::GetSpoolData(void *pData, uint32 dataSize) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 bytesLeft;
	// uint32 nextBuffer;
	// bool ret;
	// void *pData;
	// uint32 dataSize;
	uint32 id = this->m_dataBufferID;
	uint32 nextBuffer = divuRem(id + 1, this->m_nIOPSpoolBuffers);
	uint32 bytesLeft = this->m_IOPSpoolBuffers[id].m_bufferSize - this->m_IOPSpoolBuffers[id].m_offset;
	if (bytesLeft == 0 && this->m_IOPSpoolBuffers[nextBuffer].m_bufferSize != this->m_IOPSpoolBuffers[nextBuffer].m_offset) {
		this->m_dataBufferID = nextBuffer;
		bytesLeft = this->m_IOPSpoolBuffers[nextBuffer].m_bufferSize - this->m_IOPSpoolBuffers[nextBuffer].m_offset;
		nextBuffer = divuRem(nextBuffer + 1, this->m_nIOPSpoolBuffers);
	}
	if (dataSize <= bytesLeft) {
		struct CIOPBuffer &buf = this->m_IOPSpoolBuffers[this->m_dataBufferID];
		if (pData == nullptr) {
			return iopSkip(buf, dataSize);
		}
		return iopRead(buf, pData, dataSize);
	}
	// the data straddles two spool buffers
	uint32 rest = dataSize - bytesLeft;
	if (this->m_IOPSpoolBuffers[nextBuffer].m_bufferSize - this->m_IOPSpoolBuffers[nextBuffer].m_offset < rest) {
		return false;
	}
	struct CIOPBuffer &first = this->m_IOPSpoolBuffers[this->m_dataBufferID];
	bool ret;
	if (pData == nullptr) {
		ret = iopSkip(first, bytesLeft);
	} else {
		ret = iopRead(first, pData, bytesLeft);
	}
	if (!ret) {
		return false;
	}
	this->m_dataBufferID = nextBuffer;
	struct CIOPBuffer &second = this->m_IOPSpoolBuffers[nextBuffer];
	if (pData == nullptr) {
		return iopSkip(second, rest);
	}
	return iopRead(second, (char *)pData + bytesLeft, rest);
}

// 0x2af6a8 CMovie::~CMovie
CMovie::~CMovie() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
  void_hamster__SHamsterDelete d;
  
                    /* end of inlined section */

  free_dbg(this->m_pChunkHeader);
  free_dbg(this->m_pXAVHeader);
  d = void_hamster__SHamsterDelete();
  (&d)->operator()((this->m_piFile).m_pPointer);
  (this->m_piMusic).m_pPointer = nullptr;
  // the inlined ~CIOPFile of m_audioFileWrapper (free_dbg(m_pCopyInfo)) runs as the member destructor

  return;
}

// 0x2af748 CMovie::Initialise
bool CMovie::Initialise() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_bInitialised == false) && (bVar1 = false, this->m_pXAVHeader != nullptr)) {
    if (this->m_pChunkHeader == nullptr) {
      bVar1 = false;
    }
    else {
      this->m_bInitialised = true;
      this->Reset();
      bVar1 = true;
    }
  }
  return bVar1;
}

// 0x2af7a0 CMovie::Release
bool CMovie::Release() {
  this->Close();
  this->m_bInitialised = false;
  return true;
}

// 0x2af7d0 CMovie::SetLanguage
bool CMovie::SetLanguage(ELanguage language) {
	if (this->m_bInitialised == false || (uint32)language >= 0xe) {
		return false;
	}
	// jump table at 0x44a5a0 (read from the ELF): languages 0..4 -> stream 0..4, 5..13 -> stream 0.
	switch (language) {
	case eLanguage_French: this->m_audioStreamID = 1; break;
	case eLanguage_German: this->m_audioStreamID = 2; break;
	case eLanguage_Spanish: this->m_audioStreamID = 3; break;
	case eLanguage_Italian: this->m_audioStreamID = 4; break;
	default: this->m_audioStreamID = 0; break;
	}
	return true;
}

// 0x2af840 CMovie::Close
bool CMovie::Close() {
  bool bVar1;
  long lVar2;
  IFilePS2 *pIVar3;
  
  bVar1 = false;
  if (this->m_bInitialised != false) {
    this->StopMusic();
    if (this->m_bFileOpen != false) {
      pIVar3 = (this->m_piFile).m_pPointer;
      do {
        lVar2 = (pIVar3)->HasIOCompleted()
        ;
        pIVar3 = (this->m_piFile).m_pPointer;
      } while (lVar2 == 0);
      (pIVar3)->Close();
    }
    this->Reset();
    bVar1 = true;
  }
  return bVar1;
}

// 0x2af8c8 CMovie::Play
bool CMovie::Play(bool bLooping, bool bHoldLastFrame) {
  if (this->m_bInitialised == false) {
    return false;
  }
  if (this->m_bFileOpen == false) {
    return false;
  }
  this->m_bHoldLastFrame = bHoldLastFrame;
  this->m_bPlaying = true;
  this->m_bLooping = bLooping;
  this->m_bSeekToStart = false;
  return true;
}

// 0x2af908 CMovie::GetMovieDetails
bool CMovie::GetMovieDetails(struct SMovieDetails *pInfo) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int nContainerID;
	if (this->m_bInitialised == false || this->m_bFileOpen == false || this->m_bPlaying == false ||
	    (uint16_t)(this->m_materialHandle.handle_m >> 16) == 0xffff) {
		return false;
	}
	pInfo->currentFrame = this->m_currentVideoFrame;
	pInfo->videoWidth = (float)this->m_pXAVHeader->width; // unsigned -> float
	pInfo->videoHeight = (float)this->m_pXAVHeader->height;
	pInfo->textureHeight = 1024.0f;
	pInfo->vFactor = 1.0f;
	pInfo->textureWidth = 1024.0f;
	pInfo->uFactor = 1.0f;
	pInfo->materialHandle.handle_m = this->m_materialHandle.handle_m;
	return true;
}

// 0x2afa08 CMovie::GetIOPSpoolDataPointer
void *CMovie::GetIOPSpoolDataPointer(uint32 dataSize) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 bytesLeft;
	// void *pData;
	uint32 id = this->m_dataBufferID;
	uint32 nextBuffer = divuRem(id + 1, this->m_nIOPSpoolBuffers);
	uint32 bytesLeft = this->m_IOPSpoolBuffers[id].m_bufferSize - this->m_IOPSpoolBuffers[id].m_offset;
	if (bytesLeft == 0 && this->m_IOPSpoolBuffers[nextBuffer].m_bufferSize != this->m_IOPSpoolBuffers[nextBuffer].m_offset) {
		// current spool buffer used up: move on to the next one
		this->m_dataBufferID = nextBuffer;
		bytesLeft = this->m_IOPSpoolBuffers[nextBuffer].m_bufferSize - this->m_IOPSpoolBuffers[nextBuffer].m_offset;
	}
	if (bytesLeft < dataSize) {
		return nullptr;
	}
	struct CIOPBuffer &buf = this->m_IOPSpoolBuffers[this->m_dataBufferID];
	return (char *)buf.m_pIOPBuffer + buf.m_offset;
}

// 0x2afaa0 CMovie::StartMusic
void CMovie::StartMusic() {
  if ((this->m_pXAVHeader != nullptr) && (this->m_pXAVHeader->hasAudio != 0)) {
    ((CMusic *)((this->m_piMusic).m_pPointer))->Play();
  }
  return;
}

// 0x2afad8 CMovie::StopMusic
void CMovie::StopMusic() {
  if ((this->m_pXAVHeader != nullptr) && (this->m_pXAVHeader->hasAudio != 0)) {
    (this->m_audioFileWrapper).m_bytesRemaining = 0;
    ((CMusic *)((this->m_piMusic).m_pPointer))->Stop();
    this->m_pXAVHeader->hasAudio = 0;
  }
  return;
}

// 0x2afb28 CMovie::PauseMusic
void CMovie::PauseMusic() {
  if (((this->m_pXAVHeader != nullptr) && (this->m_pXAVHeader->hasAudio != 0)) && (this->m_bAudioPaused == false)) {
    ((CMusic *)((this->m_piMusic).m_pPointer))->Pause();
    this->m_bAudioPaused = true;
  }
  return;
}

// 0x2afb80 CMovie::UnPauseMusic
void CMovie::UnPauseMusic() {
  if (((this->m_pXAVHeader != nullptr) && (this->m_pXAVHeader->hasAudio != 0)) && (this->m_bAudioPaused != false)) {
    ((CMusic *)((this->m_piMusic).m_pPointer))->UnPause();
    this->m_bAudioPaused = false;
  }
  return;
}

