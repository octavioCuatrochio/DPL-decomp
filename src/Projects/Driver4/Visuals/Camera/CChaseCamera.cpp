// STATUS: PORTED (retest 2026-12-11: RESULT OK; earlier tester-gap notes resolved) untested: 0x299c88 0x299e98 (reviewed vs asm)
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/CChaseCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CChaseCamera.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <math.h>

// 0x299c88 CChaseCamera_WithOffset::Initialise
struct CAutoPtr_IChaseCamera_int_ CChaseCamera_WithOffset::Initialise(struct CAutoPtr_const_IVehicle_int_ piInterest, struct MAv4 &v4Offset, float fFocusHeight, float fRotationPerFrame) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SChaseCameraSettings settings;
	// struct MAv4 &rhs;
	// MAreal result;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// struct CChaseCamera_WithOffset *pToCopy;
	// struct CChaseCamera_WithOffset *from;
	// struct CChaseCamera_WithOffset *p;
	// struct IChaseCamera *from;
	IVehicle *pVehicle = piInterest.m_pPointer;
	CChaseCamera *pCamera = (CChaseCamera *)&this->m_chaseCamera;
	CAutoPtr_IHandling_int_ handling = pVehicle->GetHandling();
	this->m_ignore = static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject();  // vtable[60]
	this->m_piVehicle.m_pPointer = pVehicle;
	MAm4 vehicleMatrix = pVehicle->GetMatrix();
	float *heading = AP_F4(vehicleMatrix.m_Matrix.col[2]);
	// NDriver3Utilities::CCatchUp<MAv4>: m_value [0..3] (+0x0), m_target [4..7] (+0x10), m_fFactor [8] (+0x20)
	// (asm 0x299d1c sq 16($16), 0x299d24 sq 32($16), 0x299d20 swc1 0x30($16))
	float *catchUp = (float *)&this->m_thetaCatchUp;
	for (int i = 0; i < 4; i++) {
		catchUp[i] = heading[i];
		catchUp[4 + i] = heading[i];
	}
	catchUp[8] = vu0_from_bits(0x3d06594bu);
	SChaseCameraSettings settings;
	float *offset = AP_F4(v4Offset.m_Vector);
	settings.fHeight = offset[1];
	settings.fLookAtOffset = fFocusHeight;
	{
		float sum = vu0_mul(offset[0], offset[0]);
		sum = vu0_add(sum, vu0_mul(offset[1], offset[1]));
		sum = vu0_add(sum, vu0_mul(offset[2], offset[2]));
		sum = vu0_add(sum, vu0_mul(offset[3], offset[3]));
		settings.fDistance = sqrtf(sum);
	}
	CAutoPtr_const_IVehicleSpecification_int_ spec = pVehicle->GetSpecification();
	settings.fIgnoreRadius = ((CVehicleSpecification *)spec.m_pPointer)->GetCameraIgnoreRadius();
	MAv4 position = this->m_piVehicle.m_pPointer->GetPosition();
	pCamera->m_settings = settings;
	MAv4 headingIn;
	AP_SET4(headingIn.m_Vector, heading[0], heading[1], heading[2], heading[3]);
	pCamera->SetupCurrentCameraMatrix(position, headingIn);
	this->m_m4PreviousMatrix = pCamera->m_matCurrentMatrix;
	pCamera->m_matPreviousMatrix = pCamera->m_matCurrentMatrix;
	float distance = settings.fDistance * settings.fDistance;
	float lookAt = settings.fLookAtOffset * settings.fLookAtOffset;
	this->m_fOffsetDistance = sqrtf(distance + lookAt);
	new ((void *)&this->m_cCollision) CCameraCollision(this->m_m4PreviousMatrix, this->m_fOffsetDistance);
	this->m_fRotationPerFrame = fRotationPerFrame;
	this->m_fRotation = (float)((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame * -fRotationPerFrame;
	return CAutoPtr_IChaseCamera_int_{(IChaseCamera *)this};}

// 0x299e98 CChaseCamera_WithOffset::Step
void CChaseCamera_WithOffset::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matRotate;
	// MAreal dummy;
	CChaseCamera *pCamera = (CChaseCamera *)&this->m_chaseCamera;
	this->m_m4PreviousMatrix = pCamera->m_matCurrentMatrix;
	float rotation = this->m_fRotation - this->m_fRotationPerFrame;
	this->m_fRotation = rotation;
	if (rotation < 0.0f) {
		this->m_fRotation = rotation + 6.2831855f;
	}
	MAm4 matRotate;
	matRotate.setYRotation(this->m_fRotation);
	MAm4 vehicleMatrix = this->m_piVehicle.m_pPointer->GetMatrix();
	float *c2 = AP_F4(vehicleMatrix.m_Matrix.col[2]);
	float rotated[4];
	for (int i = 0; i < 4; i++) {
		float acc = vu0_mul(AP_F4(matRotate.m_Matrix.col[0])[i], c2[0]);
		acc = vu0_add(acc, vu0_mul(AP_F4(matRotate.m_Matrix.col[1])[i], c2[1]));
		acc = vu0_add(acc, vu0_mul(AP_F4(matRotate.m_Matrix.col[2])[i], c2[2]));
		rotated[i] = vu0_add(acc, vu0_mul(AP_F4(matRotate.m_Matrix.col[3])[i], c2[3]));
	}
	// CCatchUp<MAv4>: m_value [0..3], m_target [4..7], m_fFactor [8] (asm 0x299f54 lwc1 0x30($16), 0x299f6c sqc2 32($16))
	float *catchUp = (float *)&this->m_thetaCatchUp;
	float rate = catchUp[8];
	float blended[4];
	for (int i = 0; i < 4; i++) {
		float diff = vu0_sub(catchUp[i], rotated[i]);
		blended[i] = vu0_sub(catchUp[i], vu0_mul(diff, rate));
	}
	for (int i = 0; i < 4; i++) {
		catchUp[4 + i] = rotated[i];
		catchUp[i] = blended[i];
	}
	MAv4 position = this->m_piVehicle.m_pPointer->GetPosition();
	MAv4 heading;
	AP_SET4(heading.m_Vector, catchUp[0], catchUp[1], catchUp[2], catchUp[3]);
	pCamera->Step(position, heading);
	float fIgnoreRadius = pCamera->m_settings.fIgnoreRadius;
	((CCameraCollision *)&this->m_cCollision)->Step(pCamera->m_matCurrentMatrix, this->m_fOffsetDistance, this->m_ignore, fIgnoreRadius, nullptr, nullptr, false);}

