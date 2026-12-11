// STATUS: PORTED untested: 0x30ca00(PS2 crashes on every random input: garbage array pointers; reviewed by hand against asm twice)
// bucket: manual   PS2 file: Projects/Ai/Dev/Ai/Road/AIRoad.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Road/AIRoad.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <float.h>

// PS2 pointer-to-member-function constants (PMF = { delta, index, pfn }) into AI::Spline::Class, kept in the
// PS2 data section (0x44d520...). The PC build builds them from the real member functions.
template <class F> static dpl_anon_2 road_make_pmf(F f) {
	dpl_anon_2 r;
	memset(&r, 0, sizeof r);
	r.__delta = 0;
	r.__index = -1;
	void *p = nullptr;
	memcpy(&p, &f, sizeof p);
	r.__pfn_or_delta2.__pfn = (MAv4 (*)())p;
	return r;
}
typedef MAv4 (AI__Spline__Class::*SplineExtremityFn)(AIExtremityEnum);
typedef MAv4 (AI__Spline__Class::*SplineParameterFn)(float);

// table base + index, as plain integer arithmetic: the PS2 base may be 0 and base + index*size must stay non-null
template <class T> static T *road_table(T *base, unsigned int index) {
	return (T *)((uintptr_t)base + (uintptr_t)index * sizeof(T));
}

static MAv4 road_v4(float x, float y, float z, float w) {
	MAv4 r;
	AP_SET4(r.m_Vector, x, y, z, w);
	return r;
}

// 0x30bcc0 AI::Road::Class::someVector
struct MAv4 AI__Road__Class::someVector(dpl_anon_2 splineExtremityVectorFunctionPtr, dpl_anon_2 splineParameterVectorFunctionPtr, struct MAv4 &defaultVector, float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Spline__Class *splinePtr;
	// float splineParameter;
	// float parameter;
	// struct AI__Spline__Class *&returnSplinePtr;
	// float &returnSplineParameter;
	// float distance;
	// float splineStartDistance;
	// unsigned char splineIndex;
	// float splineEndDistance;
	byte splineCount = this->m_splineArraySizeAndSeperatedLanesAndCopPing & 0x3f;
	if (splineCount == 0) {
		return defaultVector;
	}
	if (parameter <= 0.0f) {
		MAv4 (*fn)(void *, int) = (MAv4 (*)(void *, int))splineExtremityVectorFunctionPtr.__pfn_or_delta2.__pfn;
		return fn((char *)(_Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex) + splineExtremityVectorFunctionPtr.__delta, 0);
	}
	if (1.0f <= parameter) {
		MAv4 (*fn)(void *, int) = (MAv4 (*)(void *, int))splineExtremityVectorFunctionPtr.__pfn_or_delta2.__pfn;
		return fn((char *)(_Q22AI4Road_theSplineArray + (uint)(ushort)this->m_splineIndex + (uint)(byte)(splineCount - 1)) + splineExtremityVectorFunctionPtr.__delta, 1);
	}
	float splineParameter = 0.0f;
	AI__Spline__Class *splinePtr = _Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex;
	float distance = parameter * this->m_length;
	byte splineIndex = 0;
	float splineStartDistance = 0.0f;
	bool found = false;
	do {
		float splineEndDistance = splineStartDistance + splinePtr->m_length;
		if (splineStartDistance <= distance && distance <= splineEndDistance) {
			float reciprocal = splinePtr->reciprocalLength();
			splineParameter = (distance - splineStartDistance) * reciprocal;
			found = true;
			break;
		}
		splineIndex = splineIndex + 1;
		splinePtr = splinePtr + 1;
		splineStartDistance = splineEndDistance;
	} while (splineIndex < splineCount);
	if (!found) {
		splinePtr = _Q22AI4Road_theSplineArray + (uint)(ushort)this->m_splineIndex + (uint)(byte)(splineCount - 1);
		splineParameter = 1.0f;
	}
	MAv4 (*fn)(void *, float) = (MAv4 (*)(void *, float))splineParameterVectorFunctionPtr.__pfn_or_delta2.__pfn;
	return fn((char *)splinePtr + splineParameterVectorFunctionPtr.__delta, splineParameter);
}

// 0x30be98 AI::Road::Class::position
struct MAv4 AI__Road__Class::position(AIExtremityEnum extremity) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// dpl_anon_2 splineVectorFunctionPtr;
	// AIExtremityEnum extremity;
	MAv4 result = road_v4(0.0f, 0.0f, 0.0f, 1.0f);
	byte splineCount = this->m_splineArraySizeAndSeperatedLanesAndCopPing & 0x3f;
	if (splineCount != 0) {
		if (extremity == AIExtremityStart) {
			result = (_Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex)->position(AIExtremityStart);
		} else {
			result = (_Q22AI4Road_theSplineArray + (uint)(ushort)this->m_splineIndex + (uint)(byte)(splineCount - 1))->position(AIExtremityEnd);
		}
	}
	return result;
}

// 0x30bf60 AI::Road::Class::tangentDirectionUnit
struct MAv4 AI__Road__Class::tangentDirectionUnit(AIExtremityEnum extremity) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// dpl_anon_2 splineVectorFunctionPtr;
	// AIExtremityEnum extremity;
	MAv4 result = road_v4(0.0f, 0.0f, 1.0f, 0.0f);
	byte splineCount = this->m_splineArraySizeAndSeperatedLanesAndCopPing & 0x3f;
	if (splineCount != 0) {
		if (extremity == AIExtremityStart) {
			result = (_Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex)->tangentDirectionUnit(AIExtremityStart);
		} else {
			result = (_Q22AI4Road_theSplineArray + (uint)(ushort)this->m_splineIndex + (uint)(byte)(splineCount - 1))->tangentDirectionUnit(AIExtremityEnd);
		}
	}
	return result;
}

// 0x30c028 AI::Road::Class::normalDirectionUnit
struct MAv4 AI__Road__Class::normalDirectionUnit(AIExtremityEnum extremity) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// dpl_anon_2 splineVectorFunctionPtr;
	// AIExtremityEnum extremity;
	MAv4 result = road_v4(1.0f, 0.0f, 0.0f, 0.0f);
	byte splineCount = this->m_splineArraySizeAndSeperatedLanesAndCopPing & 0x3f;
	if (splineCount != 0) {
		if (extremity == AIExtremityStart) {
			result = (_Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex)->normalDirectionUnit(AIExtremityStart);
		} else {
			result = (_Q22AI4Road_theSplineArray + (uint)(ushort)this->m_splineIndex + (uint)(byte)(splineCount - 1))->normalDirectionUnit(AIExtremityEnd);
		}
	}
	return result;
}

