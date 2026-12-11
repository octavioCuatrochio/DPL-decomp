// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Attractor/AttractorManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Attractor/AttractorManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x15c020 AttractorManager::CreateSuperRegionModule
struct CAutoPtr_IChunkDataModule_int_ AttractorManager::CreateSuperRegionModule() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  creator_function_return_type p = hamster__CreateObject((EFactoryType)52);
  hamster__GetFactoryName((EFactoryType)52);
  m_super_region.m_array[(uint32)(m_super_region.m_size)].m_pPointer = (AttractorSuperRegionDataModule *)p;
  // the asm re-reads m_size after the store (a full array: the store lands on m_size) and returns m_array[old size]
  asm volatile("" ::: "memory");
  uint32 size = (uint32)m_super_region.m_size;
  m_super_region.m_size = size + 1;
  asm volatile("" ::: "memory");
  return CAutoPtr_IChunkDataModule_int_{static_cast<IChunkDataModule *>(m_super_region.m_array[size].m_pPointer)};
}

// 0x15c088 AttractorManager::DeleteSuperRegionModule
void AttractorManager::DeleteSuperRegionModule(struct CAutoPtr_IChunkDataModule_int_ &piModule) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct CAutoPtr_AttractorSuperRegionDataModule_int_ *from;
	// size_t size;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
  // find(first, last, piModule): linear search (a template instance dpl.h does not declare)
  uint32 size = (uint32)m_super_region.m_size;
  uint32 index = 0;
  while (index != size && static_cast<IChunkDataModule *>(m_super_region.m_array[index].m_pPointer) != piModule.m_pPointer) index++;
  if (index != size) {
    uint32 count = size - index - 1;
    for (uint32 i = 0; i < count; i++) m_super_region.m_array[index + i].m_pPointer = m_super_region.m_array[index + i + 1].m_pPointer;
  }
  struct void_hamster__SHamsterDelete d;
  m_super_region.m_size = (uint32)m_super_region.m_size - 1;
  d(piModule.m_pPointer);
}

// 0x15c140 AttractorManager::CreateRegionModule
struct CAutoPtr_IChunkDataModule_int_ AttractorManager::CreateRegionModule() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// size_t index;
  creator_function_return_type p = hamster__CreateObject((EFactoryType)53);
  hamster__GetFactoryName((EFactoryType)53);
  m_region.m_array[(uint32)(m_region.m_size)].m_pPointer = (AttractorRegionDataModule *)p;
  m_region.m_size = (uint32)m_region.m_size + 1;
  return CAutoPtr_IChunkDataModule_int_{static_cast<IChunkDataModule *>(m_region.m_array[(uint32)m_region.m_size - 1].m_pPointer)};
}

// 0x15c1b0 AttractorManager::DeleteRegionModule
void AttractorManager::DeleteRegionModule(struct CAutoPtr_IChunkDataModule_int_ &piModule) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct CAutoPtr_IChunkDataModule_int_ &__val;
	// struct CAutoPtr_AttractorRegionDataModule_int_ *from;
	// size_t size;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
  // find(first, last, piModule): linear search (a template instance dpl.h does not declare)
  uint32 size = (uint32)m_region.m_size;
  uint32 index = 0;
  while (index != size && static_cast<IChunkDataModule *>(m_region.m_array[index].m_pPointer) != piModule.m_pPointer) index++;
  if (index != size) {
    uint32 count = size - index - 1;
    for (uint32 i = 0; i < count; i++) m_region.m_array[index + i].m_pPointer = m_region.m_array[index + i + 1].m_pPointer;
  }
  struct void_hamster__SHamsterDelete d;
  m_region.m_size = (uint32)m_region.m_size - 1;
  d(piModule.m_pPointer);
}

// 0x15c288 AttractorManager::FindAttractors
void AttractorManager::FindAttractors(struct Search &search, struct AccessorObjectBase &access) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AttractorRegionDataModule_int_ *region;
	// size_t index;
	// float radius;
	// MAreal result;
  if (search.m_search_static_structures) {
    uint32 count = (uint32)m_region.m_size;
    for (uint32 i = 0; i < count; i++) {
      AttractorRegionDataModule *module = m_region.m_array[i].m_pPointer;
      RegionDataHeader *header = module->m_header;
      if (header == nullptr) continue;
      float radius = search.m_radius;
      float whereX = AP_F4(search.m_where.m_Vector)[0];
      float whereZ = AP_F4(search.m_where.m_Vector)[2];
      bool overlaps = false;
      if (header->m_originX < whereX + radius) {
        if (whereX - radius < header->m_originX + header->m_sizeX) {
          if (header->m_originZ < whereZ + radius) {
            overlaps = whereZ - radius < header->m_originZ + header->m_sizeZ;
          }
        }
      }
      if (overlaps) module->FindAttractors(search, access);
    }
  }
  if (search.m_search_runtime_structures) {
    m_dynamic_map.FindAttractors(search, access);
  }
}

// 0x15c440 AttractorManager::Initialise
void AttractorManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  m_super_region.m_size = 0;
  m_region.m_size = 0;
  m_dynamic_map.Initialise();
}

// 0x15c4e8 AttractorManager::GetModelAttractors
bool AttractorManager::GetModelAttractors(PI_MODEL_HANDLE model_handle, struct const_iterator_var &begin, struct const_iterator_var &end) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AttractorSuperRegionDataModule_int_ *sr;
	// size_t index;
	// unsigned int nContainerID;
  uint32 count = (uint32)m_super_region.m_size;
  for (uint32 i = 0; i < count; i++) {
    AttractorSuperRegionDataModule *module = m_super_region.m_array[i].m_pPointer;
    SuperRegionDataHeader *header = module->m_header;
    if (header != nullptr && (uint32)header->m_container_id == (model_handle.handle_m >> 16)) {
      return module->GetModelAttractors(model_handle, begin, end);
    }
  }
  return false;
}

