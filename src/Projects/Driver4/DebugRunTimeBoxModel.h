// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/DebugRunTimeBoxModel.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/DebugRunTimeBoxModel.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39a798 DebugBox::DebugBox
DebugBox::DebugBox(float fXWidth, float fYHeight, float fZLength) {
	// PS2: 6 faces x 4 verts of trivial MAv4 default constructors (empty count-down loops).
  this->m_fXWidth = fXWidth;
  this->m_fYHeight = fYHeight;
  this->m_fZLength = fZLength;
  this->SetVerts(fXWidth, fYHeight, fZLength);
}

// 0x39a820 DebugBox::SetPoints
void DebugBox::SetPoints(float fLowX, float fLowY, float fLowZ, float fHighX, float fHighY, float fHighZ) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
  AP_SET4(this->m_Faces[5].m_Verts[3].m_Vector, fHighX, fLowY, fHighZ, 1.0f);
  this->m_fXWidth = fHighX - fLowX;
  this->m_fYHeight = fHighY - fLowY;
  this->m_fZLength = fHighZ - fLowZ;
  AP_SET4(this->m_Faces[4].m_Verts[0].m_Vector, fLowX, fHighY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[4].m_Verts[1].m_Vector, fLowX, fHighY, fHighZ, 1.0f);
  AP_SET4(this->m_Faces[4].m_Verts[2].m_Vector, fHighX, fHighY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[4].m_Verts[3].m_Vector, fHighX, fHighY, fHighZ, 1.0f);
  AP_SET4(this->m_Faces[5].m_Verts[0].m_Vector, fLowX, fLowY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[5].m_Verts[1].m_Vector, fLowX, fLowY, fHighZ, 1.0f);
  AP_SET4(this->m_Faces[5].m_Verts[2].m_Vector, fHighX, fLowY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[0].m_Verts[0].m_Vector, fLowX, fLowY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[0].m_Verts[1].m_Vector, fLowX, fHighY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[0].m_Verts[2].m_Vector, fHighX, fLowY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[0].m_Verts[3].m_Vector, fHighX, fHighY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[1].m_Verts[0].m_Vector, fLowX, fLowY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[1].m_Verts[1].m_Vector, fLowX, fHighY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[1].m_Verts[2].m_Vector, fLowX, fLowY, fHighZ, 1.0f);
  AP_SET4(this->m_Faces[1].m_Verts[3].m_Vector, fLowX, fHighY, fHighZ, 1.0f);
  AP_SET4(this->m_Faces[2].m_Verts[0].m_Vector, fLowX, fLowY, fHighZ, 1.0f);
  AP_SET4(this->m_Faces[2].m_Verts[1].m_Vector, fLowX, fHighY, fHighZ, 1.0f);
  AP_SET4(this->m_Faces[2].m_Verts[2].m_Vector, fHighX, fLowY, fHighZ, 1.0f);
  AP_SET4(this->m_Faces[2].m_Verts[3].m_Vector, fHighX, fHighY, fHighZ, 1.0f);
  AP_SET4(this->m_Faces[3].m_Verts[0].m_Vector, fHighX, fLowY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[3].m_Verts[1].m_Vector, fHighX, fHighY, fLowZ, 1.0f);
  AP_SET4(this->m_Faces[3].m_Verts[2].m_Vector, fHighX, fLowY, fHighZ, 1.0f);
  AP_SET4(this->m_Faces[3].m_Verts[3].m_Vector, fHighX, fHighY, fHighZ, 1.0f);
  return;
}

// 0x39a8f0 DebugBox::SetVerts
void DebugBox::SetVerts(float fXWidth, float fYHeight, float fZLength) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  
  float halfZ = fZLength * 0.5f;
  float halfX = fXWidth * 0.5f;
  float halfY = fYHeight * 0.5f;
  float negHalfX = -halfX;
  float negHalfZ = -halfZ;
  float negHalfY = -halfY;
  AP_SET4(this->m_Faces[4].m_Verts[2].m_Vector, halfX, halfY, halfZ, 1.0f);
  AP_SET4(this->m_Faces[4].m_Verts[3].m_Vector, halfX, halfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[0].m_Verts[3].m_Vector, halfX, halfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[5].m_Verts[3].m_Vector, halfX, negHalfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[4].m_Verts[0].m_Vector, negHalfX, halfY, halfZ, 1.0f);
  AP_SET4(this->m_Faces[4].m_Verts[1].m_Vector, negHalfX, halfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[5].m_Verts[0].m_Vector, negHalfX, negHalfY, halfZ, 1.0f);
  AP_SET4(this->m_Faces[5].m_Verts[1].m_Vector, negHalfX, negHalfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[5].m_Verts[2].m_Vector, halfX, negHalfY, halfZ, 1.0f);
  AP_SET4(this->m_Faces[0].m_Verts[0].m_Vector, negHalfX, negHalfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[0].m_Verts[1].m_Vector, negHalfX, halfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[0].m_Verts[2].m_Vector, halfX, negHalfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[1].m_Verts[0].m_Vector, negHalfX, negHalfY, halfZ, 1.0f);
  AP_SET4(this->m_Faces[1].m_Verts[1].m_Vector, negHalfX, halfY, halfZ, 1.0f);
  AP_SET4(this->m_Faces[1].m_Verts[2].m_Vector, halfX, negHalfY, halfZ, 1.0f);
  AP_SET4(this->m_Faces[1].m_Verts[3].m_Vector, halfX, halfY, halfZ, 1.0f);
  AP_SET4(this->m_Faces[2].m_Verts[0].m_Vector, negHalfX, negHalfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[2].m_Verts[1].m_Vector, negHalfX, negHalfY, halfZ, 1.0f);
  AP_SET4(this->m_Faces[2].m_Verts[2].m_Vector, negHalfX, halfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[2].m_Verts[3].m_Vector, negHalfX, halfY, halfZ, 1.0f);
  AP_SET4(this->m_Faces[3].m_Verts[0].m_Vector, halfX, negHalfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[3].m_Verts[1].m_Vector, halfX, negHalfY, halfZ, 1.0f);
  AP_SET4(this->m_Faces[3].m_Verts[2].m_Vector, halfX, halfY, negHalfZ, 1.0f);
  AP_SET4(this->m_Faces[3].m_Verts[3].m_Vector, halfX, halfY, halfZ, 1.0f);
  return;
}

