// STATUS: PORTED untested: 0x3cbd98 0x3cf748 0x3cfe50 (CreateModule PS2 loops on random input); DeleteModule x3 virtual dtor now in dpl.h, matches asm | asm-reviewed line by line 2026-12-12
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Data/DataManagerBase.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Data/DataManagerBase.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x3cbd98 VehicleDataManagerBase<IChunkDataManager, 12, IChunkDataModule>::CreateModule
struct CAutoPtr_IChunkDataModule_int_ VehicleDataManagerBase_IChunkDataManager__12__IChunkDataModule_::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType eFactoryType;
	// creator_function_return_type p;
	// struct fixed_node_hamster__CAutoPtr_IChunkDataModule_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_IChunkDataModule_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  using Node = fuz_inline::node_t<decltype(m_lModules)>;
  EFactoryType eFactoryID = m_eModuleType;
  IChunkDataModule *pModule = (IChunkDataModule *)hamster__CreateObject(eFactoryID);
  hamster__GetFactoryName(eFactoryID);
  Node *node = fuz_inline::node_of<Node>(m_lModules.m_allocator.m_next_free);
  fixed_list_node_pointers *links = fuz_inline::links(node);
  if ((uint32)m_lModules.m_allocator.m_num_freed == 0) {
    node->value.m_pPointer = pModule;
    m_lModules.m_allocator.m_next_free = fuz_inline::links(node + 1);
  } else {
    fixed_list_node_pointers *nextFree = links->prev;
    node->value.m_pPointer = pModule;
    m_lModules.m_allocator.m_next_free = nextFree;
    m_lModules.m_allocator.m_num_freed = (uint32)m_lModules.m_allocator.m_num_freed - 1;
  }
  fixed_list_node_pointers *last = m_lModules.m_end.prev;
  m_lModules.m_allocator.m_size = (uint32)m_lModules.m_allocator.m_size + 1;
  links->prev = last;
  links->next = &m_lModules.m_end;
  m_lModules.m_end.prev->next = links;
  m_lModules.m_end.prev = links;
  return CAutoPtr_IChunkDataModule_int_{pModule};
}

// 0x3cbe48 VehicleDataManagerBase<IChunkDataManager, 12, IChunkDataModule>::DeleteModule
void VehicleDataManagerBase_IChunkDataManager__12__IChunkDataModule_::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &rpiModule) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IChunkDataModule_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct CAutoPtr_IChunkDataModule_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
	// struct IChunkDataModule *pPointer;
	// ECageType eCage;
	// struct IChunkDataModule *ptr;
  using Node = fuz_inline::node_t<decltype(m_lModules)>;
  // find(begin, end, rpiModule), then erase(found): the erase also runs when it is end() (PS2 behaviour kept)
  fixed_list_node_pointers *it = m_lModules.m_end.next;
  while (it != &m_lModules.m_end) {
    if (fuz_inline::value<Node>(it).m_pPointer == rpiModule.m_pPointer) break;
    it = it->next;
  }
  fuz_inline::erase(m_lModules, it);
  IChunkDataModule *ptr = rpiModule.m_pPointer;
  ECageType eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != nullptr) {
      delete ptr;  // virtual deleting destructor (vtable slot 6, in_chrg 3)
    }
  } else {
    ptr->~IChunkDataModule();  // virtual destructor (vtable slot 6, in_chrg 2)
    hamster__cage_detail__FreeCageSlot(eCage, ptr);
  }
}

// 0x3cf748 VehicleDataManagerBase<IChunkDataManager, 1, IChunkDataModule>::CreateModule
struct CAutoPtr_IChunkDataModule_int_ VehicleDataManagerBase_IChunkDataManager__1__IChunkDataModule_::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType eFactoryType;
	// creator_function_return_type p;
	// struct fixed_node_hamster__CAutoPtr_IChunkDataModule_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_IChunkDataModule_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  using Node = fuz_inline::node_t<decltype(m_lModules)>;
  EFactoryType eFactoryID = m_eModuleType;
  IChunkDataModule *pModule = (IChunkDataModule *)hamster__CreateObject(eFactoryID);
  hamster__GetFactoryName(eFactoryID);
  Node *node = fuz_inline::node_of<Node>(m_lModules.m_allocator.m_next_free);
  fixed_list_node_pointers *links = fuz_inline::links(node);
  if ((uint32)m_lModules.m_allocator.m_num_freed == 0) {
    node->value.m_pPointer = pModule;
    m_lModules.m_allocator.m_next_free = fuz_inline::links(node + 1);
  } else {
    fixed_list_node_pointers *nextFree = links->prev;
    node->value.m_pPointer = pModule;
    m_lModules.m_allocator.m_next_free = nextFree;
    m_lModules.m_allocator.m_num_freed = (uint32)m_lModules.m_allocator.m_num_freed - 1;
  }
  fixed_list_node_pointers *last = m_lModules.m_end.prev;
  m_lModules.m_allocator.m_size = (uint32)m_lModules.m_allocator.m_size + 1;
  links->prev = last;
  links->next = &m_lModules.m_end;
  m_lModules.m_end.prev->next = links;
  m_lModules.m_end.prev = links;
  return CAutoPtr_IChunkDataModule_int_{pModule};
}