// 0x30c0f8 AI::Road::Class::coordinateFrame
void AI__Road__Class::coordinateFrame(float parameter, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Spline__Class *splinePtr;
	// float splineParameter;
	// uint128_t t1;
	// uint128_t t2;
	// float parameter;
	// struct AI__Spline__Class *&returnSplinePtr;
	// float &returnSplineParameter;
	// float distance;
	// float splineStartDistance;
	// unsigned char splineIndex;
	// float splineEndDistance;
	auto *returnTangentDirectionUnit__p = &returnTangentDirectionUnit;
	auto *returnNormalDirectionUnit__p = &returnNormalDirectionUnit;
	auto *returnBinormalDirectionUnit__p = &returnBinormalDirectionUnit;
  byte bVar1;
  byte bVar2;
  byte bVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  AI__Spline__Class *splinePtr;
  float splineParameter;
  
  bVar1 = this->m_splineArraySizeAndSeperatedLanesAndCopPing;
  bVar2 = bVar1 & 0x3f;
  if ((bVar1 & 0x3f) == 0) {
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[0] = 0.0f;
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[1] = 0.0f;
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[2] = 1.0f;
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[3] = 0.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[0] = 1.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[1] = 0.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[2] = 0.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[3] = 0.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[0] = 0.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[1] = 1.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[2] = 0.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[3] = 0.0f;
  }
  else if (parameter <= 0.0f) {
    ((AI__Spline__Class *)(_Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex))->AI__Spline__Class::coordinateFrame(AIExtremityStart, *returnTangentDirectionUnit__p, *returnNormalDirectionUnit__p, *returnBinormalDirectionUnit__p);
  }
  else if (1.0f <= parameter) {
    ((AI__Spline__Class *)(_Q22AI4Road_theSplineArray + (uint)(ushort)this->m_splineIndex + (uint)(byte)(bVar2 - 1)))->AI__Spline__Class::coordinateFrame(AIExtremityEnd, *returnTangentDirectionUnit__p, *returnNormalDirectionUnit__p, *returnBinormalDirectionUnit__p);
  }
  else {
    splineParameter = 0.0f;
    if ((bVar1 & 0x3f) == 0) {
      splinePtr = (AI__Spline__Class *)0x0;
    }
    else {
      splinePtr = _Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex;
      fVar5 = parameter * this->m_length;
      bVar3 = 0;
      fVar6 = 0.0f;
      if ((bVar1 & 0x3f) != 0) {
        do {
          fVar4 = fVar6 + splinePtr->m_length;
          if ((fVar6 <= fVar5) && (fVar5 <= fVar4)) {
            fVar4 = ((AI__Spline__Class *)(splinePtr))->AI__Spline__Class::reciprocalLength();
            splineParameter = (fVar5 - fVar6) * fVar4;
            goto LAB_0030c2e0;
          }
          bVar3 = bVar3 + 1;
          splinePtr = splinePtr + 1;
          fVar6 = fVar4;
        } while (bVar3 < bVar2);
      }
      splinePtr = _Q22AI4Road_theSplineArray + (uint)(ushort)this->m_splineIndex + (uint)(byte)(bVar2 - 1);
      splineParameter = 1.0f;
    }
LAB_0030c2e0:
    ((AI__Spline__Class *)(splinePtr))->AI__Spline__Class::coordinateFrame(splineParameter, *returnTangentDirectionUnit__p, *returnNormalDirectionUnit__p, *returnBinormalDirectionUnit__p);
  }
  return;
}

// 0x30c320 AI::Road::Class::coordinateFrame
void AI__Road__Class::coordinateFrame(AIExtremityEnum extremity, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	auto *returnTangentDirectionUnit__p = &returnTangentDirectionUnit;
	auto *returnNormalDirectionUnit__p = &returnNormalDirectionUnit;
	auto *returnBinormalDirectionUnit__p = &returnBinormalDirectionUnit;
  if ((this->m_splineArraySizeAndSeperatedLanesAndCopPing & 0x3f) == 0) {
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[0] = 0.0f;
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[1] = 0.0f;
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[2] = 1.0f;
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[3] = 0.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[0] = 1.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[1] = 0.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[2] = 0.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[3] = 0.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[0] = 0.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[1] = 1.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[2] = 0.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[3] = 0.0f;
  }
  else if (extremity == AIExtremityStart) {
    ((AI__Spline__Class *)(_Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex))->AI__Spline__Class::coordinateFrame(AIExtremityStart, *returnTangentDirectionUnit__p, *returnNormalDirectionUnit__p, *returnBinormalDirectionUnit__p);
  }
  else {
    ((AI__Spline__Class *)(_Q22AI4Road_theSplineArray + (uint)(ushort)this->m_splineIndex + ((this->m_splineArraySizeAndSeperatedLanesAndCopPing & 0x3f) - 1 & 0xff)))->AI__Spline__Class::coordinateFrame(AIExtremityEnd, *returnTangentDirectionUnit__p, *returnNormalDirectionUnit__p, *returnBinormalDirectionUnit__p);
  }
  return;
}

// 0x30c3e0 AI::Road::Class::closestParameter
float AI__Road__Class::closestParameter(struct MAv4 &position, float &returnDistanceSquared, struct MAv4 &returnClosestPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// float splineStartDistance;
	// float closestDistance;
	// bool gotClosest;
	// unsigned char splineIndex;
	// uint128_t t1;
	// uint128_t t2;
	// struct AI__Spline__Class *splinePtr;
	// float splineDistanceSquared;
	// struct MAv4 splineClosestPosition;
	// unsigned char splineLineIndex;
	// float splineLineParameter;
	// struct MAv4 splineLineStartPosition;
	// float splineClosestParameter;
	// MAreal x;
	auto *position__p = &position;
	auto *returnDistanceSquared__p = &returnDistanceSquared;
	auto *returnClosestPosition__p = &returnClosestPosition;
  byte bVar1;
  bool gotClosest;
  float fVar3;
  float fVar4;
  float *pfVar5;
  AI__Spline__Class *splinePtr;
  unsigned __int128 auVar6;
  byte bVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  unsigned char splineLineIndex;
  MAv4 splineClosestPosition;
  MAv4 splineLineStartPosition;
  float splineDistanceSquared;
  float splineLineParameter;
  MAv4 *pMStack_88;
  
  fVar3 = 3.40282347e+38f;
  bVar1 = this->m_splineArraySizeAndSeperatedLanesAndCopPing;
  if ((bVar1 & 0x3f) == 0) {
    *returnDistanceSquared__p = 0.0f;
    fVar10 = *returnDistanceSquared__p;
    AP_F4(returnClosestPosition__p->m_Vector)[0] = fVar10;
    AP_F4(returnClosestPosition__p->m_Vector)[1] = fVar10;
    AP_F4(returnClosestPosition__p->m_Vector)[2] = fVar10;
    AP_F4(returnClosestPosition__p->m_Vector)[3] = 1.0f;
  }
  else {
    gotClosest = false;
    fVar10 = 0.0f;
    bVar7 = 0;
    *returnDistanceSquared__p = ApRo<4, 0xff, 0xff, 0x7f, 0x7f>();
    fVar9 = 0.0f;
    splinePtr = _Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex;
    if ((bVar1 & 0x3f) != 0) {
      pfVar5 = &splinePtr->m_length;
      fVar4 = 0.5f;
      AP_LNSET<8,8>(auVar6, 0);
      AP_LNSET<0,8>(auVar6, SUB168(ZEXT416(0x3f800000) << 0x20,0));
      auVar6 = auVar6 << 0x40;
      pMStack_88 = position__p;
      do {
        splineDistanceSquared = fVar3;
        AP_F4(splineClosestPosition.m_Vector)[0] = AP_LN<0,4>(auVar6);
        AP_F4(splineClosestPosition.m_Vector)[1] = AP_LN<4,4>(auVar6);
        AP_F4(splineClosestPosition.m_Vector)[2] = AP_LN<8,4>(auVar6);
        AP_F4(splineClosestPosition.m_Vector)[3] = AP_LN<12,4>(auVar6);
        splineLineIndex = 0xff;
        AP_F4(splineLineStartPosition.m_Vector)[0] = AP_F4(splineClosestPosition.m_Vector)[0];
        AP_F4(splineLineStartPosition.m_Vector)[1] = AP_F4(splineClosestPosition.m_Vector)[1];
        AP_F4(splineLineStartPosition.m_Vector)[2] = AP_F4(splineClosestPosition.m_Vector)[2];
        AP_F4(splineLineStartPosition.m_Vector)[3] = AP_F4(splineClosestPosition.m_Vector)[3];
        splineLineParameter = fVar4;
        fVar8 = ((AI__Spline__Class *)(splinePtr))->AI__Spline__Class::closestParameter(*(pMStack_88), splineDistanceSquared, splineClosestPosition, splineLineIndex, splineLineParameter, splineLineStartPosition);
        if (*returnDistanceSquared__p <= splineDistanceSquared) {
          if (!gotClosest) {
            fVar10 = *pfVar5;
            goto LAB_0030c528;
          }
        }
        else {
          fVar10 = *pfVar5;
LAB_0030c528:
          gotClosest = true;
          *returnDistanceSquared__p = splineDistanceSquared;
          AP_F4(returnClosestPosition__p->m_Vector)[0] = AP_F4(splineClosestPosition.m_Vector)[0];
          AP_F4(returnClosestPosition__p->m_Vector)[1] = AP_F4(splineClosestPosition.m_Vector)[1];
          AP_F4(returnClosestPosition__p->m_Vector)[2] = AP_F4(splineClosestPosition.m_Vector)[2];
          AP_F4(returnClosestPosition__p->m_Vector)[3] = AP_F4(splineClosestPosition.m_Vector)[3];
          fVar10 = fVar9 + fVar8 * fVar10;
        }
        bVar7 = bVar7 + 1;
        fVar8 = *pfVar5;
        pfVar5 = pfVar5 + 4;
        fVar9 = fVar9 + fVar8;
        splinePtr = splinePtr + 1;
      } while (bVar7 < (bVar1 & 0x3f));
    }
    if (1e-05f < ABS(this->m_length)) {
      fVar10 = fVar10 * (1.0f / this->m_length);
    }
    else {
      fVar10 = fVar10 * 0.0f;
    }
  }
  return fVar10;
}

