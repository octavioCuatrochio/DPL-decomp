// STATUS: PORTED note: 0x1a2468 GetMatrix crashes natively on ~2% trials only because the tester passes this=0x4 (a base-subobject pointer it cannot map); matches asm
// bucket: manual   PS2 file: Projects/Driver4/Life/Instances/CLifeInstance_Volume.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Instances/CLifeInstance_Volume.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// ILifeActor::QueryInterface(EActorInterface_MovingObject) -> QueryGameInterface<IMovingObject>* (null when absent).
// PS2 steps back 4 bytes from the IQueryActorInterface subobject; on PC use a real downcast.
static IMovingObject *volume_moving_object(CLifeInstance_Volume *self) {
	ILifeActor *attached = self->m_piAttachedTo.m_pPointer;
	if (attached == nullptr) return nullptr;
	CAutoPtr_IQueryActorInterface_int_ q = attached->QueryInterface(EActorInterface_MovingObject);
	if (q.m_pPointer == nullptr) return nullptr;
	return static_cast<QueryGameInterface_IMovingObject_ *>(q.m_pPointer);
}

static MAv4 volume_v4(float x, float y, float z, float w) {
	MAv4 r;
	AP_SET4(r.m_Vector, x, y, z, w);
	return r;
}

static void volume_identity(MAm4 &m) {
	AP_SET4(m.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(m.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(m.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
}

// ACC = col0*x; ACC += col1*y; ACC += col2*z; out = ACC + col3*w (VU0 vmulax/vmadday/vmaddaz/vmaddw)
static void volume_transform(MAm4 &m, const float *v, float *out) {
	const float *c0 = AP_F4(m.m_Matrix.col[0]);
	const float *c1 = AP_F4(m.m_Matrix.col[1]);
	const float *c2 = AP_F4(m.m_Matrix.col[2]);
	const float *c3 = AP_F4(m.m_Matrix.col[3]);
	for (int l = 0; l < 4; l++) {
		float acc = vu0_mul(c0[l], v[0]);
		acc = vu0_add(acc, vu0_mul(c1[l], v[1]));
		acc = vu0_add(acc, vu0_mul(c2[l], v[2]));
		out[l] = vu0_add(acc, vu0_mul(c3[l], v[3]));
	}
}

// Shared prologue of InsideBox / GetDistanceFrom: builds the inverse box matrix (world -> box space).
static void volume_box_inverse(CLifeInstance_Volume *self, MAm4 &m4BoxMatrix) {
	MAm4 m4RotMatrix = self->m_rotMatrix;
	IMovingObject *mo = volume_moving_object(self);
	if (mo != nullptr) {
		MAm4 attachedMatrix = mo->GetMatrix();
		AP_SET4(attachedMatrix.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		m4RotMatrix *= attachedMatrix;
	}
	MAv4 worldPos = self->CLifeInstance_Volume::GetPosition();
	float *wp = AP_F4(worldPos.m_Vector);
	wp[1] = vu0_add(wp[1], vu0_mul(self->m_fHeightOfVolume, 0.5f));
	volume_identity(m4BoxMatrix);
	AP_SET4(m4BoxMatrix.m_Matrix.col[3], wp[0], wp[1], wp[2], wp[3]);
	m4BoxMatrix *= m4RotMatrix;
	m4BoxMatrix.invertHomogenous(m4BoxMatrix);
}

// 0x1a21c8 CLifeInstance_Volume::Initialise
struct CAutoPtr_ILifeInstance_int_ CLifeInstance_Volume::Initialise(MAm4ref matrix, float widthOrRadius, float height, float length, float rotation, uint32 type, struct CAutoPtr_ILifeActor_int_ pAttachedTo) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct CLifeInstance_Volume *pToCopy;
	// struct CLifeInstance_Volume *from;
	// struct CLifeInstance_Volume *p;
	// struct ILifeInstance *from;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar1 = AP_F4((matrix.m_Matrix).col[0])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[0])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[0])[3];
  AP_F4((this->m_rotMatrix).m_Matrix.col[0])[0] = AP_F4((matrix.m_Matrix).col[0])[0];
  AP_F4((this->m_rotMatrix).m_Matrix.col[0])[1] = fVar1;
  AP_F4((this->m_rotMatrix).m_Matrix.col[0])[2] = fVar2;
  AP_F4((this->m_rotMatrix).m_Matrix.col[0])[3] = fVar3;
  fVar1 = AP_F4((matrix.m_Matrix).col[1])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[1])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[1])[3];
  AP_F4((this->m_rotMatrix).m_Matrix.col[1])[0] = AP_F4((matrix.m_Matrix).col[1])[0];
  AP_F4((this->m_rotMatrix).m_Matrix.col[1])[1] = fVar1;
  AP_F4((this->m_rotMatrix).m_Matrix.col[1])[2] = fVar2;
  AP_F4((this->m_rotMatrix).m_Matrix.col[1])[3] = fVar3;
  fVar1 = AP_F4((matrix.m_Matrix).col[2])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[2])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[2])[3];
  AP_F4((this->m_rotMatrix).m_Matrix.col[2])[0] = AP_F4((matrix.m_Matrix).col[2])[0];
  AP_F4((this->m_rotMatrix).m_Matrix.col[2])[1] = fVar1;
  AP_F4((this->m_rotMatrix).m_Matrix.col[2])[2] = fVar2;
  AP_F4((this->m_rotMatrix).m_Matrix.col[2])[3] = fVar3;
  fVar1 = AP_F4((matrix.m_Matrix).col[3])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[3])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[3])[3];
  AP_F4((this->m_rotMatrix).m_Matrix.col[3])[0] = AP_F4((matrix.m_Matrix).col[3])[0];
  AP_F4((this->m_rotMatrix).m_Matrix.col[3])[1] = fVar1;
  AP_F4((this->m_rotMatrix).m_Matrix.col[3])[2] = fVar2;
  AP_F4((this->m_rotMatrix).m_Matrix.col[3])[3] = fVar3;
  fVar1 = AP_F4((matrix.m_Matrix).col[3])[0];
  fVar2 = AP_F4((matrix.m_Matrix).col[3])[1];
  fVar3 = AP_F4((matrix.m_Matrix).col[3])[2];
  fVar4 = AP_F4((matrix.m_Matrix).col[3])[3];
  this->m_fWidthOrRadiusOfVolume = widthOrRadius;
  AP_F4((this->m_v4PositionOfVolume).m_Vector)[0] = fVar1;
  AP_F4((this->m_v4PositionOfVolume).m_Vector)[1] = fVar2;
  AP_F4((this->m_v4PositionOfVolume).m_Vector)[2] = fVar3;
  AP_F4((this->m_v4PositionOfVolume).m_Vector)[3] = fVar4;
  this->m_fHeightOfVolume = height;
  this->m_fLengthOfVolume = length;
  this->m_fRotationOfVolume = rotation;
  this->m_eTypeOfVolume = (EVolumeType)(type);
  (this->m_piAttachedTo).m_pPointer = pAttachedTo.m_pPointer;
  AP_F4((this->m_positionalOffset).m_Vector)[0] = 0.0f;
  AP_F4((this->m_positionalOffset).m_Vector)[1] = 0.0f;
  AP_F4((this->m_positionalOffset).m_Vector)[2] = 0.0f;
  AP_F4((this->m_positionalOffset).m_Vector)[3] = 0.0f;
  (this->m_pVolume).m_pPointer = (CVolume *)0x0;
  this->m_offsetCalculated = false;
  AP_F4((this->m_rotMatrix).m_Matrix.col[3])[0] = 0.0f;
  AP_F4((this->m_rotMatrix).m_Matrix.col[3])[3] = 1.0f;
  AP_F4((this->m_rotMatrix).m_Matrix.col[3])[2] = 0.0f;
  AP_F4((this->m_rotMatrix).m_Matrix.col[3])[1] = 0.0f;
  return CAutoPtr_ILifeInstance_int_{(decltype(CAutoPtr_ILifeInstance_int_::m_pPointer))((ILifeInstance *)this)};
}

