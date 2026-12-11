// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/CMemoryCardIconPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/CMemoryCardIconPS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1dbe50 CMemoryCardIconPS2::GetProfileIcon
void *CMemoryCardIconPS2::GetProfileIcon(uint32 &size) {
  size = 0x1806c;
  return m_profileIcon;
}

// 0x1dbe68 CMemoryCardIconPS2::ReleaseProfileIcon
void CMemoryCardIconPS2::ReleaseProfileIcon(void *pIcon) {
	// empty in original (the icon is static data)
}

