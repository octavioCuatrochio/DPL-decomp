// STATUS: PORTED untested: CreateModule x3 (PS2 crashed every trial; reviewed against asm)
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Utilities/DataManagerBase.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Utilities/DataManagerBase.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x399028 DataManagerBase<RegionPhysicsDataModule, 14, 46>::CreateModule
struct CAutoPtr_IChunkDataModule_int_ DataManagerBase_RegionPhysicsDataModule__14__46_::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// size_t index;
  creator_function_return_type p = hamster__CreateObject((EFactoryType)46);
  hamster__GetFactoryName((EFactoryType)46);
  m_module.m_array[(uint32)m_module.m_size].m_pPointer = (RegionPhysicsDataModule *)p;
  m_module.m_size = (uint32)m_module.m_size + 1;
  return CAutoPtr_IChunkDataModule_int_{static_cast<IChunkDataModule *>(m_module.m_array[(uint32)m_module.m_size - 1].m_pPointer)};
}

// 0x399170 DataManagerBase<RegionPhysicsDataModule, 14, 46>::DeleteModule
void DataManagerBase_RegionPhysicsDataModule__14__46_::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct CAutoPtr_RegionPhysicsDataModule_int_ *from;
	// size_t size;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
	// struct IChunkDataModule *pPointer;
	// ECageType eCage;
	// struct IChunkDataModule *ptr;
  // find(first, last, module): linear search (a template instance dpl.h does not declare)
  uint32 size = (uint32)m_module.m_size;
  uint32 index = 0;
  while (index != size && static_cast<IChunkDataModule *>(m_module.m_array[index].m_pPointer) != module.m_pPointer) index++;
  if (index != size) {
    uint32 count = size - index - 1;
    for (uint32 i = 0; i < count; i++) m_module.m_array[index + i].m_pPointer = m_module.m_array[index + i + 1].m_pPointer;
  }
  m_module.m_size = (uint32)m_module.m_size - 1;
  IChunkDataModule *ptr = module.m_pPointer;
  ECageType eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != nullptr) {
      delete ptr;  // virtual deleting destructor (in_chrg 3)
    }
  } else {
    ptr->~IChunkDataModule();  // virtual destructor, no delete (in_chrg 2)
    hamster__cage_detail__FreeCageSlot(eCage, ptr);
  }
}

// 0x399448 DataManagerBase<SuperRegionPhysicsDataModule, 5, 45>::CreateModule
struct CAutoPtr_IChunkDataModule_int_ DataManagerBase_SuperRegionPhysicsDataModule__5__45_::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// size_t index;
  creator_function_return_type p = hamster__CreateObject((EFactoryType)45);
  hamster__GetFactoryName((EFactoryType)45);
  m_module.m_array[(uint32)m_module.m_size].m_pPointer = (SuperRegionPhysicsDataModule *)p;
  m_module.m_size = (uint32)m_module.m_size + 1;
  return CAutoPtr_IChunkDataModule_int_{static_cast<IChunkDataModule *>(m_module.m_array[(uint32)m_module.m_size - 1].m_pPointer)};
}

// 0x399590 DataManagerBase<SuperRegionPhysicsDataModule, 5, 45>::DeleteModule
void DataManagerBase_SuperRegionPhysicsDataModule__5__45_::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct CAutoPtr_SuperRegionPhysicsDataModule_int_ *from;
	// size_t size;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
	// struct IChunkDataModule *pPointer;
	// ECageType eCage;
	// struct IChunkDataModule *ptr;
  // find(first, last, module): linear search (a template instance dpl.h does not declare)
  uint32 size = (uint32)m_module.m_size;
  uint32 index = 0;
  while (index != size && static_cast<IChunkDataModule *>(m_module.m_array[index].m_pPointer) != module.m_pPointer) index++;
  if (index != size) {
    uint32 count = size - index - 1;
    for (uint32 i = 0; i < count; i++) m_module.m_array[index + i].m_pPointer = m_module.m_array[index + i + 1].m_pPointer;
  }
  m_module.m_size = (uint32)m_module.m_size - 1;
  IChunkDataModule *ptr = module.m_pPointer;
  ECageType eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != nullptr) {
      delete ptr;  // virtual deleting destructor (in_chrg 3)
    }
  } else {
    ptr->~IChunkDataModule();  // virtual destructor, no delete (in_chrg 2)
    hamster__cage_detail__FreeCageSlot(eCage, ptr);
  }
}

// 0x399830 DataManagerBase<InstanceDataModule, 14, 47>::CreateModule
struct CAutoPtr_IChunkDataModule_int_ DataManagerBase_InstanceDataModule__14__47_::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// size_t index;
  creator_function_return_type p = hamster__CreateObject((EFactoryType)47);
  hamster__GetFactoryName((EFactoryType)47);
  m_module.m_array[(uint32)m_module.m_size].m_pPointer = (InstanceDataModule *)p;
  m_module.m_size = (uint32)m_module.m_size + 1;
  return CAutoPtr_IChunkDataModule_int_{static_cast<IChunkDataModule *>(m_module.m_array[(uint32)m_module.m_size - 1].m_pPointer)};
}