// 0x30c5e8 AI::Road::Class::closestLanePtr
struct AI__Road__Lane__Class *AI__Road__Class::closestLanePtr(struct MAv4 &position, AIDirectionEnum &returnDirection, float &returnClosestParameter, float &returnDistanceSquared, struct MAv4 &returnClosestPosition, struct AI__Road__NormalLane__Class *&returnNormalLanePtr, struct AI__Road__PavementLane__Class *&returnPavementLanePtr, struct AI__Road__ParkingLane__Class *&returnParkingLanePtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__Lane__Class *returnValue;
	// AIDirectionEnum normalDirection;
	// float normalClosestParameter;
	// float normalDistanceSquared;
	// struct MAv4 normalClosestPosition;
	// float pavementClosestParameter;
	// float pavementDistanceSquared;
	// struct MAv4 pavementClosestPosition;
	// float parkingClosestParameter;
	// float parkingDistanceSquared;
	// struct MAv4 parkingClosestPosition;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 &position;
	// AIDirectionEnum &returnDirection;
	// float &returnClosestParameter;
	// float &returnDistanceSquared;
	// struct AI__Road__NormalLane__Class *returnValue;
	// unsigned int directionIndex;
	// struct MAv4 directionClosestPosition;
	// float directionDistanceSquared;
	// float directionClosestParameter;
	// AIDirectionEnum direction;
	// the PS2 FLT_MAX-style "no distance yet" constant (DAT_0044d564)
	const float noDistance = FLT_MAX;
	returnDirection = AIDirectionNumberOf;
	returnClosestParameter = 0.0f;
	returnDistanceSquared = noDistance;
	AP_SET4(returnClosestPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	returnNormalLanePtr = nullptr;
	returnPavementLanePtr = nullptr;
	returnParkingLanePtr = nullptr;
	AIDirectionEnum normalDirection = AIDirectionNumberOf;
	float normalClosestParameter = 0.0f;
	float normalDistanceSquared = noDistance;
	MAv4 normalClosestPosition = road_v4(0.0f, 0.0f, 0.0f, 1.0f);
	AI__Road__NormalLane__Class *normalResult = nullptr;
	for (unsigned int directionIndex = 0; directionIndex < 2; directionIndex++) {
		float directionClosestParameter = 0.0f;
		float directionDistanceSquared = noDistance;
		MAv4 directionClosestPosition = road_v4(0.0f, 0.0f, 0.0f, 1.0f);
		AI__Road__NormalLane__Class *lane = AI__Road__NormalLane__Class___AI__Road__closestLanePtr_AI__Road__NormalLane__Class_(
			this->m_normalLaneArraySizeArray[directionIndex], road_table(_Q22AI4Road_theNormalLaneArray, (ushort)this->m_normalLaneIndexArray[directionIndex]),
			position, directionClosestParameter, directionDistanceSquared, directionClosestPosition);
		if (directionDistanceSquared < normalDistanceSquared || normalResult == nullptr) {
			normalDirection = (AIDirectionEnum)directionIndex;
			normalClosestParameter = directionClosestParameter;
			normalDistanceSquared = directionDistanceSquared;
			normalClosestPosition = directionClosestPosition;
			normalResult = lane;
		}
	}
	AI__Road__Lane__Class *best = normalResult;
	returnDirection = normalDirection;
	returnClosestParameter = normalClosestParameter;
	returnDistanceSquared = normalDistanceSquared;
	returnClosestPosition = normalClosestPosition;
	returnNormalLanePtr = normalResult;
	returnPavementLanePtr = nullptr;
	returnParkingLanePtr = nullptr;
	float pavementClosestParameter = 0.0f;
	float pavementDistanceSquared = noDistance;
	MAv4 pavementClosestPosition = road_v4(0.0f, 0.0f, 0.0f, 1.0f);
	AI__Road__PavementLane__Class *pavementResult = AI__Road__PavementLane__Class___AI__Road__closestLanePtr_AI__Road__PavementLane__Class_(
		this->m_pavementLaneArraySize, road_table(_Q22AI4Road_thePavementLaneArray, (ushort)this->m_pavementLaneIndex),
		position, pavementClosestParameter, pavementDistanceSquared, pavementClosestPosition);
	if (pavementDistanceSquared < returnDistanceSquared || best == nullptr) {
		returnDirection = AIDirectionNumberOf;
		returnClosestParameter = pavementClosestParameter;
		returnDistanceSquared = pavementDistanceSquared;
		returnClosestPosition = pavementClosestPosition;
		returnNormalLanePtr = nullptr;
		returnPavementLanePtr = pavementResult;
		returnParkingLanePtr = nullptr;
		best = pavementResult;
	}
	float parkingClosestParameter = 0.0f;
	float parkingDistanceSquared = noDistance;
	MAv4 parkingClosestPosition = road_v4(0.0f, 0.0f, 0.0f, 1.0f);
	AI__Road__ParkingLane__Class *parkingResult = AI__Road__ParkingLane__Class___AI__Road__closestLanePtr_AI__Road__ParkingLane__Class_(
		this->m_parkingLaneArraySize, road_table(_Q22AI4Road_theParkingLaneArray, (ushort)this->m_parkingLaneIndex),
		position, parkingClosestParameter, parkingDistanceSquared, parkingClosestPosition);
	if (parkingDistanceSquared < returnDistanceSquared || best == nullptr) {
		returnDirection = AIDirectionNumberOf;
		returnClosestParameter = parkingClosestParameter;
		returnDistanceSquared = parkingDistanceSquared;
		returnClosestPosition = parkingClosestPosition;
		returnNormalLanePtr = nullptr;
		returnPavementLanePtr = nullptr;
		returnParkingLanePtr = parkingResult;
		best = parkingResult;
	}
	return best;
}

// 0x30c9c8 AI::Road::ConnectorClass::ptr
struct AI__Road__Class *AI__Road__ConnectorClass::ptr() {
  return _Q22AI4Road_theArray + ((ushort)this->m_indexAndExtremity & 0x7fff);
}

// 0x30c9e8 AI::Road::ConnectorClass::extremity
AIExtremityEnum AI__Road__ConnectorClass::extremity() {
  return (AIExtremityEnum)((uint)((ushort)this->m_indexAndExtremity >> 0xf));
}

// 0x30ca00 AI::Road::Class::import
void AI__Road__Class::import(unsigned int base, struct AI__Road__Class *array, struct AI__Spline__Class *splineArray, struct AI__Spline__LineClass *splineLineArray, struct AI__Road__ConnectorClass *connectorArray, struct AI__Road__Junction__Exit__Class *junctionExitArray, struct Class__8_15720 *trafficLightArray, struct AI__TrafficLight__Junction__Class *trafficLightJunctionArray, struct OffsetClass *laneOffsetArray, struct AI__Road__Class *roadArray, struct AI__Road__NormalLane__Junction__Exit__Class *normalLaneJunctionExitArray, unsigned short *normalLaneJunctionExitIndexArray, struct AI__Road__NormalLane__Class *normalLaneArray, struct AI__Road__ConnectorClass *normalLaneConnectorArray, struct AI__Road__PavementLane__Class *pavementLaneArray, struct AI__Road__ConnectorClass *pavementLaneConnectorArray, struct AI__Road__PavementLane__Junction__Exit__Class *pavementLaneJunctionExitArray, struct AI__Road__ParkingLane__Class *parkingLaneArray) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__TrafficLight__Junction__Class *trafficLightJunctionArray;
	// struct AI__Road__Class *roadArray;
	// struct AI__Road__ParkingLane__Class *parkingLaneArray;
	// unsigned char splineIndex;
	// unsigned int extremityIndex;
	// unsigned char connectorIndex;
	// struct AI__Road__Class *array;
	// unsigned char junctionExitIndex;
	// unsigned int directionIndex;
	// unsigned char normalLaneIndex;
	// unsigned char pavementLaneIndex;
	// unsigned char parkingLaneIndex;
	_Q22AI4Road_theNormalLaneArray = normalLaneArray;
	_Q22AI4Road_theParkingLaneArray = parkingLaneArray;
	_Q22AI4Road_theTrafficLightJunctionArray = trafficLightJunctionArray;
	_Q22AI4Road_thePavementLaneArray = pavementLaneArray;
	_Q22AI4Road_theSplineArray = splineArray;
	_Q22AI4Road_theConnectorArray = connectorArray;
	_Q22AI4Road_theJunctionExitArray = junctionExitArray;
	_Q22AI4Road_theTrafficLightArray = trafficLightArray;
	unsigned char splineArraySizeValue = this->splineArraySize();
	if (splineArraySizeValue != 0) {
		unsigned char splineIndex = 0;
		do {
			this->spline(splineIndex).import(base, splineLineArray);
			splineIndex = (unsigned char)(splineIndex + 1);
		} while (splineIndex < splineArraySizeValue);
	}
	for (unsigned int extremityIndex = 0; extremityIndex < 2; extremityIndex++) {
		AIExtremityEnum extremity = (AIExtremityEnum)extremityIndex;
		if (this->m_connectorArraySizeArray[extremityIndex] != 0) {
			unsigned char connectorIndex = 0;
			do {
				this->connector(extremity, connectorIndex);
				connectorIndex = (unsigned char)(connectorIndex + 1);
				_Q22AI4Road_theArray = array;
			} while (connectorIndex < this->m_connectorArraySizeArray[extremityIndex]);
		}
		if (this->m_junctionExitArraySizeArray[extremityIndex] != 0) {
			unsigned char junctionExitIndex = 0;
			do {
				this->junctionExit(extremity, junctionExitIndex).import(base, array);
				junctionExitIndex = (unsigned char)(junctionExitIndex + 1);
			} while (junctionExitIndex < this->m_junctionExitArraySizeArray[extremityIndex]);
		}
	}
	for (unsigned int directionIndex = 0; directionIndex < 2; directionIndex++) {
		AIDirectionEnum direction = (AIDirectionEnum)directionIndex;
		if (this->m_normalLaneArraySizeArray[directionIndex] != 0) {
			unsigned char normalLaneIndex = 0;
			do {
				this->normalLane(direction, normalLaneIndex).import(base, laneOffsetArray, roadArray, normalLaneJunctionExitArray, normalLaneJunctionExitIndexArray, normalLaneArray, normalLaneConnectorArray);
				normalLaneIndex = (unsigned char)(normalLaneIndex + 1);
			} while (normalLaneIndex < this->m_normalLaneArraySizeArray[directionIndex]);
		}
	}
	if (this->m_pavementLaneArraySize != 0) {
		unsigned char pavementLaneIndex = 0;
		do {
			this->pavementLane(pavementLaneIndex).import(base, laneOffsetArray, roadArray, pavementLaneArray, pavementLaneConnectorArray, pavementLaneJunctionExitArray);
			pavementLaneIndex = (unsigned char)(pavementLaneIndex + 1);
		} while (pavementLaneIndex < this->m_pavementLaneArraySize);
	}
	if (this->m_parkingLaneArraySize != 0) {
		unsigned char parkingLaneIndex = 0;
		do {
			this->parkingLane(parkingLaneIndex).import(base, laneOffsetArray, roadArray);
			parkingLaneIndex = (unsigned char)(parkingLaneIndex + 1);
		} while (parkingLaneIndex < this->m_parkingLaneArraySize);
	}
}

