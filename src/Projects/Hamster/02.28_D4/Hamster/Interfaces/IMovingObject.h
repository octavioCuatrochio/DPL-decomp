// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Hamster/02.28_D4/Hamster/Interfaces/IMovingObject.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Interfaces/IMovingObject.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x38b798 IMovingObject::GetTopSpeed
MAreal IMovingObject::GetTopSpeed() {
  return 0.0f;
}

// 0x397550 IMovingObject::GetHeading
MAreal IMovingObject::GetHeading() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 fHeadingVector;
  MAv4 headingVector;
  MAreal maATan22;
  
  headingVector = (this)->GetHeadingVector();
  maATan22 = maATan2(AP_F4(headingVector.m_Vector)[0],AP_F4(headingVector.m_Vector)[2]);
  return maATan22;
}

// 0x397588 IMovingObject::GetHeadingVector
struct MAv4 IMovingObject::GetHeadingVector() {
	// PS2: fHeading = this->GetHeading() (virtual, vtable slot 0x2c, this + delta).
	// Result lanes: x = sin(fHeading), y = 0, z = cos(fHeading), w = 0 (the VU0 sin/cos microprograms).
	float fHeading = this->GetHeading();
	MAv4 result;
	AP_SET4(result.m_Vector, vu0_sin(fHeading), 0.0f, vu0_cos(fHeading), 0.0f);
	return result;
}

// 0x3975e0 IMovingObject::GetBoundingRadius
MAreal IMovingObject::GetBoundingRadius() {
  return 0.0f;
}

