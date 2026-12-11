// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/FileSystem/PS2/CFileSystemPS2.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/FileSystem/PS2/CFileSystemPS2.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c7b48 CFileSystemPS2::GetSectorSize
uint32 CFileSystemPS2::GetSectorSize() {
  return 0x800;
}

// 0x3c7b50 CFileSystemPS2::IsBusy
bool CFileSystemPS2::IsBusy() {
  return this->m_bBusy;
}

