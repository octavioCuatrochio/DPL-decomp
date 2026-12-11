// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/CMemoryUnitPS2.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/CMemoryUnitPS2.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c6ef8 CMemoryUnitPS2::IsBusy
bool CMemoryUnitPS2::IsBusy() {
  return this->m_phase != MU_PHASE_IDLE;
}

// 0x3c6f08 CMemoryUnitPS2::IsPresent
bool CMemoryUnitPS2::IsPresent() {
  return this->m_bInserted;
}

// 0x3c6f10 CMemoryUnitPS2::IsFormatted
bool CMemoryUnitPS2::IsFormatted() {
  return this->m_bFormatted != 0;
}

// 0x3c6f20 CMemoryUnitPS2::HasChanged
bool CMemoryUnitPS2::HasChanged() {
  return this->m_bChanged;
}

// 0x3c6f28 CMemoryUnitPS2::ClearChanged
void CMemoryUnitPS2::ClearChanged() {
  this->m_bChanged = false;
  return;
}

// 0x3c6f30 CMemoryUnitPS2::GetResult
bool CMemoryUnitPS2::GetResult() {
  return this->m_bCmdSuccess;
}

// 0x3c6f38 CMemoryUnitPS2::GetUsage
float CMemoryUnitPS2::GetUsage() {
  uint32 bytesFree;
  
  bytesFree = this->BytesFree();
  return (float)(0x7cf800 - bytesFree) * 1.2210084e-07f;
}

// 0x3c6fa8 CMemoryUnitPS2::GetBlockSize
uint32 CMemoryUnitPS2::GetBlockSize() {
  return 0x400;
}

// 0x3c6fb0 CMemoryUnitPS2::GetBlocksFree
uint32 CMemoryUnitPS2::GetBlocksFree() {
  uint32 bytesFree;
  
  bytesFree = this->BytesFree();
  return bytesFree >> 10;
}

// 0x3c6fd0 CMemoryUnitPS2::GetLastError
MU_ERROR CMemoryUnitPS2::GetLastError() {
  return this->m_lastError;
}

// 0x3c6fd8 CMemoryUnitPS2::FindNextFileClose
void CMemoryUnitPS2::FindNextFileClose(RI_HMUFILE &handle) {
  handle = -1;
  return;
}

// 0x3c6fe8 CMemoryUnitPS2::FindNextDirectoryClose
void CMemoryUnitPS2::FindNextDirectoryClose(RI_HMUFILE &handle) {
  handle = -1;
  return;
}

