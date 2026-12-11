// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Hamster/02.28_d4/Hamster/Physics/D3Phys.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Physics/D3Phys.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c2398 MaterialCallback
void MaterialCallback(PHint nIndex, struct PHmaterialData *materialDataOut) {
  MAreal eT2;
  MAreal friction2;
  
  if ((uint)nIndex < 0x42) {
    friction2 = g_PhysicsMaterial[nIndex].friction;
    eT2 = g_PhysicsMaterial[nIndex].eT;
    materialDataOut->elasticity = g_PhysicsMaterial[nIndex].elasticity;
    materialDataOut->eT = eT2;
    materialDataOut->friction = friction2;
    return;
  }
  materialDataOut->elasticity = 0.5f;
  materialDataOut->eT = 1.0f;
  materialDataOut->friction = 0.77f;
  return;
}

// 0x3caab0 Cd3phys::~Cd3phys
Cd3phys::~Cd3phys() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  phEngineKill(this->phys);
  if (this->physmem != nullptr) {
    __builtin_vec_delete(this->physmem);
  }

  return;
}

// 0x3cab20 Cd3phys::GetPhysicsEngine
PHengine *Cd3phys::GetPhysicsEngine() {
  return this->phys;
}

// 0x3cab28 Cd3phys::Initialise
void Cd3phys::Initialise(MAreal fStepTime) {
	// locals in the PS2 build (incl. inlined callees):
	// int enginesize;
	// struct MAv3 gravity;
	// int diff;
	// uint128_t t1;
	// uint128_t t2;
  m_fStepTime = fStepTime;
  MAv3 gravity;
  AP_SET4(gravity.m_Vector, 0.0f, -10.0f, 0.0f, 0.0f);
  unsigned int enginesize = (unsigned int)phEngineSizeOfEx(0x50, 9, 0x14, 10, 8, 0);
  char *mem = (char *)operator_new___(enginesize + 0x10, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Physics/D3Phys.cpp", 0x16c);
  // 16-byte alignment of the engine memory: (mem + (mem < 0 ? 15 : 0)) >> 4 << 4, plus 0x10 (32-bit PS2 address maths)
  int32_t addr = (int32_t)(intptr_t)mem;
  int32_t diff = addr + (-1 < addr ? 0 : 0xf);
  physmem = mem;
  phEngineCreateEx(mem + ((((diff >> 4) << 4) + 0x10) - addr), enginesize, 0x50, 9, &gravity, fStepTime, &phys, 0x14, 10, 8, 0);
  phCollisionGroupsSet(phys, 0, 0, 0);
  phCollisionGroupsSet(phys, 0, 1, 2);
  phCollisionGroupsSet(phys, 0, 2, 2);
  phCollisionGroupsSet(phys, 0, 3, 2);
  phCollisionGroupsSet(phys, 0, 4, 0);
  phCollisionGroupsSet(phys, 0, 5, 2);
  phCollisionGroupsSet(phys, 0, 6, 2);
  phCollisionGroupsSet(phys, 0, 7, 2);
  phCollisionGroupsSet(phys, 1, 1, 2);
  phCollisionGroupsSet(phys, 1, 2, 2);
  phCollisionGroupsSet(phys, 1, 3, 2);
  phCollisionGroupsSet(phys, 1, 4, 2);
  phCollisionGroupsSet(phys, 1, 5, 2);
  phCollisionGroupsSet(phys, 1, 6, 2);
  phCollisionGroupsSet(phys, 1, 7, 2);
  phCollisionGroupsSet(phys, 2, 2, 0);
  phCollisionGroupsSet(phys, 2, 3, 0);
  phCollisionGroupsSet(phys, 2, 4, 0);
  phCollisionGroupsSet(phys, 2, 5, 0);
  phCollisionGroupsSet(phys, 2, 6, 0);
  phCollisionGroupsSet(phys, 2, 7, 2);
  phCollisionGroupsSet(phys, 3, 3, 0);
  phCollisionGroupsSet(phys, 3, 4, 0);
  phCollisionGroupsSet(phys, 3, 5, 0);
  phCollisionGroupsSet(phys, 3, 6, 0);
  phCollisionGroupsSet(phys, 3, 7, 2);
  phCollisionGroupsSet(phys, 5, 4, 2);
  phCollisionGroupsSet(phys, 5, 5, 2);
  phCollisionGroupsSet(phys, 5, 6, 0);
  phCollisionGroupsSet(phys, 5, 7, 2);
  phCollisionGroupsSet(phys, 4, 4, 0);
  phCollisionGroupsSet(phys, 4, 6, 0);
  phCollisionGroupsSet(phys, 4, 7, 2);
  phCollisionGroupsSet(phys, 6, 6, 2);
  phCollisionGroupsSet(phys, 6, 7, 2);
  phCollisionGroupsSet(phys, 7, 7, 2);
  phEngineMaterialCallBackSet(phys, MaterialCallback);
  phEngineWaterMaterialIndexSet(phys, 0x11);
}

// 0x3caf00 Cd3phys::update
void Cd3phys::update(int unused0) {
  phEngineRun(this->phys,this->m_fStepTime);
  return;
}

