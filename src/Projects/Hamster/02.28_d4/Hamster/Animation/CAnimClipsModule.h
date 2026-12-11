// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/CAnimClipsModule.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/CAnimClipsModule.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c6548 CAnimClipsModule::AreYouDoneYet
bool CAnimClipsModule::AreYouDoneYet() {
  return true;
}

// 0x3c6550 CAnimClipsModule::GetChunkID
uint32 CAnimClipsModule::GetChunkID() {
  return 0x504c4341;
}

