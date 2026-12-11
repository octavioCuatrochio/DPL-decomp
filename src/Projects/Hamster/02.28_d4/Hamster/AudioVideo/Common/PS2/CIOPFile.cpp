// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/CIOPFile.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Common/PS2/CIOPFile.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2af320 CIOPFile::~CIOPFile
CIOPFile::~CIOPFile() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  free_dbg(this->m_pCopyInfo);

  return;
}

// 0x2af380 CIOPFile::Open
bool CIOPFile::Open(char *szName, OPENMODE mode) {
  this->m_bytesRemaining = 0;
  this->m_pAddr = nullptr;
  return true;
}

// 0x2af390 CIOPFile::Close
bool CIOPFile::Close() {
  this->m_bytesRemaining = 0;
  this->m_pAddr = nullptr;
  return true;
}

// 0x2af3a0 CIOPFile::HasIOCompleted
bool CIOPFile::HasIOCompleted() {
  return this->m_bytesRemaining == 0;
}

// 0x2af3b0 CIOPFile::ReadIOP
bool CIOPFile::ReadIOP(void *addr, uint32 length) {
  this->m_bytesRemaining = length;
  this->m_pAddr = (char *)(addr);
  return true;
}

