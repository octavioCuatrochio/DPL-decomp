// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Shared-All/Source/CrossPlatform/AI/Vector/AIVector.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-All/Source/CrossPlatform/AI/Vector/AIVector.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38e670 AIVector3FloatClass::length
float AIVector3FloatClass::length() {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector3FloatClass &rhs;
  return SQRT(this->m_x * this->m_x + this->m_y * this->m_y + this->m_z * this->m_z);
}

// 0x38f388 AIVector2FloatClass::length
float AIVector2FloatClass::length() {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector2FloatClass &rhs;
  return SQRT(this->m_s * this->m_s + this->m_t * this->m_t);
}