// 0x30ccf8 AI::Road::Class::splineArraySize
unsigned char AI__Road__Class::splineArraySize() {
  return this->m_splineArraySizeAndSeperatedLanesAndCopPing & 0x3f;
}

// 0x30cd08 AI::Road::Class::splineArray
struct AI__Spline__Class *AI__Road__Class::splineArray() {
  return _Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex;
}

// 0x30cd20 AI::Road::Class::spline
struct AI__Spline__Class &AI__Road__Class::spline(unsigned char index) {
  return *(_Q22AI4Road_theSplineArray + (uint)(ushort)this->m_splineIndex + (uint)index);
}

// 0x30cd40 AI::Road::Class::reciprocalLength
float AI__Road__Class::reciprocalLength() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
  if (ABS(this->m_length) <= 1e-05f) {
    return 0.0f;
  }
  return 1.0f / this->m_length;
}

// 0x30cd88 AI::Road::Class::connectorArray
struct AI__Road__ConnectorClass *AI__Road__Class::connectorArray(AIExtremityEnum extremity) {
  return _Q22AI4Road_theConnectorArray + (ushort)this->m_connectorIndexArray[extremity];
}

// 0x30cda8 AI::Road::Class::connector
struct AI__Road__ConnectorClass &AI__Road__Class::connector(AIExtremityEnum extremity, unsigned char index) {
  return *(_Q22AI4Road_theConnectorArray + (uint)(ushort)this->m_connectorIndexArray[extremity] + (uint)index);
}

