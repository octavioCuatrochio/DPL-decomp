// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_D4/Hamster/AudioVideo/Common/PS2/CIOPFile.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/AudioVideo/Common/PS2/CIOPFile.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c6ab8 CIOPFile::Read
bool CIOPFile::Read(void *addr, uint32 length) {
  return false;
}

// 0x3c6ac0 CIOPFile::Seek
int32 CIOPFile::Seek(int32 offset, SEEKMODE mode) {
  return 0;
}

// 0x3c6ac8 CIOPFile::GetSize
int32 CIOPFile::GetSize() {
  return 0;
}

// 0x3c6ad0 CIOPFile::EndOfFile
bool CIOPFile::EndOfFile() {
  return false;
}

// 0x3c6ad8 CIOPFile::SetHighPriority
void CIOPFile::SetHighPriority() {
	// empty in original
}