// 0x29a000 CChaseCamera::SetupCurrentCameraMatrix
void CChaseCamera::SetupCurrentCameraMatrix(MAv4ref position, MAv4ref heading_in) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 heading;
	// struct MAm4 trans;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal s;
	// MAreal dummy;
	// MAreal y;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  unsigned __int128 auVar5;
  MAv4ref to;
  MAv4ref normal;
  float fVar6;
  float fVar7;
  float fVar8;
  unsigned __int128 auVar9;
  float fVar10;
  float fVar11;
  MAv4ref to_00;
  MAv4ref from;
  float fVar12;
  MAm4 trans;
  MAm4 MStack_b0;
  MAv4 heading;
  
  fVar12 = 1.0f;
  auVar9 = ZEXT416(0);
  AP_F4(heading.m_Vector)[0] = AP_F4(heading_in.m_Vector)[0];
  AP_F4(heading.m_Vector)[1] = AP_F4(heading_in.m_Vector)[1];
  AP_F4(heading.m_Vector)[2] = AP_F4(heading_in.m_Vector)[2];
  AP_F4(heading.m_Vector)[3] = AP_F4(heading_in.m_Vector)[3];
  ApplyPitchLimit(heading);
  AP_LNSET<8,8>(auVar5, 0);
  AP_LNSET<0,8>(auVar5, AP_LN<0,8>(auVar9));
  fVar8 = 0.0f;
  fVar7 = 1.0f;
  AP_F4(normal.m_Vector)[2] = ((float)AP_LN<0,4>(auVar9));
  AP_F4(normal.m_Vector)[3] = ((float)AP_LN<4,4>(auVar9));
  AP_F4(normal.m_Vector)[0] = 0.0f;
  AP_F4(normal.m_Vector)[1] = 1.0f;
  AP_F4(to.m_Vector)[1] = AP_F4(heading.m_Vector)[1];
  AP_F4(to.m_Vector)[0] = AP_F4(heading.m_Vector)[0];
  AP_F4(to.m_Vector)[2] = AP_F4(heading.m_Vector)[2];
  AP_F4(to.m_Vector)[3] = AP_F4(heading.m_Vector)[3];
  fVar11 = ((this->m_settings).fHeight - (this->m_settings).fLookAtOffset) /
           (this->m_settings).fDistance;
  fVar6 = 0.0f;
  trans = CreateLookAtMatrix(AP_VEC<MAv4ref>((auVar5 << 0x40)), to, normal);
  fVar1 = AP_F4(trans.m_Matrix.col[0])[0] * fVar6 + AP_F4(trans.m_Matrix.col[1])[0] * fVar11 +
          AP_F4(trans.m_Matrix.col[2])[0] * fVar7 + AP_F4(trans.m_Matrix.col[3])[0] * fVar8;
  fVar2 = AP_F4(trans.m_Matrix.col[0])[1] * fVar6 + AP_F4(trans.m_Matrix.col[1])[1] * fVar11 +
          AP_F4(trans.m_Matrix.col[2])[1] * fVar7 + AP_F4(trans.m_Matrix.col[3])[1] * fVar8;
  fVar3 = AP_F4(trans.m_Matrix.col[0])[2] * fVar6 + AP_F4(trans.m_Matrix.col[1])[2] * fVar11 +
          AP_F4(trans.m_Matrix.col[2])[2] * fVar7 + AP_F4(trans.m_Matrix.col[3])[2] * fVar8;
  fVar4 = AP_F4(trans.m_Matrix.col[0])[3] * fVar6 + AP_F4(trans.m_Matrix.col[1])[3] * fVar11 +
          AP_F4(trans.m_Matrix.col[2])[3] * fVar7 + AP_F4(trans.m_Matrix.col[3])[3] * fVar8;
  fVar10 = (this->m_settings).fDistance;
  fVar12 = fVar12 / SQRT(fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4);
  fVar8 = AP_F4(position.m_Vector)[0] + 0.0f;
  fVar6 = AP_F4(position.m_Vector)[1] + (this->m_settings).fLookAtOffset;
  fVar7 = AP_F4(position.m_Vector)[2] + AP_LN<0,4>(auVar9);
  fVar11 = AP_F4(position.m_Vector)[3] + AP_LN<4,4>(auVar9);
  AP_F4(to_00.m_Vector)[1] = fVar6;
  AP_F4(to_00.m_Vector)[0] = fVar8;
  AP_F4(to_00.m_Vector)[2] = fVar7;
  AP_F4(to_00.m_Vector)[3] = fVar11;
  AP_F4(from.m_Vector)[1] = fVar6 + fVar2 * fVar12 * fVar10;
  AP_F4(from.m_Vector)[0] = fVar8 + fVar1 * fVar12 * fVar10;
  AP_F4(from.m_Vector)[2] = fVar7 + fVar3 * fVar12 * fVar10;
  AP_F4(from.m_Vector)[3] = fVar11 + fVar4 * fVar12 * fVar10;
  MStack_b0 = CreateLookAtMatrix(from, to_00, normal);
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[0] = AP_F4(MStack_b0.m_Matrix.col[0])[0];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[1] = AP_F4(MStack_b0.m_Matrix.col[0])[1];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[2] = AP_F4(MStack_b0.m_Matrix.col[0])[2];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[3] = AP_F4(MStack_b0.m_Matrix.col[0])[3];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[0] = AP_F4(MStack_b0.m_Matrix.col[3])[0];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[1] = AP_F4(MStack_b0.m_Matrix.col[3])[1];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[2] = AP_F4(MStack_b0.m_Matrix.col[3])[2];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[3] = AP_F4(MStack_b0.m_Matrix.col[3])[3];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[0] = AP_F4(MStack_b0.m_Matrix.col[1])[0];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[1] = AP_F4(MStack_b0.m_Matrix.col[1])[1];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[2] = AP_F4(MStack_b0.m_Matrix.col[1])[2];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[3] = AP_F4(MStack_b0.m_Matrix.col[1])[3];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[0] = AP_F4(MStack_b0.m_Matrix.col[2])[0];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[1] = AP_F4(MStack_b0.m_Matrix.col[2])[1];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[2] = AP_F4(MStack_b0.m_Matrix.col[2])[2];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[3] = AP_F4(MStack_b0.m_Matrix.col[2])[3];
  return;
}