// 0x30cdd8 AI::Road::Class::junctionExitArray
struct AI__Road__Junction__Exit__Class *AI__Road__Class::junctionExitArray(AIExtremityEnum extremity) {
  return _Q22AI4Road_theJunctionExitArray + (ushort)this->m_junctionExitIndexArray[extremity];
}

// 0x30cdf8 AI::Road::Class::junctionExit
struct AI__Road__Junction__Exit__Class &AI__Road__Class::junctionExit(AIExtremityEnum extremity, unsigned char index) {
	return *(_Q22AI4Road_theJunctionExitArray + (uint)(ushort)this->m_junctionExitIndexArray[extremity] + (uint)index);
}

// 0x30ce28 AI::Road::Class::speedLimit
Enum__7_15079 AI__Road__Class::speedLimit() {
	return (Enum__7_15079)((this->m_startExtremityCulDeSacAndEndExtremityCulDeSacAndSpeedLimitAndHelicopterRouteFindAndVehicleRouteFindAndMatchesTerrainAndDuplicateAndLitter >> 2) & 1);
}

// 0x30ce38 AI::Road::Class::helicopterRouteFind
bool AI__Road__Class::helicopterRouteFind() {
  return (bool)(this-> m_startExtremityCulDeSacAndEndExtremityCulDeSacAndSpeedLimitAndHelicopterRouteFindAndVehicleRouteFindAndMatchesTerrainAndDuplicateAndLitter >> 3 & 1);
}

// 0x30ce48 AI::Road::Class::vehicleRouteFind
bool AI__Road__Class::vehicleRouteFind() {
  return (bool)(this-> m_startExtremityCulDeSacAndEndExtremityCulDeSacAndSpeedLimitAndHelicopterRouteFindAndVehicleRouteFindAndMatchesTerrainAndDuplicateAndLitter >> 4 & 1);
}

// 0x30ce58 AI::Road::Class::matchesTerrain
bool AI__Road__Class::matchesTerrain() {
  return (bool)(this-> m_startExtremityCulDeSacAndEndExtremityCulDeSacAndSpeedLimitAndHelicopterRouteFindAndVehicleRouteFindAndMatchesTerrainAndDuplicateAndLitter >> 5 & 1);
}

// 0x30ce68 AI::Road::Class::duplicate
bool AI__Road__Class::duplicate() {
  return (bool)(this-> m_startExtremityCulDeSacAndEndExtremityCulDeSacAndSpeedLimitAndHelicopterRouteFindAndVehicleRouteFindAndMatchesTerrainAndDuplicateAndLitter >> 6 & 1);
}

// 0x30ce78 AI::Road::Class::litter
bool AI__Road__Class::litter() {
  return (bool)(this-> m_startExtremityCulDeSacAndEndExtremityCulDeSacAndSpeedLimitAndHelicopterRouteFindAndVehicleRouteFindAndMatchesTerrainAndDuplicateAndLitter >> 7);
}

// 0x30ce88 AI::Road::Class::seperatedLanes
bool AI__Road__Class::seperatedLanes() {
  return (bool)(this->m_splineArraySizeAndSeperatedLanesAndCopPing >> 6 & 1);
}

// 0x30ce98 AI::Road::Class::copPing
bool AI__Road__Class::copPing() {
  return (bool)(this->m_splineArraySizeAndSeperatedLanesAndCopPing >> 7);
}

// 0x30cea8 AI::Road::Class::normalLaneArray
struct AI__Road__NormalLane__Class *AI__Road__Class::normalLaneArray(AIDirectionEnum direction) {
  return _Q22AI4Road_theNormalLaneArray + (ushort)this->m_normalLaneIndexArray[direction];
}

// 0x30ced0 AI::Road::Class::normalLane
struct AI__Road__NormalLane__Class &AI__Road__Class::normalLane(AIDirectionEnum direction, unsigned char index) {
  return *(_Q22AI4Road_theNormalLaneArray + (uint)(ushort)this->m_normalLaneIndexArray[direction] + (uint)index);
}

// 0x30cf00 AI::Road::Class::pavementLaneArray
struct AI__Road__PavementLane__Class *AI__Road__Class::pavementLaneArray() {
  return road_table(_Q22AI4Road_thePavementLaneArray, (ushort)this->m_pavementLaneIndex);
}

// 0x30cf20 AI::Road::Class::pavementLane
struct AI__Road__PavementLane__Class &AI__Road__Class::pavementLane(unsigned char index) {
  return *(_Q22AI4Road_thePavementLaneArray + (uint)(ushort)this->m_pavementLaneIndex + (uint)index);
}

// 0x30cf48 AI::Road::Class::parkingLaneArray
struct AI__Road__ParkingLane__Class *AI__Road__Class::parkingLaneArray() {
  return road_table(_Q22AI4Road_theParkingLaneArray, (ushort)this->m_parkingLaneIndex);
}

// 0x30cf60 AI::Road::Class::parkingLane
struct AI__Road__ParkingLane__Class &AI__Road__Class::parkingLane(unsigned char index) {
  return *(_Q22AI4Road_theParkingLaneArray + (uint)(ushort)this->m_parkingLaneIndex + (uint)index);
}

// 0x30cf88 AI::Road::Class::spline
void AI__Road__Class::spline(float parameter, struct AI__Spline__Class *&returnSplinePtr, float &returnSplineParameter) {
	// locals in the PS2 build (incl. inlined callees):
	// float splineStartDistance;
	// float distance;
	// unsigned char splineIndex;
	// float splineEndDistance;
  byte bVar1;
  AI__Spline__Class *this_00;
  byte bVar2;
  float fVar3;
  float length;
  float fVar5;
  
  bVar1 = this->m_splineArraySizeAndSeperatedLanesAndCopPing;
  if ((bVar1 & 0x3f) == 0) {
    returnSplinePtr = nullptr;
    returnSplineParameter = 0.0f;
  }
  else {
    length = parameter * this->m_length;
    returnSplinePtr = _Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex;
    bVar2 = 0;
    fVar5 = 0.0f;
    if ((bVar1 & 0x3f) != 0) {
      do {
        this_00 = returnSplinePtr;
        fVar3 = fVar5 + this_00->m_length;
        if ((fVar5 <= length) && (length <= fVar3)) {
          fVar3 = this_00->reciprocalLength();
          returnSplineParameter = (length - fVar5) * fVar3;
          return;
        }
        bVar2 = bVar2 + 1;
        returnSplinePtr = this_00 + 1;
        fVar5 = fVar3;
      } while (bVar2 < (bVar1 & 0x3f));
    }
    returnSplinePtr =
         _Q22AI4Road_theSplineArray + (uint)(ushort)this->m_splineIndex + (uint)(byte)((bVar1 & 0x3f) - 1);
    returnSplineParameter = 1.0f;
  }
  return;
}

// 0x30d098 AI::Road::Class::position
struct MAv4 AI__Road__Class::position(float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	MAv4 defaultVector = road_v4(0.0f, 0.0f, 0.0f, 1.0f);
	return this->someVector(road_make_pmf(static_cast<SplineExtremityFn>(&AI__Spline__Class::position)), road_make_pmf(static_cast<SplineParameterFn>(&AI__Spline__Class::position)), defaultVector, parameter);
}

// 0x30d0f0 AI::Road::Class::tangentDirectionUnit
struct MAv4 AI__Road__Class::tangentDirectionUnit(float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	MAv4 defaultVector = road_v4(0.0f, 0.0f, 1.0f, 0.0f);
	return this->someVector(road_make_pmf(static_cast<SplineExtremityFn>(&AI__Spline__Class::tangentDirectionUnit)), road_make_pmf(static_cast<SplineParameterFn>(&AI__Spline__Class::tangentDirectionUnit)), defaultVector, parameter);
}