// 0x1a2250 CLifeInstance_Volume::GetPosition
struct MAv4 CLifeInstance_Volume::GetPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4WorldPos;
	// struct CAutoPtr_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// struct QueryGameInterface_IMovingObject_ *result;
	// struct MAm4 objectPos;
	MAv4 v4WorldPos = this->m_v4PositionOfVolume;
	float *w = AP_F4(v4WorldPos.m_Vector);
	float *offset = AP_F4(this->m_positionalOffset.m_Vector);
	if (this->m_piAttachedTo.m_pPointer == nullptr) {
		AP_SET4(this->m_positionalOffset.m_Vector, w[0], w[1], w[2], w[3]);
	} else {
		IMovingObject *piMovingObject = volume_moving_object(this);
		if (piMovingObject != nullptr) {
			MAm4 objectPos = piMovingObject->GetMatrix();
			const float *pos = AP_F4(objectPos.m_Matrix.col[3]);
			if (!this->m_offsetCalculated) {
				this->m_offsetCalculated = true;
				for (int l = 0; l < 4; l++) offset[l] = vu0_sub(w[l], pos[l]);
			}
			for (int l = 0; l < 4; l++) w[l] = vu0_add(pos[l], offset[l]);
		}
	}
	return v4WorldPos;
}

// 0x1a2308 CLifeInstance_Volume::GetSpeed
MAreal CLifeInstance_Volume::GetSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fSpeed;
	// struct CAutoPtr_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// struct QueryGameInterface_IMovingObject_ *result;
	MAreal fSpeed = 0.0f;
	IMovingObject *piMovingObject = volume_moving_object(this);
	if (piMovingObject != nullptr) {
		fSpeed = piMovingObject->GetSpeed();
	}
	return fSpeed;
}

