// STATUS: PORTED (retest 2026-12-11: RESULT OK)
// bucket: platform   PS2 file: Projects/Hamster/02.28_D4/Hamster/AudioVideo/Common/PS2/Common.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/AudioVideo/Common/PS2/Common.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c6a50 CBuffer::SetBufferPointer
void CBuffer::SetBufferPointer(void *pBuffer) {
  this->m_pBuffer = (char *)(pBuffer);
  this->m_offset = 0;
  this->m_bufferSize = 0;
  return;
}

// 0x3c6a60 CBuffer::SetBufferRefreshed
void CBuffer::SetBufferRefreshed(uint32 bufferSize) {
  this->m_bufferSize = bufferSize;
  this->m_offset = 0;
  return;
}

// 0x3c6a70 CBuffer::GetBufferBytesRemaining
uint32 CBuffer::GetBufferBytesRemaining() {
  return this->m_bufferSize - this->m_offset;
}

// 0x3c6a80 CBuffer::GetBufferPointer
void *CBuffer::GetBufferPointer() {
  return this->m_pBuffer;
}

// 0x3c6a88 CBuffer::GetBufferBytes
void *CBuffer::GetBufferBytes(uint32 dataSize) {
  uint32 offset;
  uint uVar2;
  
  offset = this->m_offset;
  uVar2 = offset + dataSize;
  if (this->m_bufferSize < uVar2) {
    return 0;
  }
  this->m_offset = uVar2;
  return this->m_pBuffer + offset;
}

