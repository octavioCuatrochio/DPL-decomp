// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Ai/AIHelicopter/AIHelicopter.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/AIHelicopter/AIHelicopter.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3968d8 AIHelicopterClass::SFXRenderingPriority
eVehiclePriority AIHelicopterClass::SFXRenderingPriority() {
  return eVehicleControlCopAI;
}

// 0x3968e0 AIHelicopterClass::GetPosition
struct MAv4 AIHelicopterClass::GetPosition() {
  return AP_VEC<MAv4>(*&(this->m_v4Position).m_Vector);
}

// 0x3968e8 AIHelicopterClass::GetVelocity
struct MAv4 AIHelicopterClass::GetVelocity() {
  return AP_VEC<MAv4>(*&(this->m_v4Velocity).m_Vector);
}

// 0x3968f0 AIHelicopterClass::GetSpeed
MAreal AIHelicopterClass::GetSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  float v4Velocity_x;
  float v4Velocity_y;
  float v4Velocity_z;
  float v4Velocity_w;
  
  v4Velocity_x = AP_F4((this->m_v4Velocity).m_Vector)[0];
  v4Velocity_y = AP_F4((this->m_v4Velocity).m_Vector)[1];
  v4Velocity_z = AP_F4((this->m_v4Velocity).m_Vector)[2];
  v4Velocity_w = AP_F4((this->m_v4Velocity).m_Vector)[3];
  return SQRT(v4Velocity_x * v4Velocity_x + v4Velocity_y * v4Velocity_y + v4Velocity_z * v4Velocity_z + v4Velocity_w * v4Velocity_w);
}

// 0x396920 AIHelicopterClass::GetHeadingVector
struct MAv4 AIHelicopterClass::GetHeadingVector() {
  return AP_VEC<MAv4>(*&(this->m_v4Tangent).m_Vector);
}

// 0x396928 AIHelicopterClass::GetHeading
MAreal AIHelicopterClass::GetHeading() {
  MAreal MVar1;
  
  MVar1 = maATan2(AP_F4((this->m_v4Heading).m_Vector)[0],AP_F4((this->m_v4Heading).m_Vector)[2]);
  return MVar1;
}

// 0x396970 AIHelicopterClass::GetMatrix
struct MAm4 AIHelicopterClass::GetMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 worldTransformationMatrix;
	MAm4 worldTransformationMatrix;
	worldTransformationMatrix.m_Matrix.col[0] = m_v4Normal.m_Vector;
	worldTransformationMatrix.m_Matrix.col[1] = m_v4Binormal.m_Vector;
	worldTransformationMatrix.m_Matrix.col[2] = m_v4Tangent.m_Vector;
	MAv4 position = this->GetPosition();  // virtual call (vtable[3])
	worldTransformationMatrix.m_Matrix.col[3] = position.m_Vector;
	return worldTransformationMatrix;
}

// 0x3969e8 AIHelicopterClass::movingObjectWidth
float AIHelicopterClass::movingObjectWidth() {
  return AP_F4((this->m_v3Size).m_Vector)[0];
}

// 0x3969f0 AIHelicopterClass::movingObjectLength
float AIHelicopterClass::movingObjectLength() {
  return AP_F4((this->m_v3Size).m_Vector)[2];
}

// 0x3969f8 AIHelicopterClass::movingObjectHeight
float AIHelicopterClass::movingObjectHeight() {
  return AP_F4((this->m_v3Size).m_Vector)[1];
}

// 0x396a00 AIHelicopterClass::GetBoundingRadius
MAreal AIHelicopterClass::GetBoundingRadius() {
  return ((this->m_piVehicleSpecification).m_pPointer)->m_BoundingRadius;
}

// 0x396a18 AIHelicopterClass::GetDamage
MAreal AIHelicopterClass::GetDamage() {
  return this->m_rDamage;
}

