// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Instances/CLifeInstance_Area.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Instances/CLifeInstance_Area.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x19ba80 CLifeInstance_Area::GetPosition
struct MAv4 CLifeInstance_Area::GetPosition() {
	ILifeActor *piAttachedTo = (this->m_piAttachedTo).m_pPointer;
	MAv4 v4WorldPos = this->m_v4Position;
	if (piAttachedTo != nullptr) {
		CAutoPtr_IQueryActorInterface_int_ queryInterface = piAttachedTo->QueryInterface(EActorInterface_MovingObject);
		IMovingObject *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(queryInterface.m_pPointer);
		if (piMovingObject != nullptr) {
			MAm4 matrix = piMovingObject->GetMatrix();
			float *pos = AP_F4(v4WorldPos.m_Vector);
			float *col0 = AP_F4(matrix.m_Matrix.col[0]);
			float *col1 = AP_F4(matrix.m_Matrix.col[1]);
			float *col2 = AP_F4(matrix.m_Matrix.col[2]);
			float *col3 = AP_F4(matrix.m_Matrix.col[3]);
			float x = pos[0], y = pos[1], z = pos[2], w = pos[3];
			pos[0] = col0[0] * x + col1[0] * y + col2[0] * z + col3[0] * w;
			pos[1] = col0[1] * x + col1[1] * y + col2[1] * z + col3[1] * w;
			pos[2] = col0[2] * x + col1[2] * y + col2[2] * z + col3[2] * w;
			pos[3] = col0[3] * x + col1[3] * y + col2[3] * z + col3[3] * w;
		}
	}
	return v4WorldPos;
}

// 0x19bb18 CLifeInstance_Area::GetSpeed
MAreal CLifeInstance_Area::GetSpeed() {
	ILifeActor *piAttachedTo = (this->m_piAttachedTo).m_pPointer;
	if (piAttachedTo != nullptr) {
		CAutoPtr_IQueryActorInterface_int_ queryInterface = piAttachedTo->QueryInterface(EActorInterface_MovingObject);
		IMovingObject *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(queryInterface.m_pPointer);
		if (piMovingObject != nullptr) {
			return piMovingObject->GetSpeed();
		}
	}
	return 0.0f;
}

// 0x19bb88 CLifeInstance_Area::GetVelocity
struct MAv4 CLifeInstance_Area::GetVelocity() {
	MAv4 velocity;
	AP_SET4(velocity.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	ILifeActor *piAttachedTo = (this->m_piAttachedTo).m_pPointer;
	if (piAttachedTo != nullptr) {
		CAutoPtr_IQueryActorInterface_int_ queryInterface = piAttachedTo->QueryInterface(EActorInterface_MovingObject);
		IMovingObject *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(queryInterface.m_pPointer);
		if (piMovingObject != nullptr) {
			velocity = piMovingObject->GetVelocity();
		}
	}
	return velocity;
}

// 0x19bc10 CLifeInstance_Area::GetHeading
MAreal CLifeInstance_Area::GetHeading() {
	ILifeActor *piAttachedTo = (this->m_piAttachedTo).m_pPointer;
	if (piAttachedTo != nullptr) {
		CAutoPtr_IQueryActorInterface_int_ queryInterface = piAttachedTo->QueryInterface(EActorInterface_MovingObject);
		IMovingObject *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(queryInterface.m_pPointer);
		if (piMovingObject != nullptr) {
			return piMovingObject->GetHeading();
		}
	}
	return 0.0f;
}

// 0x19bc78 CLifeInstance_Area::GetMatrix
struct MAm4 CLifeInstance_Area::GetMatrix() {
	static const float identity[16] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
	MAm4 m4Matrix;
	memcpy(&m4Matrix, identity, sizeof(m4Matrix));
	ILifeActor *piAttachedTo = (this->m_piAttachedTo).m_pPointer;
	if (piAttachedTo != nullptr) {
		CAutoPtr_IQueryActorInterface_int_ queryInterface = piAttachedTo->QueryInterface(EActorInterface_MovingObject);
		IMovingObject *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(queryInterface.m_pPointer);
		if (piMovingObject != nullptr) {
			m4Matrix = piMovingObject->GetMatrix();
		}
	}
	return m4Matrix;
}

// 0x19bd58 CLifeInstance_Area::GetDistanceFrom
float CLifeInstance_Area::GetDistanceFrom(struct MAv4 &v4Position) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4WorldPos;
	// float dx;
	// float dz;
	// MAreal result;
	// MAreal x;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
  MAv4 position;
  float fVar2;
  float fVar3;
  
  position = this->GetPosition();
  if (this->m_eType == EAreaType_Radius) {
    fVar2 = AP_F4(position.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
    fVar3 = AP_F4(position.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
    fVar2 = SQRT(fVar3 * fVar3 + 0.0f + fVar2 * fVar2 + 1.0f) - this->m_fRadius;
  }
  else {
    fVar2 = 0.0f;
  }
  return fVar2;
}

// 0x19be68 CLifeInstance_Area::Create
void CLifeInstance_Area::Create() {
  return;
}

// 0x19be70 CLifeInstance_Area::Delete
void CLifeInstance_Area::Delete() {
  return;
}

// 0x19be78 CLifeInstance_Area::GetBoundingRadius
MAreal CLifeInstance_Area::GetBoundingRadius() {
  return this->m_fRadius;
}

// 0x19be80 CLifeInstance_Area::movingObjectHeight
float CLifeInstance_Area::movingObjectHeight() {
  return this->m_fRadius + this->m_fRadius;
}

// 0x19be90 CLifeInstance_Area::movingObjectLength
float CLifeInstance_Area::movingObjectLength() {
  return this->m_fRadius + this->m_fRadius;
}

// 0x19bea0 CLifeInstance_Area::movingObjectWidth
float CLifeInstance_Area::movingObjectWidth() {
  return this->m_fRadius + this->m_fRadius;
}

// 0x19beb0 CLifeInstance_Area::Initialise
struct CAutoPtr_IZoneInstance_int_ CLifeInstance_Area::Initialise(struct CAutoPtr_ILifeActor_int_ piAttachedTo, float fRadius) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeInstance_Area *pToCopy;
	// struct CLifeInstance_Area *from;
	// struct CLifeInstance_Area *p;
	// struct IZoneInstance *from;
  (this->m_piAttachedTo).m_pPointer = piAttachedTo.m_pPointer;
  this->m_fRadius = fRadius;
  return CAutoPtr_IZoneInstance_int_{(decltype(CAutoPtr_IZoneInstance_int_::m_pPointer))((IZoneInstance *)this)};
}

// 0x19bec0 CLifeInstance_Area::Inside
bool CLifeInstance_Area::Inside(struct MAv4 &v4Position) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4WorldPos;
	// float dx;
	// float dz;
	// MAreal result;
  bool bVar1;
  MAv4 position;
  float fVar3;
  float fVar4;
  
  position = this->GetPosition();
  if (this->m_eType == EAreaType_Radius) {
    fVar4 = AP_F4(position.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
    fVar3 = AP_F4(position.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
    bVar1 = true;
    if (this->m_fRadius * this->m_fRadius <= fVar3 * fVar3 + fVar4 * fVar4) {
      bVar1 = false;
    }
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

