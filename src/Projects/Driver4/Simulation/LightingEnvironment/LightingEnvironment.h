// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/LightingEnvironment/LightingEnvironment.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LightingEnvironment/LightingEnvironment.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3bb240 LightingEnvironment::GetWSGridLocationModulus
struct WSGridLocation &LightingEnvironment::GetWSGridLocationModulus(struct WSGridLocation &location, struct WSGridLocation &ws_grid_location) {
	auto *location__p = &location;
	auto *ws_grid_location__p = &ws_grid_location;
  ws_grid_location__p->m_x = (location__p->m_x + 100000) % 0x1f;
  ws_grid_location__p->m_y = (location__p->m_y + 100000) % 7;
  ws_grid_location__p->m_z = (location__p->m_z + 100000) % 0x1f;
  return *(ws_grid_location__p);
}

// 0x3bb2a0 LightingEnvironment::IsValidHandle
bool LightingEnvironment::IsValidHandle(struct Handle__10_33240 handle) {
  bool bVar1;
  
  bVar1 = false;
  if (handle.m_light != (LightSource *)0x0) {
    bVar1 = handle.m_light->m_issue == handle.m_issue;
  }
  return bVar1;
}

