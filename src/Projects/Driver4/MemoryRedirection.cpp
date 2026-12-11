// STATUS: PORTED intended: libc heap (malloc/free/memalign are the C library: the tester stubs them on PS2, the port calls the host libc; bodies match asm)
// note (regression 2026-12-11): malloc_dbg/free_dbg/memalign_dbg/__builtin_new/operator new/__builtin_vec_new/__builtin_delete/__builtin_vec_delete FAIL by design: host libc heap pointers vs the PS2 stubbed heap (free of a random pointer crashes the host libc)
// bucket: auto   PS2 file: Projects/Driver4/MemoryRedirection.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryRedirection.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

extern "C" void *memalign(unsigned int, unsigned int);

// 0x1003e8 malloc_dbg
void *malloc_dbg(unsigned int _size, char *_filename, int _line) {
  void *pvVar1;
  
  memloginfo = _filename;
  memlogline = _line;
  pvVar1 = (void *)malloc(_size);
  return pvVar1;
}

// 0x100410 free_dbg
void free_dbg(void *p) {
  free(p);
  return;
}

// 0x100430 memalign_dbg
void *memalign_dbg(unsigned int _boundry, unsigned int _size, char *_filename, int _line) {
	memloginfo = _filename;
	memlogline = _line;
	return memalign(_boundry, _size);
}

// 0x100458 __builtin_new
void *__builtin_new(unsigned int _size) {
  void *pvVar1;
  
  memloginfo = (char *)"Unknown New";
  memlogline = -1;
  pvVar1 = (void *)malloc(_size);
  return pvVar1;
}

// 0x100490 operator new
void *operator_new(unsigned int _size, char *_filename, int _line) {
  void *pvVar1;
  
  memloginfo = _filename;
  memlogline = _line;
  pvVar1 = (void *)malloc(_size);
  return pvVar1;
}

// 0x1004b8 __builtin_vec_new
void *__builtin_vec_new(unsigned int _size) {
  void *pvVar1;
  
  memloginfo = (char *)"Unknown New[]";
  memlogline = -1;
  pvVar1 = (void *)malloc(_size + 4);
  return pvVar1;
}

// 0x1004f0 operator new []
void *operator_new___(unsigned int _size, char *_filename, int _line) {
  void *pvVar1;
  
  memloginfo = _filename;
  memlogline = _line;
  pvVar1 = (void *)malloc(_size + 4);
  return pvVar1;
}

// 0x100520 __builtin_delete
void __builtin_delete(void *p) {
  free(p);
  return;
}

// 0x100548 __builtin_vec_delete
void __builtin_vec_delete(void *p) {
  free(p);
  return;
}

