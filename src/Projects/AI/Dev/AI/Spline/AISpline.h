// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/AI/Dev/AI/Spline/AISpline.h
// Bodies: python3 -I tools/agent.py body Projects/AI/Dev/AI/Spline/AISpline.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a1d08 AI::Spline::LineClass::LineClass
AI__Spline__LineClass::AI__Spline__LineClass(struct MAq &orientation, float length) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  float orientation_w;
  
  this->m_orientationX = AP_F4(orientation.m_Quaternion)[0];
  this->m_orientationY = AP_F4(orientation.m_Quaternion)[1] + 0.0f;
  this->m_orientationZ = AP_F4(orientation.m_Quaternion)[2] + 0.0f;
  orientation_w = AP_F4(orientation.m_Quaternion)[3];
  this->m_length = length;
  this->m_orientationW = orientation_w + 0.0f;
}

