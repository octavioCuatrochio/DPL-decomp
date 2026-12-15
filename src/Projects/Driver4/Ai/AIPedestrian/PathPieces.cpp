// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/AIPedestrian/PathPieces.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/AIPedestrian/PathPieces.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <math.h>

// vabs/vmaxw/vmulx/ppac5/ppach idiom: true when every lane of |a-b| < max(|a+b|, 1.0f) * 5e-06 (all four sign bits of the difference set)
static bool nearlyEqual4(const float *a, const float *b) {
	for (int i = 0; i < 4; i++) {
		float sum = fabsf(a[i] + b[i]);
		float tol = (sum > 1.0f ? sum : 1.0f) * 5e-06f;
		float t = fabsf(a[i] - b[i]) - tol;
		uint32_t bits;
		memcpy(&bits, &t, 4);
		if ((bits & 0x80000000u) == 0) {
			return false;
		}
	}
	return true;
}

// 0x158950 ChamferArc::initialise
bool ChamferArc::initialise(TurnDirectionEnum eInTurnDirection, MAreal rInRadius, struct MAv4 v4InStartPosition, struct MAv4 v4InEndPosition, struct MAv4 v4InTurnFulcrum) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal rInAngle;
	// MAreal rOutAngle;
	// MAreal rArcRads;
	// uint64_t result64;
	// uint128_t resultI;
	if (nearlyEqual4(AP_F4(v4InStartPosition.m_Vector), AP_F4(v4InEndPosition.m_Vector))) {
		return false;
	}
	float *fulc = AP_F4(v4InTurnFulcrum.m_Vector);
	float *start = AP_F4(v4InStartPosition.m_Vector);
	float *end = AP_F4(v4InEndPosition.m_Vector);
	this->m_rRadius = rInRadius;
	this->m_eTurnDirection = eInTurnDirection;
	AP_COPY4(this->m_v4StartPosition.m_Vector, v4InStartPosition.m_Vector);
	AP_COPY4(this->m_v4EndPosition.m_Vector, v4InEndPosition.m_Vector);
	AP_COPY4(this->m_v4TurnFulcrum.m_Vector, v4InTurnFulcrum.m_Vector);
	float rInAngle = maATan2(fulc[0] - start[0], fulc[2] - start[2]);
	float rOutAngle = maATan2(fulc[0] - end[0], fulc[2] - end[2]);
	const float twoPi = 6.2831855f;
	float rArcRads;
	if (eInTurnDirection == TurnDirectionClockwise) {
		float limit = rOutAngle + twoPi;
		while (rInAngle < limit) {
			rInAngle = rInAngle + twoPi;
		}
		rArcRads = rInAngle - limit;
	} else {
		float limit = rInAngle + twoPi;
		while (rOutAngle < limit) {
			rOutAngle = rOutAngle + twoPi;
		}
		rArcRads = rOutAngle - limit;
	}
	float length = rArcRads * this->m_rRadius;
	this->ePavementPieceType = PavementPieceTypeArc;
	this->m_rLength = length;
	this->m_rreciprocalLength = 1.0f / length;
	return true;}