// 0x29a158 CChaseCamera::ApplyPitchLimit
void CChaseCamera::ApplyPitchLimit(struct MAv4 &heading) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &rhs;
	// MAreal dummy;
  float heading_y;
  float heading_x;
  float heading_y2;
  float heading_z;
  float heading_w;
  float fVar6;
  
  heading_y = AP_F4(heading.m_Vector)[1];
  if (heading_y <= 0.17364f) {
    if (-0.17364f <= heading_y) {
      return;
    }
    AP_F4(heading.m_Vector)[1] = 0.0f;
  }
  else {
    AP_F4(heading.m_Vector)[1] = 0.0f;
  }
  heading_x = AP_F4(heading.m_Vector)[0];
  heading_y2 = AP_F4(heading.m_Vector)[1];
  heading_z = AP_F4(heading.m_Vector)[2];
  heading_w = AP_F4(heading.m_Vector)[3];
  fVar6 = vu0_rsqrt(1.0f, heading_x * heading_x + heading_y2 * heading_y2 + heading_z * heading_z + heading_w * heading_w);
  AP_SET4(heading.m_Vector, heading_x * fVar6 * 0.9848f, heading_y2 * fVar6 * 0.9848f, heading_z * fVar6 * 0.9848f, heading_w * fVar6 * 0.9848f);
  if (heading_y <= 0.17364f) {
    AP_F4(heading.m_Vector)[1] = -0.17364f;
  }
  else {
    AP_F4(heading.m_Vector)[1] = 0.17364f;
  }
  return;
}