// 0x1a2378 CLifeInstance_Volume::GetVelocity
struct MAv4 CLifeInstance_Volume::GetVelocity() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4Velocity;
	// uint128_t t1;
	// uint128_t t2;
	// struct CAutoPtr_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// struct QueryGameInterface_IMovingObject_ *result;
	MAv4 v4Velocity = volume_v4(0.0f, 0.0f, 0.0f, 1.0f);
	IMovingObject *piMovingObject = volume_moving_object(this);
	if (piMovingObject != nullptr) {
		v4Velocity = piMovingObject->GetVelocity();
	}
	return v4Velocity;
}

// 0x1a2400 CLifeInstance_Volume::GetHeading
MAreal CLifeInstance_Volume::GetHeading() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// struct QueryGameInterface_IMovingObject_ *result;
	IMovingObject *piMovingObject = volume_moving_object(this);
	if (piMovingObject != nullptr) {
		return piMovingObject->GetHeading();
	}
	return 0.0f;
}

// 0x1a2468 CLifeInstance_Volume::GetMatrix
struct MAm4 CLifeInstance_Volume::GetMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Matrix;
	// struct MAv4 v4Position;
	// struct CAutoPtr_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// struct QueryGameInterface_IMovingObject_ *result;
	MAm4 m4Matrix;
	volume_identity(m4Matrix);
	m4Matrix.setYRotation(this->GetHeading());
	IMovingObject *piMovingObject = volume_moving_object(this);
	if (piMovingObject != nullptr) {
		m4Matrix = piMovingObject->GetMatrix();
	}
	// GetPosition() is called for its side effect on m_positionalOffset
	(void)this->GetPosition();
	float *col3 = AP_F4(m4Matrix.m_Matrix.col[3]);
	const float *offset = AP_F4(this->m_positionalOffset.m_Vector);
	for (int l = 0; l < 3; l++) col3[l] = vu0_add(col3[l], offset[l]);
	col3[3] = 1.0f;
	return m4Matrix;
}

// 0x1a25b8 CLifeInstance_Volume::InsideCylinder
bool CLifeInstance_Volume::InsideCylinder(struct MAv4 &v4Position) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4WorldPos;
	// float dx;
	// float dz;
	// MAreal result;
  bool bVar1;
  MAv4 position;
  bool bVar3;
  float position_x;
  float position_z;
  
  position = this->CLifeInstance_Volume::GetPosition();
  position_x = AP_F4(v4Position.m_Vector)[0] - AP_F4(position.m_Vector)[0];
  position_z = AP_F4(v4Position.m_Vector)[2] - AP_F4(position.m_Vector)[2];
  bVar3 = false;
  if ((AP_F4(v4Position.m_Vector)[1] <= AP_F4(position.m_Vector)[1] + this->m_fHeightOfVolume) && (AP_F4(position.m_Vector)[1] <= AP_F4(v4Position.m_Vector)[1])) {
    bVar3 = true;
  }
  bVar1 = false;
  if (position_x * position_x + position_z * position_z < this->m_fWidthOrRadiusOfVolume * this->m_fWidthOrRadiusOfVolume) {
    bVar1 = bVar3;
  }
  return bVar1;
}