// 0x158b40 ChamferArc::closestParameter
MAreal ChamferArc::closestParameter(struct MAv4 INCurrentPosition, MAreal &DistanceSquared, struct MAv4 &ClosestNextLanePosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 CurrentPosition;
	// struct MAv4 v4CentreToPositionUnit;
	// MAreal rPositionAngle;
	// struct MAv4 v4CentreToStart;
	// MAreal rStartAngle;
	// struct MAv4 v4CentreToEnd;
	// MAreal rEndAngle;
	// uint64_t result64;
	// uint128_t resultI;
	// MAreal dummy;
	// struct MAv4 &rhs;
	// MAreal result;
	float cur[4];
	for (int i = 0; i < 4; i++) {
		cur[i] = AP_F4(INCurrentPosition.m_Vector)[i];
	}
	float *fulc = AP_F4(this->m_v4TurnFulcrum.m_Vector);
	if (nearlyEqual4(fulc, cur)) {
		for (int i = 0; i < 4; i++) {
			cur[i] = AP_F4(this->m_v4EndPosition.m_Vector)[i];
		}
	}
	// VU0 arithmetic (round toward zero) for the vector part
	float d[4];
	for (int i = 0; i < 4; i++) {
		d[i] = vu0_sub(fulc[i], cur[i]);
	}
	float sumsq = vu0_add(vu0_add(vu0_mul(d[0], d[0]), vu0_mul(d[1], d[1])), vu0_mul(d[2], d[2]));
	float q = vu0_rsqrt(1.0f, sumsq);
	float u[4];
	for (int i = 0; i < 4; i++) {
		u[i] = vu0_mul(d[i], q);
	}
	float rPositionAngle = maATan2(u[0], u[2]);
	float rStartAngle = maATan2(fulc[0] - AP_F4(this->m_v4StartPosition.m_Vector)[0], fulc[2] - AP_F4(this->m_v4StartPosition.m_Vector)[2]);
	float rEndAngle = maATan2(fulc[0] - AP_F4(this->m_v4EndPosition.m_Vector)[0], fulc[2] - AP_F4(this->m_v4EndPosition.m_Vector)[2]);
	float radius = this->m_rRadius;
	float closest[4];
	for (int i = 0; i < 4; i++) {
		closest[i] = vu0_sub(fulc[i], vu0_mul(u[i], radius));
	}
	AP_SET4(ClosestNextLanePosition.m_Vector, closest[0], closest[1], closest[2], closest[3]);
	float e[4];
	for (int i = 0; i < 4; i++) {
		e[i] = vu0_sub(cur[i], closest[i]);
	}
	DistanceSquared = vu0_add(vu0_add(vu0_add(vu0_mul(e[0], e[0]), vu0_mul(e[1], e[1])), vu0_mul(e[2], e[2])), vu0_mul(e[3], e[3]));
	const float twoPi = 6.2831855f;
	if (this->m_eTurnDirection == TurnDirectionClockwise) {
		rPositionAngle = -rPositionAngle;
		rStartAngle = -rStartAngle;
		rEndAngle = -rEndAngle;
	}
	if (rStartAngle < 0.0f) {
		rEndAngle = rEndAngle + twoPi;
		rStartAngle = rStartAngle + twoPi;
		rPositionAngle = rPositionAngle + twoPi;
	}
	if (rEndAngle < rStartAngle) {
		rEndAngle = rEndAngle + twoPi;
	}
	if (rPositionAngle < rStartAngle || rEndAngle < rPositionAngle) {
		rPositionAngle = rPositionAngle + twoPi;
	}
	rPositionAngle = rPositionAngle - rStartAngle;
	float span = rEndAngle - rStartAngle;
	if (rPositionAngle < 0.0f) {
		rPositionAngle = 0.0f;
	}
	if (span < rPositionAngle) {
		rPositionAngle = span;
	}
	return rPositionAngle / span;}

// 0x158da8 ChamferArc::normalDirectionUnit
struct MAv4 ChamferArc::normalDirectionUnit(MAreal parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4CentreToStart;
	// MAreal rStartAngle;
	// struct MAv4 v4CentreToEnd;
	// MAreal rEndAngle;
	// MAreal rAngleCovered;
	// MAreal rFinalParameterAngle;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	float *fulc = AP_F4(this->m_v4TurnFulcrum.m_Vector);
	float rStartAngle = maATan2(fulc[0] - AP_F4(this->m_v4StartPosition.m_Vector)[0], fulc[2] - AP_F4(this->m_v4StartPosition.m_Vector)[2]);
	float rEndAngle = maATan2(fulc[0] - AP_F4(this->m_v4EndPosition.m_Vector)[0], fulc[2] - AP_F4(this->m_v4EndPosition.m_Vector)[2]);
	bool clockwise = this->m_eTurnDirection == TurnDirectionClockwise;
	const float twoPi = 6.2831855f;
	if (clockwise) {
		rStartAngle = -rStartAngle;
		rEndAngle = -rEndAngle;
	}
	if (rEndAngle < rStartAngle) {
		rEndAngle = rEndAngle + twoPi;
	}
	float rAngleCovered = rEndAngle - rStartAngle;
	if (clockwise) {
		rStartAngle = -rStartAngle;
		rAngleCovered = -rAngleCovered;
	}
	float rFinalParameterAngle = rStartAngle + rAngleCovered * parameter;
	if (3.1415927f < rFinalParameterAngle) {
		rFinalParameterAngle = rFinalParameterAngle - twoPi;
	} else if (rFinalParameterAngle < -3.1415927f) {
		rFinalParameterAngle = rFinalParameterAngle + twoPi;
	}
	float sn = vu0_sin(rFinalParameterAngle);
	float cs = vu0_cos(rFinalParameterAngle);
	MAv4 result;
	if (!clockwise) {
		AP_SET4(result.m_Vector, 0.0f - sn, 0.0f - 0.0f, 0.0f - cs, 0.0f);
	} else {
		AP_SET4(result.m_Vector, sn, 0.0f, cs, 0.0f);
	}
	return AP_VEC<MAv4>(result.m_Vector);}

