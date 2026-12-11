// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Random.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Random.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x1b2b00 CLifeNode_Random::OnInitialise
void CLifeNode_Random::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ pStream, struct CAutoPtr_CLifeEventData_int_ pOwner) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
  uint32 uVar1;
  int flags = 0;
  
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetInteger((char *)"Dead Outputs", this->m_deadOutputs);
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
  this->m_bLatchedOn = false;
  this->m_bLatch = (bool)((byte)(flags >> 5) & 1);
  uVar1 = ((WireCollection *)(&this->m_wireCollection))->WireCollection::GetNumberOfWires();
  this->m_numOutputs = uVar1;
  return;
}

// 0x1b2b98 CLifeNode_Random::OnEnable
void CLifeNode_Random::OnEnable() {
  char cVar1;
  int randomNumber;
  uint wireNumber;
  
  if (this->m_bLatchedOn == false) {
    randomNumber = this->GetRandomNumber();
    this->m_wireIndex = randomNumber % (int)(this->m_numOutputs + this->m_deadOutputs);
    cVar1 = this->m_bLatch;
  }
  else {
    cVar1 = this->m_bLatch;
  }
  if (cVar1 == '\0') {
    wireNumber = this->m_wireIndex;
  }
  else if (this->m_bLatchedOn == false) {
    this->m_bLatchedOn = true;
    wireNumber = this->m_wireIndex;
  }
  else {
    wireNumber = this->m_wireIndex;
  }
  if (wireNumber < this->m_numOutputs) {
    ((WireCollection *)(&this->m_wireCollection))->NotifyWireSuccess(wireNumber);
  }
  return;
}

// 0x1b2c20 CLifeNode_Random::OnDisable
void CLifeNode_Random::OnDisable() {
  return;
}

// 0x1b2c28 CLifeNode_Random::GetRandomNumber
int CLifeNode_Random::GetRandomNumber() {
	HamsterRandomClass *hamsterRandom = (HamsterRandomClass *)_7hamster_g_aSingletons[0xae];
	return (int)(fuz_inline::hamster_uint32(*hamsterRandom) >> 4);
}

// 0x3a5880 CLifeNode_Random::~CLifeNode_Random
CLifeNode_Random::~CLifeNode_Random() {


  return;
}