// 0x30d148 AI::Road::Class::normalDirectionUnit
struct MAv4 AI__Road__Class::normalDirectionUnit(float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	MAv4 defaultVector = road_v4(1.0f, 0.0f, 0.0f, 0.0f);
	return this->someVector(road_make_pmf(static_cast<SplineExtremityFn>(&AI__Spline__Class::normalDirectionUnit)), road_make_pmf(static_cast<SplineParameterFn>(&AI__Spline__Class::normalDirectionUnit)), defaultVector, parameter);
}

// 0x30d1a0 AI::Road::Class::binormalDirectionUnit
struct MAv4 AI__Road__Class::binormalDirectionUnit(float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	MAv4 defaultVector = road_v4(0.0f, 1.0f, 0.0f, 0.0f);
	return this->someVector(road_make_pmf(static_cast<SplineExtremityFn>(&AI__Spline__Class::binormalDirectionUnit)), road_make_pmf(static_cast<SplineParameterFn>(&AI__Spline__Class::binormalDirectionUnit)), defaultVector, parameter);
}

// 0x30d1f8 AI::Road::Class::closestNormalLanePtr
struct AI__Road__NormalLane__Class *AI__Road__Class::closestNormalLanePtr(struct MAv4 &position, AIDirectionEnum &returnDirection, float &returnClosestParameter, float &returnDistanceSquared, struct MAv4 &returnClosestPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__NormalLane__Class *returnValue;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int directionIndex;
	// float directionClosestParameter;
	// float directionDistanceSquared;
	// struct MAv4 directionClosestPosition;
	// AIDirectionEnum direction;
	// struct MAv4 &position;
	const float noDistance = FLT_MAX;   // DAT_0044d568
	AI__Road__NormalLane__Class *returnValue = nullptr;
	returnDirection = AIDirectionNumberOf;
	returnClosestParameter = 0.0f;
	returnDistanceSquared = noDistance;
	AP_SET4(returnClosestPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	for (unsigned int directionIndex = 0; directionIndex < 2; directionIndex++) {
		float directionClosestParameter = 0.0f;
		float directionDistanceSquared = noDistance;
		MAv4 directionClosestPosition = road_v4(0.0f, 0.0f, 0.0f, 1.0f);
		AI__Road__NormalLane__Class *lane = AI__Road__NormalLane__Class___AI__Road__closestLanePtr_AI__Road__NormalLane__Class_(
			this->m_normalLaneArraySizeArray[directionIndex], road_table(_Q22AI4Road_theNormalLaneArray, (ushort)this->m_normalLaneIndexArray[directionIndex]),
			position, directionClosestParameter, directionDistanceSquared, directionClosestPosition);
		if (directionDistanceSquared < returnDistanceSquared || returnValue == nullptr) {
			returnDirection = (AIDirectionEnum)directionIndex;
			returnClosestParameter = directionClosestParameter;
			returnDistanceSquared = directionDistanceSquared;
			returnClosestPosition = directionClosestPosition;
			returnValue = lane;
		}
	}
	return returnValue;
}

// 0x30d370 AI::Road::Class::closestPavementLanePtr
struct AI__Road__PavementLane__Class *AI__Road__Class::closestPavementLanePtr(struct MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, struct MAv4 &returnClosestPosition) {
	return AI__Road__PavementLane__Class___AI__Road__closestLanePtr_AI__Road__PavementLane__Class_(this->m_pavementLaneArraySize, road_table(_Q22AI4Road_thePavementLaneArray, (ushort)this->m_pavementLaneIndex), position, returnClosestParameter, returnDistanceSquared, returnClosestPosition);
}

// 0x30d3c0 AI::Road::Class::closestParkingLanePtr
struct AI__Road__ParkingLane__Class *AI__Road__Class::closestParkingLanePtr(struct MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, struct MAv4 &returnClosestPosition) {
	return AI__Road__ParkingLane__Class___AI__Road__closestLanePtr_AI__Road__ParkingLane__Class_(this->m_parkingLaneArraySize, road_table(_Q22AI4Road_theParkingLaneArray, (ushort)this->m_parkingLaneIndex), position, returnClosestParameter, returnDistanceSquared, returnClosestPosition);
}

// 0x30d410 AI::Road::Class::intersectHorizontalCircle
unsigned int AI__Road__Class::intersectHorizontalCircle(struct MAv2 &position, float radiusSquared, float *intersectionParameterArray, struct MAv4 *intersectionPositionArray, unsigned int intersectionArraySize) {
	// locals in the PS2 build (incl. inlined callees):
	// float splineDistance;
	// unsigned int intersectionIndex;
	// struct AI__Spline__Class *splinePtr;
	// unsigned int splineIndex;
	// unsigned int numberOfSplineIntersections;
	// unsigned int splineIntersectionIndex;
	// MAreal x;
	unsigned int intersectionIndex = 0;
	float splineDistance = 0.0f;
	unsigned int splineCount = this->m_splineArraySizeAndSeperatedLanesAndCopPing & 0x3f;
	AI__Spline__Class *splinePtr = _Q22AI4Road_theSplineArray + (ushort)this->m_splineIndex;
	if (splineCount != 0) {
		unsigned int splineIndex = 0;
		do {
			float splineLength = splinePtr->m_length;
			unsigned int numberOfSplineIntersections = splinePtr->intersectHorizontalCircle(position, radiusSquared, intersectionParameterArray + intersectionIndex, intersectionPositionArray + intersectionIndex, intersectionArraySize - intersectionIndex);
			for (unsigned int splineIntersectionIndex = 0; splineIntersectionIndex < numberOfSplineIntersections; splineIntersectionIndex++) {
				if (!(intersectionIndex < intersectionArraySize)) {
					return intersectionIndex;
				}
				float reciprocal = 0.0f;
				if (1e-05f < fabsf(this->m_length)) {
					reciprocal = 1.0f / this->m_length;
				}
				intersectionParameterArray[intersectionIndex] = (splineDistance + intersectionParameterArray[intersectionIndex] * splineLength) * reciprocal;
				intersectionIndex = intersectionIndex + 1;
			}
			splineIndex = splineIndex + 1;
			splineDistance = splineDistance + splineLength;
			splinePtr = splinePtr + 1;
		} while (splineIndex < splineCount);
	}
	return intersectionIndex;
}

// 0x30d5d8 AI::Road::Class::splineCurvature
Enum__6_12975 AI__Road__Class::splineCurvature() {
	// locals in the PS2 build (incl. inlined callees):
	// Enum__6_12975 returnValue;
	// struct AI__Spline__Class *splinePtr;
	// unsigned char splineIndex;
  byte bVar1;
  byte bVar2;
  Enum__6_12975 EVar3;
  unsigned char *puVar4;
  byte bVar5;
  
  bVar1 = this->m_splineArraySizeAndSeperatedLanesAndCopPing;
  if ((bVar1 & 0x3f) == 0) {
    return Straight;
  }
  bVar5 = 0;
  EVar3 = Straight;
  if ((bVar1 & 0x3f) != 0) {
    puVar4 = &_Q22AI4Road_theSplineArray[(ushort)this->m_splineIndex].m_curvature;
    EVar3 = Straight;
    do {
      bVar2 = *puVar4;
      bVar5 = bVar5 + 1;
      puVar4 = puVar4 + 0x10;
      if (EVar3 < bVar2) {
        EVar3 = (Enum__6_12975)((uint)bVar2);
      }
    } while (bVar5 < (bVar1 & 0x3f));
  }
  return EVar3;
}

// 0x30d638 AI::Road::Class::normalLaneIndex
unsigned char AI__Road__Class::normalLaneIndex(struct AI__Road__NormalLane__Class &normalLane, AIDirectionEnum direction) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned char normalLaneArraySize;
	// struct AI__Road__NormalLane__Class *normalLanePtr;
	// AIDirectionEnum direction;
	// unsigned char thisNormalLaneIndex;
  byte bVar1;
  byte bVar2;
  AI__Road__NormalLane__Class *normalLanePtr;
  
  normalLanePtr = _Q22AI4Road_theNormalLaneArray + (ushort)this->m_normalLaneIndexArray[direction];
  bVar2 = 0;
  if (this->m_normalLaneArraySizeArray[direction] != 0) {
    do {
      bVar1 = bVar2 + 1;
      if (normalLanePtr == (&normalLane)) {
        return bVar2;
      }
      normalLanePtr = normalLanePtr + 1;
      bVar2 = bVar1;
    } while (bVar1 < this->m_normalLaneArraySizeArray[direction]);
  }
  return 0xff;
}

