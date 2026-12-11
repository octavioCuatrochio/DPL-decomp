// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/AudioVideo/Music/MusicSystem.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/AudioVideo/Music/MusicSystem.h
#include "dpl.h"
#include "ps2_libc.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39eb70 SPlayList::GeneratePlayOrder
void SPlayList::GeneratePlayOrder(bool bShuffle) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bSelected[48];
	// uint i;
	// bool bFound;
	// uint count;
	// uint8 index;
	// uint8 j;
	// uint8 i;
  byte bVar1;
  bool bFound;
  int rand2;
  unsigned char *puVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  bool bSelected [48];
  
  if (bShuffle) {
    uVar6 = 0;
    memset(bSelected,0,0x30);
    if (this->nEntries != '\0') {
      do {
        bFound = false;
        uVar8 = uVar6 + 1;
        for (uVar7 = 0; uVar7 < 100; uVar7 = uVar7 + 1) {
          rand2 = ps2_rand();
          uVar5 = rand2 % (int)(uint)this->nEntries;
          if (bSelected[uVar5 & 0xff] == false) {
            bSelected[uVar5 & 0xff] = true;
            this->playOrder[uVar6] = (unsigned char)uVar5;
            bFound = true;
            break;
          }
        }
        if (bFound) {
          bVar1 = this->nEntries;
        }
        else {
          if (this->nEntries != 0) {
            uVar7 = 1;
            if (bSelected[0] == false) {
              bSelected[0] = true;
              this->playOrder[uVar6] = '\0';
            }
            else {
              while( true ) {
                uVar5 = uVar7 & 0xff;
                if (this->nEntries <= uVar5) break;
                if (bSelected[uVar5] == false) {
                  bSelected[uVar5] = true;
                  this->playOrder[uVar6] = (unsigned char)uVar7;
                  break;
                }
                uVar7 = uVar5 + 1;
              }
            }
          }
          bVar1 = this->nEntries;
        }
        uVar6 = uVar8;
      } while (uVar8 < bVar1);
    }
  }
  else {
    uVar6 = 0;
    if (this->nEntries != '\0') {
      puVar4 = this->playOrder;
      do {
        *puVar4 = (unsigned char)uVar6;
        uVar6 = uVar6 + 1 & 0xff;
        puVar4 = this->playOrder + uVar6;
      } while (uVar6 < this->nEntries);
    }
  }
  return;
}