// 0x1a2690 CLifeInstance_Volume::InsideBox
bool CLifeInstance_Volume::InsideBox(struct MAv4 &v4TestPos) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bInside;
	// struct MAm4 m4RotMatrix;
	// struct MAv4 v4WorldPos;
	// struct MAm4 m4BoxMatrix;
	// struct MAv4 v4LocalSpace;
	// struct MAv4 v4Dimensions;
	// struct CAutoPtr_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// struct QueryGameInterface_IMovingObject_ *result;
	// struct MAm4 matObject;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 &v0;
	// int i;
	// MAint i;
	bool bInside = true;
	MAm4 m4BoxMatrix;
	volume_box_inverse(this, m4BoxMatrix);
	float v4Dimensions[4] = { vu0_mul(this->m_fWidthOrRadiusOfVolume, 0.5f), vu0_mul(this->m_fHeightOfVolume, 0.5f),
	                          vu0_mul(this->m_fLengthOfVolume, 0.5f), 1.0f };
	float v4LocalSpace[4];
	volume_transform(m4BoxMatrix, AP_F4(v4TestPos.m_Vector), v4LocalSpace);
	for (int i = 0; i < 3; i++) {
		if (v4LocalSpace[i] < -v4Dimensions[i] || v4Dimensions[i] < v4LocalSpace[i]) {
			bInside = false;
		}
	}
	return bInside;
}

// 0x1a28b0 CLifeInstance_Volume::GetDistanceFrom
float CLifeInstance_Volume::GetDistanceFrom(struct MAv4 &v4TestPos) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4WorldPos;
	// float fDistance2d;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm4 m4RotMatrix;
	// struct MAm4 m4BoxMatrix;
	// struct MAv4 v4LocalSpace;
	// struct MAv4 v4Dimensions;
	// struct MAv4 v4distance;
	// struct CAutoPtr_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// struct QueryGameInterface_IMovingObject_ *result;
	// struct MAm4 matObject;
	// struct MAv4 &v0;
	// MAreal x;
	if (this->m_eTypeOfVolume == EVolumeType_Cylinder) {
		MAv4 v4WorldPos = this->CLifeInstance_Volume::GetPosition();
		const float *wp = AP_F4(v4WorldPos.m_Vector);
		const float *tp = AP_F4(v4TestPos.m_Vector);
		float dx = vu0_sub(wp[0], tp[0]);
		float dz = vu0_sub(wp[2], tp[2]);
		float sum = vu0_add(vu0_add(vu0_add(vu0_mul(dx, dx), 0.0f), vu0_mul(dz, dz)), 1.0f);
		float fDistance2d = sqrtf(sum) - this->m_fWidthOrRadiusOfVolume;
		if (!(fDistance2d <= 0.0f)) {
			return fDistance2d;
		}
		if (tp[1] - wp[1] < 0.0f) return 1.0f;
		if (wp[1] + this->m_fHeightOfVolume < tp[1]) return 1.0f;
		return fDistance2d;
	}
	if (this->m_eTypeOfVolume != EVolumeType_Box) {
		return 0.0f;
	}
	MAm4 m4BoxMatrix;
	volume_box_inverse(this, m4BoxMatrix);
	float v4Dimensions[4] = { vu0_mul(this->m_fWidthOrRadiusOfVolume, 0.5f), vu0_mul(this->m_fHeightOfVolume, 0.5f),
	                          vu0_mul(this->m_fLengthOfVolume, 0.5f), 1.0f };
	float local[4];
	volume_transform(m4BoxMatrix, AP_F4(v4TestPos.m_Vector), local);
	float ax = fabsf(local[0]);
	float ay = fabsf(local[1]);
	float az = fabsf(local[2]);
	if (ax <= v4Dimensions[0] && ay <= v4Dimensions[1] && az <= v4Dimensions[2]) {
		return 0.0f;
	}
	float v4distance[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
	if (v4Dimensions[0] < ax) v4distance[0] = vu0_sub(ax, v4Dimensions[0]);
	if (v4Dimensions[1] < ay) v4distance[1] = vu0_sub(ay, v4Dimensions[1]);
	if (v4Dimensions[2] < az) v4distance[2] = vu0_sub(az, v4Dimensions[2]);
	float sum = vu0_mul(v4distance[0], v4distance[0]);
	sum = vu0_add(sum, vu0_mul(v4distance[1], v4distance[1]));
	sum = vu0_add(sum, vu0_mul(v4distance[2], v4distance[2]));
	sum = vu0_add(sum, vu0_mul(v4distance[3], v4distance[3]));
	return sqrtf(sum);
}

