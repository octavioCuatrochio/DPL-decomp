// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/IVehicleSpecificationManager_Data.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/IVehicleSpecificationManager_Data.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3d0430 IVehicleSpecificationManager_Data::~IVehicleSpecificationManager_Data
IVehicleSpecificationManager_Data::~IVehicleSpecificationManager_Data() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// int __in_chrg;
  size_t sVar1;
  int iVar2;

  sVar1 = (this->m_observers).m_size;
  if (sVar1 != 0) {
    for (iVar2 = sVar1 - 2; iVar2 != -1; iVar2 = iVar2 + -1) {
    }
  }

  return;
}