// 0x158f18 StraightSection::initialise
bool StraightSection::initialise(struct MAv4 v4Start, struct MAv4 v4End) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64_t result64;
	// uint128_t resultI;
	// MAreal result;
	// MAreal dummy;
	if (nearlyEqual4(AP_F4(v4Start.m_Vector), AP_F4(v4End.m_Vector))) {
		return false;
	}
	float d0 = AP_F4(v4End.m_Vector)[0] - AP_F4(v4Start.m_Vector)[0];
	float d1 = AP_F4(v4End.m_Vector)[1] - AP_F4(v4Start.m_Vector)[1];
	float d2 = AP_F4(v4End.m_Vector)[2] - AP_F4(v4Start.m_Vector)[2];
	float d3 = AP_F4(v4End.m_Vector)[3] - AP_F4(v4Start.m_Vector)[3];
	this->ePavementPieceType = PavementPieceTypeStraight;
	AP_COPY4(this->m_v4ExtremityStart.m_Vector, v4Start.m_Vector);
	float length = SQRT(d0 * d0 + d1 * d1 + d2 * d2 + d3 * d3);
	float recip = 1.0f / length;
	this->m_rLength = length;
	AP_SET4(this->m_v4Tangent.m_Vector, d0 * recip, d1 * recip, d2 * recip, d3 * recip);
	this->m_rreciprocalLength = recip;
	return true;}

// 0x158ff8 StraightSection::closestParameter
MAreal StraightSection::closestParameter(struct MAv4 CurrentPosition, MAreal &DistanceSquared, struct MAv4 &ClosestNextLanePosition) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal difference;
	// MAreal rReturnParameter;
	// MAreal result;
	// MAreal dummy;
  float fVar1;
  float fVar2;
  MAreal MVar3;
  float fVar4;
  float fVar5;
  float v4Tangent_y;
  float v4Tangent_z;
  float v4Tangent_w;
  
  fVar1 = AP_F4((this->m_v4Tangent).m_Vector)[0];
  fVar2 = AP_F4((this->m_v4Tangent).m_Vector)[1];
  fVar4 = AP_F4((this->m_v4Tangent).m_Vector)[2];
  fVar5 = AP_F4((this->m_v4Tangent).m_Vector)[3];
  MVar3 = 0.0f;
  fVar1 = (AP_F4(CurrentPosition.m_Vector)[0] * fVar1 + AP_F4(CurrentPosition.m_Vector)[1] * fVar2 + AP_F4(CurrentPosition.m_Vector)[2] * fVar4 + AP_F4(CurrentPosition.m_Vector)[3] * fVar5) -
          (AP_F4((this->m_v4ExtremityStart).m_Vector)[0] * fVar1 + AP_F4((this->m_v4ExtremityStart).m_Vector)[1] * fVar2 + AP_F4((this->m_v4ExtremityStart).m_Vector)[2] * fVar4 + AP_F4((this->m_v4ExtremityStart).m_Vector)[3] * fVar5);
  fVar2 = this->m_rLength;
  if (fVar1 <= 0.0f) {
    fVar2 = fVar2 * 0.0f;
  }
  else {
    MVar3 = 1.0f;
    if (fVar1 <= fVar2) {
      MVar3 = fVar1 / fVar2;
      fVar2 = MVar3 * fVar2;
    }
    else {
      fVar2 = fVar2 * 1.0f;
    }
  }
  DistanceSquared = fVar2 * fVar2;
  v4Tangent_y = AP_F4((this->m_v4Tangent).m_Vector)[1];
  v4Tangent_z = AP_F4((this->m_v4Tangent).m_Vector)[2];
  v4Tangent_w = AP_F4((this->m_v4Tangent).m_Vector)[3];
  fVar1 = AP_F4((this->m_v4ExtremityStart).m_Vector)[1];
  fVar4 = AP_F4((this->m_v4ExtremityStart).m_Vector)[2];
  fVar5 = AP_F4((this->m_v4ExtremityStart).m_Vector)[3];
  AP_F4(ClosestNextLanePosition.m_Vector)[0] =
       AP_F4((this->m_v4ExtremityStart).m_Vector)[0] + AP_F4((this->m_v4Tangent).m_Vector)[0] * fVar2;
  AP_F4(ClosestNextLanePosition.m_Vector)[1] = fVar1 + v4Tangent_y * fVar2;
  AP_F4(ClosestNextLanePosition.m_Vector)[2] = fVar4 + v4Tangent_z * fVar2;
  AP_F4(ClosestNextLanePosition.m_Vector)[3] = fVar5 + v4Tangent_w * fVar2;
  return MVar3;
}

