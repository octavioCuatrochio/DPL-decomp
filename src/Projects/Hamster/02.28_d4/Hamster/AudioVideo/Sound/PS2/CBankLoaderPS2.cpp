// STATUS: PORTED (retest 2026-12-11: RESULT OK) untested: 0x2ab288 (PS2 crashes on random input; reviewed vs asm)
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/CBankLoaderPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/CBankLoaderPS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_data.h"
#include "ps2_sdk.h"

// 0x2ab288 CBankLoader::Initialise
bool CBankLoader::Initialise(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	this->m_pRPCClient = ((CRPCManager *)&g_cRPCManager)->GetClient(0x27f81035);
	this->m_piSound.m_pPointer = (decltype(this->m_piSound.m_pPointer))_7hamster_g_aSingletons[0x1c];
	this->m_pFileHeader = (struct SNDFileHeader *)memalign_dbg(0x40, 0x800, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/CBankLoaderPS2.cpp", 0x2d);
	if (this->m_pFileHeader != nullptr) {
		IFilePS2 *file = (IFilePS2 *)hamster__CreateObject(EFactoryType_File);
		hamster__GetFactoryName(EFactoryType_File);
		this->m_piFile.m_pPointer = file;
		if (file->Open(szFilename, (OPENMODE)0)) {
			bool readOk = this->m_piFile.m_pPointer->Read(this->m_pFileHeader, 0x800);
			if (readOk) {
				while (!this->m_piFile.m_pPointer->HasIOCompleted()) {
				}
				if (this->m_pFileHeader->headerID == 0x31334b42) {
					// 0x160 bank slots
					struct BankStatus *banks = (struct BankStatus *)operator_new___(sizeof(struct BankStatus) * 0x160,
					    (char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/CBankLoaderPS2.cpp", 0x3a);
					for (int i = 0; i < 0x160; i++) {
						banks[i].eState = (EState__387_10836)0; // eState_Idle
						banks[i].bLoaded = false;
						banks[i].refCnt = 0;
						banks[i].pIOPHeader = nullptr;
						banks[i].ramAddress = 0;
					}
					this->m_pBankStatus = banks;
					if (this->m_pBankStatus != nullptr) {
						this->m_bInitialised = true;
						return true;
					}
				}
			}
			this->m_piFile.m_pPointer->Close();
		}
	}
	this->Release();
	return false;
}

// 0x2ab428 CBankLoader::Release
void CBankLoader::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// struct void_hamster__SHamsterDelete d;
	if (this->m_pFileHeader != nullptr && this->m_pBankStatus != nullptr) {
		for (int bank = 0; bank < 0x160; bank++) {
			if (this->m_pBankStatus[bank].bLoaded != false) {
				((CSound *)this->m_piSound.m_pPointer)->ClearBank(bank);
				this->m_pBankStatus[bank].refCnt = 0;
				this->m_pBankStatus[bank].bLoaded = false;
			}
		}
	}
	if (this->m_pFileHeader == nullptr || this->m_pBankStatus != nullptr) {
		if (this->m_pBankStatus != nullptr) {
			__builtin_vec_delete(this->m_pBankStatus);
			this->m_pBankStatus = nullptr;
		}
	}
	if (this->m_pFileHeader != nullptr) {
		free_dbg(this->m_pFileHeader);
		this->m_pFileHeader = nullptr;
	}
	if (this->m_piFile.m_pPointer != nullptr) {
		this->m_piFile.m_pPointer->Close();
		void_hamster__SHamsterDelete d = void_hamster__SHamsterDelete();
		d(this->m_piFile.m_pPointer);
		this->m_piFile.m_pPointer = nullptr;
	}
	this->m_bInitialised = false;
	this->m_piSound.m_pPointer = nullptr;
}

// 0x2ab530 CBankLoader::LoadBank
bool CBankLoader::LoadBank(int bankID) {
	// locals in the PS2 build (incl. inlined callees):
	// int length;
	// struct CBankLoader *pToCopy;
	// struct CBankLoader *from;
	// struct CBankLoader *p;
	// struct ITaskParam *from;
  SNDFileHeader *pSVar1;
  BankStatus *pBVar2;
  BankStatus *pBVar3;
  int iVar4;
  
  if (this->m_bInitialised != false) {
    if (bankID < 0) {
      return false;
    }
    pSVar1 = this->m_pFileHeader;
    if (bankID < pSVar1->nBanks) {
      pBVar2 = this->m_pBankStatus;
      pBVar3 = pBVar2 + bankID;
      if ((pBVar3->bLoaded != false) || (pBVar3->eState != eState_Idle)) {
        pBVar2[bankID].refCnt = pBVar2[bankID].refCnt + 1;
        return true;
      }
      iVar4 = pSVar1->bankOffsets[bankID + 1] - pSVar1->bankOffsets[bankID];
      if (0 < iVar4) {
        pBVar3->ramAddress = 0;
        this->m_pBankStatus[bankID].offset = this->m_pFileHeader->bankOffsets[bankID];
        this->m_pBankStatus[bankID].length = iVar4;
        this->m_pBankStatus[bankID].eState = eState_Allocating;
        ((CTaskManager *)(_7hamster_g_aSingletons[9]))->AddTask(CAutoPtr_ITaskParam_int_{static_cast<ITaskParam *>(this)}, bankID);   // vtable 0x18: AddTask(ITaskParam, uParam) ($5 this, $6 bankID)
        return true;
      }
    }
  }
  return false;
}

// 0x2ab638 CBankLoader::AreYouDoneYet
bool CBankLoader::AreYouDoneYet(int bankID) {
	// EState: 0 Idle, 1 Allocating, 2 Seeking, 3 Reading, 4 Upload, 5 Uploading, 6 SPUTransfer,
	// 7 CheckSPUTransfer, 8 AllocatingFromMemory, 9 DMAing, 10 SetSPUAddress, 11 UploadToAddress
	CRPCClient *client;
	uint32 state = (uint32)this->m_pBankStatus[bankID].eState;
	if (state >= 0xc) goto cleanup;
	switch (state) {
	case 0:
		return true;
	case 1:
		this->m_pBankStatus[bankID].pIOPHeader = sceSifAllocIopHeap(this->m_pBankStatus[bankID].length);
		if (this->m_pBankStatus[bankID].pIOPHeader == nullptr) goto finish;
		if (this->m_piFile.m_pPointer->Seek(this->m_pBankStatus[bankID].offset, (SEEKMODE)0) == -1) goto cleanup; // vtable[5]
		this->m_pBankStatus[bankID].eState = (EState__387_10836)2;
		// fall through
	case 2:
		if (!this->m_piFile.m_pPointer->HasIOCompleted()) return false; // vtable[7]
		if (!this->m_piFile.m_pPointer->ReadIOP(this->m_pBankStatus[bankID].pIOPHeader, (uint32)this->m_pBankStatus[bankID].length)) goto cleanup; // vtable[8]
		this->m_pBankStatus[bankID].eState = (EState__387_10836)3;
		// fall through
	case 3:
		if (!this->m_piFile.m_pPointer->HasIOCompleted()) return false;
		this->m_pBankStatus[bankID].eState = (EState__387_10836)4;
		// fall through
	case 4: {
		client = this->m_pRPCClient;
		void *pIOPHeader = this->m_pBankStatus[bankID].pIOPHeader;
		client->WaitForCompletion();
		dpl_store32(client->m_pSBuff, pIOPHeader); // IOP address word
		if (client->SendIt(eRPC_NOWAIT, (uint32)bankID, client->m_pSBuff, 0x10, client->m_pSBuff, 0x50) == 0) goto cleanup;
		this->m_pBankStatus[bankID].eState = (EState__387_10836)5;
	}
		// fall through
	case 5:
		client = this->m_pRPCClient;
		if (client->m_bBlocked != false) return false;
		if (client->m_lastRes < 1) goto cleanup;
		((CSound *)this->m_piSound.m_pPointer)->LoadBank(bankID, (SNDSampleInfo *)client->m_pSBuff);
		this->m_pBankStatus[bankID].eState = (EState__387_10836)6;
		// fall through
	case 6:
		client = this->m_pRPCClient;
		client->WaitForCompletion();
		if (client->SendIt(eRPC_NOWAIT, 0x1000000, nullptr, 0, nullptr, 0) == 0) return false;
		this->m_pBankStatus[bankID].eState = (EState__387_10836)7;
		// fall through
	case 7:
		client = this->m_pRPCClient;
		if (client->m_bBlocked != false) return false;
		if (client->m_lastRes != 1) {
			this->m_pBankStatus[bankID].eState = (EState__387_10836)6;
			return false;
		}
		this->m_pBankStatus[bankID].bLoaded = true;
		goto cleanup;
	case 8: {
		this->m_pBankStatus[bankID].pIOPHeader = sceSifAllocIopHeap(this->m_pBankStatus[bankID].length);
		if (this->m_pBankStatus[bankID].pIOPHeader == nullptr) goto finish;
		struct sceSifDmaData sd;
		sd.data = (unsigned int)this->m_pBankStatus[bankID].offset; // EE address of the bank in memory
		sd.addr = dpl_word32(this->m_pBankStatus[bankID].pIOPHeader);
		sd.size = (unsigned int)this->m_pBankStatus[bankID].length;
		sd.mode = 0;
		do {
			this->m_pBankStatus[bankID].uDMA = sceSifSetDma(&sd, 1);
		} while (this->m_pBankStatus[bankID].uDMA == 0);
		this->m_pBankStatus[bankID].eState = (EState__387_10836)9;
		return false;
	}
	case 9:
		if (-1 < sceSifDmaStat(this->m_pBankStatus[bankID].uDMA)) return false;
		this->m_pBankStatus[bankID].eState = (EState__387_10836)10;
		// fall through
	case 10: {
		client = this->m_pRPCClient;
		uint32 command = this->m_pBankStatus[bankID].ramAddress & 0xffffff | 0x5000000;
		client->WaitForCompletion();
		if (client->SendIt(eRPC_NOWAIT, command, nullptr, 0, nullptr, 0) == 0) goto cleanup;
		this->m_pBankStatus[bankID].eState = (EState__387_10836)11;
	}
		// fall through
	case 11: {
		client = this->m_pRPCClient;
		uint32 command = (uint32)bankID | 0x6000000;
		void *pIOPHeader = this->m_pBankStatus[bankID].pIOPHeader;
		client->WaitForCompletion();
		dpl_store32(client->m_pSBuff, pIOPHeader);
		if (client->SendIt(eRPC_NOWAIT, command, client->m_pSBuff, 0x10, client->m_pSBuff, 0x50) == 0) goto cleanup;
		this->m_pBankStatus[bankID].eState = (EState__387_10836)5;
		return false;
	}
	}
cleanup:
	if (this->m_pBankStatus[bankID].pIOPHeader != nullptr) {
		sceSifFreeIopHeap(this->m_pBankStatus[bankID].pIOPHeader);
		this->m_pBankStatus[bankID].pIOPHeader = nullptr;
	}
finish:
	if (this->m_pBankStatus[bankID].bLoaded != false) {
		this->m_pBankStatus[bankID].refCnt = this->m_pBankStatus[bankID].refCnt + 1;
	}
	this->m_pBankStatus[bankID].eState = (EState__387_10836)0;
	return true;
}

// 0x2b0068 CBankLoader::CBankLoader
CBankLoader::CBankLoader() {
                    /* end of inlined section */
  this->m_bInitialised = false;

  (this->m_piSound).m_pPointer = nullptr;
  this->m_pFileHeader = nullptr;
  this->m_pBankStatus = nullptr;
  (this->m_piFile).m_pPointer = nullptr;
}

// 0x2b0090 CBankLoader::~CBankLoader
CBankLoader::~CBankLoader() {
	// empty in original
}

// 0x2b00c0 CBankLoader::UnloadBank
void CBankLoader::UnloadBank(int bankID) {
  BankStatus *pBVar1;
  CRPCClient *this_00;
  int iVar2;
  
  if ((((this->m_bInitialised != false) && (-1 < bankID)) && (bankID < this->m_pFileHeader->nBanks)) && ((pBVar1 = this->m_pBankStatus, pBVar1[bankID].bLoaded != false && (iVar2 = pBVar1[bankID].refCnt + -1, pBVar1[bankID].refCnt = iVar2, iVar2 == 0)))) {
    ((CSound *)((this->m_piSound).m_pPointer))->ClearBank(bankID);
    this->m_pBankStatus[bankID].bLoaded = false;
    this->m_pBankStatus[bankID].ramAddress = 0;
    this_00 = this->m_pRPCClient;
    this_00->WaitForCompletion();
    this_00->SendIt(eRPC_NOWAIT, bankID | 0x2000000, 0, 0, 0, 0);
  }
  return;
}

// 0x2b0198 CBankLoader::AllocateSoundMemory
uint CBankLoader::AllocateSoundMemory(uint size) {
  CRPCClient *this_00;
  uint uVar1;
  
  uVar1 = 0;
  if ((this->m_bInitialised != false) && (size != 0)) {
    this_00 = this->m_pRPCClient;
    this_00->WaitForCompletion();
    uVar1 = this_00->SendIt(eRPC_WAIT, size & 0xffffff | 0x3000000, 0, 0, 0, 0);
  }
  return uVar1;
}

// 0x2b0218 CBankLoader::ReleaseSoundMemory
void CBankLoader::ReleaseSoundMemory(uint ramAddress) {
  CRPCClient *this_00;
  
  if ((this->m_bInitialised != false) && (ramAddress != 0)) {
    this_00 = this->m_pRPCClient;
    this_00->WaitForCompletion();
    this_00->SendIt(eRPC_NOWAIT, ramAddress & 0xffffff | 0x4000000, 0, 0, 0, 0);
  }
  return;
}

// 0x2b0290 CBankLoader::LoadBankFromMemory
bool CBankLoader::LoadBankFromMemory(uint ramAddress, int bankID, void *pData, uint dataSize) {
	if (this->m_bInitialised == false || ramAddress == 0 || bankID < 0 || 0x15f < bankID) {
		return false;
	}
	this->m_pBankStatus[bankID].ramAddress = ramAddress;
	this->m_pBankStatus[bankID].offset = (int)(intptr_t)pData; // the PS2 keeps the source pointer in the offset field
	this->m_pBankStatus[bankID].length = dataSize;
	this->m_pBankStatus[bankID].eState = eState_AllocatingFromMemory;
	this->m_pBankStatus[bankID].refCnt = 0;
	return true;
}

// 0x2b0308 CBankLoader::UnloadBankFromMemory
void CBankLoader::UnloadBankFromMemory(int bankID) {
  CRPCClient *this_00;
  
  if (((this->m_bInitialised != false) && (-1 < bankID)) && (bankID < 0x160)) {
    ((CSound *)((this->m_piSound).m_pPointer))->ClearBank(bankID);
    this_00 = this->m_pRPCClient;
    this_00->WaitForCompletion();
    this_00->SendIt(eRPC_NOWAIT, bankID | 0x2000000, 0, 0, 0, 0);
    this->m_pBankStatus[bankID].bLoaded = false;
    this->m_pBankStatus[bankID].ramAddress = 0;
    this->m_pBankStatus[bankID].refCnt = 0;
  }
  return;
}

// 0x2b03c0 CBankLoader::IsBankLoadedFromMemoryYet
bool CBankLoader::IsBankLoadedFromMemoryYet(int bankID) {
  bool bVar1;
  
  bVar1 = true;
  if (this->m_bInitialised != false) {
    if ((bankID < 0) || (0x15f < bankID)) {
      bVar1 = true;
    }
    else {
      bVar1 = (this)->AreYouDoneYet(bankID);
    }
  }
  return bVar1;
}

