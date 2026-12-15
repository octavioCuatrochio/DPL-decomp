// STATUS: PORTED intended: PC sizes (phMatrixCacheSizeOf returns sizeof(PHmatrixCache), PS2 0x34c4)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/interface/matrixcache.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/interface/matrixcache.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x350dc8 phMatrixCacheSizeOf
unsigned int phMatrixCacheSizeOf() {
  // PS2 0x34c4; PC: the PC record size (its 197 instance pointers are 8 bytes; physics PC sizes, user decision)
  return (unsigned int)sizeof(PHmatrixCache);
}