// 0x399978 DataManagerBase<InstanceDataModule, 14, 47>::DeleteModule
void DataManagerBase_InstanceDataModule__14__47_::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct CAutoPtr_InstanceDataModule_int_ *from;
	// size_t size;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
	// struct IChunkDataModule *pPointer;
	// ECageType eCage;
	// struct IChunkDataModule *ptr;
  // find(first, last, module): linear search (a template instance dpl.h does not declare)
  uint32 size = (uint32)m_module.m_size;
  uint32 index = 0;
  while (index != size && static_cast<IChunkDataModule *>(m_module.m_array[index].m_pPointer) != module.m_pPointer) index++;
  if (index != size) {
    uint32 count = size - index - 1;
    for (uint32 i = 0; i < count; i++) m_module.m_array[index + i].m_pPointer = m_module.m_array[index + i + 1].m_pPointer;
  }
  m_module.m_size = (uint32)m_module.m_size - 1;
  IChunkDataModule *ptr = module.m_pPointer;
  ECageType eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != nullptr) {
      delete ptr;  // virtual deleting destructor (in_chrg 3)
    }
  } else {
    ptr->~IChunkDataModule();  // virtual destructor, no delete (in_chrg 2)
    hamster__cage_detail__FreeCageSlot(eCage, ptr);
  }
}

// 0x399c10 DataManagerBase<TerrainDataModule, 9, 48>::CreateModule
struct CAutoPtr_IChunkDataModule_int_ DataManagerBase_TerrainDataModule__9__48_::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// size_t index;
  creator_function_return_type p = hamster__CreateObject((EFactoryType)48);
  hamster__GetFactoryName((EFactoryType)48);
  m_module.m_array[(uint32)m_module.m_size].m_pPointer = (TerrainDataModule *)p;
  m_module.m_size = (uint32)m_module.m_size + 1;
  return CAutoPtr_IChunkDataModule_int_{static_cast<IChunkDataModule *>(m_module.m_array[(uint32)m_module.m_size - 1].m_pPointer)};
}

// 0x399d58 DataManagerBase<TerrainDataModule, 9, 48>::DeleteModule
void DataManagerBase_TerrainDataModule__9__48_::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct CAutoPtr_TerrainDataModule_int_ *from;
	// size_t size;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
	// struct IChunkDataModule *pPointer;
	// ECageType eCage;
	// struct IChunkDataModule *ptr;
  // find(first, last, module): linear search (a template instance dpl.h does not declare)
  uint32 size = (uint32)m_module.m_size;
  uint32 index = 0;
  while (index != size && static_cast<IChunkDataModule *>(m_module.m_array[index].m_pPointer) != module.m_pPointer) index++;
  if (index != size) {
    uint32 count = size - index - 1;
    for (uint32 i = 0; i < count; i++) m_module.m_array[index + i].m_pPointer = m_module.m_array[index + i + 1].m_pPointer;
  }
  m_module.m_size = (uint32)m_module.m_size - 1;
  IChunkDataModule *ptr = module.m_pPointer;
  ECageType eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != nullptr) {
      delete ptr;  // virtual deleting destructor (in_chrg 3)
    }
  } else {
    ptr->~IChunkDataModule();  // virtual destructor, no delete (in_chrg 2)
    hamster__cage_detail__FreeCageSlot(eCage, ptr);
  }
}

// 0x39a300 DataManagerBase<PropDataModule, 6, 51>::CreateModule
struct CAutoPtr_IChunkDataModule_int_ DataManagerBase_PropDataModule__6__51_::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// size_t index;
  creator_function_return_type p = hamster__CreateObject((EFactoryType)51);
  hamster__GetFactoryName((EFactoryType)51);
  m_module.m_array[(uint32)m_module.m_size].m_pPointer = (PropDataModule *)p;
  m_module.m_size = (uint32)m_module.m_size + 1;
  return CAutoPtr_IChunkDataModule_int_{static_cast<IChunkDataModule *>(m_module.m_array[(uint32)m_module.m_size - 1].m_pPointer)};
}

