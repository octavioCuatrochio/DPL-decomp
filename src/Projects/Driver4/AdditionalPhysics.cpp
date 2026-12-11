// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/AdditionalPhysics.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/AdditionalPhysics.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x100008 physics::line_test::GetClosestCollisionDistance
float physics__line_test__GetClosestCollisionDistance(MAv4ref start, MAv4ref direction, float length, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand, water_test_enum water_test) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PHLineCollisionParameters params;
	// struct PHLineCollisionResult collision_result;
  PHreal PVar1;
  PHLineCollisionParameters params;
  PHLineCollisionResult collision_result;
  
  if (length == 0.0f) {
    PVar1 = 0.0f;
  }
  else {
    AP_SET3(params.direction.m_Vector, AP_F4(direction.m_Vector)[0] + 0.0f, AP_F4(direction.m_Vector)[1] + 0.0f, AP_F4(direction.m_Vector)[2] + 0.0f);
    AP_SET3(params.point.m_Vector, AP_F4(start.m_Vector)[0] + 0.0f, AP_F4(start.m_Vector)[1] + 0.0f, AP_F4(start.m_Vector)[2] + 0.0f);
    AP_F4(params.direction.m_Vector)[3] = 0.0f;
    AP_F4(params.point.m_Vector)[3] = 0.0f;
    params.exclude = ignore;
    params.length = length;
    params.lineCheck = test_type;
    phLineCollision(g_physics_engine,&params,&collision_result,terrain_check,expand, (BPStaticOverlaps *)0x0,(BPStaticOverlaps *)0x0,4);
    PVar1 = collision_result.intercept;
    if (((water_test == collide_with_water) && (0.0f <= collision_result.water_intercept)) && (PVar1 = collision_result.water_intercept, collision_result.intercept <= collision_result.water_intercept)) {
      PVar1 = collision_result.intercept;
    }
  }
  return PVar1;
}

// 0x1000e8 physics::point_test::GetCollisionVolume
PHobject *physics__point_test__GetCollisionVolume(MAv4ref point, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PHLineCollisionParameters params;
	// struct PHLineCollisionResult collision_result;
	// uint128_t t2;
	// uint128_t t1;
  PHobject *pPVar1;
  PHLineCollisionParameters params;
  PHLineCollisionResult collision_result;
  
  AP_SET3(params.point.m_Vector, AP_F4(point.m_Vector)[0] + 0.0f, AP_F4(point.m_Vector)[1] + 0.0f, AP_F4(point.m_Vector)[2] + 0.0f);
  params.length = 1.0f;
  AP_SET4(params.direction.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
  AP_F4(params.point.m_Vector)[3] = 0.0f;
  params.exclude = ignore;
  params.lineCheck = test_type;
  phLineCollision(g_physics_engine,&params,&collision_result,terrain_check,expand, (BPStaticOverlaps *)0x0,(BPStaticOverlaps *)0x0,4);
  pPVar1 = nullptr;
  if (collision_result.intercept == 0.0f) {
    pPVar1 = collision_result.hitObj;
  }
  return pPVar1;
}