// 0x1590b0 ChamferArc::length
MAreal ChamferArc::length() {
                    /* end of inlined section */
  return this->m_rLength;
}

// 0x1590b8 ChamferArc::reciprocalLength
MAreal ChamferArc::reciprocalLength() {
  return this->m_rreciprocalLength;
}

// 0x1590c0 ChamferArc::tangentDirectionUnit
struct MAv4 ChamferArc::tangentDirectionUnit(MAreal parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 normal;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
  MAv4 MVar1;
  MAv4 MVar2;
  
  MVar1 = (this)->normalDirectionUnit(parameter);
  AP_F4(MVar2.m_Vector)[1] = 0.0f;
  AP_F4(MVar2.m_Vector)[0] = AP_F4(MVar1.m_Vector)[2];
  AP_F4(MVar2.m_Vector)[2] = -AP_F4(MVar1.m_Vector)[0];
  AP_F4(MVar2.m_Vector)[3] = 0.0f;
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x159120 ChamferArc::position
struct MAv4 ChamferArc::position(AIExtremityEnum eExtremity) {
  if (eExtremity == AIExtremityStart) {
    return AP_VEC<MAv4>(*&(this->m_v4StartPosition).m_Vector);
  }
  return AP_VEC<MAv4>(*&(this->m_v4EndPosition).m_Vector);
}

// 0x159138 ChamferArc::position
struct MAv4 ChamferArc::position(MAreal parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4Normal;
	// MAreal dummy;
  MAv4 MVar1;
  MAv4 MVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  
  MVar1 = (this)->normalDirectionUnit(parameter);
  if (this->m_eTurnDirection == TurnDirectionClockwise) {
    fVar3 = AP_F4(MVar1.m_Vector)[0];
    fVar4 = AP_F4(MVar1.m_Vector)[2];
    fVar5 = AP_F4(MVar1.m_Vector)[3];
    AP_F4(MVar1.m_Vector)[1] = AP_F4(MVar1.m_Vector)[1] * -1.0f;
    AP_F4(MVar1.m_Vector)[0] = fVar3 * -1.0f;
    AP_F4(MVar1.m_Vector)[2] = fVar4 * -1.0f;
    AP_F4(MVar1.m_Vector)[3] = fVar5 * -1.0f;
  }
  fVar3 = this->m_rRadius;
  AP_F4(MVar2.m_Vector)[0] = AP_F4((this->m_v4TurnFulcrum).m_Vector)[0] + AP_F4(MVar1.m_Vector)[0] * fVar3;
  AP_F4(MVar2.m_Vector)[1] = AP_F4((this->m_v4TurnFulcrum).m_Vector)[1] + AP_F4(MVar1.m_Vector)[1] * fVar3;
  AP_F4(MVar2.m_Vector)[2] = AP_F4((this->m_v4TurnFulcrum).m_Vector)[2] + AP_F4(MVar1.m_Vector)[2] * fVar3;
  AP_F4(MVar2.m_Vector)[3] = AP_F4((this->m_v4TurnFulcrum).m_Vector)[3] + AP_F4(MVar1.m_Vector)[3] * fVar3;
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x1591b0 StraightSection::length
MAreal StraightSection::length() {
  return this->m_rLength;
}

// 0x1591b8 StraightSection::reciprocalLength
MAreal StraightSection::reciprocalLength() {
  return this->m_rreciprocalLength;
}

// 0x1591c0 StraightSection::tangentDirectionUnit
struct MAv4 StraightSection::tangentDirectionUnit(MAreal parameter) {
  return AP_VEC<MAv4>(*&(this->m_v4Tangent).m_Vector);
}

// 0x1591c8 StraightSection::normalDirectionUnit
struct MAv4 StraightSection::normalDirectionUnit(MAreal parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
  MAv4 MVar1;
  
  AP_F4(MVar1.m_Vector)[1] = 0.0f;
  AP_F4(MVar1.m_Vector)[0] = -AP_F4((this->m_v4Tangent).m_Vector)[2];
  AP_F4(MVar1.m_Vector)[2] = AP_F4((this->m_v4Tangent).m_Vector)[0];
  AP_F4(MVar1.m_Vector)[3] = 0.0f;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x159208 StraightSection::position
struct MAv4 StraightSection::position(AIExtremityEnum eExtremity) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
  MAv4 MVar1;
  float dummy;
  
  if (eExtremity == AIExtremityStart) {
    return AP_VEC<MAv4>(*&(this->m_v4ExtremityStart).m_Vector);
  }
  dummy = this->m_rLength;
  AP_F4(MVar1.m_Vector)[0] =
       AP_F4((this->m_v4ExtremityStart).m_Vector)[0] + AP_F4((this->m_v4Tangent).m_Vector)[0] * dummy;
  AP_F4(MVar1.m_Vector)[1] =
       AP_F4((this->m_v4ExtremityStart).m_Vector)[1] + AP_F4((this->m_v4Tangent).m_Vector)[1] * dummy;
  AP_F4(MVar1.m_Vector)[2] =
       AP_F4((this->m_v4ExtremityStart).m_Vector)[2] + AP_F4((this->m_v4Tangent).m_Vector)[2] * dummy;
  AP_F4(MVar1.m_Vector)[3] =
       AP_F4((this->m_v4ExtremityStart).m_Vector)[3] + AP_F4((this->m_v4Tangent).m_Vector)[3] * dummy;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x159240 StraightSection::position
struct MAv4 StraightSection::position(MAreal parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
  MAv4 MVar1;
  MAv4 MVar2;
  float dummy;
  
  MVar1 = (this)->tangentDirectionUnit(parameter);
  dummy = this->m_rLength * parameter;
  AP_F4(MVar2.m_Vector)[0] = AP_F4((this->m_v4ExtremityStart).m_Vector)[0] + AP_F4(MVar1.m_Vector)[0] * dummy;
  AP_F4(MVar2.m_Vector)[1] = AP_F4((this->m_v4ExtremityStart).m_Vector)[1] + AP_F4(MVar1.m_Vector)[1] * dummy;
  AP_F4(MVar2.m_Vector)[2] = AP_F4((this->m_v4ExtremityStart).m_Vector)[2] + AP_F4(MVar1.m_Vector)[2] * dummy;
  AP_F4(MVar2.m_Vector)[3] = AP_F4((this->m_v4ExtremityStart).m_Vector)[3] + AP_F4(MVar1.m_Vector)[3] * dummy;
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x1592a8 GenericPavementWrapper::initialise
void GenericPavementWrapper::initialise(GenericPavementWrapper_WrappedType INeRoadSegmentType, struct CAutoPtr_const_PavementPiece_int_ INpPavementSegment, struct CAutoPtr_const_AI__Road__PavementLane__Class_int_ INpPavementLane, bool INbDirectionWith, MAreal INrStartParameter) {
  if (INeRoadSegmentType == WrappedType_Segment) {
    this->eRoadSegmentType = WrappedType_Segment;
    (this->pPavementSegment).m_pPointer = INpPavementSegment.m_pPointer;
    this->m_bDirectionWith = INbDirectionWith;
    this->m_rStartParameter = INrStartParameter;
    (this->pPavementLane).m_pPointer = nullptr;
  }
  else if (INeRoadSegmentType == WrappedType_Road) {
    this->eRoadSegmentType = WrappedType_Road;
    (this->pPavementLane).m_pPointer = INpPavementLane.m_pPointer;
    this->m_bDirectionWith = INbDirectionWith;
    this->m_rStartParameter = INrStartParameter;
    (this->pPavementSegment).m_pPointer = nullptr;
  }
  this->m_rLowParamaterBlockage = -9.9f;
  this->m_rHighParamaterBlockage = 9.9f;
  return;
}

// 0x159310 GenericPavementWrapper::release
void GenericPavementWrapper::release() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_PavementPiece_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_const_PavementPiece_int_ &r;
  PavementPiece *pPointer;
  void_hamster__SHamsterDelete d;
  
  if ((this->eRoadSegmentType == WrappedType_Segment) && (pPointer = (this->pPavementSegment).m_pPointer, pPointer != nullptr)) {
    d = void_hamster__SHamsterDelete();
    (&d)->operator()(pPointer);
    (this->pPavementSegment).m_pPointer = nullptr;
  }
  return;
}

// 0x159360 GenericPavementWrapper::closestParameter
MAreal GenericPavementWrapper::closestParameter(struct MAv4 CurrentPosition, MAreal &DistanceSquared, struct MAv4 &ClosestNextLanePosition) {
	auto *DistanceSquared__p = &DistanceSquared;
	auto *ClosestNextLanePosition__p = &ClosestNextLanePosition;
  PavementPiece *pPVar1;
  MAreal MVar3;
  MAv4 MStack_20;
  
  AP_F4(MStack_20.m_Vector)[0] = AP_F4(CurrentPosition.m_Vector)[0];
  AP_F4(MStack_20.m_Vector)[1] = AP_F4(CurrentPosition.m_Vector)[1];
  AP_F4(MStack_20.m_Vector)[2] = AP_F4(CurrentPosition.m_Vector)[2];
  AP_F4(MStack_20.m_Vector)[3] = AP_F4(CurrentPosition.m_Vector)[3];
  if (this->eRoadSegmentType == WrappedType_Road) {
    MVar3 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)(this->pPavementLane).m_pPointer))->AI__Road__Lane__Class::closestParameter(MStack_20, *(DistanceSquared__p), *(ClosestNextLanePosition__p));
  }
  else {
    pPVar1 = (this->pPavementSegment).m_pPointer;
    MVar3 = (pPVar1)->closestParameter(CurrentPosition, *(DistanceSquared__p), *(ClosestNextLanePosition__p));
  }
  return MVar3;
}