// 0x1a2cd8 CLifeInstance_Volume::Create
void CLifeInstance_Volume::Create() {
  return;
}

// 0x1a2ce0 CLifeInstance_Volume::Delete
void CLifeInstance_Volume::Delete() {
  return;
}

// 0x1a2ce8 CLifeInstance_Volume::GetBoundingRadius
MAreal CLifeInstance_Volume::GetBoundingRadius() {
  float fLengthOfVolume;
  float fWidthOrRadiusOfVolume;
  
  if (this->m_eTypeOfVolume == EVolumeType_Cylinder) {
    return this->m_fWidthOrRadiusOfVolume;
  }
  fLengthOfVolume = this->m_fLengthOfVolume;
  fWidthOrRadiusOfVolume = this->m_fWidthOrRadiusOfVolume;
  return BITCAST(MAreal,BITCAST(int,fWidthOrRadiusOfVolume) * (uint)(fLengthOfVolume < fWidthOrRadiusOfVolume) | BITCAST(int,fLengthOfVolume) * (uint)(fLengthOfVolume >= fWidthOrRadiusOfVolume));
}

// 0x1a2d10 CLifeInstance_Volume::movingObjectHeight
float CLifeInstance_Volume::movingObjectHeight() {
  return this->m_fHeightOfVolume;
}

// 0x1a2d18 CLifeInstance_Volume::movingObjectLength
float CLifeInstance_Volume::movingObjectLength() {
  if (this->m_eTypeOfVolume == EVolumeType_Cylinder) {
    return this->m_fWidthOrRadiusOfVolume;
  }
  return this->m_fLengthOfVolume;
}

// 0x1a2d38 CLifeInstance_Volume::movingObjectWidth
float CLifeInstance_Volume::movingObjectWidth() {
  return this->m_fWidthOrRadiusOfVolume;
}

// 0x1a2d40 CLifeInstance_Volume::GetPosition
bool CLifeInstance_Volume::GetPosition(int unused0, struct MAv4 &vPos) {
  float v4PositionOfVolume_y;
  float v4PositionOfVolume_z;
  float v4PositionOfVolume_w;
  
  v4PositionOfVolume_y = AP_F4((this->m_v4PositionOfVolume).m_Vector)[1];
  v4PositionOfVolume_z = AP_F4((this->m_v4PositionOfVolume).m_Vector)[2];
  v4PositionOfVolume_w = AP_F4((this->m_v4PositionOfVolume).m_Vector)[3];
  AP_SET4(vPos.m_Vector, AP_F4((this->m_v4PositionOfVolume).m_Vector)[0], v4PositionOfVolume_y, v4PositionOfVolume_z, v4PositionOfVolume_w);
  return true;
}

// 0x1a2d50 CLifeInstance_Volume::Initialise
struct CAutoPtr_IZoneInstance_int_ CLifeInstance_Volume::Initialise(struct CAutoPtr_ILifeActor_int_ piAttachedTo, float fRadius) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeInstance_Volume *pToCopy;
	// struct CLifeInstance_Volume *from;
	// struct CLifeInstance_Volume *p;
	// struct IZoneInstance *from;
  (this->m_piAttachedTo).m_pPointer = piAttachedTo.m_pPointer;
  this->m_fWidthOrRadiusOfVolume = fRadius;
  return CAutoPtr_IZoneInstance_int_{(decltype(CAutoPtr_IZoneInstance_int_::m_pPointer))((IZoneInstance *)this)};
}

// 0x1a2d60 CLifeInstance_Volume::Inside
bool CLifeInstance_Volume::Inside(struct MAv4 &v4Position) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bInside;
	auto *v4Position__p = &v4Position;
  bool bInside;
  
  if (this->m_eTypeOfVolume == EVolumeType_Cylinder) {
    bInside = this->InsideCylinder(*(v4Position__p));
  }
  else {
    if (this->m_eTypeOfVolume != EVolumeType_Box) {
      return false;
    }
    bInside = this->InsideBox(*(v4Position__p));
  }
  return bInside;
}