// 0x39a448 DataManagerBase<PropDataModule, 6, 51>::DeleteModule
void DataManagerBase_PropDataModule__6__51_::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct CAutoPtr_PropDataModule_int_ *from;
	// size_t size;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
	// struct IChunkDataModule *pPointer;
	// ECageType eCage;
	// struct IChunkDataModule *ptr;
  // find(first, last, module): linear search (a template instance dpl.h does not declare)
  uint32 size = (uint32)m_module.m_size;
  uint32 index = 0;
  while (index != size && static_cast<IChunkDataModule *>(m_module.m_array[index].m_pPointer) != module.m_pPointer) index++;
  if (index != size) {
    uint32 count = size - index - 1;
    for (uint32 i = 0; i < count; i++) m_module.m_array[index + i].m_pPointer = m_module.m_array[index + i + 1].m_pPointer;
  }
  m_module.m_size = (uint32)m_module.m_size - 1;
  IChunkDataModule *ptr = module.m_pPointer;
  ECageType eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != nullptr) {
      delete ptr;  // virtual deleting destructor (in_chrg 3)
    }
  } else {
    ptr->~IChunkDataModule();  // virtual destructor, no delete (in_chrg 2)
    hamster__cage_detail__FreeCageSlot(eCage, ptr);
  }
}

// 0x39ab20 DataManagerBase<AnimatedObjectDataModule, 5, 50>::CreateModule
struct CAutoPtr_IChunkDataModule_int_ DataManagerBase_AnimatedObjectDataModule__5__50_::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// size_t index;
  creator_function_return_type p = hamster__CreateObject((EFactoryType)50);
  hamster__GetFactoryName((EFactoryType)50);
  m_module.m_array[(uint32)m_module.m_size].m_pPointer = (AnimatedObjectDataModule *)p;
  m_module.m_size = (uint32)m_module.m_size + 1;
  return CAutoPtr_IChunkDataModule_int_{static_cast<IChunkDataModule *>(m_module.m_array[(uint32)m_module.m_size - 1].m_pPointer)};
}

// 0x39ac68 DataManagerBase<AnimatedObjectDataModule, 5, 50>::DeleteModule
void DataManagerBase_AnimatedObjectDataModule__5__50_::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct CAutoPtr_AnimatedObjectDataModule_int_ *from;
	// size_t size;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
	// struct IChunkDataModule *pPointer;
	// ECageType eCage;
	// struct IChunkDataModule *ptr;
  // find(first, last, module): linear search (a template instance dpl.h does not declare)
  uint32 size = (uint32)m_module.m_size;
  uint32 index = 0;
  while (index != size && static_cast<IChunkDataModule *>(m_module.m_array[index].m_pPointer) != module.m_pPointer) index++;
  if (index != size) {
    uint32 count = size - index - 1;
    for (uint32 i = 0; i < count; i++) m_module.m_array[index + i].m_pPointer = m_module.m_array[index + i + 1].m_pPointer;
  }
  m_module.m_size = (uint32)m_module.m_size - 1;
  IChunkDataModule *ptr = module.m_pPointer;
  ECageType eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != nullptr) {
      delete ptr;  // virtual deleting destructor (in_chrg 3)
    }
  } else {
    ptr->~IChunkDataModule();  // virtual destructor, no delete (in_chrg 2)
    hamster__cage_detail__FreeCageSlot(eCage, ptr);
  }
}

// 0x39be50 DataManagerBase<ProjectedMeshDataModule, 9, 56>::CreateModule
struct CAutoPtr_IChunkDataModule_int_ DataManagerBase_ProjectedMeshDataModule__9__56_::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// size_t index;
  creator_function_return_type p = hamster__CreateObject((EFactoryType)56);
  hamster__GetFactoryName((EFactoryType)56);
  m_module.m_array[(uint32)m_module.m_size].m_pPointer = (ProjectedMeshDataModule *)p;
  m_module.m_size = (uint32)m_module.m_size + 1;
  return CAutoPtr_IChunkDataModule_int_{static_cast<IChunkDataModule *>(m_module.m_array[(uint32)m_module.m_size - 1].m_pPointer)};
}

// 0x39bf98 DataManagerBase<ProjectedMeshDataModule, 9, 56>::DeleteModule
void DataManagerBase_ProjectedMeshDataModule__9__56_::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct CAutoPtr_ProjectedMeshDataModule_int_ *from;
	// size_t size;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
	// struct IChunkDataModule *pPointer;
	// ECageType eCage;
	// struct IChunkDataModule *ptr;
  // find(first, last, module): linear search (a template instance dpl.h does not declare)
  uint32 size = (uint32)m_module.m_size;
  uint32 index = 0;
  while (index != size && static_cast<IChunkDataModule *>(m_module.m_array[index].m_pPointer) != module.m_pPointer) index++;
  if (index != size) {
    uint32 count = size - index - 1;
    for (uint32 i = 0; i < count; i++) m_module.m_array[index + i].m_pPointer = m_module.m_array[index + i + 1].m_pPointer;
  }
  m_module.m_size = (uint32)m_module.m_size - 1;
  IChunkDataModule *ptr = module.m_pPointer;
  ECageType eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != nullptr) {
      delete ptr;  // virtual deleting destructor (in_chrg 3)
    }
  } else {
    ptr->~IChunkDataModule();  // virtual destructor, no delete (in_chrg 2)
    hamster__cage_detail__FreeCageSlot(eCage, ptr);
  }
}