// 0x30d698 AI::Road::Class::roadTrafficLightPtr
struct Class__8_15720 *AI__Road__Class::roadTrafficLightPtr(AIExtremityEnum extremity) {
  if (this->m_roadTrafficLightIndexArray[extremity] == 0xff) {
    return nullptr;
  }
  return _Q22AI4Road_theTrafficLightArray + this->m_roadTrafficLightIndexArray[extremity];
}

// 0x30d6c8 AI::Road::Class::pedestrianTrafficLightPtr
struct Class__8_15720 *AI__Road__Class::pedestrianTrafficLightPtr(AIExtremityEnum extremity) {
  return _Q22AI4Road_theTrafficLightArray + this->m_pedestrianTrafficLightIndexArray[extremity];
}

// 0x3d9ff8 AI::Road::NormalLane::Class * AI::Road::closestLanePtr<AI::Road::NormalLane::Class>
struct AI__Road__NormalLane__Class *AI__Road__NormalLane__Class___AI__Road__closestLanePtr_AI__Road__NormalLane__Class_(unsigned char laneArraySize, struct AI__Road__NormalLane__Class *laneArray, struct MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, struct MAv4 &returnClosestPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__NormalLane__Class *returnValue;
	// struct AI__Road__NormalLane__Class *lanePtr;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int laneindex;
	// float laneDistanceSquared;
	// struct MAv4 laneClosestPosition;
	// float laneClosestParameter;
	auto *position__p = &position;
	auto *returnClosestParameter__p = &returnClosestParameter;
	auto *returnDistanceSquared__p = &returnDistanceSquared;
	auto *returnClosestPosition__p = &returnClosestPosition;
  float fVar1;
  AI__Road__NormalLane__Class *pCVar2;
  unsigned __int128 auVar3;
  AI__Road__NormalLane__Class *pCVar4;
  uint uVar5;
  uint uVar6;
  float fVar7;
  MAv4 laneClosestPosition;
  float laneDistanceSquared;
  MAv4 *pMStack_7c;
  
  fVar1 = 3.40282347e+38f;
  uVar5 = (uint)laneArraySize;
  pCVar2 = (AI__Road__NormalLane__Class *)0x0;
  *returnClosestParameter__p = 0.0f;
  *returnDistanceSquared__p = fVar1;
  AP_LNSET<8,8>(auVar3, 0);
  AP_LNSET<0,8>(auVar3, SUB168(ZEXT416(0x3f800000),0) << 0x20);
  auVar3 = auVar3 << 0x40;
  AP_F4(returnClosestPosition__p->m_Vector)[0] = 0.0f;
  AP_F4(returnClosestPosition__p->m_Vector)[1] = 0.0f;
  AP_F4(returnClosestPosition__p->m_Vector)[2] = 0.0f;
  AP_F4(returnClosestPosition__p->m_Vector)[3] = 1.0f;
  // compare as an integer: the PS2 table base may legitimately be 0 (laneArray = base + index*size)
  if ((uVar5 == 0) || ((uintptr_t)laneArray == 0)) {
    pCVar2 = (AI__Road__NormalLane__Class *)0x0;
  }
  else {
    uVar6 = 0;
    if (uVar5 != 0) {
      pCVar4 = laneArray;
      pMStack_7c = position__p;
      do {
        laneDistanceSquared = fVar1;
        AP_F4(laneClosestPosition.m_Vector)[0] = AP_LN<0,4>(auVar3);
        AP_F4(laneClosestPosition.m_Vector)[1] = AP_LN<4,4>(auVar3);
        AP_F4(laneClosestPosition.m_Vector)[2] = AP_LN<8,4>(auVar3);
        AP_F4(laneClosestPosition.m_Vector)[3] = AP_LN<12,4>(auVar3);
        fVar7 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)laneArray))->AI__Road__Lane__Class::closestParameter(*(pMStack_7c), laneDistanceSquared, laneClosestPosition);
        if (*returnDistanceSquared__p <= laneDistanceSquared) {
          if (pCVar2 == (AI__Road__NormalLane__Class *)0x0) {
            *returnClosestParameter__p = fVar7;
            goto LAB_003da0dc;
          }
        }
        else {
          *returnClosestParameter__p = fVar7;
LAB_003da0dc:
          *returnDistanceSquared__p = laneDistanceSquared;
          AP_F4(returnClosestPosition__p->m_Vector)[0] = AP_F4(laneClosestPosition.m_Vector)[0];
          AP_F4(returnClosestPosition__p->m_Vector)[1] = AP_F4(laneClosestPosition.m_Vector)[1];
          AP_F4(returnClosestPosition__p->m_Vector)[2] = AP_F4(laneClosestPosition.m_Vector)[2];
          AP_F4(returnClosestPosition__p->m_Vector)[3] = AP_F4(laneClosestPosition.m_Vector)[3];
          pCVar2 = pCVar4;
        }
        uVar6 = uVar6 + 1;
        pCVar4 = pCVar4 + 1;
        laneArray = laneArray + 1;
      } while (uVar6 < uVar5);
    }
  }
  return pCVar2;
}