// 0x1593c8 GenericPavementWrapper::normalDirectionUnit
struct MAv4 GenericPavementWrapper::normalDirectionUnit(MAreal parameter) {
  PavementPiece *pPVar1;
  MAv4 MVar3;
  
  if (this->eRoadSegmentType == WrappedType_Road) {
    MVar3 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)(this->pPavementLane).m_pPointer))->AI__Road__Lane__Class::normalDirectionUnit(parameter);
  }
  else {
    pPVar1 = (this->pPavementSegment).m_pPointer;
    MVar3 = (pPVar1)->normalDirectionUnit(parameter);
  }
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x159418 GenericPavementWrapper::position
struct MAv4 GenericPavementWrapper::position(AIExtremityEnum eExtremity) {
  PavementPiece *pPVar1;
  MAv4 MVar3;
  
  if (this->eRoadSegmentType == WrappedType_Road) {
    MVar3 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)(this->pPavementLane).m_pPointer))->AI__Road__Lane__Class::position(eExtremity);
  }
  else {
    pPVar1 = (this->pPavementSegment).m_pPointer;
    MVar3 = (pPVar1)->position(eExtremity);
  }
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x159468 GenericPavementWrapper::position
struct MAv4 GenericPavementWrapper::position(MAreal parameter) {
  MAv4 MVar3;
  