// 0x3cf7f8 VehicleDataManagerBase<IChunkDataManager, 1, IChunkDataModule>::DeleteModule
void VehicleDataManagerBase_IChunkDataManager__1__IChunkDataModule_::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &rpiModule) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IChunkDataModule_int__1_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct CAutoPtr_IChunkDataModule_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
	// struct IChunkDataModule *pPointer;
	// ECageType eCage;
	// struct IChunkDataModule *ptr;
  using Node = fuz_inline::node_t<decltype(m_lModules)>;
  // find(begin, end, rpiModule), then erase(found): the erase also runs when it is end() (PS2 behaviour kept)
  fixed_list_node_pointers *it = m_lModules.m_end.next;
  while (it != &m_lModules.m_end) {
    if (fuz_inline::value<Node>(it).m_pPointer == rpiModule.m_pPointer) break;
    it = it->next;
  }
  fuz_inline::erase(m_lModules, it);
  IChunkDataModule *ptr = rpiModule.m_pPointer;
  ECageType eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != nullptr) {
      delete ptr;  // virtual deleting destructor (vtable slot 6, in_chrg 3)
    }
  } else {
    ptr->~IChunkDataModule();  // virtual destructor (vtable slot 6, in_chrg 2)
    hamster__cage_detail__FreeCageSlot(eCage, ptr);
  }
}

// 0x3cfe50 VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::CreateModule
struct CAutoPtr_IChunkDataModule_int_ VehicleDataManagerBase_IVehicleSpecificationManager_Data__12__IChunkDataModule_::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType eFactoryType;
	// creator_function_return_type p;
	// struct fixed_node_hamster__CAutoPtr_IChunkDataModule_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_IChunkDataModule_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  using Node = fuz_inline::node_t<decltype(m_lModules)>;
  EFactoryType eFactoryID = m_eModuleType;
  IChunkDataModule *pModule = (IChunkDataModule *)hamster__CreateObject(eFactoryID);
  hamster__GetFactoryName(eFactoryID);
  Node *node = fuz_inline::node_of<Node>(m_lModules.m_allocator.m_next_free);
  fixed_list_node_pointers *links = fuz_inline::links(node);
  if ((uint32)m_lModules.m_allocator.m_num_freed == 0) {
    node->value.m_pPointer = pModule;
    m_lModules.m_allocator.m_next_free = fuz_inline::links(node + 1);
  } else {
    fixed_list_node_pointers *nextFree = links->prev;
    node->value.m_pPointer = pModule;
    m_lModules.m_allocator.m_next_free = nextFree;
    m_lModules.m_allocator.m_num_freed = (uint32)m_lModules.m_allocator.m_num_freed - 1;
  }
  fixed_list_node_pointers *last = m_lModules.m_end.prev;
  m_lModules.m_allocator.m_size = (uint32)m_lModules.m_allocator.m_size + 1;
  links->prev = last;
  links->next = &m_lModules.m_end;
  m_lModules.m_end.prev->next = links;
  m_lModules.m_end.prev = links;
  return CAutoPtr_IChunkDataModule_int_{pModule};
}

// 0x3cff00 VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::DeleteModule
void VehicleDataManagerBase_IVehicleSpecificationManager_Data__12__IChunkDataModule_::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &rpiModule) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IChunkDataModule_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct CAutoPtr_IChunkDataModule_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
	// struct IChunkDataModule *pPointer;
	// ECageType eCage;
	// struct IChunkDataModule *ptr;
  using Node = fuz_inline::node_t<decltype(m_lModules)>;
  // find(begin, end, rpiModule), then erase(found): the erase also runs when it is end() (PS2 behaviour kept)
  fixed_list_node_pointers *it = m_lModules.m_end.next;
  while (it != &m_lModules.m_end) {
    if (fuz_inline::value<Node>(it).m_pPointer == rpiModule.m_pPointer) break;
    it = it->next;
  }
  fuz_inline::erase(m_lModules, it);
  IChunkDataModule *ptr = rpiModule.m_pPointer;
  ECageType eCage = hamster__FindCageSlot(ptr);
  if (eCage == ECageType_End) {
    if (ptr != nullptr) {
      delete ptr;  // virtual deleting destructor (vtable slot 6, in_chrg 3)
    }
  } else {
    ptr->~IChunkDataModule();  // virtual destructor (vtable slot 6, in_chrg 2)
    hamster__cage_detail__FreeCageSlot(eCage, ptr);
  }
}

// 0x3d0380 VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::~VehicleDataManagerBase
VehicleDataManagerBase_IVehicleSpecificationManager_Data__12__IChunkDataModule_::~VehicleDataManagerBase_IVehicleSpecificationManager_Data__12__IChunkDataModule_() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IChunkDataModule_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
	// size_t size;
  size_t sVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  int iVar4;
  
  pfVar3 = &(this->m_lModules).m_end;

  pfVar2 = (this->m_lModules).m_end.next;
  if (pfVar2 != pfVar3) {
    for (pfVar2 = pfVar2->next; pfVar2 != pfVar3; pfVar2 = pfVar2->next) {
    }
  }
  sVar1 = (this->m_observers).m_size;

  if (sVar1 != 0) {
    for (iVar4 = sVar1 - 2; iVar4 != -1; iVar4 = iVar4 + -1) {
    }
  }

  return;
}