// 0x3da138 AI::Road::PavementLane::Class * AI::Road::closestLanePtr<AI::Road::PavementLane::Class>
struct AI__Road__PavementLane__Class *AI__Road__PavementLane__Class___AI__Road__closestLanePtr_AI__Road__PavementLane__Class_(unsigned char laneArraySize, struct AI__Road__PavementLane__Class *laneArray, struct MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, struct MAv4 &returnClosestPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__PavementLane__Class *returnValue;
	// struct AI__Road__PavementLane__Class *lanePtr;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int laneindex;
	// float laneDistanceSquared;
	// struct MAv4 laneClosestPosition;
	// float laneClosestParameter;
	auto *position__p = &position;
	auto *returnClosestParameter__p = &returnClosestParameter;
	auto *returnDistanceSquared__p = &returnDistanceSquared;
	auto *returnClosestPosition__p = &returnClosestPosition;
  float fVar1;
  AI__Road__PavementLane__Class *pCVar2;
  unsigned __int128 auVar3;
  AI__Road__PavementLane__Class *pCVar4;
  uint uVar5;
  uint uVar6;
  float fVar7;
  MAv4 laneClosestPosition;
  float laneDistanceSquared;
  MAv4 *pMStack_7c;
  
  fVar1 = 3.40282347e+38f;
  uVar5 = (uint)laneArraySize;
  pCVar2 = (AI__Road__PavementLane__Class *)0x0;
  *returnClosestParameter__p = 0.0f;
  *returnDistanceSquared__p = fVar1;
  AP_LNSET<8,8>(auVar3, 0);
  AP_LNSET<0,8>(auVar3, SUB168(ZEXT416(0x3f800000),0) << 0x20);
  auVar3 = auVar3 << 0x40;
  AP_F4(returnClosestPosition__p->m_Vector)[0] = 0.0f;
  AP_F4(returnClosestPosition__p->m_Vector)[1] = 0.0f;
  AP_F4(returnClosestPosition__p->m_Vector)[2] = 0.0f;
  AP_F4(returnClosestPosition__p->m_Vector)[3] = 1.0f;
  // compare as an integer: the PS2 table base may legitimately be 0 (laneArray = base + index*size)
  if ((uVar5 == 0) || ((uintptr_t)laneArray == 0)) {
    pCVar2 = (AI__Road__PavementLane__Class *)0x0;
  }
  else {
    uVar6 = 0;
    if (uVar5 != 0) {
      pCVar4 = laneArray;
      pMStack_7c = position__p;
      do {
        laneDistanceSquared = fVar1;
        AP_F4(laneClosestPosition.m_Vector)[0] = AP_LN<0,4>(auVar3);
        AP_F4(laneClosestPosition.m_Vector)[1] = AP_LN<4,4>(auVar3);
        AP_F4(laneClosestPosition.m_Vector)[2] = AP_LN<8,4>(auVar3);
        AP_F4(laneClosestPosition.m_Vector)[3] = AP_LN<12,4>(auVar3);
        fVar7 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)laneArray))->AI__Road__Lane__Class::closestParameter(*(pMStack_7c), laneDistanceSquared, laneClosestPosition);
        if (*returnDistanceSquared__p <= laneDistanceSquared) {
          if (pCVar2 == (AI__Road__PavementLane__Class *)0x0) {
            *returnClosestParameter__p = fVar7;
            goto LAB_003da21c;
          }
        }
        else {
          *returnClosestParameter__p = fVar7;
LAB_003da21c:
          *returnDistanceSquared__p = laneDistanceSquared;
          AP_F4(returnClosestPosition__p->m_Vector)[0] = AP_F4(laneClosestPosition.m_Vector)[0];
          AP_F4(returnClosestPosition__p->m_Vector)[1] = AP_F4(laneClosestPosition.m_Vector)[1];
          AP_F4(returnClosestPosition__p->m_Vector)[2] = AP_F4(laneClosestPosition.m_Vector)[2];
          AP_F4(returnClosestPosition__p->m_Vector)[3] = AP_F4(laneClosestPosition.m_Vector)[3];
          pCVar2 = pCVar4;
        }
        uVar6 = uVar6 + 1;
        pCVar4 = pCVar4 + 1;
        laneArray = laneArray + 1;
      } while (uVar6 < uVar5);
    }
  }
  return pCVar2;
}

// 0x3da278 AI::Road::ParkingLane::Class * AI::Road::closestLanePtr<AI::Road::ParkingLane::Class>
struct AI__Road__ParkingLane__Class *AI__Road__ParkingLane__Class___AI__Road__closestLanePtr_AI__Road__ParkingLane__Class_(unsigned char laneArraySize, struct AI__Road__ParkingLane__Class *laneArray, struct MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, struct MAv4 &returnClosestPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__ParkingLane__Class *returnValue;
	// struct AI__Road__ParkingLane__Class *lanePtr;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int laneindex;
	// float laneDistanceSquared;
	// struct MAv4 laneClosestPosition;
	// float laneClosestParameter;
	auto *position__p = &position;
	auto *returnClosestParameter__p = &returnClosestParameter;
	auto *returnDistanceSquared__p = &returnDistanceSquared;
	auto *returnClosestPosition__p = &returnClosestPosition;
  float fVar1;
  AI__Road__ParkingLane__Class *pCVar2;
  unsigned __int128 auVar3;
  AI__Road__ParkingLane__Class *pCVar4;
  uint uVar5;
  uint uVar6;
  float fVar7;
  MAv4 laneClosestPosition;
  float laneDistanceSquared;
  MAv4 *pMStack_7c;
  
  fVar1 = 3.40282347e+38f;
  uVar5 = (uint)laneArraySize;
  pCVar2 = (AI__Road__ParkingLane__Class *)0x0;
  *returnClosestParameter__p = 0.0f;
  *returnDistanceSquared__p = fVar1;
  AP_LNSET<8,8>(auVar3, 0);
  AP_LNSET<0,8>(auVar3, SUB168(ZEXT416(0x3f800000),0) << 0x20);
  auVar3 = auVar3 << 0x40;
  AP_F4(returnClosestPosition__p->m_Vector)[0] = 0.0f;
  AP_F4(returnClosestPosition__p->m_Vector)[1] = 0.0f;
  AP_F4(returnClosestPosition__p->m_Vector)[2] = 0.0f;
  AP_F4(returnClosestPosition__p->m_Vector)[3] = 1.0f;
  // compare as an integer: the PS2 table base may legitimately be 0 (laneArray = base + index*size)
  if ((uVar5 == 0) || ((uintptr_t)laneArray == 0)) {
    pCVar2 = (AI__Road__ParkingLane__Class *)0x0;
  }
  else {
    uVar6 = 0;
    if (uVar5 != 0) {
      pCVar4 = laneArray;
      pMStack_7c = position__p;
      do {
        laneDistanceSquared = fVar1;
        AP_F4(laneClosestPosition.m_Vector)[0] = AP_LN<0,4>(auVar3);
        AP_F4(laneClosestPosition.m_Vector)[1] = AP_LN<4,4>(auVar3);
        AP_F4(laneClosestPosition.m_Vector)[2] = AP_LN<8,4>(auVar3);
        AP_F4(laneClosestPosition.m_Vector)[3] = AP_LN<12,4>(auVar3);
        fVar7 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)laneArray))->AI__Road__Lane__Class::closestParameter(*(pMStack_7c), laneDistanceSquared, laneClosestPosition);
        if (*returnDistanceSquared__p <= laneDistanceSquared) {
          if (pCVar2 == (AI__Road__ParkingLane__Class *)0x0) {
            *returnClosestParameter__p = fVar7;
            goto LAB_003da35c;
          }
        }
        else {
          *returnClosestParameter__p = fVar7;
LAB_003da35c:
          *returnDistanceSquared__p = laneDistanceSquared;
          AP_F4(returnClosestPosition__p->m_Vector)[0] = AP_F4(laneClosestPosition.m_Vector)[0];
          AP_F4(returnClosestPosition__p->m_Vector)[1] = AP_F4(laneClosestPosition.m_Vector)[1];
          AP_F4(returnClosestPosition__p->m_Vector)[2] = AP_F4(laneClosestPosition.m_Vector)[2];
          AP_F4(returnClosestPosition__p->m_Vector)[3] = AP_F4(laneClosestPosition.m_Vector)[3];
          pCVar2 = pCVar4;
        }
        uVar6 = uVar6 + 1;
        pCVar4 = pCVar4 + 1;
        laneArray = laneArray + 1;
      } while (uVar6 < uVar5);
    }
  }
  return pCVar2;
}

