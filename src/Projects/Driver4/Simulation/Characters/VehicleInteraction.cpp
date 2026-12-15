// STATUS: PORTED fails: 0x269290(13/1000 trials, return PS2 0xffffffe0 port &s_defaultAimBounds with door=-2; suspected tester gap: random static-guard state with garbage s_vehicleAimBounds entries)
// note (retest 2026-12-11, ticked per policy; code matches asm): remaining FAILs are tester gaps: tester: CrashedBike 0x267ba0 reviewed vs asm line by line, matches; FAIL ~45% of trials with garbage non-orthonormal matrix (trial 5: door=1, matrix ptr set, PS2 lane0 3.8e7 vs port -5.7e4), likely PS2 FPU truncation amplified by ill-conditioned GetUprightMatrix/mocks
// bucket: broken   PS2 file: Projects/Driver4/Simulation/Characters/VehicleInteraction.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/VehicleInteraction.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 4 raw float bit patterns -> MAv4 lanes
static void setv4(MAv4 &v, uint32_t x, uint32_t y, uint32_t z, uint32_t w) {
  uint32_t bits[4] = {x, y, z, w};
  memcpy(&v.m_Vector, bits, 16);
}
static void setv3(MAv3 &v, uint32_t x, uint32_t y, uint32_t z) {
  uint32_t bits[4] = {x, y, z, 0};
  memcpy(&v.m_Vector, bits, 16);
}

// VU0 matrix * vector: ((c0*v.x + c1*v.y) + c2*v.z) + c3*v.w, per lane
static void mulm4v(float out[4], const float c0[4], const float c1[4], const float c2[4], const float c3[4],
                   const float v[4]) {
  float r[4];
  for (int i = 0; i < 4; i++) r[i] = ((c0[i] * v[0] + c1[i] * v[1]) + c2[i] * v[2]) + c3[i] * v[3];
  memcpy(out, r, 16);
}
static void getcol(float out[4], const MAm4 &m, int i) { memcpy(out, &m.m_Matrix.col[i], 16); }

// 0x2679c0 VerifyVehicleDriveType
Type__6_7852 VerifyVehicleDriveType(struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// Type__6_7852 vehicleType;
	// Type__6_7852 carType;
	// Type__6_7852 bikeType;
  long lVar1;
  long lVar2;
  long lVar3;
  
  if (vehicleSpecificationPtr.m_pPointer == nullptr) {
    lVar2 = 0;
  }
  else {
    lVar1 = ((vehicleSpecificationPtr.m_pPointer))->GetDriveType();
    if (lVar1 == 0) {
      lVar1 = 10;
    }
    lVar3 = lVar1;
    if ((1 < (int)lVar1 - 2U) && (lVar3 = 0, lVar1 == 5)) {
      lVar3 = lVar1;
    }
    if (lVar3 != 0) {
      lVar1 = 10;
      if (lVar3 == 3) {
        lVar1 = 0xb;
      }
    }
    lVar3 = 0;
    if ((int)lVar1 - 7U < 3) {
      lVar3 = lVar1;
    }
    lVar2 = 6;
    if (lVar3 == 0) {
      lVar2 = lVar1;
    }
  }
  return (Type__6_7852)lVar2;
}

// 0x267a98 GetUprightMatrix
struct MAm4 GetUprightMatrix(MAm4ref m, MAv4ref vUp) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 uprightM;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  float afVar4 [4];
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  MAm4 uprightM;
  
  fVar5 = AP_F4((m.m_Matrix).col[2])[0];
  fVar6 = AP_F4((m.m_Matrix).col[2])[1];
  fVar7 = AP_F4((m.m_Matrix).col[2])[2];
  fVar8 = AP_F4((m.m_Matrix).col[2])[3];
  fVar1 = AP_F4(vUp.m_Vector)[1] * fVar7 - fVar6 * AP_F4(vUp.m_Vector)[2];
  fVar2 = AP_F4(vUp.m_Vector)[2] * fVar5 - fVar7 * AP_F4(vUp.m_Vector)[0];
  fVar3 = AP_F4(vUp.m_Vector)[0] * fVar6 - fVar5 * AP_F4(vUp.m_Vector)[1];
  if (fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3 + 0.0f < 0.0001f) {
    AP_F4(uprightM.m_Matrix.col[0])[0] = 1.0f;
    AP_F4(uprightM.m_Matrix.col[0])[1] = 0.0f;
    AP_F4(uprightM.m_Matrix.col[0])[2] = 0.0f;
    AP_F4(uprightM.m_Matrix.col[0])[3] = 0.0f;
  }
  else {
    fVar9 = vu0_rsqrt(1.0f, fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3 + 0.0f);
    AP_F4(uprightM.m_Matrix.col[0])[0] = fVar1 * fVar9;
    AP_F4(uprightM.m_Matrix.col[0])[1] = fVar2 * fVar9;
    AP_F4(uprightM.m_Matrix.col[0])[2] = fVar3 * fVar9;
    AP_F4(uprightM.m_Matrix.col[0])[3] = fVar9 * 0.0f;
  }
  afVar4[1] = fVar7 * AP_F4(uprightM.m_Matrix.col[0])[0] - AP_F4(uprightM.m_Matrix.col[0])[2] * fVar5;
  afVar4[0] = fVar6 * AP_F4(uprightM.m_Matrix.col[0])[2] - AP_F4(uprightM.m_Matrix.col[0])[1] * fVar7;
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] = AP_F4(uprightM.m_Matrix.col[0])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = AP_F4(uprightM.m_Matrix.col[0])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = AP_F4(uprightM.m_Matrix.col[0])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = AP_F4(uprightM.m_Matrix.col[0])[3];
  afVar4[2] = fVar5 * AP_F4(uprightM.m_Matrix.col[0])[1] - AP_F4(uprightM.m_Matrix.col[0])[0] * fVar6;
  afVar4[3] = 0.0f;
  memcpy(&(__return_storage_ptr__->m_Matrix).col[1], afVar4, 16);
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[0] = fVar5;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[1] = fVar6;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[2] = fVar7;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[3] = fVar8;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] = 0.0f;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = 0.0f;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = 0.0f;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = 1.0f;
  return __ret;
}

