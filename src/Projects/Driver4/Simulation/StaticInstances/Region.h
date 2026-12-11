// STATUS: PORTED
// note (retest 2026-12-11, ticked per policy): GetCentre FAIL = interior case reads m_scene_data.m_interior, the tester fills that union as a QuadTree (PC layout differs at +8); code matches asm
// bucket: header   PS2 file: Projects/Driver4/Simulation/StaticInstances/Region.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/StaticInstances/Region.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b5df0 static_inst::Region::Intersects
bool static_inst__Region::Intersects(MAv4ref where, MAreal radius) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal radius;
	// MAreal result;
	// MAreal maxZ;
	// MAreal minZ;
	// MAreal maxX;
	// MAreal minX;
  ERegionType region_type;
  QuadTree *pQVar2;
  SInteriorHeader *pSVar3;
  float where_z;
  bool bVar5;
  float where_x;
  float fVar7;
  
  region_type = this->m_region_type;
  if (-1 < (int)region_type) {
    where_x = AP_F4(where.m_Vector)[0];
    where_z = AP_F4(where.m_Vector)[2];
    if ((int)region_type < 2) {
      pQVar2 = (this->m_config).m_scene_data.m_quad_tree;
      bVar5 = false;
      if ((((pQVar2->m_minX <= where_x + radius) && (where_x - radius < pQVar2->m_minX + pQVar2->m_region_size)) && (pQVar2->m_minZ <= where_z + radius)) && (where_z - radius < pQVar2->m_minZ + pQVar2->m_region_size)) {
        bVar5 = true;
      }
      return bVar5;
    }
    if (region_type == ERegionType_Interior) {
      pSVar3 = (this->m_config).m_scene_data.m_interior;
      fVar7 = pSVar3->m_region_size * 0.5f;
      bVar5 = false;
      if (((pSVar3->m_worldX - fVar7 <= where_x + radius) && (where_x - radius < pSVar3->m_worldX + fVar7)) && ((pSVar3->m_worldZ - fVar7 <= where_z + radius && (where_z - radius < pSVar3->m_worldZ + fVar7) ))) {
        bVar5 = true;
      }
      return bVar5;
    }
  }
  return false;
}

// 0x3b5f50 static_inst::Region::GetCentre
struct MAv4 static_inst__Region::GetCentre() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
  ERegionType EVar1;
  QuadTree *pQVar2;
  MAv4 MVar4;
  MAv4 MVar5;
  float fVar6;
  
  EVar1 = this->m_region_type;
  if (-1 < (int)EVar1) {
    if ((int)EVar1 < 2) {
      pQVar2 = (this->m_config).m_scene_data.m_quad_tree;
      fVar6 = pQVar2->m_region_size * 0.5f;
      AP_F4(MVar4.m_Vector)[3] = 1.0f;
      AP_F4(MVar4.m_Vector)[2] = pQVar2->m_minZ + fVar6;
      AP_F4(MVar4.m_Vector)[1] = 0.0f;
      AP_F4(MVar4.m_Vector)[0] = pQVar2->m_minX + fVar6;
      return AP_VEC<MAv4>(MVar4.m_Vector);
    }
    if (EVar1 == ERegionType_Interior) {
      SInteriorHeader *interior = (this->m_config).m_scene_data.m_interior;
      AP_F4(MVar5.m_Vector)[0] = interior->m_worldX;
      AP_F4(MVar5.m_Vector)[1] = 0.0f;
      AP_F4(MVar5.m_Vector)[2] = interior->m_worldZ;
      AP_F4(MVar5.m_Vector)[3] = 1.0f;
      return AP_VEC<MAv4>(MVar5.m_Vector);
    }
  }
  // unknown region type: (0, 0, 0, 1)
  AP_F4(MVar5.m_Vector)[0] = 0.0f;
  AP_F4(MVar5.m_Vector)[1] = 0.0f;
  AP_F4(MVar5.m_Vector)[2] = 0.0f;
  AP_F4(MVar5.m_Vector)[3] = 1.0f;
  return AP_VEC<MAv4>(MVar5.m_Vector);
}

