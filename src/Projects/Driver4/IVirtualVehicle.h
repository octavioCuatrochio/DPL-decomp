// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/IVirtualVehicle.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/IVirtualVehicle.h
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x395c68 CVirtualVehicle::CVirtualVehicle
CVirtualVehicle::CVirtualVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;

  AP_SET4((this->m_Velocity).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_fHeading = 0.0f;
  this->m_bIsSafeToDevirtualise4 = true;
  AP_SET4((this->m_Position).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_bIsSafeToDevirtualise = true;
  this->m_bIsSafeToDevirtualise2 = true;
  this->m_bIsSafeToDevirtualise3 = true;
}

// 0x395cb0 CVirtualVehicle::~CVirtualVehicle
CVirtualVehicle::~CVirtualVehicle() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x395ce0 CVirtualVehicle::GetHeading
MAreal CVirtualVehicle::GetHeading() {
  return this->m_fHeading;
}

// 0x395ce8 CVirtualVehicle::GetHeadingVector
struct MAv4 CVirtualVehicle::GetHeadingVector() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  float x;
  float y;
  float z;
  MAv4 result;
  float w;
  float invLength;
  
  result.m_Vector = *&(this->m_Velocity).m_Vector;
  x = AP_F4(result.m_Vector)[0];
  y = AP_F4(result.m_Vector)[1];
  z = AP_F4(result.m_Vector)[2];
  w = AP_F4(result.m_Vector)[3];
  if (9.9999994e-11f /* 0x2edbe6fe */ <= x * x + y * y + z * z + w * w) {
    invLength = vu0_rsqrt(1.0f, x * x + y * y + z * z + w * w);
    AP_F4(result.m_Vector)[1] = y * invLength;
    AP_F4(result.m_Vector)[0] = x * invLength;
    AP_F4(result.m_Vector)[2] = z * invLength;
    AP_F4(result.m_Vector)[3] = w * invLength;
  }
  return AP_VEC<MAv4>(result.m_Vector);
}

// 0x395d60 CVirtualVehicle::GetSpeed
MAreal CVirtualVehicle::GetSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  float Velocity_x;
  float Velocity_y;
  float Velocity_z;
  float Velocity_w;
  
  Velocity_x = AP_F4((this->m_Velocity).m_Vector)[0];
  Velocity_y = AP_F4((this->m_Velocity).m_Vector)[1];
  Velocity_z = AP_F4((this->m_Velocity).m_Vector)[2];
  Velocity_w = AP_F4((this->m_Velocity).m_Vector)[3];
  return SQRT(Velocity_x * Velocity_x + Velocity_y * Velocity_y + Velocity_z * Velocity_z + Velocity_w * Velocity_w);
}

// 0x395d90 CVirtualVehicle::GetVelocity
struct MAv4 CVirtualVehicle::GetVelocity() {
  return AP_VEC<MAv4>(*&(this->m_Velocity).m_Vector);
}

// 0x395d98 CVirtualVehicle::GetTopSpeed
MAreal CVirtualVehicle::GetTopSpeed() {
  return 0.0f;
}

// 0x395da8 CVirtualVehicle::GetBoundingRadius
MAreal CVirtualVehicle::GetBoundingRadius() {
  return 0.0f;
}

// 0x395db8 CVirtualVehicle::movingObjectWidth
float CVirtualVehicle::movingObjectWidth() {
  return 0.0f;
}

// 0x395dc8 CVirtualVehicle::movingObjectLength
float CVirtualVehicle::movingObjectLength() {
  return 0.0f;
}

// 0x395dd8 CVirtualVehicle::movingObjectHeight
float CVirtualVehicle::movingObjectHeight() {
  return 0.0f;
}

// 0x395de8 CVirtualVehicle::GetMatrix
struct MAm4 CVirtualVehicle::GetMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 temp;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float Position_x;
  float Position_y;
  float Position_z;
  float Position_w;
  
  Position_x = AP_F4((this->m_Position).m_Vector)[0];
  Position_y = AP_F4((this->m_Position).m_Vector)[1];
  Position_z = AP_F4((this->m_Position).m_Vector)[2];
  Position_w = AP_F4((this->m_Position).m_Vector)[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], Position_x, Position_y, Position_z, Position_w);
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  return __ret;
}