// 0x29a250 CChaseCamera_WithOffset::Draw
void CChaseCamera_WithOffset::Draw(struct SCameraDrawData &rCameraDraw) {
	auto *rCameraDraw__p = &rCameraDraw;
  MAm4 MStack_60;
  
                    /* end of inlined section */
  MStack_60 = LinearInterpolate(this->m_m4PreviousMatrix, *((MAm4 *)&this->m_chaseCamera), *(MAreal *)_7hamster_g_aSingletons[0x25], 1, 2);
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[0])[0] = AP_F4(MStack_60.m_Matrix.col[0])[0];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[0])[1] = AP_F4(MStack_60.m_Matrix.col[0])[1];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[0])[2] = AP_F4(MStack_60.m_Matrix.col[0])[2];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[0])[3] = AP_F4(MStack_60.m_Matrix.col[0])[3];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[1])[0] = AP_F4(MStack_60.m_Matrix.col[1])[0];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[1])[1] = AP_F4(MStack_60.m_Matrix.col[1])[1];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[1])[2] = AP_F4(MStack_60.m_Matrix.col[1])[2];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[1])[3] = AP_F4(MStack_60.m_Matrix.col[1])[3];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[2])[0] = AP_F4(MStack_60.m_Matrix.col[2])[0];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[2])[1] = AP_F4(MStack_60.m_Matrix.col[2])[1];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[2])[2] = AP_F4(MStack_60.m_Matrix.col[2])[2];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[2])[3] = AP_F4(MStack_60.m_Matrix.col[2])[3];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[3])[0] = AP_F4(MStack_60.m_Matrix.col[3])[0];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[3])[1] = AP_F4(MStack_60.m_Matrix.col[3])[1];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[3])[2] = AP_F4(MStack_60.m_Matrix.col[3])[2];
  AP_F4((rCameraDraw__p->matrix).m_Matrix.col[3])[3] = AP_F4(MStack_60.m_Matrix.col[3])[3];
  ((CCameraCollision *)((CCameraCollision *)&this->m_cCollision))->CCameraCollision::Draw(*(rCameraDraw__p));
  return;
}

