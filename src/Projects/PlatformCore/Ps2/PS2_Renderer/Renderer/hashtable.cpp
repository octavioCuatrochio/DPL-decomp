// STATUS: PARTIAL all bodies written; addEntry/findEntry FAIL only with table_m = NULL (tester, see BLOCKED); untested: 0x3358e8(ctor: HeapBigMalloc mocked to break)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/hashtable.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/hashtable.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x335750 HashTable::addEntry
unsigned int HashTable::addEntry(int key) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int k;
	// int key;
  int iVar1;
  HashEntry *pHVar2;
  unsigned int uVar3;
  
  uVar3 = (((key & 0xffU) * 0x21 + (key >> 8 & 0xffU)) * 0x21 + (key >> 0x10 & 0xffU)) * 0x21 +
          ((uint)key >> 0x18) & this->tableMask_m;
  pHVar2 = this->table_m + uVar3;
  if (pHVar2->occupied == '\0') {
    pHVar2 = this->table_m;
  }
  else {
    iVar1 = (pHVar2->value).intValue;
    while (iVar1 != key) {
      uVar3 = uVar3 + 1 & this->tableMask_m;
      pHVar2 = this->table_m + uVar3;
      if (pHVar2->occupied == '\0') {
        pHVar2 = this->table_m;
        goto LAB_003357f0;
      }
      iVar1 = (pHVar2->value).intValue;
    }
    pHVar2 = this->table_m;
  }
LAB_003357f0:
  pHVar2[uVar3].value.intValue = key;
  this->table_m[uVar3].occupied = '\x01';
  return uVar3;
}

// 0x335820 HashTable::findEntry
int HashTable::findEntry(int key) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int startK;
	// unsigned int k;
	// int key;
  short sVar1;
  short sVar2;
  int iVar3;
  HashEntry *pHVar4;
  uint uVar5;
  uint k2;
  
  uVar5 = (((key & 0xffU) * 0x21 + (key >> 8 & 0xffU)) * 0x21 + (key >> 0x10 & 0xffU)) * 0x21 +
          ((uint)key >> 0x18) & this->tableMask_m;
  pHVar4 = this->table_m + uVar5;
  AP_LNSET<0,1>(sVar1, pHVar4->occupied);
  AP_LNSET<1,1>(sVar1, pHVar4->deleted);
  k2 = uVar5;
  if (sVar1 != 0) {
    iVar3 = (pHVar4->value).intValue;
    while (iVar3 != key) {
      k2 = k2 + 1 & this->tableMask_m;
      if (k2 == uVar5) {
        return -1;
      }
      pHVar4 = this->table_m + k2;
      AP_LNSET<0,1>(sVar2, pHVar4->occupied);
      AP_LNSET<1,1>(sVar2, pHVar4->deleted);
      if (sVar2 == 0) {
        pHVar4 = this->table_m;
        goto LAB_003358cc;
      }
      iVar3 = (pHVar4->value).intValue;
    }
  }
  pHVar4 = this->table_m;
LAB_003358cc:
  uVar5 = 0xffffffff;
  if (pHVar4[k2].occupied != '\0') {
    uVar5 = k2;
  }
  return uVar5;
}

// 0x3358e8 HashTable::HashTable
HashTable::HashTable(unsigned int tableBits) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numEntries;
	// unsigned int i;
	unsigned int numEntries = 1u << (tableBits & 31);
	this->tableMask_m = numEntries - 1;
	this->table_m = (struct HashEntry *)HeapBigMalloc(rendererMemory_g, numEntries * sizeof(struct HashEntry));
	for (unsigned int i = 0; i < numEntries; i++) {
		this->table_m[i].occupied = 0;
		this->table_m[i].deleted = 0;
		this->table_m[i].value.intValue = 0;
	}
}

// 0x335980 HashTable::removeEntry
int HashTable::removeEntry(int key) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int k;
  int k;
  
  k = this->findEntry(key);
  this->table_m[k].occupied = '\0';
  this->table_m[k].deleted = '\x01';
  return k;
}