  if (this->eRoadSegmentType == WrappedType_Road) {
    MVar3 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)(this->pPavementLane).m_pPointer))->AI__Road__Lane__Class::position(parameter);
  }
  else {
    MVar3 = (this->pPavementSegment).m_pPointer->position(parameter);
  }
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x1594b8 GenericPavementWrapper::length
MAreal GenericPavementWrapper::length() {
  PavementPiece *pPVar1;
  MAreal MVar3;
  
  if (this->eRoadSegmentType == WrappedType_Road) {
    MVar3 = (((AI__Road__Lane__Class *)(this->pPavementLane).m_pPointer))->AI__Road__Lane__Class::length();
  }
  else {
    pPVar1 = (this->pPavementSegment).m_pPointer;
    MVar3 = (pPVar1)->length();
  }
  return MVar3;
}

// 0x159508 GenericPavementWrapper::reciprocalLength
MAreal GenericPavementWrapper::reciprocalLength() {
  PavementPiece *pPVar1;
  MAreal MVar3;
  
  if (this->eRoadSegmentType == WrappedType_Road) {
    MVar3 = (((AI__Road__Lane__Class *)(this->pPavementLane).m_pPointer))->AI__Road__Lane__Class::reciprocalLength();
  }
  else {
    pPVar1 = (this->pPavementSegment).m_pPointer;
    MVar3 = (pPVar1)->reciprocalLength()
    ;
  }
  return MVar3;
}

