// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/StaticInstances/RegionConfig.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/StaticInstances/RegionConfig.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b5dd8 static_inst::RegionConfig::Clear
void static_inst__RegionConfig::Clear() {
  this->m_physics_broadphase = nullptr;
  (this->m_region_id).xz = 0xffffffff;
  (this->m_scene_data).m_quad_tree = nullptr;
  this->m_instance_data = nullptr;
  return;
}

