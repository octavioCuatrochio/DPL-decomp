// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/AnimatedObjects/AnimObjectComponent.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/AnimatedObjects/AnimObjectComponent.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x283ae8 anim_obj::Component::Step
struct MAv3 anim_obj__Component::Step(uint32_t steps_elapsed) {
	// locals in the PS2 build (incl. inlined callees):
	// float anim_time;
	// float result;
	// int128_t vec1;
	// MAreal s;
	// MAreal dummy;
	struct MAv3 result;
	float *r = AP_F4(result.m_Vector);
	r[0] = r[1] = r[2] = r[3] = 0.0f;
	if (this->m_max_time < vu0_from_bits(0x3727c5acu)) {
		return MAv3Zero;
	}
	this->m_time = this->m_time + this->m_multiplier * (float)steps_elapsed * vu0_from_bits(0x3c088889u);
	float anim_time = NormaliseTime();
	float factor = anim_time;
	if (this->m_motion == EMotion_Smooth) {
		factor = vu0_cos(anim_time * vu0_from_bits(0x40490fdbu)) * -0.5f + 0.5f;
	}
	const float *d = AP_F4(this->m_displacement.m_Vector);
	r[0] = d[0] * factor;
	r[1] = d[1] * factor;
	r[2] = d[2] * factor;
	return result;
}

// 0x283c10 anim_obj::Component::NormaliseTime
float anim_obj__Component::NormaliseTime() {
	// locals in the PS2 build (incl. inlined callees):
	// float anim_time;
	// MAreal x;
	// MAreal y;
  EType__80_11932 type2;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar4 = this->m_max_time;
  if (fVar4 < 1e-05f) {
    fVar2 = 0.0f;
  }
  else {
    type2 = this->m_type;
    if (type2 == EType_PingPongContinuous) {
      fVar2 = this->m_time;
      if (fVar2 < 0.0f) {
        fVar4 = fmodf(fVar2,fVar4);
        this->m_time = this->m_max_time + fVar4;
        fVar2 = this->m_time;
        fVar4 = this->m_max_time;
      }
      else {
        fVar4 = this->m_max_time;
      }
      if (fVar4 < fVar2) {
        fVar4 = fmodf(fVar2,fVar4);
        this->m_time = fVar4;
        fVar4 = this->m_max_time;
      }
      else {
        fVar4 = this->m_max_time;
      }
      fVar4 = this->m_time / fVar4;
      fVar2 = fVar4 + fVar4;
      if (0.5f <= fVar4) {
        fVar2 = 2.0f - fVar2;
      }
    }
    else if ((int)type2 < 2) {
      fVar2 = 0.0f;
      if (type2 == EType_Triggered) {
        fVar2 = this->m_time;
        fVar3 = BITCAST(float,BITCAST(int,fVar2) * (uint)(fVar2 < fVar4) | BITCAST(int,fVar4) * (uint)(fVar2 >= fVar4));
        fVar3 = BITCAST(float,BITCAST(int,fVar3) * (uint)(0.0f < fVar3));
        fVar2 = fVar3 / fVar4;
        this->m_time = fVar3;
      }
    }
    else {
      fVar2 = 0.0f;
      if (type2 == EType_Continuous) {
        fVar2 = this->m_time;
        if (fVar2 < 0.0f) {
          fVar4 = fmodf(fVar2,fVar4);
          this->m_time = this->m_max_time + fVar4;
          fVar2 = this->m_time;
          fVar4 = this->m_max_time;
        }
        else {
          fVar4 = this->m_max_time;
        }
        if (fVar4 < fVar2) {
          fVar4 = fmodf(fVar2,fVar4);
          this->m_time = fVar4;
          fVar2 = this->m_max_time;
        }
        else {
          fVar2 = this->m_max_time;
        }
        fVar2 = this->m_time / fVar2;
      }
    }
  }
  return fVar2;
}

// 0x283de8 anim_obj::Component::Reset
void anim_obj__Component::Reset() {
  this->m_max_time = 0.0f;
  return;
}