// 0x159558 GenericPavementWrapper::TravelAlignedSegmentExtremity
AIExtremityEnum GenericPavementWrapper::TravelAlignedSegmentExtremity() {
  return (AIExtremityEnum)(this->m_bDirectionWith != false);
}

// 0x159568 GenericPavementWrapper::TravelAlignedTangent
struct MAv4 GenericPavementWrapper::TravelAlignedTangent(AIExtremityEnum eExtremity) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal rParameter;
  MAv4 MVar1;
  MAreal rParameter;
  
  rParameter = 1.0f;
  if (eExtremity == AIExtremityStart) {
    rParameter = 0.0f;
  }
  MVar1 = this->TravelAlignedTangent(rParameter);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x159598 GenericPavementWrapper::TravelAlignedTangent
struct MAv4 GenericPavementWrapper::TravelAlignedTangent(MAreal rParameter) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal parameter;
  PavementPiece *pPVar1;
  MAv4 MVar3;
  MAv4 MVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  
  fVar11 = 1.0f;
  fVar10 = 0.0f;
  fVar9 = 0.0f;
  fVar8 = 0.0f;
  if (this->eRoadSegmentType == WrappedType_Road) {
    MVar3 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)(this->pPavementLane).m_pPointer))->AI__Road__Lane__Class::tangentDirectionUnit(rParameter);
  }
  else {
    pPVar1 = (this->pPavementSegment).m_pPointer;
    MVar3 = (pPVar1)->tangentDirectionUnit(rParameter);
  }
  if (this->m_bDirectionWith == false) {
    fVar5 = AP_F4(MVar3.m_Vector)[0];
    fVar6 = AP_F4(MVar3.m_Vector)[2];
    fVar7 = AP_F4(MVar3.m_Vector)[3];
    AP_F4(MVar3.m_Vector)[1] = fVar9 - AP_F4(MVar3.m_Vector)[1];
    AP_F4(MVar3.m_Vector)[0] = fVar8 - fVar5;
    AP_F4(MVar3.m_Vector)[2] = fVar10 - fVar6;
    AP_F4(MVar3.m_Vector)[3] = (fVar11 - fVar7) - fVar11;
  }
  AP_F4(MVar4.m_Vector)[0] = AP_F4(MVar3.m_Vector)[0];
  AP_F4(MVar4.m_Vector)[1] = AP_F4(MVar3.m_Vector)[1];
  AP_F4(MVar4.m_Vector)[2] = AP_F4(MVar3.m_Vector)[2];
  AP_F4(MVar4.m_Vector)[3] = AP_F4(MVar3.m_Vector)[3];
  return AP_VEC<MAv4>(MVar4.m_Vector);
}

