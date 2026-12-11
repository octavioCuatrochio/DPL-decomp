// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/LightingEnvironment/Types.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LightingEnvironment/Types.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3bb0a0 lighting_env::LightSourceFinder::~LightSourceFinder
lighting_env__LightSourceFinder::~lighting_env__LightSourceFinder() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x3bb0d0 lighting_env::Sample::operator=
struct lighting_env__Sample &lighting_env__Sample::operator=(struct StackSample &sam) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 clamped_colour;
	// MAreal result;
	auto *sam__p = &sam;
  GridCoord GVar1;
  GridCoord GVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  fVar9 = AP_F4((sam__p->m_colour).m_Vector)[2];
  fVar5 = AP_F4((sam__p->m_colour).m_Vector)[1];
  fVar4 = AP_F4((sam__p->m_colour).m_Vector)[3];
  fVar3 = AP_F4((sam__p->m_colour).m_Vector)[0];
  fVar8 = BITCAST(float,BITCAST(int,fVar4) * (uint)(fVar4 < 1.0f) | (uint)(fVar4 >= 1.0f) * 0x3f800000 );
  fVar6 = BITCAST(float,BITCAST(int,fVar3) * (uint)(fVar3 < 1.0f) | (uint)(fVar3 >= 1.0f) * 0x3f800000 );
  fVar7 = BITCAST(float,BITCAST(int,fVar5) * (uint)(fVar5 < 1.0f) | (uint)(fVar5 >= 1.0f) * 0x3f800000 );
  fVar9 = BITCAST(float,BITCAST(int,fVar9) * (uint)(fVar9 < 1.0f) | (uint)(fVar9 >= 1.0f) * 0x3f800000 );
  fVar3 = AP_F4((sam__p->m_direction).m_Vector)[1];
  fVar4 = AP_F4((sam__p->m_direction).m_Vector)[2];
  fVar5 = AP_F4((sam__p->m_direction).m_Vector)[3];
  AP_F4((this->m_direction).m_Vector)[0] = AP_F4((sam__p->m_direction).m_Vector)[0];
  AP_F4((this->m_direction).m_Vector)[1] = fVar3;
  AP_F4((this->m_direction).m_Vector)[2] = fVar4;
  AP_F4((this->m_direction).m_Vector)[3] = fVar5;
  (this->m_colour).g =
       (uint8_t)(int)(BITCAST(float,BITCAST(int,fVar7) * (uint)(0.0f < fVar7)) * 255.0f);
  (this->m_colour).b =
       (uint8_t)(int)(BITCAST(float,BITCAST(int,fVar9) * (uint)(0.0f < fVar9)) * 255.0f);
  (this->m_colour).r =
       (uint8_t)(int)(BITCAST(float,BITCAST(int,fVar6) * (uint)(0.0f < fVar6)) * 255.0f);
  (this->m_colour).a =
       (uint8_t)(int)(BITCAST(float,BITCAST(int,fVar8) * (uint)(0.0f < fVar8)) * 255.0f);
  GVar1 = (sam__p->m_grid_location).m_y;
  GVar2 = (sam__p->m_grid_location).m_z;
  (this->m_grid_location).m_x = (sam__p->m_grid_location).m_x;
  (this->m_grid_location).m_y = GVar1;
  (this->m_grid_location).m_z = GVar2;
  this->m_intensity = sam__p->m_intensity;
  this->m_is_valid = sam__p->m_is_valid;
  return *(this);
}