// 0x29a2d0 CChaseCamera_WithOffset::GetMatrix
struct MAm4 CChaseCamera_WithOffset::GetMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 result;
	MAm4 result = ((CChaseCamera *)&this->m_chaseCamera)->m_matCurrentMatrix;
	((CCameraCollision *)&this->m_cCollision)->AdjustMatrix(result);
	return result;}

// 0x29a348 CChaseCamera::Step
void CChaseCamera::Step(MAv4ref new_position, MAv4ref new_heading) {
  float matCurrentMatrix_x;
  float matCurrentMatrix_y;
  float matCurrentMatrix_z;
  float matCurrentMatrix_w;
  float matCurrentMatrix_x2;
  float matCurrentMatrix_y2;
  float matCurrentMatrix_z2;
  float matCurrentMatrix_w2;
  float matCurrentMatrix_x3;
  float matCurrentMatrix_y3;
  float matCurrentMatrix_z3;
  float matCurrentMatrix_w3;
  float matCurrentMatrix_y4;
  float matCurrentMatrix_z4;
  float matCurrentMatrix_w4;
  
  matCurrentMatrix_y4 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[1];
  matCurrentMatrix_z4 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[2];
  matCurrentMatrix_w4 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[3];
  matCurrentMatrix_x3 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[0];
  matCurrentMatrix_y3 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[1];
  matCurrentMatrix_z3 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[2];
  matCurrentMatrix_w3 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[3];
  matCurrentMatrix_x = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[0];
  matCurrentMatrix_y = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[1];
  matCurrentMatrix_z = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[2];
  matCurrentMatrix_w = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[3];
  matCurrentMatrix_x2 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[0];
  matCurrentMatrix_y2 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[1];
  matCurrentMatrix_z2 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[2];
  matCurrentMatrix_w2 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[3];
  AP_SET4((this->m_matPreviousMatrix).m_Matrix.col[0], AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[0], matCurrentMatrix_y4, matCurrentMatrix_z4, matCurrentMatrix_w4);
  AP_SET4((this->m_matPreviousMatrix).m_Matrix.col[1], matCurrentMatrix_x3, matCurrentMatrix_y3, matCurrentMatrix_z3, matCurrentMatrix_w3);
  AP_SET4((this->m_matPreviousMatrix).m_Matrix.col[2], matCurrentMatrix_x, matCurrentMatrix_y, matCurrentMatrix_z, matCurrentMatrix_w);
  AP_SET4((this->m_matPreviousMatrix).m_Matrix.col[3], matCurrentMatrix_x2, matCurrentMatrix_y2, matCurrentMatrix_z2, matCurrentMatrix_w2);
  this->SetupCurrentCameraMatrix(new_position, new_heading);
  return;
}

// 0x3c2cb8 CChaseCamera_WithOffset::~CChaseCamera_WithOffset
CChaseCamera_WithOffset::~CChaseCamera_WithOffset() {

  return;
}