// 0x159610 GenericPavementWrapper::TravelAlignedNormal
struct MAv4 GenericPavementWrapper::TravelAlignedNormal(AIExtremityEnum eExtremity) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal rParameter;
  MAv4 MVar1;
  MAreal rParameter;
  
  rParameter = 1.0f;
  if (eExtremity == AIExtremityStart) {
    rParameter = 0.0f;
  }
  MVar1 = this->TravelAlignedNormal(rParameter);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x159640 GenericPavementWrapper::TravelAlignedNormal
struct MAv4 GenericPavementWrapper::TravelAlignedNormal(MAreal rParameter) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal parameter;
  PavementPiece *pPVar1;
  MAv4 MVar3;
  MAv4 MVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  
  fVar11 = 1.0f;
  fVar10 = 0.0f;
  fVar9 = 0.0f;
  fVar8 = 0.0f;
  if (this->eRoadSegmentType == WrappedType_Road) {
    MVar3 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)(this->pPavementLane).m_pPointer))->AI__Road__Lane__Class::normalDirectionUnit(rParameter);
  }
  else {
    pPVar1 = (this->pPavementSegment).m_pPointer;
    MVar3 = (pPVar1)->normalDirectionUnit(rParameter);
  }
  if (this->m_bDirectionWith == false) {
    fVar5 = AP_F4(MVar3.m_Vector)[0];
    fVar6 = AP_F4(MVar3.m_Vector)[2];
    fVar7 = AP_F4(MVar3.m_Vector)[3];
    AP_F4(MVar3.m_Vector)[1] = fVar9 - AP_F4(MVar3.m_Vector)[1];
    AP_F4(MVar3.m_Vector)[0] = fVar8 - fVar5;
    AP_F4(MVar3.m_Vector)[2] = fVar10 - fVar6;
    AP_F4(MVar3.m_Vector)[3] = (fVar11 - fVar7) - fVar11;
  }
  AP_F4(MVar4.m_Vector)[0] = AP_F4(MVar3.m_Vector)[0];
  AP_F4(MVar4.m_Vector)[1] = AP_F4(MVar3.m_Vector)[1];
  AP_F4(MVar4.m_Vector)[2] = AP_F4(MVar3.m_Vector)[2];
  AP_F4(MVar4.m_Vector)[3] = AP_F4(MVar3.m_Vector)[3];
  return AP_VEC<MAv4>(MVar4.m_Vector);
}

// 0x1596b8 GenericPavementWrapper::addBlockage
void GenericPavementWrapper::addBlockage(MAreal rStartBlock, MAreal rEndBlock, MAreal rCurrentPedestrianParameter, bool directionWith) {
  bool bVar1;
  
  if (((rEndBlock <= 1.0f) && (0.0f <= rEndBlock)) && (rEndBlock < rCurrentPedestrianParameter)) {
    if (0.0f <= this->m_rLowParamaterBlockage) {
      if (this->m_rLowParamaterBlockage < rEndBlock) {
        this->m_rLowParamaterBlockage = rEndBlock;
      }
    }
    else {
      this->m_rLowParamaterBlockage = rEndBlock;
    }
  }
  if (((0.0f <= rStartBlock) && (rStartBlock <= 1.0f)) && (rCurrentPedestrianParameter < rStartBlock))
  {
    if (this->m_rHighParamaterBlockage <= 1.0f) {
      if (rStartBlock < this->m_rHighParamaterBlockage) {
        this->m_rHighParamaterBlockage = rStartBlock;
      }
    }
    else {
      this->m_rHighParamaterBlockage = rStartBlock;
    }
  }
  if ((rStartBlock < rCurrentPedestrianParameter) && (rCurrentPedestrianParameter < rEndBlock)) {
    bVar1 = rCurrentPedestrianParameter - rStartBlock < rEndBlock - rCurrentPedestrianParameter;
    if (directionWith) {
      if (bVar1) {
        this->m_rHighParamaterBlockage = rCurrentPedestrianParameter + 0.05f;
        return;
      }
    }
    else if (!bVar1) {
      this->m_rLowParamaterBlockage = rCurrentPedestrianParameter - 0.05f;
    }
  }
  return;
}

// 0x159818 GenericPavementWrapper::clearBlockages
void GenericPavementWrapper::clearBlockages() {
  this->m_rLowParamaterBlockage = -9.9f;
  this->m_rHighParamaterBlockage = 9.9f;
  return;
}

