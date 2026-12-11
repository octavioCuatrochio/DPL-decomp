// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Life/SpoolableMissionObject.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/SpoolableMissionObject.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a2ad8 CSpoolableMissionObject::~CSpoolableMissionObject
CSpoolableMissionObject::~CSpoolableMissionObject() {
	// empty in original: only the vtable reset to IInterface and the deleting-destructor
	// `__in_chrg & 1 -> delete`, both done by C++.
}

// 0x3a2b08 CSpoolableMissionObject::GetPosition
struct MAv4 CSpoolableMissionObject::GetPosition() {
	// Hand-written from the asm (0x3a2b08): the override moving object's position, else the last
	// known position.
	SDependentObjectReference r = this->m_ref;
	SPositionalStuff &ps = r.list->m_positional;
	if (ps.piOverrideMovingObject != nullptr) {
		return ps.piOverrideMovingObject->GetPosition();
	}
	return ps.v4LastKnownPosition;
}

// 0x3a2b60 CSpoolableMissionObject::GetHeading
MAreal CSpoolableMissionObject::GetHeading() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  IMovingObject *pIVar1;
  MAreal MVar2;
  SDependentObjectReference r;
  
  r.list = (this->m_ref).list;
  pIVar1 = ((r.list)->m_positional).piOverrideMovingObject;
  if (pIVar1 == nullptr) {
    MVar2 = ((r.list)->m_positional).fLastKnownHeading;
  }
  else {
    MVar2 = (pIVar1)->GetHeading();
  }
  return MVar2;
}

// 0x3a2bb8 CSpoolableMissionObject::GetHeadingVector
struct MAv4 CSpoolableMissionObject::GetHeadingVector() {
	// Hand-written from the asm (0x3a2bb8): the override moving object's heading vector, else
	// (sin h, 0, cos h, 0) of the last known heading (VU0 table sine/cosine).
	SDependentObjectReference r = this->m_ref;
	SPositionalStuff &ps = r.list->m_positional;
	if (ps.piOverrideMovingObject != nullptr) {
		return ps.piOverrideMovingObject->GetHeadingVector();
	}
	float h = ps.fLastKnownHeading;
	MAv4 v;
	float *f = AP_F4(v.m_Vector);
	f[0] = vu0_sin(h);
	f[1] = 0.0f;
	f[2] = vu0_cos(h);
	f[3] = 0.0f;
	return v;
}

// 0x3a2c38 CSpoolableMissionObject::GetVelocity
struct MAv4 CSpoolableMissionObject::GetVelocity() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
	// uint128_t t1;
	// uint128_t t2;
  IMovingObject *pIVar1;
  MAv4 MVar2;
  SDependentObjectReference r;
  
  r.list = (this->m_ref).list;
  pIVar1 = ((r.list)->m_positional).piOverrideMovingObject;
  if (pIVar1 == (IMovingObject *)0x0) {
    { unsigned __int128 ap_v = (ZEXT816(0)); memcpy((void *)&(MVar2.m_Vector), &ap_v, 16); }
  }
  else {
    MVar2 = (pIVar1)->GetVelocity();
  }
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x3a2c98 CSpoolableMissionObject::GetMatrix
struct MAm4 CSpoolableMissionObject::GetMatrix() {
	// Hand-written from the asm (0x3a2c98): the override moving object's matrix, else identity at
	// the last known position.
	SDependentObjectReference r = this->m_ref;
	IMovingObject *o = r.list->m_positional.piOverrideMovingObject;
	if (o != nullptr) {
		return o->GetMatrix();
	}
	MAm4 m4;
	for (int c = 0; c < 4; c++) {
		float *col = AP_F4(m4.m_Matrix.col[c]);
		for (int k = 0; k < 4; k++) {
			col[k] = c == k ? 1.0f : 0.0f;
		}
	}
	SDependentObjectReference r2 = this->m_ref;
	SPositionalStuff &ps = r2.list->m_positional;
	if (ps.piOverrideMovingObject != nullptr) {
		MAv4 p = ps.piOverrideMovingObject->GetPosition();
		m4.m_Matrix.col[3] = p.m_Vector;
	} else {
		m4.m_Matrix.col[3] = ps.v4LastKnownPosition.m_Vector;
	}
	return m4;
}

// 0x3a2d98 CSpoolableMissionObject::GetSpeed
MAreal CSpoolableMissionObject::GetSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  IMovingObject *pIVar1;
  MAreal MVar2;
  SDependentObjectReference r;
  
  r.list = (this->m_ref).list;
  pIVar1 = ((r.list)->m_positional).piOverrideMovingObject;
  if (pIVar1 == nullptr) {
    MVar2 = 0.0f;
  }
  else {
    MVar2 = (pIVar1)->GetSpeed();
  }
  return MVar2;
}

// 0x3a2de8 CSpoolableMissionObject::GetBoundingRadius
MAreal CSpoolableMissionObject::GetBoundingRadius() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  IMovingObject *pIVar1;
  MAreal MVar2;
  SDependentObjectReference r;
  
  r.list = (this->m_ref).list;
  pIVar1 = ((r.list)->m_positional).piOverrideMovingObject;
  if (pIVar1 == nullptr) {
    MVar2 = 0.0f;
  }
  else {
    MVar2 = (pIVar1)->GetBoundingRadius();
  }
  return MVar2;
}

// 0x3a2e38 CSpoolableMissionObject::movingObjectWidth
float CSpoolableMissionObject::movingObjectWidth() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  IMovingObject *pIVar1;
  float fVar2;
  SDependentObjectReference r;
  
  r.list = (this->m_ref).list;
  pIVar1 = ((r.list)->m_positional).piOverrideMovingObject;
  if (pIVar1 == nullptr) {
    fVar2 = 0.0f;
  }
  else {
    fVar2 = (pIVar1)->movingObjectWidth();
  }
  return fVar2;
}

// 0x3a2e88 CSpoolableMissionObject::movingObjectLength
float CSpoolableMissionObject::movingObjectLength() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  IMovingObject *pIVar1;
  float fVar2;
  SDependentObjectReference r;
  
  r.list = (this->m_ref).list;
  pIVar1 = ((r.list)->m_positional).piOverrideMovingObject;
  if (pIVar1 == nullptr) {
    fVar2 = 0.0f;
  }
  else {
    fVar2 = (pIVar1)->movingObjectLength();
  }
  return fVar2;
}

// 0x3a2ed8 CSpoolableMissionObject::movingObjectHeight
float CSpoolableMissionObject::movingObjectHeight() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDependentObjectReference r;
  IMovingObject *pIVar1;
  float fVar2;
  SDependentObjectReference r;
  
  r.list = (this->m_ref).list;
  pIVar1 = ((r.list)->m_positional).piOverrideMovingObject;
  if (pIVar1 == nullptr) {
    fVar2 = 0.0f;
  }
  else {
    fVar2 = (pIVar1)->movingObjectHeight();
  }
  return fVar2;
}

