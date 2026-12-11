// STATUS: PORTED untested: 0x39bc00 GetChunkID (PS2 crashed every trial; hand-reviewed)
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Interfaces/IChunkDataReceiver.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Interfaces/IChunkDataReceiver.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39bc00 IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID
uint32 IChunkDataReceiverTemplate_IChunkDataModule___104_9629::GetChunkID() {
  return this->_vb9619->m_nChunkID;
}

// 0x39bc10 IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule
struct CAutoPtr_IChunkDataModule_int_ IChunkDataReceiverTemplate_IChunkDataModule___104_9629::CreateModule() {
	// PS2 asm: the IChunkDataModule sub-object (this+4 on PS2), or NULL when this is NULL. Base-class pointer on PC.
	IChunkDataModule *pIVar1 = static_cast<IChunkDataModule *>(this);
	if (this == nullptr) {
		pIVar1 = nullptr;
	}
	struct CAutoPtr_IChunkDataModule_int_ result;
	result.m_pPointer = pIVar1;
	return result;
}

// 0x39bc20 IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule
void IChunkDataReceiverTemplate_IChunkDataModule___104_9629::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x39ffb8 IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet
bool IChunkDataReceiverTemplate_IChunkDataModule___158_9590::AreYouDoneYet() {
  return true;
}

// 0x3bcb38 IChunkDataReceiverTemplate<IChunkDataModule>::~IChunkDataReceiverTemplate
IChunkDataReceiverTemplate_IChunkDataModule___158_9590::~IChunkDataReceiverTemplate_IChunkDataModule___158_9590() {


  return;
}

