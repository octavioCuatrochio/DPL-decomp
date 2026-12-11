// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Animation/CAnimIndexManager.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Animation/CAnimIndexManager.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c6560 CAnimIndexManager::~CAnimIndexManager
CAnimIndexManager::~CAnimIndexManager() {


  return;
}

// 0x3c65a0 CAnimIndexManager::AreYouDoneYet
bool CAnimIndexManager::AreYouDoneYet() {
  return true;
}

// 0x3c65a8 CAnimIndexManager::GetChunkID
uint32 CAnimIndexManager::GetChunkID() {
  return 0x58444941;
}