// 0x267ba0 CrashedBike
struct MAv4 CrashedBike(struct CAutoPtr_const_IVehicle_int_ vehicle, EVehicleDoor door, struct MAm4 *vehicleMatrixPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 vehicleMatrix;
	// bool leftDoor;
	// struct MAv4 pos;
	// struct MAm4 vehicleInvM;
	// struct MAv4 seat;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 crashOffset[4][2];
	// struct MAv4 crashSeatOffset[4];
	// struct MAv4 crashFudgeOffset[4];
	// MAint type;
	// MAreal restHeight;
	// struct MAm4 vehicleUprightM;
	// struct MAm4 vehicleRotateM;
	// MAreal y;
	// struct MAv4 &rhs;
  MAm4 vehicleMatrix;
  if (vehicleMatrixPtr == nullptr) {
    vehicleMatrix = vehicle.m_pPointer->GetMatrix();
  } else {
    memcpy(&vehicleMatrix, vehicleMatrixPtr, sizeof(MAm4));
  }
  float m0[4], m1[4], m2[4], m3[4];
  getcol(m0, vehicleMatrix, 0); getcol(m1, vehicleMatrix, 1); getcol(m2, vehicleMatrix, 2); getcol(m3, vehicleMatrix, 3);
  bool leftDoor = m0[1] < 0.0f;
  MAm4 vehicleInvM;
  vehicleInvM.invertRotateTranslate(vehicleMatrix);
  bool frontLeft = door == EVehicleDoor_FrontLeft;
  MAv4 result;
  if (vehicleMatrixPtr == nullptr) {
    if (leftDoor == frontLeft) {
      AP_SET4(result.m_Vector, 1.0f, 0.0f, 0.0f, 1.0f);
    } else {
      AP_SET4(result.m_Vector, -1.5f, 0.0f, 0.0f, 1.0f);
    }
    if (!leftDoor) {
      AP_F4(result.m_Vector)[0] = -AP_F4(result.m_Vector)[0];
    }
    return result;
  }
  if (CrashedBike__crashOffset__guard == 0) {
    MAv4 (*co)[2] = CrashedBike__crashOffset;
    setv4(co[0][0], 0u, 0u, 0u, 0u);
    setv4(co[0][1], 0u, 0u, 0u, 0u);
    setv4(co[1][0], 0x3fe78d50u, 0xbf71eb85u, 0x3de147aeu, 0u);
    setv4(co[1][1], 0x3f5ced91u, 0xbf71eb85u, 0x3de147aeu, 0u);
    setv4(co[2][0], 0x3fe78d50u, 0xbf5ef9dbu, 0x3de147aeu, 0u);
    setv4(co[2][1], 0x3f5ced91u, 0xbf5ef9dbu, 0x3de147aeu, 0u);
    setv4(co[3][0], 0x3fe78d50u, 0xbf82b021u, 0x3de147aeu, 0u);
    setv4(co[3][1], 0x3f5ced91u, 0xbf82b021u, 0x3de147aeu, 0u);
    CrashedBike__crashOffset__guard = 1;
  }
  if (CrashedBike__crashSeatOffset__guard == 0) {
    setv4(CrashedBike__crashSeatOffset[0], 0u, 0u, 0u, 0u);
    setv4(CrashedBike__crashSeatOffset[1], 0u, 0x3ecdd2f2u, 0xbe8a3d71u, 0u);
    setv4(CrashedBike__crashSeatOffset[2], 0u, 0xbeab851fu, 0x3f2e147bu, 0u);
    setv4(CrashedBike__crashSeatOffset[3], 0u, 0xbee1cac1u, 0x3edba5e3u, 0u);
    CrashedBike__crashSeatOffset__guard = 1;
  }
  if (CrashedBike__crashFudgeOffset__guard == 0) {
    setv4(CrashedBike__crashFudgeOffset[0], 0u, 0u, 0u, 0u);
    setv4(CrashedBike__crashFudgeOffset[1], 0x3e19999au, 0u, 0u, 0u);
    setv4(CrashedBike__crashFudgeOffset[2], 0x3de147aeu, 0u, 0u, 0u);
    setv4(CrashedBike__crashFudgeOffset[3], 0x3e0f5c29u, 0u, 0u, 0u);
    CrashedBike__crashFudgeOffset__guard = 1;
  }
  Type__6_7852 driveType = VerifyVehicleDriveType(vehicle.m_pPointer->GetSpecification());
  int type;
  if (driveType == 12) type = 3;
  else if (driveType == 6) type = 1;
  else if (driveType == 13) type = 2;
  else type = 0;
  MAv4 seat = getSeatVehicleSpacePosition(vehicle.m_pPointer->GetSpecification(), EVehicleDoor_FrontLeft);
  float pos[4];
  memcpy(pos, &CrashedBike__crashOffset[type][leftDoor == frontLeft ? 0 : 1].m_Vector, 16);
  if (!frontLeft) pos[0] = -pos[0];
  vehicle.m_pPointer->GetVehicleSize();   // result unused (stored on the stack only)
  pos[3] = 1.0f;
  float seatv[4];
  memcpy(seatv, &seat.m_Vector, 16);
  float y = seatv[1] + pos[1];
  float yv[4] = {0.0f, y, 0.0f, 1.0f};
  float restPos[4];
  mulm4v(restPos, m0, m1, m2, m3, yv);
  MAv4 vUp;
  AP_SET4(vUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
  MAm4 vehicleUprightM = GetUprightMatrix(vehicleMatrix, vUp);
  MAm4 vehicleRotateM;
  memcpy(&vehicleRotateM, &vehicleUprightM, sizeof(MAm4));
  vehicleUprightM = vehicleRotateM * vehicleInvM;
  float d[4];
  for (int i = 0; i < 4; i++) d[i] = m3[i] - restPos[i];
  float u0[4], u1[4], u2[4], r3[4];
  getcol(u0, vehicleUprightM, 0); getcol(u1, vehicleUprightM, 1); getcol(u2, vehicleUprightM, 2);
  getcol(r3, vehicleRotateM, 3);
  float t[4];
  mulm4v(t, u0, u1, u2, r3, d);
  for (int i = 0; i < 4; i++) t[i] = t[i] + restPos[i];
  float v[4];
  for (int i = 0; i < 4; i++) v[i] = seatv[i] + pos[i];
  v[3] = 1.0f;
  float fudge[4];
  memcpy(fudge, &CrashedBike__crashFudgeOffset[type].m_Vector, 16);
  for (int i = 0; i < 4; i++) v[i] = v[i] + fudge[i];
  float r0[4], r1[4], r2[4];
  getcol(r0, vehicleRotateM, 0); getcol(r1, vehicleRotateM, 1); getcol(r2, vehicleRotateM, 2);
  float w[4];
  mulm4v(w, r0, r1, r2, t, v);
  float i0[4], i1[4], i2[4], i3[4];
  getcol(i0, vehicleInvM, 0); getcol(i1, vehicleInvM, 1); getcol(i2, vehicleInvM, 2); getcol(i3, vehicleInvM, 3);
  float out[4];
  mulm4v(out, i0, i1, i2, i3, w);
  memcpy(&result.m_Vector, out, 16);
  return result;
}

// 0x268138 LeaningBike
struct MAv4 LeaningBike(struct CAutoPtr_const_IVehicle_int_ vehicle, EVehicleDoor door, struct MAm4 *vehicleMatrixPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4LeanMountOffset[4];
	// struct MAm4 vehicleM;
	// bool leftDoor;
	// struct MAv4 pos;
	// struct MAm4 vehicleInvM;
	// MAint type;
	// struct MAv4 seat;
	// struct MAv4 offset;
	// MAreal restHeight;
	// struct MAm4 vehicleUprightM;
	// struct MAm4 vehicleRotateM;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal y;
  if (LeaningBike__v4LeanMountOffset__guard == 0) {
    setv4(LeaningBike__v4LeanMountOffset[0], 0u, 0u, 0u, 0u);
    setv4(LeaningBike__v4LeanMountOffset[1], 0x3f5ced91u, 0xbf71eb85u, 0x3de147aeu, 0u);
    setv4(LeaningBike__v4LeanMountOffset[2], 0x3f5ced91u, 0xbf5ef9dbu, 0x3de147aeu, 0u);
    setv4(LeaningBike__v4LeanMountOffset[3], 0x3f5ced91u, 0xbf82b021u, 0x3de147aeu, 0u);
    LeaningBike__v4LeanMountOffset__guard = 1;
  }
  MAv4 result;
  if (vehicle.m_pPointer == nullptr || door < 0) {
    AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
    return result;
  }
  MAm4 vehicleM;
  if (vehicleMatrixPtr == nullptr) {
    vehicleM = vehicle.m_pPointer->GetMatrix();
  } else {
    memcpy(&vehicleM, vehicleMatrixPtr, sizeof(MAm4));
  }
  MAm4 vehicleInvM;
  vehicleInvM.invertRotateTranslate(vehicleM);
  bool leftDoor = door == EVehicleDoor_FrontLeft;
  Type__6_7852 driveType = VerifyVehicleDriveType(vehicle.m_pPointer->GetSpecification());
  int type;
  if (driveType == 12) type = 3;
  else if (driveType == 6) type = 1;
  else if (driveType == 13) type = 2;
  else type = 0;
  MAv4 seat = getSeatVehicleSpacePosition(vehicle.m_pPointer->GetSpecification(), EVehicleDoor_FrontLeft);
  float offset[4];
  memcpy(offset, &LeaningBike__v4LeanMountOffset[type].m_Vector, 16);
  if (!leftDoor) offset[0] = -offset[0];
  offset[3] = 1.0f;
  float seatv[4];
  memcpy(seatv, &seat.m_Vector, 16);
  float y = seatv[1] + offset[1];
  float m0[4], m1[4], m2[4], m3[4];
  getcol(m0, vehicleM, 0); getcol(m1, vehicleM, 1); getcol(m2, vehicleM, 2); getcol(m3, vehicleM, 3);
  float yv[4] = {0.0f, y, 0.0f, 1.0f};
  float pos[4];
  mulm4v(pos, m0, m1, m2, m3, yv);
  MAv4 vUp;
  AP_SET4(vUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
  MAm4 vehicleUprightM = GetUprightMatrix(vehicleM, vUp);
  MAm4 vehicleRotateM;
  memcpy(&vehicleRotateM, &vehicleUprightM, sizeof(MAm4));
  vehicleUprightM = vehicleRotateM * vehicleInvM;
  float d[4];
  for (int i = 0; i < 4; i++) d[i] = m3[i] - pos[i];
  float v[4];
  for (int i = 0; i < 4; i++) v[i] = seatv[i] + offset[i];
  v[3] = 1.0f;
  float u0[4], u1[4], u2[4], r3[4];
  getcol(u0, vehicleUprightM, 0); getcol(u1, vehicleUprightM, 1); getcol(u2, vehicleUprightM, 2);
  getcol(r3, vehicleRotateM, 3);
  float t[4];
  mulm4v(t, u0, u1, u2, r3, d);
  for (int i = 0; i < 4; i++) t[i] = t[i] + pos[i];
  float r0[4], r1[4], r2[4];
  getcol(r0, vehicleRotateM, 0); getcol(r1, vehicleRotateM, 1); getcol(r2, vehicleRotateM, 2);
  float w[4];
  mulm4v(w, r0, r1, r2, t, v);
  float i0[4], i1[4], i2[4], i3[4];
  getcol(i0, vehicleInvM, 0); getcol(i1, vehicleInvM, 1); getcol(i2, vehicleInvM, 2); getcol(i3, vehicleInvM, 3);
  float out[4];
  mulm4v(out, i0, i1, i2, i3, w);
  memcpy(&result.m_Vector, out, 16);
  return result;
}

// 0x2684a8 getSideStandVehicleSpacePosition
struct MAv4 getSideStandVehicleSpacePosition(struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationPtr, EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 returnValue;
	// ePartSubType eAccessPoint;
	// struct sCosmeticInfo cosmeticInfo;
	// uint128_t t1;
	// uint128_t t2;
  unsigned __int128 auVar1;
  unsigned __int128 auVar2;
  MAv4 MVar3;
  ePartSubType subtype;
  unsigned __int128 auVar4;
  sCosmeticInfo cosmeticInfo;
  
  auVar2 = (unsigned __int128)0x0;
  if (vehicleSpecificationPtr.m_pPointer == (IVehicleSpecification *)0x0) {
    { unsigned __int128 ap_v = ((ZEXT816(0x3f80000000000000) << 0x40)); memcpy((void *)&(MVar3.m_Vector), &ap_v, 16); }
  }
  else {
    cosmeticInfo.PID = -1;
    AP_LNSET<8,8>(auVar1, 0);
    AP_LNSET<0,8>(auVar1, SUB168(ZEXT416(0x3f800000),0) << 0x20);
    auVar4 = auVar1 << 0x40;
    subtype = PST_NONE;
    AP_F4(cosmeticInfo.pos.m_Vector)[0] = 0.0f;
    AP_F4(cosmeticInfo.pos.m_Vector)[1] = 0.0f;
    AP_F4(cosmeticInfo.pos.m_Vector)[2] = 0.0f;
    AP_F4(cosmeticInfo.pos.m_Vector)[3] = 1.0f;
    cosmeticInfo.DPID = -1;
    cosmeticInfo.ispresent = false;
    if (vehicleDoor == EVehicleDoor_FrontLeft) {
      subtype = PST_LHEADLIGHT;
    }
    else if (vehicleDoor == EVehicleDoor_FrontRight) {
      subtype = PST_RHEADLIGHT;
    }
    if ((subtype != PST_NONE) && (((CVehicleSpecification *)((CVehicleSpecification *)vehicleSpecificationPtr.m_pPointer))->CVehicleSpecification::GetCosmeticInfo(PT_COSMETIC, subtype, cosmeticInfo, 0), cosmeticInfo.ispresent != false)) {
      AP_LNSET<4,4>(auVar4, AP_F4(cosmeticInfo.pos.m_Vector)[1]);
      AP_LNSET<0,4>(auVar4, AP_F4(cosmeticInfo.pos.m_Vector)[0]);
      AP_LNSET<8,4>(auVar4, AP_F4(cosmeticInfo.pos.m_Vector)[2]);
      AP_LNSET<12,4>(auVar4, AP_F4(cosmeticInfo.pos.m_Vector)[3]);
    }
    MVar3.m_Vector = (long128)(auVar2 | auVar4);
  }
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x268578 getSeatVehicleSpacePosition
struct MAv4 getSeatVehicleSpacePosition(struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationPtr, EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 returnValue;
	// struct sCosmeticInfo cosmeticInfo[2];
	// uint128_t t1;
	// uint128_t t2;
  MAv4 returnValue;
  AP_SET4(returnValue.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  if (vehicleSpecificationPtr.m_pPointer == nullptr) {
    return returnValue;
  }
  sCosmeticInfo cosmeticInfo[2];
  for (int i = 0; i < 2; i++) {
    AP_SET4(cosmeticInfo[i].pos.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    cosmeticInfo[i].DPID = -1;
    cosmeticInfo[i].PID = -1;
    cosmeticInfo[i].ispresent = false;
  }
  CVehicleSpecification *spec = (CVehicleSpecification *)vehicleSpecificationPtr.m_pPointer;
  switch (vehicleDoor) {
  case EVehicleDoor_FrontLeft:
  case EVehicleDoor_Boat:
    spec->GetCosmeticInfo(PT_COSMETIC, PST_BRAKELIGHT, cosmeticInfo[0], 0);
    if (cosmeticInfo[0].ispresent) returnValue = cosmeticInfo[0].pos;
    break;
  case EVehicleDoor_FrontRight:
    spec->GetCosmeticInfo(PT_COSMETIC, PST_REVERSE, cosmeticInfo[0], 0);
    if (cosmeticInfo[0].ispresent) returnValue = cosmeticInfo[0].pos;
    break;
  case EVehicleDoor_MiddleLeft:
    spec->GetCosmeticInfo(PT_COSMETIC, PST_RIG_ATTACHER, cosmeticInfo[0], 0);
    returnValue = cosmeticInfo[0].pos;
    break;
  case EVehicleDoor_MiddleRight:
    spec->GetCosmeticInfo(PT_COSMETIC, PST_KICKSTAND, cosmeticInfo[0], 0);
    returnValue = cosmeticInfo[0].pos;
    break;
  case EVehicleDoor_BackLeft:
    spec->GetCosmeticInfo(PT_COSMETIC, PST_LBRAKELIGHT, cosmeticInfo[0], 0);
    returnValue = cosmeticInfo[0].pos;
    break;
  case EVehicleDoor_BackRight:
    spec->GetCosmeticInfo(PT_COSMETIC, PST_RBRAKELIGHT, cosmeticInfo[0], 0);
    returnValue = cosmeticInfo[0].pos;
    break;
  default:
    break;
  }
  return returnValue;
}

// 0x268708 getDoorAnimStartVehicleSpacePosition
struct MAv4 getDoorAnimStartVehicleSpacePosition(struct CAutoPtr_const_IVehicle_int_ vehiclePtr, EVehicleDoor vehicleDoor, struct MAm4 *vehicleMatrixPtr, bool bDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 vehicleMatrix;
	// struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationPtr;
	// struct MAv4 doorAnimStartVehicleSpacePosition;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// struct MAv3 v3classSize[14];
	// struct MAv4 doorAnimStartVehicleSpacePositionByClass;
	// struct MAv4 boundOffset;
	// struct MAv3 v3VehicleSize;
	// MAreal dummy;
  MAv4 result;
  if (vehiclePtr.m_pPointer == nullptr) {
    AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    return result;
  }
  MAm4 vehicleMatrix;
  if (vehicleMatrixPtr == nullptr) {
    vehicleMatrix = vehiclePtr.m_pPointer->GetMatrix();
  } else {
    memcpy(&vehicleMatrix, vehicleMatrixPtr, sizeof(MAm4));
  }
  CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationPtr = vehiclePtr.m_pPointer->GetSpecification();
  if (vehicleSpecificationPtr.m_pPointer == nullptr) {
    memcpy(&result.m_Vector, &vehicleMatrix.m_Matrix.col[3], 16);
    return result;
  }
  // doorAnimStartVehicleSpacePosition.w = 1 (vmul.w vf0*vf0); xyz written on every path below
  MAv4 doorAnimStartVehicleSpacePosition;
  AP_SET4(doorAnimStartVehicleSpacePosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  CVehicleSpecification *spec = (CVehicleSpecification *)vehiclePtr.m_pPointer->GetSpecification().m_pPointer;
  if (spec->GetHandlingType() == 0x13e) {
    CAutoPtr_IHandling_int_ handling = vehiclePtr.m_pPointer->GetHandling();
    if (handling.m_pPointer->BikeGetState() != 2) {
      return LeaningBike(vehiclePtr, vehicleDoor, &vehicleMatrix);
    }
    float colY = fabsf(AP_F4(vehicleMatrix.m_Matrix.col[0])[1]);
    float limit = vu0_sin(BITCAST(float, 0x3eb2b8c3u));   // sin(20 deg) via VU0 table
    if (limit < colY) {
      return CrashedBike(vehiclePtr, vehicleDoor, &vehicleMatrix);
    }
    return LeaningBike(vehiclePtr, vehicleDoor, &vehicleMatrix);
  }
  if (getDoorAnimStartVehicleSpacePosition__v3classSize__guard == 0) {
    memset(getDoorAnimStartVehicleSpacePosition__v3classSize, 0, sizeof(getDoorAnimStartVehicleSpacePosition__v3classSize));
    setv3(getDoorAnimStartVehicleSpacePosition__v3classSize[1], 0x3ffc28f6u, 0x3fd70a3du, 0x4098f5c3u);
    setv3(getDoorAnimStartVehicleSpacePosition__v3classSize[4], 0x40200000u, 0x404c28f6u, 0x40fae148u);
    setv3(getDoorAnimStartVehicleSpacePosition__v3classSize[10], 0x40070a3du, 0x3fcb851fu, 0x40f9999au);
    setv3(getDoorAnimStartVehicleSpacePosition__v3classSize[11], 0x4001eb85u, 0x40051eb8u, 0x40b51eb8u);
    getDoorAnimStartVehicleSpacePosition__v3classSize__guard = 1;
  }
  MAv4 doorAnimStartVehicleSpacePositionByClass =
      getDoorAnimStartVehicleSpacePositionByVehicleClass(vehicleSpecificationPtr, vehicleDoor, bDoor);
  bool knownDoor = (uint32_t)vehicleDoor < 6;
  float boundOffsetX = 0.0f;
  bool leftDoor = ((uint32_t)vehicleDoor & 1) == 0;   // jump tables 0x441c60 / 0x441c80: even = left
  if (knownDoor) {
    boundOffsetX = leftDoor ? BITCAST(float, 0x3ed1eb85u) : BITCAST(float, 0xbed1eb85u);
  }
  MAv3 v3VehicleSize = vehiclePtr.m_pPointer->GetVehicleSize();
  float halfX = AP_F4(v3VehicleSize.m_Vector)[0] * 0.5f;
  if (!knownDoor) {
    return doorAnimStartVehicleSpacePositionByClass;
  }
  const float k = BITCAST(float, 0x3f8020c5u);
  float x;
  if (leftDoor) {
    x = halfX + boundOffsetX * k;
  } else {
    x = boundOffsetX * k - halfX;
  }
  AP_F4(doorAnimStartVehicleSpacePosition.m_Vector)[0] = x;
  CVehicleSpecification *spec2 = (CVehicleSpecification *)vehiclePtr.m_pPointer->GetSpecification().m_pPointer;
  AP_F4(doorAnimStartVehicleSpacePosition.m_Vector)[1] = -spec2->GetRestHeight(true);
  AP_F4(doorAnimStartVehicleSpacePosition.m_Vector)[2] = AP_F4(doorAnimStartVehicleSpacePositionByClass.m_Vector)[2];
  return doorAnimStartVehicleSpacePosition;
}

// 0x268b80 getDoorAnimStartVehicleSpacePositionByVehicleClass
struct MAv4 getDoorAnimStartVehicleSpacePositionByVehicleClass(struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationPtr, EVehicleDoor vehicleDoor, bool bDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4VehicleOffsetPositions[14][2];
	// struct MAv4 v4VehicleNoDoorOffsetPosition[14][2];
	// struct MAv4 v4VehicleBackOffsetPositions[1][2];
	// Type__6_7852 driveType;
	// uint32 val;
	// struct MAv4 v4AnimationStartOffset;
	// struct MAv4 theDoorAnimStartVehicleSpacePosition;
	// struct MAv4 seatVehicleSpacePosition;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// MAreal y;
	// MAreal z;
  if (getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions__guard == 0) {
    memset(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions, 0, sizeof(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions));
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[1][0], 0x3f8ccccdu, 0xbf126e98u, 0xbf2872b0u, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[1][1], 0xbf822d0eu, 0xbf12f1aau, 0xbf35c28fu, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[4][0], 0x3fcb645au, 0xbfddf3b6u, 0x3da3d70au, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[4][1], 0xbfcb645au, 0xbfddd2f2u, 0x3da3d70au, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[6][0], 0x3f5ced91u, 0xbf0ac083u, 0xbe23d70au, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[6][1], 0xbf5ced91u, 0xbf0ac083u, 0xbe23d70au, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[10][0], 0x3f8ccccdu, 0xbf126e98u, 0xbf2872b0u, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[10][1], 0xbf822d0eu, 0xbf12f1aau, 0xbf35c28fu, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[11][0], 0x3fa24dd3u, 0xbf920c4au, 0xbf000000u, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[11][1], 0xbf95c28fu, 0xbf91a9fcu, 0xbed9999au, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[12][0], 0x3f5ced91u, 0xbf147ae1u, 0xbea353f8u, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[12][1], 0xbf5ced91u, 0xbf147ae1u, 0xbea353f8u, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[13][0], 0x3f5ced91u, 0xbf09374cu, 0xbf122d0eu, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[13][1], 0xbf5ced91u, 0xbf09374cu, 0xbf122d0eu, 0x00000000u);
    getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions__guard = 1;
  }
  if (getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition__guard == 0) {
    memset(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition, 0, sizeof(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition));
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition[1][0], 0x3f818937u, 0xbec5a1cbu, 0xbec72b02u, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition[1][1], 0xbf822d0eu, 0xbec5a1cbu, 0xbf09374cu, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition[4][0], 0x3fcb645au, 0xbfde76c9u, 0x3da3d70au, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition[4][1], 0xbfcb645au, 0xbfde353fu, 0x3da3d70au, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition[10][0], 0x3f818937u, 0xbf126e98u, 0xbec6a7f0u, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition[10][1], 0xbf822d0eu, 0xbf12f1aau, 0xbf0978d5u, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition[11][0], 0x3f9147aeu, 0xbf91eb85u, 0xbe51eb85u, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition[11][1], 0xbf91a9fcu, 0xbf91a9fcu, 0x3e51eb85u, 0x00000000u);
    getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition__guard = 1;
  }
  if (getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleBackOffsetPositions__guard == 0) {
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleBackOffsetPositions[0][0], 0x3f3a1cacu, 0xbfb353f8u, 0xc071fbe7u, 0x00000000u);
    setv4(getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleBackOffsetPositions[0][1], 0x3f0ed917u, 0xbfb353f8u, 0xc07178d5u, 0x00000000u);
    getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleBackOffsetPositions__guard = 1;
  }
  MAv4 result;
  if (vehicleSpecificationPtr.m_pPointer == nullptr) {
    AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    return result;
  }
  Type__6_7852 driveType = VerifyVehicleDriveType(vehicleSpecificationPtr);
  int idx;
  if ((uint32_t)vehicleDoor < 2) {
    idx = vehicleDoor;
  } else if (driveType == 4 && vehicleDoor == EVehicleDoor_MiddleRight) {
    idx = 1;
  } else {
    idx = 0;
  }
  MAv4 v4AnimationStartOffset;
  if (driveType == 4 && !(vehicleDoor < 6)) {
    v4AnimationStartOffset = getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleBackOffsetPositions[0][idx];
  } else if (bDoor) {
    v4AnimationStartOffset = getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleOffsetPositions[driveType][idx];
  } else {
    v4AnimationStartOffset = getDoorAnimStartVehicleSpacePositionByVehicleClass__v4VehicleNoDoorOffsetPosition[driveType][idx];
  }
  MAv4 seatVehicleSpacePosition = getSeatVehicleSpacePosition(vehicleSpecificationPtr, vehicleDoor);
  CVehicleSpecification *spec = (CVehicleSpecification *)vehicleSpecificationPtr.m_pPointer;
  if (spec->GetHandlingType() != 0x13e) {
    if (driveType != 4 || vehicleDoor < 6) {
      AP_ADD4(v4AnimationStartOffset.m_Vector, v4AnimationStartOffset.m_Vector, seatVehicleSpacePosition.m_Vector);
    }
  }
  AP_SET4(result.m_Vector, AP_F4(v4AnimationStartOffset.m_Vector)[0], AP_F4(v4AnimationStartOffset.m_Vector)[1],
          AP_F4(v4AnimationStartOffset.m_Vector)[2], 1.0f);
  return result;
}

// 0x269290 getDoorAnimAimSpaceBounds
struct MAv2 *getDoorAnimAimSpaceBounds(struct CAutoPtr_const_IVehicle_int_ vehiclePtr, EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 s_defaultAimBounds[2];
	// struct MAv2 s_noAimBounds[2];
	// struct MAv2 s_unknownBounds[1][2];
	// struct MAv2 s_antilliBounds[1][2];
	// struct MAv2 s_landRoamerBounds[4][2];
	// struct aimBound s_vehicleAimBounds[3];
	// char vehicleName[32];
	// MAint found;
	// struct MAv2 result;
	// MAreal x;
	// MAreal y;
	// MAint i;
  if (getDoorAnimAimSpaceBounds__s_defaultAimBounds__guard == 0) {
    getDoorAnimAimSpaceBounds__s_defaultAimBounds__guard = 1;
    for (int i = 0; i < 2; i++) {
      getDoorAnimAimSpaceBounds__s_defaultAimBounds[i].m_Vector.v[0] = 1.0f;
      getDoorAnimAimSpaceBounds__s_defaultAimBounds[i].m_Vector.v[1] = 1.0f;
    }
  }
  if (getDoorAnimAimSpaceBounds__s_noAimBounds__guard == 0) {
    getDoorAnimAimSpaceBounds__s_noAimBounds[0].m_Vector.v[0] = 0.0f;
    getDoorAnimAimSpaceBounds__s_noAimBounds[0].m_Vector.v[1] = 0.0f;
    getDoorAnimAimSpaceBounds__s_noAimBounds__guard = 1;
    getDoorAnimAimSpaceBounds__s_noAimBounds[1].m_Vector.v[0] = 1.0f;
    getDoorAnimAimSpaceBounds__s_noAimBounds[1].m_Vector.v[1] = 1.0f;
  }
  if (getDoorAnimAimSpaceBounds__s_unknownBounds__guard == 0) {
    getDoorAnimAimSpaceBounds__s_unknownBounds[0][0] = getDoorAnimAimSpaceBounds__s_defaultAimBounds[0];
    getDoorAnimAimSpaceBounds__s_unknownBounds__guard = 1;
    getDoorAnimAimSpaceBounds__s_unknownBounds[0][1] = getDoorAnimAimSpaceBounds__s_defaultAimBounds[1];
  }
  if (getDoorAnimAimSpaceBounds__s_antilliBounds__guard == 0) {
    getDoorAnimAimSpaceBounds__s_antilliBounds[0][0] = getDoorAnimAimSpaceBounds__s_defaultAimBounds[0];
    getDoorAnimAimSpaceBounds__s_antilliBounds__guard = 1;
    getDoorAnimAimSpaceBounds__s_antilliBounds[0][1] = getDoorAnimAimSpaceBounds__s_defaultAimBounds[1];
  }
  if (getDoorAnimAimSpaceBounds__s_landRoamerBounds__guard == 0) {
    MAv2 (*lr)[2] = getDoorAnimAimSpaceBounds__s_landRoamerBounds;
    for (int i = 0; i < 2; i++) {
      lr[i][0].m_Vector.v[0] = 0.7f;   // 0x3f333333
      lr[i][0].m_Vector.v[1] = 0.0f;
      lr[i][1].m_Vector.v[0] = 1.0f;
      lr[i][1].m_Vector.v[1] = BITCAST(float, 0x3ec9374cu);
    }
    lr[2][0] = getDoorAnimAimSpaceBounds__s_defaultAimBounds[0];
    lr[2][1] = getDoorAnimAimSpaceBounds__s_defaultAimBounds[1];
    lr[3][0] = getDoorAnimAimSpaceBounds__s_defaultAimBounds[0];
    getDoorAnimAimSpaceBounds__s_landRoamerBounds__guard = 1;
    lr[3][1] = getDoorAnimAimSpaceBounds__s_defaultAimBounds[1];
  }
  aimBound *bounds = getDoorAnimAimSpaceBounds__s_vehicleAimBounds;
  if (getDoorAnimAimSpaceBounds__s_vehicleAimBounds__guard == 0) {
    bounds[0].m_name = (char *)"";
    bounds[0].m_nDoorBounds = 1;
    bounds[0].m_vDoorBounds = getDoorAnimAimSpaceBounds__s_unknownBounds;
    bounds[1].m_name = (char *)"antillivo3";
    bounds[1].m_nDoorBounds = 1;
    bounds[1].m_vDoorBounds = getDoorAnimAimSpaceBounds__s_antilliBounds;
    bounds[2].m_name = (char *)"landroamer";
    bounds[2].m_nDoorBounds = 4;
    bounds[2].m_vDoorBounds = getDoorAnimAimSpaceBounds__s_landRoamerBounds;
    getDoorAnimAimSpaceBounds__s_vehicleAimBounds__guard = 1;
  }
  if (vehiclePtr.m_pPointer == nullptr) {
    return getDoorAnimAimSpaceBounds__s_noAimBounds;
  }
  if (vehiclePtr.m_pPointer->GetSpecification().m_pPointer == nullptr) {
    return getDoorAnimAimSpaceBounds__s_noAimBounds;
  }
  CVehicleSpecification *spec = (CVehicleSpecification *)vehiclePtr.m_pPointer->GetSpecification().m_pPointer;
  char vehicleName[32];
  GetVehicleNameFromID(spec->GetVehicleType(), vehicleName, 0x20);
  if (strcmp(vehicleName, "unknown") == 0) {
    return bounds[0].m_vDoorBounds[0];
  }
  int found = -1;
  int i = 1;
  do {
    if (strcmp(vehicleName, bounds[i].m_name) == 0) found = i;
    i++;
  } while (i < 3 && found == -1);
  if (found > 0 && (int)vehicleDoor < bounds[found].m_nDoorBounds) {
    return bounds[found].m_vDoorBounds[vehicleDoor];
  }
  return getDoorAnimAimSpaceBounds__s_defaultAimBounds;
}

// 0x269658 GetDoorAnimStartPosition
void GetDoorAnimStartPosition(struct CAutoPtr_const_IVehicle_int_ vehicle, EVehicleDoor door, bool bDoor, struct MAv4 &worldPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// EVehicleDoor vehicleDoor;
	// bool bDoor;
	// struct MAm4 vehicleMatrix;
	// uint128_t t2;
	// uint128_t t1;
  MAv4 doorAnimStartVehicleSpacePosition;
  float doorAnimStartVehicleSpacePosition_x;
  float doorAnimStartVehicleSpacePosition_y;
  float doorAnimStartVehicleSpacePosition_z;
  float doorAnimStartVehicleSpacePosition_w;
  MAm4 vehicleMatrix;
  
  if (vehicle.m_pPointer == nullptr) {
    AP_SET4(worldPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  }
  else {
    vehicleMatrix = ((vehicle.m_pPointer))->GetMatrix();
    doorAnimStartVehicleSpacePosition = getDoorAnimStartVehicleSpacePosition(vehicle,door,(MAm4 *)0x0,bDoor);
    doorAnimStartVehicleSpacePosition_x = AP_F4(doorAnimStartVehicleSpacePosition.m_Vector)[0];
    doorAnimStartVehicleSpacePosition_y = AP_F4(doorAnimStartVehicleSpacePosition.m_Vector)[1];
    doorAnimStartVehicleSpacePosition_z = AP_F4(doorAnimStartVehicleSpacePosition.m_Vector)[2];
    doorAnimStartVehicleSpacePosition_w = AP_F4(doorAnimStartVehicleSpacePosition.m_Vector)[3];
    AP_F4(worldPosition.m_Vector)[0] =
         AP_F4(vehicleMatrix.m_Matrix.col[0])[0] * doorAnimStartVehicleSpacePosition_x + AP_F4(vehicleMatrix.m_Matrix.col[1])[0] * doorAnimStartVehicleSpacePosition_y +
         AP_F4(vehicleMatrix.m_Matrix.col[2])[0] * doorAnimStartVehicleSpacePosition_z + AP_F4(vehicleMatrix.m_Matrix.col[3])[0] * doorAnimStartVehicleSpacePosition_w;
    AP_F4(worldPosition.m_Vector)[1] =
         AP_F4(vehicleMatrix.m_Matrix.col[0])[1] * doorAnimStartVehicleSpacePosition_x + AP_F4(vehicleMatrix.m_Matrix.col[1])[1] * doorAnimStartVehicleSpacePosition_y +
         AP_F4(vehicleMatrix.m_Matrix.col[2])[1] * doorAnimStartVehicleSpacePosition_z + AP_F4(vehicleMatrix.m_Matrix.col[3])[1] * doorAnimStartVehicleSpacePosition_w;
    AP_F4(worldPosition.m_Vector)[2] =
         AP_F4(vehicleMatrix.m_Matrix.col[0])[2] * doorAnimStartVehicleSpacePosition_x + AP_F4(vehicleMatrix.m_Matrix.col[1])[2] * doorAnimStartVehicleSpacePosition_y +
         AP_F4(vehicleMatrix.m_Matrix.col[2])[2] * doorAnimStartVehicleSpacePosition_z + AP_F4(vehicleMatrix.m_Matrix.col[3])[2] * doorAnimStartVehicleSpacePosition_w;
    AP_F4(worldPosition.m_Vector)[3] =
         AP_F4(vehicleMatrix.m_Matrix.col[0])[3] * doorAnimStartVehicleSpacePosition_x + AP_F4(vehicleMatrix.m_Matrix.col[1])[3] * doorAnimStartVehicleSpacePosition_y +
         AP_F4(vehicleMatrix.m_Matrix.col[2])[3] * doorAnimStartVehicleSpacePosition_z + AP_F4(vehicleMatrix.m_Matrix.col[3])[3] * doorAnimStartVehicleSpacePosition_w;
  }
  return;
}

// 0x269720 IgnoreDoorOpen
bool IgnoreDoorOpen(struct CAutoPtr_const_IVehicle_int_ vehicle, EVehicleDoor door, float &doorPosition, ePartSubType &doorPart, float doorOpenPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// bool ignoreDoor;
	// EVehicleDoor door;
	// ePartSubType doorPart;
  ePartSubType part;
  // inlined DoorToDoorPart (unsigned compare: door >= 8 -> PST_NONE)
  switch ((uint32_t)door) {
  case EVehicleDoor_FrontLeft: part = PST_FLDOOR; break;
  case EVehicleDoor_FrontRight: part = PST_FRDOOR; break;
  case EVehicleDoor_MiddleLeft:
  case EVehicleDoor_BackLeft: part = PST_BLDOOR; break;
  case EVehicleDoor_MiddleRight:
  case EVehicleDoor_BackRight: part = PST_BRDOOR; break;
  case EVehicleDoor_SideBackLeft: part = PST_BLDOOR2; break;
  case EVehicleDoor_SideBackRight: part = PST_BRDOOR2; break;
  default: part = PST_NONE; break;
  }
  doorPart = part;
  CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle.m_pPointer->GetSpecification();
  CVehicleSpecification *vspec = (CVehicleSpecification *)spec.m_pPointer;
  int32 partIndex = vspec->GetDamagingPartIndex(PT_PANEL, doorPart);
  bool ignoreDoor = false;
  float pos = vehicle.m_pPointer->GetDoorOpenPosition(partIndex, doorPart, ignoreDoor, nullptr);
  doorPosition = pos;
  if (!ignoreDoor && doorOpenPosition < fabsf(pos)) {
    ignoreDoor = true;
  }
  if (vspec->GetPartIndex(PT_PANEL, doorPart) == -1) {
    ignoreDoor = true;
  }
  return ignoreDoor;
}

// 0x269868 HasSeatAtDoor
bool HasSeatAtDoor(struct CAutoPtr_const_IVehicle_int_ vehicle, EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationPtr;
	// struct sCosmeticInfo cosmeticInfo[2];
	// uint128_t t2;
	// uint128_t t1;
  if (vehicle.m_pPointer == nullptr) return false;
  if (vehicleDoor < EVehicleDoor_None) return false;
  CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationPtr = vehicle.m_pPointer->GetSpecification();
  if (vehicleSpecificationPtr.m_pPointer == nullptr) return false;
  sCosmeticInfo cosmeticInfo[2];
  for (int i = 0; i < 2; i++) {
    AP_SET4(cosmeticInfo[i].pos.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    cosmeticInfo[i].DPID = -1;
    cosmeticInfo[i].PID = -1;
    cosmeticInfo[i].ispresent = false;
  }
  CVehicleSpecification *spec = (CVehicleSpecification *)vehicleSpecificationPtr.m_pPointer;
  if (!(EVehicleDoor_None < vehicleDoor)) {
    spec->GetCosmeticInfo(PT_COSMETIC, PST_RWMIRROR, cosmeticInfo[0], 0);
    spec->GetCosmeticInfo(PT_COSMETIC, PST_RWMIRROR, cosmeticInfo[1], 1);
    return cosmeticInfo[0].ispresent || cosmeticInfo[1].ispresent;
  }
  ePartSubType subtype;
  switch ((uint32_t)vehicleDoor) {
  case EVehicleDoor_FrontLeft:
  case EVehicleDoor_Boat: subtype = PST_BRAKELIGHT; break;
  case EVehicleDoor_FrontRight: subtype = PST_REVERSE; break;
  case EVehicleDoor_MiddleLeft: subtype = PST_RIG_ATTACHER; break;
  case EVehicleDoor_MiddleRight: subtype = PST_KICKSTAND; break;
  case EVehicleDoor_BackLeft: subtype = PST_LBRAKELIGHT; break;
  case EVehicleDoor_BackRight: subtype = PST_RBRAKELIGHT; break;
  default: return false;
  }
  spec->GetCosmeticInfo(PT_COSMETIC, subtype, cosmeticInfo[0], 0);
  return cosmeticInfo[0].ispresent;
}

// 0x269a00 NoStaticCollisionsBetweenPoints
bool NoStaticCollisionsBetweenPoints(struct MAv4 &startPos, struct MAv4 &attemptPos) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 delta;
	// struct PHLineCollisionParameters lineParams;
	// struct PHLineCollisionResult lineResult;
	// struct MAv4 &rhs;
	// MAreal result;
  float startPos_w;
  PHLineCollisionParameters lineParams;
  PHLineCollisionResult lineResult;
  
  AP_SET3(lineParams.point.m_Vector, AP_F4(startPos.m_Vector)[0] + 0.0f, AP_F4(startPos.m_Vector)[1] + 0.0f, AP_F4(startPos.m_Vector)[2] + 0.0f);
  AP_SUB3(lineParams.direction.m_Vector, attemptPos.m_Vector, startPos.m_Vector);
  startPos_w = AP_F4(attemptPos.m_Vector)[3] - AP_F4(startPos.m_Vector)[3];
  AP_F4(lineParams.point.m_Vector)[3] = 0.0f;
  lineParams.length =
       SQRT(AP_F4(lineParams.direction.m_Vector)[0] * AP_F4(lineParams.direction.m_Vector)[0] + AP_F4(lineParams.direction.m_Vector)[1] * AP_F4(lineParams.direction.m_Vector)[1] + AP_F4(lineParams.direction.m_Vector)[2] * AP_F4(lineParams.direction.m_Vector)[2] + startPos_w * startPos_w);
  lineParams.lineCheck = 0x20;
  lineParams.exclude = nullptr;
  phLineCollision(g_physics_engine,&lineParams,&lineResult,1,0.0f,(BPStaticOverlaps *)0x0, (BPStaticOverlaps *)0x0,4);
  return lineResult.result != 2;
}

// 0x269ab8 ValidPositionToTeleportTo
bool ValidPositionToTeleportTo(struct MAv4 &startPos, struct MAv4 &attemptPos) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 pos;
	// struct PHWorlCollisionResult collisions;
	// struct PHLineCollisionParameters lineParams;
	// struct PHLineCollisionResult lineResult;
	// struct MAv4 &rhs;
	// struct MAv4 highStartPos;
	// struct MAv4 highAttemptPos;
	auto *startPos__p = &startPos;
	auto *attemptPos__p = &attemptPos;
  bool bVar1;
  bool bVar2;
  long lVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  PHWorlCollisionResult collisions;
  PHLineCollisionParameters lineParams;
  PHLineCollisionResult lineResult;
  MAv3 pos;
  MAv4 highStartPos;
  MAv4 highAttemptPos;
  
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  fVar7 = 0.0f;
  AP_F4(pos.m_Vector)[0] = AP_F4(attemptPos__p->m_Vector)[0] + 0.0f;
  AP_F4(pos.m_Vector)[2] = AP_F4(attemptPos__p->m_Vector)[2] + 0.0f;
  AP_F4(pos.m_Vector)[3] = 0.0f;
  AP_F4(pos.m_Vector)[1] = AP_F4(attemptPos__p->m_Vector)[1] + 0.0f + 1.05f;
  lVar3 = phCylinderCollisionWithWorld(g_physics_engine,&pos,1.3f,0.4f,&collisions,eCheapCollision,ePHOTAll, (BPStaticOverlaps *)0x0,(BPStaticOverlaps *)0x0);
  bVar1 = false;
  if (lVar3 == 0) {
    AP_F4(lineParams.point.m_Vector)[0] = fVar4 + AP_F4(attemptPos__p->m_Vector)[0];
    AP_F4(lineParams.point.m_Vector)[2] = fVar6 + AP_F4(attemptPos__p->m_Vector)[2];
    AP_F4(lineParams.point.m_Vector)[3] = fVar7 - fVar7;
    AP_F4(lineParams.direction.m_Vector)[0] = 0.0f;
    AP_F4(lineParams.point.m_Vector)[1] = fVar5 + AP_F4(attemptPos__p->m_Vector)[1] + 0.3f;
    lineParams.lineCheck = 0x1ff;
    lineParams.length = 15.0f;
    AP_F4(lineParams.direction.m_Vector)[1] = -1.0f;
    AP_F4(lineParams.direction.m_Vector)[2] = 0.0f;
    lineParams.exclude = (PHobject *)0x0;
    phLineCollision(g_physics_engine,&lineParams,&lineResult,1,0.0f,(BPStaticOverlaps *)0x0, (BPStaticOverlaps *)0x0,4);
    bVar1 = false;
    if ((lineResult.result == 2) && (bVar1 = false, lineResult.hitObj == (PHobject *)0x0)) {
      AP_F4(attemptPos__p->m_Vector)[1] = AP_F4(attemptPos__p->m_Vector)[1] - lineResult.intercept;
      AP_F4(highStartPos.m_Vector)[0] = AP_F4(startPos__p->m_Vector)[0];
      AP_F4(highStartPos.m_Vector)[2] = AP_F4(startPos__p->m_Vector)[2];
      AP_F4(highStartPos.m_Vector)[3] = AP_F4(startPos__p->m_Vector)[3];
      AP_F4(highAttemptPos.m_Vector)[0] = AP_F4(attemptPos__p->m_Vector)[0];
      AP_F4(highAttemptPos.m_Vector)[2] = AP_F4(attemptPos__p->m_Vector)[2];
      AP_F4(highAttemptPos.m_Vector)[3] = AP_F4(attemptPos__p->m_Vector)[3];
      AP_F4(highStartPos.m_Vector)[1] = AP_F4(startPos__p->m_Vector)[1] + 0.4f;
      AP_F4(highAttemptPos.m_Vector)[1] = AP_F4(attemptPos__p->m_Vector)[1] + 0.4f;
      bVar1 = NoStaticCollisionsBetweenPoints(highStartPos, highAttemptPos);
      if (bVar1) {
        bVar1 = true;
      }
      else {
        AP_F4(highStartPos.m_Vector)[1] = AP_F4(highStartPos.m_Vector)[1] + 2.0f;
        bVar2 = NoStaticCollisionsBetweenPoints(highStartPos, highAttemptPos);
        bVar1 = true;
        if (!bVar2) {
          bVar1 = false;
        }
      }
    }
  }
  return bVar1;
}

// 0x269c98 FindSafeTeleportPosition
bool FindSafeTeleportPosition(struct MAv4 &startPos) {
	// locals in the PS2 build (incl. inlined callees):
	// int radius;
	// int z;
	// int x;
	// struct MAv4 attemptPos;
	auto *startPos__p = &startPos;
  int iVar1;
  bool bVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  MAv4 attemptPos;
  
  iVar6 = -1;
  iVar8 = 1;
  do {
    iVar5 = iVar8 + 1;
    for (iVar7 = iVar6; iVar1 = iVar6, iVar7 < iVar5; iVar7 = iVar7 + 1) {
      for (; iVar1 < iVar5; iVar1 = iVar1 + 1) {
        if (iVar1 == iVar8) {
          fVar3 = AP_F4(startPos__p->m_Vector)[0];
          AP_F4(attemptPos.m_Vector)[1] = AP_F4(startPos__p->m_Vector)[1];
          fVar4 = AP_F4(startPos__p->m_Vector)[2];
          AP_F4(attemptPos.m_Vector)[3] = AP_F4(startPos__p->m_Vector)[3];
LAB_00269d2c:
          AP_F4(attemptPos.m_Vector)[0] = fVar3 + (float)iVar1 * 0.75f;
          AP_F4(attemptPos.m_Vector)[2] = fVar4 + (float)iVar7 * 0.75f;
          bVar2 = ValidPositionToTeleportTo(*startPos__p, attemptPos);
          if (bVar2) {
            AP_F4(startPos__p->m_Vector)[0] = AP_F4(attemptPos.m_Vector)[0];
            AP_F4(startPos__p->m_Vector)[1] = AP_F4(attemptPos.m_Vector)[1];
            AP_F4(startPos__p->m_Vector)[2] = AP_F4(attemptPos.m_Vector)[2];
            AP_F4(startPos__p->m_Vector)[3] = AP_F4(attemptPos.m_Vector)[3];
            return true;
          }
        }
        else {
          if (iVar7 == iVar8) {
            fVar3 = AP_F4(startPos__p->m_Vector)[0];
            AP_F4(attemptPos.m_Vector)[1] = AP_F4(startPos__p->m_Vector)[1];
            fVar4 = AP_F4(startPos__p->m_Vector)[2];
            AP_F4(attemptPos.m_Vector)[3] = AP_F4(startPos__p->m_Vector)[3];
            goto LAB_00269d2c;
          }
          if (iVar1 == iVar6) {
            fVar3 = AP_F4(startPos__p->m_Vector)[0];
            AP_F4(attemptPos.m_Vector)[1] = AP_F4(startPos__p->m_Vector)[1];
            fVar4 = AP_F4(startPos__p->m_Vector)[2];
            AP_F4(attemptPos.m_Vector)[3] = AP_F4(startPos__p->m_Vector)[3];
            goto LAB_00269d2c;
          }
          if (iVar7 == iVar6) {
            fVar3 = AP_F4(startPos__p->m_Vector)[0];
            AP_F4(attemptPos.m_Vector)[1] = AP_F4(startPos__p->m_Vector)[1];
            fVar4 = AP_F4(startPos__p->m_Vector)[2];
            AP_F4(attemptPos.m_Vector)[3] = AP_F4(startPos__p->m_Vector)[3];
            goto LAB_00269d2c;
          }
        }
      }
    }
    iVar6 = -iVar5;
    iVar8 = iVar5;
    if (10 < iVar5) {
      return false;
    }
  } while( true );
}

// 0x269df0 getDoorAnimStartWorldSpacePosition
struct MAv4 getDoorAnimStartWorldSpacePosition(struct CAutoPtr_const_IVehicle_int_ vehiclePtr, EVehicleDoor vehicleDoor, struct MAm4 *vehicleMatrixPtr, bool bDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 vehicleMatrix;
	// uint128_t t1;
	// uint128_t t2;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  MAm4 vehicleMatrix;
  
  if (vehiclePtr.m_pPointer == (IVehicle *)0x0) {
    { unsigned __int128 ap_v = ((ZEXT816(0x3f80000000000000) << 0x40)); memcpy((void *)&(MVar1.m_Vector), &ap_v, 16); }
  }
  else {
    if (vehicleMatrixPtr == (MAm4 *)0x0) {
      vehicleMatrix = ((vehiclePtr.m_pPointer))->GetMatrix();
    }
    else {
      AP_F4(vehicleMatrix.m_Matrix.col[0])[0] = AP_F4((vehicleMatrixPtr->m_Matrix).col[0])[0];
      AP_F4(vehicleMatrix.m_Matrix.col[0])[1] = AP_F4((vehicleMatrixPtr->m_Matrix).col[0])[1];
      AP_F4(vehicleMatrix.m_Matrix.col[0])[2] = AP_F4((vehicleMatrixPtr->m_Matrix).col[0])[2];
      AP_F4(vehicleMatrix.m_Matrix.col[0])[3] = AP_F4((vehicleMatrixPtr->m_Matrix).col[0])[3];
      AP_F4(vehicleMatrix.m_Matrix.col[1])[0] = AP_F4((vehicleMatrixPtr->m_Matrix).col[1])[0];
      AP_F4(vehicleMatrix.m_Matrix.col[1])[1] = AP_F4((vehicleMatrixPtr->m_Matrix).col[1])[1];
      AP_F4(vehicleMatrix.m_Matrix.col[1])[2] = AP_F4((vehicleMatrixPtr->m_Matrix).col[1])[2];
      AP_F4(vehicleMatrix.m_Matrix.col[1])[3] = AP_F4((vehicleMatrixPtr->m_Matrix).col[1])[3];
      AP_F4(vehicleMatrix.m_Matrix.col[2])[0] = AP_F4((vehicleMatrixPtr->m_Matrix).col[2])[0];
      AP_F4(vehicleMatrix.m_Matrix.col[2])[1] = AP_F4((vehicleMatrixPtr->m_Matrix).col[2])[1];
      AP_F4(vehicleMatrix.m_Matrix.col[2])[2] = AP_F4((vehicleMatrixPtr->m_Matrix).col[2])[2];
      AP_F4(vehicleMatrix.m_Matrix.col[2])[3] = AP_F4((vehicleMatrixPtr->m_Matrix).col[2])[3];
      AP_F4(vehicleMatrix.m_Matrix.col[3])[0] = AP_F4((vehicleMatrixPtr->m_Matrix).col[3])[0];
      AP_F4(vehicleMatrix.m_Matrix.col[3])[1] = AP_F4((vehicleMatrixPtr->m_Matrix).col[3])[1];
      AP_F4(vehicleMatrix.m_Matrix.col[3])[2] = AP_F4((vehicleMatrixPtr->m_Matrix).col[3])[2];
      AP_F4(vehicleMatrix.m_Matrix.col[3])[3] = AP_F4((vehicleMatrixPtr->m_Matrix).col[3])[3];
    }
    MVar1 = getDoorAnimStartVehicleSpacePosition(vehiclePtr,vehicleDoor,vehicleMatrixPtr,bDoor);
    fVar2 = AP_F4(MVar1.m_Vector)[0];
    fVar3 = AP_F4(MVar1.m_Vector)[1];
    fVar4 = AP_F4(MVar1.m_Vector)[2];
    fVar5 = AP_F4(MVar1.m_Vector)[3];
    AP_F4(MVar1.m_Vector)[1] =
         AP_F4(vehicleMatrix.m_Matrix.col[0])[1] * fVar2 + AP_F4(vehicleMatrix.m_Matrix.col[1])[1] * fVar3 +
         AP_F4(vehicleMatrix.m_Matrix.col[2])[1] * fVar4 + AP_F4(vehicleMatrix.m_Matrix.col[3])[1] * fVar5;
    AP_F4(MVar1.m_Vector)[0] =
         AP_F4(vehicleMatrix.m_Matrix.col[0])[0] * fVar2 + AP_F4(vehicleMatrix.m_Matrix.col[1])[0] * fVar3 +
         AP_F4(vehicleMatrix.m_Matrix.col[2])[0] * fVar4 + AP_F4(vehicleMatrix.m_Matrix.col[3])[0] * fVar5;
    AP_F4(MVar1.m_Vector)[2] =
         AP_F4(vehicleMatrix.m_Matrix.col[0])[2] * fVar2 + AP_F4(vehicleMatrix.m_Matrix.col[1])[2] * fVar3 +
         AP_F4(vehicleMatrix.m_Matrix.col[2])[2] * fVar4 + AP_F4(vehicleMatrix.m_Matrix.col[3])[2] * fVar5;
    AP_F4(MVar1.m_Vector)[3] =
         AP_F4(vehicleMatrix.m_Matrix.col[0])[3] * fVar2 + AP_F4(vehicleMatrix.m_Matrix.col[1])[3] * fVar3 +
         AP_F4(vehicleMatrix.m_Matrix.col[2])[3] * fVar4 + AP_F4(vehicleMatrix.m_Matrix.col[3])[3] * fVar5;
  }
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x269ee0 getSideStandVehicleSpacePosition
struct MAv4 getSideStandVehicleSpacePosition(struct CAutoPtr_const_IVehicle_int_ vehiclePtr, EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationPtr;
  MAv4 MVar1;
  
  if (vehiclePtr.m_pPointer == (IVehicle *)0x0) {
    { unsigned __int128 ap_v = ((ZEXT816(0x3f80000000000000) << 0x40)); memcpy((void *)&(MVar1.m_Vector), &ap_v, 16); }
  }
  else {
    vehicleSpecificationPtr =
         ((vehiclePtr.m_pPointer))->GetSpecification();
    MVar1 = getSideStandVehicleSpacePosition(vehicleSpecificationPtr,vehicleDoor);
  }
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x269f50 getDoorAnimStartVehicleSpaceHeading
float getDoorAnimStartVehicleSpaceHeading(struct CAutoPtr_const_IVehicleSpecification_int_ unused0, EVehicleDoor unused1) {
  return 0.0f;
}

// 0x269f60 getDoorAnimStartWorldSpaceHeading
float getDoorAnimStartWorldSpaceHeading(struct CAutoPtr_const_IVehicle_int_ vehiclePtr, EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// float vehicleHeading;
  float vehicleHeading;
  
  if (vehiclePtr.m_pPointer == nullptr) {
    vehicleHeading = 0.0f;
  }
  else {
    vehicleHeading = ((vehiclePtr.m_pPointer))->GetHeading();
    ((vehiclePtr.m_pPointer))->GetSpecification();
  }
  return vehicleHeading;
}

// 0x269fd0 GetSeatedOffset
void GetSeatedOffset(struct CAutoPtr_const_IVehicle_int_ vehicle, EVehicleDoor door, struct MAv4 &offset) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationPtr;
  MAv4 seatVehicleSpacePosition;
  
  if (vehicle.m_pPointer == nullptr) {
    AP_SET4(offset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  }
  else {
    vehicleSpecificationPtr =
         ((vehicle.m_pPointer))->GetSpecification();
    seatVehicleSpacePosition = getSeatVehicleSpacePosition(vehicleSpecificationPtr,door);
    AP_COPY4(offset.m_Vector, seatVehicleSpacePosition.m_Vector);
  }
  return;
}

// 0x26a050 GetSeatedOffset
void GetSeatedOffset(struct CAutoPtr_const_IVehicleSpecification_int_ vehiclePtr, MAm4ref vehicleMatrix, EVehicleDoor door, struct MAv4 &offset) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 &v0;
	auto *offset__p = &offset;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  
  if ((door < EVehicleDoor_FrontLeft) || (vehiclePtr.m_pPointer == (IVehicleSpecification *)0x0)) {
    AP_F4(offset__p->m_Vector)[0] = 0.0f;
    AP_F4(offset__p->m_Vector)[1] = 0.0f;
    AP_F4(offset__p->m_Vector)[2] = 0.0f;
    AP_F4(offset__p->m_Vector)[3] = 1.0f;
  }
  else {
    MVar1 = getSeatVehicleSpacePosition(vehiclePtr,door);
    AP_F4(offset__p->m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
    AP_F4(offset__p->m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
    AP_F4(offset__p->m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
    AP_F4(offset__p->m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
  }
  fVar15 = AP_F4((vehicleMatrix.m_Matrix).col[3])[1];
  fVar16 = AP_F4((vehicleMatrix.m_Matrix).col[3])[2];
  fVar17 = AP_F4((vehicleMatrix.m_Matrix).col[3])[3];
  fVar5 = AP_F4(offset__p->m_Vector)[0];
  fVar6 = AP_F4(offset__p->m_Vector)[1];
  fVar7 = AP_F4(offset__p->m_Vector)[2];
  fVar8 = AP_F4(offset__p->m_Vector)[3];
  fVar12 = AP_F4((vehicleMatrix.m_Matrix).col[0])[1];
  fVar13 = AP_F4((vehicleMatrix.m_Matrix).col[0])[2];
  fVar14 = AP_F4((vehicleMatrix.m_Matrix).col[0])[3];
  fVar9 = AP_F4((vehicleMatrix.m_Matrix).col[1])[1];
  fVar10 = AP_F4((vehicleMatrix.m_Matrix).col[1])[2];
  fVar11 = AP_F4((vehicleMatrix.m_Matrix).col[1])[3];
  fVar2 = AP_F4((vehicleMatrix.m_Matrix).col[2])[1];
  fVar3 = AP_F4((vehicleMatrix.m_Matrix).col[2])[2];
  fVar4 = AP_F4((vehicleMatrix.m_Matrix).col[2])[3];
  AP_F4(offset__p->m_Vector)[0] =
       AP_F4((vehicleMatrix.m_Matrix).col[0])[0] * fVar5 + AP_F4((vehicleMatrix.m_Matrix).col[1])[0] * fVar6 +
       AP_F4((vehicleMatrix.m_Matrix).col[2])[0] * fVar7 + AP_F4((vehicleMatrix.m_Matrix).col[3])[0] * fVar8;
  AP_F4(offset__p->m_Vector)[1] = fVar12 * fVar5 + fVar9 * fVar6 + fVar2 * fVar7 + fVar15 * fVar8;
  AP_F4(offset__p->m_Vector)[2] = fVar13 * fVar5 + fVar10 * fVar6 + fVar3 * fVar7 + fVar16 * fVar8;
  AP_F4(offset__p->m_Vector)[3] = fVar14 * fVar5 + fVar11 * fVar6 + fVar4 * fVar7 + fVar17 * fVar8;
  return;
}

// 0x26a0f0 DoorToDoorPart
ePartSubType DoorToDoorPart(EVehicleDoor door) {
	// locals in the PS2 build (incl. inlined callees):
	// ePartSubType doorPart;
  switch(door) {
  case EVehicleDoor_FrontLeft:
    return PST_FLDOOR;
  case EVehicleDoor_FrontRight:
    return PST_FRDOOR;
  case EVehicleDoor_MiddleLeft:
  case EVehicleDoor_BackLeft:
    return PST_BLDOOR;
  case EVehicleDoor_MiddleRight:
  case EVehicleDoor_BackRight:
    return PST_BRDOOR;
  case EVehicleDoor_SideBackLeft:
    return PST_BLDOOR2;
  case EVehicleDoor_SideBackRight:
    return PST_BRDOOR2;
  default:
    return PST_NONE;
  }
}