// 0x395e40 CVirtualVehicle::GetPosition
struct MAv4 CVirtualVehicle::GetPosition() {
  return AP_VEC<MAv4>(*&(this->m_Position).m_Vector);
}

// 0x395e48 CVirtualVehicle::SetPosition
void CVirtualVehicle::SetPosition(struct MAv4 &v4position) {
  float v4position_y;
  float v4position_z;
  float v4position_w;
  
  v4position_y = AP_F4(v4position.m_Vector)[1];
  v4position_z = AP_F4(v4position.m_Vector)[2];
  v4position_w = AP_F4(v4position.m_Vector)[3];
  AP_SET4((this->m_Position).m_Vector, AP_F4(v4position.m_Vector)[0], v4position_y, v4position_z, v4position_w);
  return;
}

// 0x395e58 CVirtualVehicle::SetVelocity
void CVirtualVehicle::SetVelocity(struct MAv4 &v4velocity) {
  float v4velocity_y;
  float v4velocity_z;
  float v4velocity_w;
  
  v4velocity_y = AP_F4(v4velocity.m_Vector)[1];
  v4velocity_z = AP_F4(v4velocity.m_Vector)[2];
  v4velocity_w = AP_F4(v4velocity.m_Vector)[3];
  AP_SET4((this->m_Velocity).m_Vector, AP_F4(v4velocity.m_Vector)[0], v4velocity_y, v4velocity_z, v4velocity_w);
  return;
}

// 0x395e68 CVirtualVehicle::SetHeading
void CVirtualVehicle::SetHeading(MAreal fHeading) {
  this->m_fHeading = fHeading;
  return;
}

// 0x395e70 CVirtualVehicle::SetIsSafeToDevirtualise
void CVirtualVehicle::SetIsSafeToDevirtualise(bool inIsSafe) {
  this->m_bIsSafeToDevirtualise = inIsSafe;
  return;
}

// 0x395e78 CVirtualVehicle::GetIsSafeToDevirtualise
bool CVirtualVehicle::GetIsSafeToDevirtualise() {
  return this->m_bIsSafeToDevirtualise;
}

// 0x395e80 CVirtualVehicle::SetIsSafeToDevirtualise2
void CVirtualVehicle::SetIsSafeToDevirtualise2(bool inIsSafe) {
  this->m_bIsSafeToDevirtualise2 = inIsSafe;
  return;
}

// 0x395e88 CVirtualVehicle::GetIsSafeToDevirtualise2
bool CVirtualVehicle::GetIsSafeToDevirtualise2() {
  return this->m_bIsSafeToDevirtualise2;
}

// 0x395e90 CVirtualVehicle::SetIsSafeToDevirtualise3
void CVirtualVehicle::SetIsSafeToDevirtualise3(bool inIsSafe) {
  this->m_bIsSafeToDevirtualise3 = inIsSafe;
  return;
}

// 0x395e98 CVirtualVehicle::GetIsSafeToDevirtualise3
bool CVirtualVehicle::GetIsSafeToDevirtualise3() {
  return this->m_bIsSafeToDevirtualise3;
}

// 0x395ea0 CVirtualVehicle::SetIsSafeToDevirtualise4
void CVirtualVehicle::SetIsSafeToDevirtualise4(bool inIsSafe) {
  this->m_bIsSafeToDevirtualise4 = inIsSafe;
  return;
}

// 0x395ea8 CVirtualVehicle::GetIsSafeToDevirtualise4
bool CVirtualVehicle::GetIsSafeToDevirtualise4() {
  return this->m_bIsSafeToDevirtualise4;
}

// 0x395eb0 CVirtualVehicle::GetDamageBufferPtr
void *CVirtualVehicle::GetDamageBufferPtr() {
  return this->m_ui8DamageBuffer;
}

