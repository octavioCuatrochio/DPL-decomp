// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Simulation/Characters/LookAt.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/LookAt.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <math.h>

// 0x247e88 CLookAt::Initialise
void CLookAt::Initialise(struct CAutoPtr_CTarget_int_ p_target, MAqref lookFrom, MAqref lookIdle, MAreal duration, bool bound, MAreal boundAng) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// float result;
	// int128_t vec1;
  CTarget *this_00;
  MAv4 MVar1;
  unsigned __int128 auVar2;
  MAq *q;
  float x;
  MAreal MVar4;
  unsigned __int128 auVar5;
  MAv4 MStack_80;
  MAv4 aMStack_70 [3];
  
  this_00 = (this->m_pTarget).m_pPointer;
  if (this_00 == (CTarget *)0x0) {
    this->Release();
  }
  else {
    ((CTarget *)(this_00))->CTarget::AssignTarget(p_target);
    MVar4 = _7CLookAt_s_fZero;
    this->m_time = 0.0f;
    this->m_timeToFrom = 0.0f;
    this->m_duration = duration;
    if (MVar4 <= duration) {
      MVar4 = _7CLookAt_s_fDefaultToTime;
    }
    else {
      MVar4 = this->m_time;
    }
    this->m_durationTo = MVar4;
    MVar4 = _7CLookAt_s_fNever;
    AP_F4((this->m_lookFrom).m_Quaternion)[0] = AP_F4(lookFrom.m_Quaternion)[0];
    AP_F4((this->m_lookFrom).m_Quaternion)[1] = AP_F4(lookFrom.m_Quaternion)[1];
    AP_F4((this->m_lookFrom).m_Quaternion)[2] = AP_F4(lookFrom.m_Quaternion)[2];
    AP_F4((this->m_lookFrom).m_Quaternion)[3] = AP_F4(lookFrom.m_Quaternion)[3];
    AP_F4((this->m_lookIdle).m_Quaternion)[0] = AP_F4(lookIdle.m_Quaternion)[0];
    AP_F4((this->m_lookIdle).m_Quaternion)[1] = AP_F4(lookIdle.m_Quaternion)[1];
    AP_F4((this->m_lookIdle).m_Quaternion)[2] = AP_F4(lookIdle.m_Quaternion)[2];
    AP_F4((this->m_lookIdle).m_Quaternion)[3] = AP_F4(lookIdle.m_Quaternion)[3];
    AP_F4(MStack_80.m_Vector)[0] = 0.0f;
    AP_F4(MStack_80.m_Vector)[1] = 0.0f;
    AP_F4(MStack_80.m_Vector)[2] = 1.0f;
    AP_F4(MStack_80.m_Vector)[3] = 0.0f;
    q = &this->m_lookIdle;
    this->m_durationFrom = MVar4;
    MVar1 = ((MAv4 *)(&MStack_80))->MAv4::rotate(*(q));
    AP_F4((this->m_lookIdleFacing).m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
    AP_F4((this->m_lookIdleFacing).m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
    AP_F4((this->m_lookIdleFacing).m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
    AP_F4((this->m_lookIdleFacing).m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
    AP_F4(aMStack_70[0].m_Vector)[0] = 0.0f;
    AP_F4(aMStack_70[0].m_Vector)[1] = 1.0f;
    AP_F4(aMStack_70[0].m_Vector)[2] = 0.0f;
    AP_F4(aMStack_70[0].m_Vector)[3] = 0.0f;
    MVar1 = ((MAv4 *)(aMStack_70))->MAv4::rotate(*(q));
    AP_F4((this->m_lookIdleUp).m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
    AP_F4((this->m_lookIdleUp).m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
    AP_F4((this->m_lookIdleUp).m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
    AP_F4((this->m_lookIdleUp).m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
    AP_LNSET<8,8>(auVar5, AP_LN<8,8>(MVar1.m_Vector));
    this->m_bBound = bound;
    if (bound) {
      x = fmodf(boundAng,6.2831855f);
      this->m_fMaxBound = x;
      if (3.1415927f < ABS(x)) {
        if (x < 0.0f) {
          MVar4 = x + 6.2831855f;
        }
        else {
          MVar4 = x - 6.2831855f;
        }
        this->m_fMaxBound = MVar4;
      }
      AP_LNSET<0,8>(auVar2, (long)BITCAST(int,this->m_fMaxBound));
      AP_LNSET<8,8>(auVar2, AP_LN<8,8>(auVar5));
      auVar5 = AP_VU0_COS(auVar2);
      MVar4 = AP_LN<0,4>(auVar5);
    }
    else {
      AP_LNSET<0,8>(auVar5, (long)BITCAST(int,_7CLookAt_s_fDefaultBound));
      this->m_fMaxBound = _7CLookAt_s_fDefaultBound;
      auVar5 = AP_VU0_COS(auVar5);
      MVar4 = AP_LN<0,4>(auVar5);
    }
    this->m_fCosMaxBound = MVar4;
  }
  return;
}

// 0x248050 CLookAt::Initialise
void CLookAt::Initialise(MAv4ref position, MAqref lookFrom, MAqref lookIdle, MAreal duration, bool bound, MAreal boundAng) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// float result;
	// int128_t vec1;
  CTarget *this_00;
  MAv4 MVar1;
  unsigned __int128 auVar2;
  MAq *q;
  float x;
  MAreal MVar4;
  unsigned __int128 auVar5;
  MAv4 MStack_80;
  MAv4 aMStack_70 [3];
  
  this_00 = (this->m_pTarget).m_pPointer;
  if (this_00 == (CTarget *)0x0) {
    this->Release();
  }
  else {
    ((CTarget *)(this_00))->CTarget::SetAsPosition(position);
    MVar4 = _7CLookAt_s_fZero;
    this->m_time = 0.0f;
    this->m_timeToFrom = 0.0f;
    this->m_duration = duration;
    if (MVar4 <= duration) {
      MVar4 = _7CLookAt_s_fDefaultToTime;
    }
    else {
      MVar4 = this->m_time;
    }
    this->m_durationTo = MVar4;
    MVar4 = _7CLookAt_s_fNever;
    AP_F4((this->m_lookFrom).m_Quaternion)[0] = AP_F4(lookFrom.m_Quaternion)[0];
    AP_F4((this->m_lookFrom).m_Quaternion)[1] = AP_F4(lookFrom.m_Quaternion)[1];
    AP_F4((this->m_lookFrom).m_Quaternion)[2] = AP_F4(lookFrom.m_Quaternion)[2];
    AP_F4((this->m_lookFrom).m_Quaternion)[3] = AP_F4(lookFrom.m_Quaternion)[3];
    AP_F4((this->m_lookIdle).m_Quaternion)[0] = AP_F4(lookIdle.m_Quaternion)[0];
    AP_F4((this->m_lookIdle).m_Quaternion)[1] = AP_F4(lookIdle.m_Quaternion)[1];
    AP_F4((this->m_lookIdle).m_Quaternion)[2] = AP_F4(lookIdle.m_Quaternion)[2];
    AP_F4((this->m_lookIdle).m_Quaternion)[3] = AP_F4(lookIdle.m_Quaternion)[3];
    AP_F4(MStack_80.m_Vector)[0] = 0.0f;
    AP_F4(MStack_80.m_Vector)[1] = 0.0f;
    AP_F4(MStack_80.m_Vector)[2] = 1.0f;
    AP_F4(MStack_80.m_Vector)[3] = 0.0f;
    q = &this->m_lookIdle;
    this->m_durationFrom = MVar4;
    MVar1 = ((MAv4 *)(&MStack_80))->MAv4::rotate(*(q));
    AP_F4((this->m_lookIdleFacing).m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
    AP_F4((this->m_lookIdleFacing).m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
    AP_F4((this->m_lookIdleFacing).m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
    AP_F4((this->m_lookIdleFacing).m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
    AP_F4(aMStack_70[0].m_Vector)[0] = 0.0f;
    AP_F4(aMStack_70[0].m_Vector)[1] = 1.0f;
    AP_F4(aMStack_70[0].m_Vector)[2] = 0.0f;
    AP_F4(aMStack_70[0].m_Vector)[3] = 0.0f;
    MVar1 = ((MAv4 *)(aMStack_70))->MAv4::rotate(*(q));
    AP_F4((this->m_lookIdleUp).m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
    AP_F4((this->m_lookIdleUp).m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
    AP_F4((this->m_lookIdleUp).m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
    AP_F4((this->m_lookIdleUp).m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
    AP_LNSET<8,8>(auVar5, AP_LN<8,8>(MVar1.m_Vector));
    this->m_bBound = bound;
    if (bound) {
      x = fmodf(boundAng,6.2831855f);
      this->m_fMaxBound = x;
      if (3.1415927f < ABS(x)) {
        if (x < 0.0f) {
          MVar4 = x + 6.2831855f;
        }
        else {
          MVar4 = x - 6.2831855f;
        }
        this->m_fMaxBound = MVar4;
      }
      AP_LNSET<0,8>(auVar2, (long)BITCAST(int,this->m_fMaxBound));
      AP_LNSET<8,8>(auVar2, AP_LN<8,8>(auVar5));
      auVar5 = AP_VU0_COS(auVar2);
      MVar4 = AP_LN<0,4>(auVar5);
    }
    else {
      AP_LNSET<0,8>(auVar5, (long)BITCAST(int,_7CLookAt_s_fDefaultBound));
      this->m_fMaxBound = _7CLookAt_s_fDefaultBound;
      auVar5 = AP_VU0_COS(auVar5);
      MVar4 = AP_LN<0,4>(auVar5);
    }
    this->m_fCosMaxBound = MVar4;
  }
  return;
}

// 0x248218 CLookAt::Release
void CLookAt::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// float result;
	// int128_t vec1;
	// Hand-written from the asm (0x248218).
	if (this->m_pTarget.m_pPointer != nullptr)
		this->m_pTarget.m_pPointer->Invalidate();
	float never = _7CLookAt_s_fNever;
	this->m_bBound = false;
	float bound = _7CLookAt_s_fDefaultBound;
	this->m_timeToFrom = never;
	AP_SET4(this->m_lookat.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(this->m_looking.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_looking.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(this->m_lookFrom.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_lookIdle.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
	this->m_duration = never;
	this->m_durationTo = never;
	this->m_durationFrom = never;
	this->m_time = never;
	AP_SET4(this->m_looking.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(this->m_looking.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	this->m_fMaxBound = bound;
	this->m_fCosMaxBound = vu0_cos(bound);   // vcallms 0x530
}

// 0x2482e8 CLookAt::Step
void CLookAt::Step(MAv4ref facing, MAv4ref up, MAreal dt) {
  CTarget *pCVar1;
  MAreal MVar2;
  MAreal MVar3;
  bool bVar4;
  MAq MVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  if (_7CLookAt_s_fZero <= this->m_duration) {
    bVar4 = _7CLookAt_s_fZero <= this->m_durationTo;
    this->m_time = this->m_time + dt;
    if ((bVar4) && (fVar9 = this->m_timeToFrom + dt, this->m_timeToFrom = fVar9, MVar2 = _7CLookAt_s_fNever, this->m_durationTo < fVar9)) {
      this->m_timeToFrom = _7CLookAt_s_fNever;
      this->m_durationTo = MVar2;
    }
    if (this->m_duration < this->m_time) {
      pCVar1 = (this->m_pTarget).m_pPointer;
      if ((pCVar1 == (CTarget *)0x0) || (bVar4 = ((CTarget *)(pCVar1))->CTarget::IsValid(), MVar3 = _7CLookAt_s_fDefaultFromTime, MVar2 = _7CLookAt_s_fNever, !bVar4)) {
        this->Release();
      }
      else {
        pCVar1 = (this->m_pTarget).m_pPointer;
        this->m_timeToFrom = 0.0f;
        this->m_durationTo = MVar2;
        this->m_durationFrom = MVar3;
        this->m_time = MVar2;
        this->m_duration = MVar2;
        ((CTarget *)(pCVar1))->CTarget::Invalidate();
        MVar5 = MAq::construct(this->m_looking);
        fVar9 = AP_F4((this->m_looking).m_Matrix.col[2])[0];
        fVar6 = AP_F4((this->m_looking).m_Matrix.col[2])[1];
        fVar7 = AP_F4((this->m_looking).m_Matrix.col[2])[2];
        fVar8 = AP_F4((this->m_looking).m_Matrix.col[2])[3];
        AP_F4((this->m_lookFrom).m_Quaternion)[0] = AP_F4(MVar5.m_Quaternion)[0];
        AP_F4((this->m_lookFrom).m_Quaternion)[1] = AP_F4(MVar5.m_Quaternion)[1];
        AP_F4((this->m_lookFrom).m_Quaternion)[2] = AP_F4(MVar5.m_Quaternion)[2];
        AP_F4((this->m_lookFrom).m_Quaternion)[3] = AP_F4(MVar5.m_Quaternion)[3];
        AP_F4((this->m_lookat).m_Vector)[0] = fVar9;
        AP_F4((this->m_lookat).m_Vector)[1] = fVar6;
        AP_F4((this->m_lookat).m_Vector)[2] = fVar7;
        AP_F4((this->m_lookat).m_Vector)[3] = fVar8;
      }
      MVar3 = _7CLookAt_s_fDefaultFromTime;
      MVar2 = _7CLookAt_s_fNever;
      this->m_time = _7CLookAt_s_fNever;
      this->m_durationFrom = MVar3;
      this->m_duration = MVar2;
      this->m_timeToFrom = 0.0f;
    }
  }
  else if (_7CLookAt_s_fZero <= this->m_durationFrom) {
    fVar9 = this->m_timeToFrom + dt;
    this->m_timeToFrom = fVar9;
    MVar2 = _7CLookAt_s_fNever;
    if (this->m_durationFrom < fVar9) {
      this->m_timeToFrom = _7CLookAt_s_fNever;
      this->m_durationFrom = MVar2;
      this->Release();
    }
  }
  else {
    AP_F4((this->m_looking).m_Matrix.col[0])[0] = 1.0f;
    AP_F4((this->m_looking).m_Matrix.col[0])[1] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[0])[2] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[0])[3] = 0.0f;
    AP_F4((this->m_lookat).m_Vector)[0] = 0.0f;
    AP_F4((this->m_lookat).m_Vector)[1] = 0.0f;
    AP_F4((this->m_lookat).m_Vector)[2] = 0.0f;
    AP_F4((this->m_lookat).m_Vector)[3] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[3])[0] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[3])[1] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[3])[2] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[3])[3] = 1.0f;
    AP_F4((this->m_looking).m_Matrix.col[2])[0] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[2])[1] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[2])[2] = 1.0f;
    AP_F4((this->m_looking).m_Matrix.col[2])[3] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[1])[0] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[1])[1] = 1.0f;
    AP_F4((this->m_looking).m_Matrix.col[1])[2] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[1])[3] = 0.0f;
  }
  return;
}

// VU0 helpers for CLookAt::LookAt (lane order as the asm).
static void la_get(float d[4], const long128 &v) { memcpy(d, AP_F4(v), 16); }
static void la_set(long128 &v, const float d[4]) { memcpy(AP_F4(v), d, 16); }
static float la_dot4(const float a[4], const float b[4]) { return ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3]; }
static float la_dot3(const float a[4], const float b[4]) { return (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]; }
// vopmula ACC, a, b; vopmsub d, b, a  ->  d.xyz = a x b
static void la_cross(float d[4], const float a[4], const float b[4]) {
	float x = a[1] * b[2] - b[1] * a[2], y = a[2] * b[0] - b[2] * a[0], z = a[0] * b[1] - b[0] * a[1];
	d[0] = x; d[1] = y; d[2] = z;
}
// inlined MAq multiply a * b
static void la_qmul(float d[4], const float a[4], const float b[4]) {
	float c[4];
	la_cross(c, a, b);
	float dot = la_dot3(a, b);
	float w = a[3] * b[3] - dot;
	for (int l = 0; l < 3; l++)
		d[l] = (b[l] * a[3] + a[l] * b[3]) + c[l];
	d[3] = w;
}
// inlined fast asin (0x2486a4..0x248798)
static float la_asin(float x) {
	if (x < 0.0f) {
		float n = -x;
		float poly = ((n * BITCAST(float, 0xbc996e30u) + BITCAST(float, 0x3d981627u)) * n - BITCAST(float, 0x3e593484u)) * n + BITCAST(float, 0x3fc90da4u);
		return poly * sqrtf(1.0f - n) - BITCAST(float, 0x3fc90fdbu);
	}
	float poly = ((x * BITCAST(float, 0xbc996e30u) + BITCAST(float, 0x3d981627u)) * x - BITCAST(float, 0x3e593484u)) * x + BITCAST(float, 0x3fc90da4u);
	return BITCAST(float, 0x3fc90fdbu) - poly * sqrtf(1.0f - x);
}
static float la_clamp_t(float t) {
	if (BITCAST(float, 0x34000000u) < t)
		return t < 1.0f ? t : 1.0f;   // min.s
	return 0.0f;
}

// 0x2484a0 CLookAt::LookAt
struct MAv4 CLookAt::LookAt(MAm4ref m, MAv4ref off, MAqref ori, MAqref animOri) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vTarget;
	// struct MAm4 m4WorldToLook;
	// MAreal result;
	// MAreal fRLen;
	// MAreal s;
	// struct MAv4 vLook;
	// struct MAq to;
	// MAreal fAxisSinTheta;
	// MAreal fAxisTheta;
	// struct MAq targetTo;
	// struct MAq lookTo;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// MAreal theta;
	// MAreal halfTheta;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// struct MAv4 &rhs;
	// MAreal fAng;
	// struct MAq qCross;
	// struct MAq qRot;
	// struct MAq from;
	// struct MAq fromLook;
	// Hand-written from the asm (0x2484a0).
	const float eps = BITCAST(float, 0x3727c5acu);   // 1e-5
	float zero4[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	if (this->m_pTarget.m_pPointer == nullptr) {
		la_set(this->m_lookat.m_Vector, zero4);
		return this->m_lookat;
	}
	if (this->m_pTarget.m_pPointer->IsValid()) {
		struct MAv4 targetPos = this->m_pTarget.m_pPointer->GetPosition();
		struct MAm4 inv;
		inv.invertRotateTranslate(m);
		float c0[4], c1[4], c2[4], c3[4], p[4], o[4], diff[4];
		la_get(c0, inv.m_Matrix.col[0]); la_get(c1, inv.m_Matrix.col[1]);
		la_get(c2, inv.m_Matrix.col[2]); la_get(c3, inv.m_Matrix.col[3]);
		la_get(p, targetPos.m_Vector);
		la_get(o, off.m_Vector);
		for (int l = 0; l < 4; l++)
			diff[l] = (((c0[l] * p[0] + c1[l] * p[1]) + c2[l] * p[2]) + c3[l] * p[3]) - o[l];
		float d2 = la_dot4(diff, diff);
		if (!(eps < d2)) {
			this->m_lookat = this->m_lookIdleFacing;
		} else {
			float invDist = 1.0f / sqrtf(d2);   // rsqrt.s
			if (!(_7CLookAt_s_fZero < this->m_durationTo)) {
				float q = 1.0f / sqrtf(d2);   // vrsqrt
				float n[4];
				for (int l = 0; l < 4; l++)
					n[l] = diff[l] * q;
				la_set(this->m_lookat.m_Vector, n);
			} else {
				float t = la_clamp_t(this->m_timeToFrom / this->m_durationTo);
				float fwd[4] = {0.0f, 0.0f, 1.0f, 0.0f};
				la_set(this->m_lookat.m_Vector, fwd);
				float dir[4];
				for (int l = 0; l < 4; l++)
					dir[l] = diff[l] * invDist;
				struct MAq lookFrom = this->m_lookFrom;
				struct MAv4 vLook;
				la_set(vLook.m_Vector, fwd);
				vLook.rotate(lookFrom);   // result unused on the PS2
				float axis[4];
				la_cross(axis, fwd, dir);
				axis[3] = 0.0f;
				float len = sqrtf(la_dot4(axis, axis));
				if (1.0f < len)
					len = 1.0f;
				else if (len < -1.0f)
					len = -1.0f;
				float half = la_asin(len) * 0.5f;
				float inv_len = 1.0f / len;
				for (int l = 0; l < 4; l++)
					axis[l] = axis[l] * inv_len;
				for (int l = 0; l < 3; l++)
					axis[l] = vu0_add(0.0f, axis[l]);   // vadd vf0+ (asm 0x2487c0)
				axis[3] = 0.0f;
				float qn = 1.0f / sqrtf(la_dot3(axis, axis));   // vrsqrt
				for (int l = 0; l < 4; l++)
					axis[l] = axis[l] * qn;
				float sn = vu0_sin(half), cs = vu0_cos(half);
				float quat[4] = {axis[0] * sn, axis[1] * sn, axis[2] * sn, cs};
				float qs = 1.0f / sqrtf(la_dot4(quat, quat));   // rsqrt.s
				for (int l = 0; l < 4; l++)
					quat[l] = quat[l] * qs;
				struct MAq targetTo;
				la_set(targetTo.m_Quaternion, quat);
				struct MAq lookTo = targetTo.slerp(lookFrom, 1.0f - t);
				struct MAv4 rotated = this->m_lookat.rotate(lookTo);
				float dist = 1.0f / invDist;
				float r[4];
				la_get(r, rotated.m_Vector);
				for (int l = 0; l < 4; l++)
					r[l] = r[l] * dist;
				la_set(this->m_lookat.m_Vector, r);
			}
		}
		if (this->m_bBound != true)
			return this->m_lookat;
		float look[4], facing[4];
		la_get(look, this->m_lookat.m_Vector);
		la_get(facing, this->m_lookIdleFacing.m_Vector);
		if (!(la_dot4(look, facing) < this->m_fCosMaxBound))
			return this->m_lookat;
		float axis[4];
		axis[3] = look[3];
		la_cross(axis, look, facing);
		axis[3] = 0.0f;
		float q1 = 1.0f / sqrtf(la_dot4(axis, axis));   // vrsqrt
		float axisN[4];
		for (int l = 0; l < 4; l++)
			axisN[l] = axis[l] * q1;
		if (!(eps < la_dot4(axisN, axisN))) {
			this->m_lookat = this->m_lookIdleFacing;
			return this->m_lookat;
		}
		float axis2[4] = {vu0_add(0.0f, axisN[0]), vu0_add(0.0f, axisN[1]), vu0_add(0.0f, axisN[2]), 0.0f};   // vadd vf0+ (asm 0x248980)
		float q2 = 1.0f / sqrtf(la_dot3(axis2, axis2));   // vrsqrt
		for (int l = 0; l < 4; l++)
			axis2[l] = axis2[l] * q2;
		float half = this->m_fMaxBound * 0.5f;
		float sn = vu0_sin(half), cs = vu0_cos(half);
		float quat[4] = {axis2[0] * sn, axis2[1] * sn, axis2[2] * sn, cs};
		float qs = 1.0f / sqrtf(la_dot4(quat, quat));   // rsqrt.s
		for (int l = 0; l < 4; l++)
			quat[l] = quat[l] * qs;
		struct MAq qRot;
		la_set(qRot.m_Quaternion, quat);
		struct MAv4 r = this->m_lookIdleFacing.rotate(qRot);
		float rv[4], check[4];
		la_get(rv, r.m_Vector);
		la_get(facing, this->m_lookIdleFacing.m_Vector);
		la_cross(check, rv, facing);
		check[3] = 0.0f;
		float q3 = 1.0f / sqrtf(la_dot4(check, check));   // vrsqrt
		for (int l = 0; l < 4; l++)
			check[l] = check[l] * q3;
		float d = la_dot4(axisN, check) + 1.0f;
		if (fabsf(d) < eps) {
			float conj[4] = {-quat[0], -quat[1], -quat[2], quat[3]};
			struct MAq qCross;
			la_set(qCross.m_Quaternion, conj);
			r = this->m_lookIdleFacing.rotate(qCross);
		}
		this->m_lookat = r;
		return this->m_lookat;
	}
	if (!(_7CLookAt_s_fZero < this->m_durationFrom)) {
		la_set(this->m_lookat.m_Vector, zero4);
		return this->m_lookat;
	}
	float look[4];
	la_get(look, this->m_lookat.m_Vector);
	struct MAv4 vTarget;
	if (!(eps < la_dot4(look, look))) {
		la_set(vTarget.m_Vector, zero4);
		return vTarget;
	}
	float idle[4], from[4], conjIdle[4], rel[4], anim[4], qa[4];
	la_get(idle, this->m_lookIdle.m_Quaternion);
	la_get(from, this->m_lookFrom.m_Quaternion);
	conjIdle[0] = -idle[0]; conjIdle[1] = -idle[1]; conjIdle[2] = -idle[2]; conjIdle[3] = idle[3];
	la_qmul(rel, from, conjIdle);
	struct MAq qRel, to;
	la_set(qRel.m_Quaternion, rel);
	float conjRel[4] = {-rel[0], -rel[1], -rel[2], rel[3]};
	la_set(to.m_Quaternion, conjRel);
	vTarget = this->m_lookat;
	vTarget = vTarget.rotate(to);
	float t = la_clamp_t(this->m_timeToFrom / this->m_durationFrom);
	la_get(anim, animOri.m_Quaternion);
	la_qmul(qa, anim, conjIdle);
	struct MAq qAnim;
	la_set(qAnim.m_Quaternion, qa);
	struct MAq qSlerp = qAnim.slerp(qRel, 1.0f - t);
	vTarget = vTarget.rotate(qSlerp);
	return vTarget;
}

// 0x248ca0 CLookAt::Looking
struct MAm4 CLookAt::Looking(MAm4ref m, MAv4ref off, MAqref ori, MAqref anim) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vLookAt;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm4 result;
	// struct MAq looking;
	// MAreal s;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  CTarget *this_00;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  MAqref ori_00;
  MAqref animOri;
  bool bVar8;
  MAv3 MVar9;
  MAq MVar10;
  MAq *this_01;
  float fVar11;
  MAreal t;
  float fVar12;
  MAm4 result;
  MAv3 MStack_80;
  MAq MStack_70;
  MAq looking;
  MAq MStack_50;
  MAv4 vLookAt;
  
  AP_F4(MStack_50.m_Quaternion)[0] = AP_F4(anim.m_Quaternion)[0];
  AP_F4(MStack_50.m_Quaternion)[1] = AP_F4(anim.m_Quaternion)[1];
  AP_F4(MStack_50.m_Quaternion)[2] = AP_F4(anim.m_Quaternion)[2];
  AP_F4(MStack_50.m_Quaternion)[3] = AP_F4(anim.m_Quaternion)[3];
  AP_F4(MStack_70.m_Quaternion)[0] = AP_F4(ori.m_Quaternion)[0];
  AP_F4(MStack_70.m_Quaternion)[1] = AP_F4(ori.m_Quaternion)[1];
  AP_F4(MStack_70.m_Quaternion)[2] = AP_F4(ori.m_Quaternion)[2];
  AP_F4(MStack_70.m_Quaternion)[3] = AP_F4(ori.m_Quaternion)[3];
  fVar11 = 1.0f;
  this_00 = (this->m_pTarget).m_pPointer;
  if (this_00 == (CTarget *)0x0) {
    AP_F4((this->m_looking).m_Matrix.col[3])[0] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[3])[1] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[3])[2] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[3])[3] = 1.0f;
    AP_F4((this->m_looking).m_Matrix.col[2])[0] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[2])[1] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[2])[2] = 1.0f;
    AP_F4((this->m_looking).m_Matrix.col[2])[3] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[1])[0] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[1])[1] = 1.0f;
    AP_F4((this->m_looking).m_Matrix.col[1])[2] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[1])[3] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[0])[0] = 1.0f;
    AP_F4((this->m_looking).m_Matrix.col[0])[1] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[0])[2] = 0.0f;
    AP_F4((this->m_looking).m_Matrix.col[0])[3] = 0.0f;
    AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] = 1.0f;
    AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = 0.0f;
    AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = 0.0f;
    AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = 0.0f;
    fVar11 = AP_F4((this->m_looking).m_Matrix.col[1])[1];
    fVar4 = AP_F4((this->m_looking).m_Matrix.col[1])[2];
    fVar5 = AP_F4((this->m_looking).m_Matrix.col[1])[3];
    AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] = AP_F4((this->m_looking).m_Matrix.col[1])[0];
    AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = fVar11;
    AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = fVar4;
    AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = fVar5;
    fVar11 = AP_F4((this->m_looking).m_Matrix.col[2])[1];
    fVar4 = AP_F4((this->m_looking).m_Matrix.col[2])[2];
    fVar5 = AP_F4((this->m_looking).m_Matrix.col[2])[3];
    AP_F4((__return_storage_ptr__->m_Matrix).col[2])[0] = AP_F4((this->m_looking).m_Matrix.col[2])[0];
    AP_F4((__return_storage_ptr__->m_Matrix).col[2])[1] = fVar11;
    AP_F4((__return_storage_ptr__->m_Matrix).col[2])[2] = fVar4;
    AP_F4((__return_storage_ptr__->m_Matrix).col[2])[3] = fVar5;
    fVar11 = AP_F4((this->m_looking).m_Matrix.col[3])[1];
    fVar4 = AP_F4((this->m_looking).m_Matrix.col[3])[2];
    fVar5 = AP_F4((this->m_looking).m_Matrix.col[3])[3];
    AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] = AP_F4((this->m_looking).m_Matrix.col[3])[0];
    AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = fVar11;
    AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = fVar4;
    AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = fVar5;
  }
  else {
    bVar8 = ((CTarget *)(this_00))->CTarget::IsValid();
    AP_F4(ori_00.m_Quaternion)[1] = AP_F4(MStack_70.m_Quaternion)[1];
    AP_F4(ori_00.m_Quaternion)[0] = AP_F4(MStack_70.m_Quaternion)[0];
    AP_F4(ori_00.m_Quaternion)[2] = AP_F4(MStack_70.m_Quaternion)[2];
    AP_F4(ori_00.m_Quaternion)[3] = AP_F4(MStack_70.m_Quaternion)[3];
    if (bVar8) {
      AP_F4(animOri.m_Quaternion)[1] = AP_F4(MStack_50.m_Quaternion)[1];
      AP_F4(animOri.m_Quaternion)[0] = AP_F4(MStack_50.m_Quaternion)[0];
      AP_F4(animOri.m_Quaternion)[2] = AP_F4(MStack_50.m_Quaternion)[2];
      AP_F4(animOri.m_Quaternion)[3] = AP_F4(MStack_50.m_Quaternion)[3];
      vLookAt = this->LookAt(m, off, ori_00, animOri);
      if (1e-05f < AP_F4(vLookAt.m_Vector)[0] * AP_F4(vLookAt.m_Vector)[0] + AP_F4(vLookAt.m_Vector)[1] * AP_F4(vLookAt.m_Vector)[1] + AP_F4(vLookAt.m_Vector)[2] * AP_F4(vLookAt.m_Vector)[2] + AP_F4(vLookAt.m_Vector)[3] * AP_F4(vLookAt.m_Vector)[3]) {
        AP_F4(MStack_80.m_Vector)[0] = 0.0f;
        AP_F4(MStack_80.m_Vector)[1] = 1.0f;
        AP_F4(MStack_80.m_Vector)[2] = 0.0f;
        AP_F4(MStack_80.m_Vector)[3] = 0.0f;
        MVar9 = ((MAv3 *)(&MStack_80))->MAv3::rotate(this->m_lookIdle);
        fVar1 = AP_F4(MVar9.m_Vector)[0] * fVar11;
        fVar2 = AP_F4(MVar9.m_Vector)[1] * fVar11;
        fVar3 = AP_F4(MVar9.m_Vector)[2] * fVar11;
        AP_F4((this->m_looking).m_Matrix.col[2])[0] = AP_F4(vLookAt.m_Vector)[0];
        AP_F4((this->m_looking).m_Matrix.col[2])[1] = AP_F4(vLookAt.m_Vector)[1];
        AP_F4((this->m_looking).m_Matrix.col[2])[2] = AP_F4(vLookAt.m_Vector)[2];
        AP_F4((this->m_looking).m_Matrix.col[2])[3] = AP_F4(vLookAt.m_Vector)[3];
        fVar4 = fVar2 * AP_F4(vLookAt.m_Vector)[2] - AP_F4(vLookAt.m_Vector)[1] * fVar3;
        fVar5 = fVar3 * AP_F4(vLookAt.m_Vector)[0] - AP_F4(vLookAt.m_Vector)[2] * fVar1;
        fVar6 = fVar1 * AP_F4(vLookAt.m_Vector)[1] - AP_F4(vLookAt.m_Vector)[0] * fVar2;
        AP_F4((this->m_looking).m_Matrix.col[1])[0] = fVar1;
        AP_F4((this->m_looking).m_Matrix.col[1])[1] = fVar2;
        AP_F4((this->m_looking).m_Matrix.col[1])[2] = fVar3;
        AP_F4((this->m_looking).m_Matrix.col[1])[3] = AP_F4(MVar9.m_Vector)[3] * fVar11;
        fVar7 = fVar11 - fVar11;
        AP_F4((this->m_looking).m_Matrix.col[1])[0] = fVar1;
        AP_F4((this->m_looking).m_Matrix.col[1])[1] = fVar2;
        AP_F4((this->m_looking).m_Matrix.col[1])[2] = fVar3;
        AP_F4((this->m_looking).m_Matrix.col[1])[3] = fVar11 - fVar11;
        fVar12 = fVar11 / SQRT(fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6 + fVar7 * fVar7);
        fVar4 = fVar4 * fVar12;
        fVar5 = fVar5 * fVar12;
        fVar6 = fVar6 * fVar12;
        AP_F4((this->m_looking).m_Matrix.col[0])[0] = fVar4;
        AP_F4((this->m_looking).m_Matrix.col[0])[1] = fVar5;
        AP_F4((this->m_looking).m_Matrix.col[0])[2] = fVar6;
        AP_F4((this->m_looking).m_Matrix.col[0])[3] = fVar7 * fVar12;
        AP_F4((this->m_looking).m_Matrix.col[2])[0] = fVar5 * fVar3 - fVar2 * fVar6;
        AP_F4((this->m_looking).m_Matrix.col[2])[1] = fVar6 * fVar1 - fVar3 * fVar4;
        AP_F4((this->m_looking).m_Matrix.col[2])[2] = fVar4 * fVar2 - fVar1 * fVar5;
        AP_F4((this->m_looking).m_Matrix.col[2])[3] = fVar11 - fVar11;
      }
      else {
        ((MAm4 *)(&result))->MAm4::initFromQandV3(MStack_70, AP_VEC<MAv3>(ZEXT816(0)));
      }
      fVar11 = AP_F4((this->m_looking).m_Matrix.col[0])[1];
      fVar4 = AP_F4((this->m_looking).m_Matrix.col[0])[2];
      fVar5 = AP_F4((this->m_looking).m_Matrix.col[0])[3];
      AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] = AP_F4((this->m_looking).m_Matrix.col[0])[0];
      AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = fVar11;
      AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = fVar4;
      AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = fVar5;
      fVar11 = AP_F4((this->m_looking).m_Matrix.col[1])[1];
      fVar4 = AP_F4((this->m_looking).m_Matrix.col[1])[2];
      fVar5 = AP_F4((this->m_looking).m_Matrix.col[1])[3];
      AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] = AP_F4((this->m_looking).m_Matrix.col[1])[0];
      AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = fVar11;
      AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = fVar4;
      AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = fVar5;
      fVar11 = AP_F4((this->m_looking).m_Matrix.col[2])[1];
      fVar4 = AP_F4((this->m_looking).m_Matrix.col[2])[2];
      fVar5 = AP_F4((this->m_looking).m_Matrix.col[2])[3];
      AP_F4((__return_storage_ptr__->m_Matrix).col[2])[0] = AP_F4((this->m_looking).m_Matrix.col[2])[0];
      AP_F4((__return_storage_ptr__->m_Matrix).col[2])[1] = fVar11;
      AP_F4((__return_storage_ptr__->m_Matrix).col[2])[2] = fVar4;
      AP_F4((__return_storage_ptr__->m_Matrix).col[2])[3] = fVar5;
      fVar11 = AP_F4((this->m_looking).m_Matrix.col[3])[1];
      fVar4 = AP_F4((this->m_looking).m_Matrix.col[3])[2];
      fVar5 = AP_F4((this->m_looking).m_Matrix.col[3])[3];
      AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] = AP_F4((this->m_looking).m_Matrix.col[3])[0];
      AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = fVar11;
      AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = fVar4;
      AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = fVar5;
    }
    else {
      if (_7CLookAt_s_fZero < this->m_durationFrom) {
        MVar10 = MAq::construct(this->m_looking);
        fVar11 = this->m_timeToFrom / this->m_durationFrom;
        AP_F4(looking.m_Quaternion)[0] = AP_F4(MVar10.m_Quaternion)[0];
        AP_F4(looking.m_Quaternion)[1] = AP_F4(MVar10.m_Quaternion)[1];
        AP_F4(looking.m_Quaternion)[2] = AP_F4(MVar10.m_Quaternion)[2];
        AP_F4(looking.m_Quaternion)[3] = AP_F4(MVar10.m_Quaternion)[3];
        if (1.1920929e-07f < fVar11) {
          t = BITCAST(MAreal,BITCAST(int,fVar11) * (uint)(fVar11 < 1.0f) | (uint)(fVar11 >= 1.0f) * 0x3f800000);
        }
        else {
          t = 0.0f;
        }
        this_01 = &looking;
        MVar10 = ((MAq *)(this_01))->MAq::slerp(MStack_50, t);
        AP_F4(looking.m_Quaternion)[0] = AP_F4(MVar10.m_Quaternion)[0];
        AP_F4(looking.m_Quaternion)[1] = AP_F4(MVar10.m_Quaternion)[1];
        AP_F4(looking.m_Quaternion)[2] = AP_F4(MVar10.m_Quaternion)[2];
        AP_F4(looking.m_Quaternion)[3] = AP_F4(MVar10.m_Quaternion)[3];
      }
      else {
        this_01 = &MStack_50;
      }
      ((MAm4 *)(&result))->MAm4::initFromQandV3(*(this_01), AP_VEC<MAv3>(ZEXT816(0)));
      AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] = AP_F4(result.m_Matrix.col[0])[0];
      AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = AP_F4(result.m_Matrix.col[0])[1];
      AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = AP_F4(result.m_Matrix.col[0])[2];
      AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = AP_F4(result.m_Matrix.col[0])[3];
      AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] = AP_F4(result.m_Matrix.col[1])[0];
      AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = AP_F4(result.m_Matrix.col[1])[1];
      AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = AP_F4(result.m_Matrix.col[1])[2];
      AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = AP_F4(result.m_Matrix.col[1])[3];
      AP_F4((__return_storage_ptr__->m_Matrix).col[2])[0] = AP_F4(result.m_Matrix.col[2])[0];
      AP_F4((__return_storage_ptr__->m_Matrix).col[2])[1] = AP_F4(result.m_Matrix.col[2])[1];
      AP_F4((__return_storage_ptr__->m_Matrix).col[2])[2] = AP_F4(result.m_Matrix.col[2])[2];
      AP_F4((__return_storage_ptr__->m_Matrix).col[2])[3] = AP_F4(result.m_Matrix.col[2])[3];
      AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] = AP_F4(result.m_Matrix.col[3])[0];
      AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = AP_F4(result.m_Matrix.col[3])[1];
      AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = AP_F4(result.m_Matrix.col[3])[2];
      AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = AP_F4(result.m_Matrix.col[3])[3];
    }
  }
  return __ret;
}

// 0x249000 CLookAt::CLookAt
CLookAt::CLookAt() {
  CAutoPtr_CTarget_int_ createTarget;
  
                    /* end of inlined section */
  createTarget = ((CCharacterTargetManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager]))->CreateTarget();
  (this->m_pTarget).m_pPointer = createTarget.m_pPointer;
  this->Reset(true);
}

// 0x249040 CLookAt::~CLookAt
CLookAt::~CLookAt() {
  this->Release();
  ((CCharacterTargetManager *)(_7hamster_g_aSingletons[0x73]))->CCharacterTargetManager::DeleteTarget(this->m_pTarget);
  return;
}

// 0x249098 CLookAt::Reset
void CLookAt::Reset(bool bFull) {
  CTarget *pCVar1;
  MAreal MVar2;
  MAreal MVar3;
  bool bVar4;
  MAq MVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  if (bFull) {
    this->Release();
  }
  else {
    pCVar1 = (this->m_pTarget).m_pPointer;
    if (pCVar1 == (CTarget *)0x0) {
      this->Release();
    }
    else {
      bVar4 = ((CTarget *)(pCVar1))->CTarget::IsValid();
      MVar3 = _7CLookAt_s_fDefaultFromTime;
      MVar2 = _7CLookAt_s_fNever;
      if (bVar4) {
        pCVar1 = (this->m_pTarget).m_pPointer;
        this->m_timeToFrom = 0.0f;
        this->m_durationTo = MVar2;
        this->m_durationFrom = MVar3;
        this->m_time = MVar2;
        this->m_duration = MVar2;
        ((CTarget *)(pCVar1))->CTarget::Invalidate();
        MVar5 = MAq::construct(this->m_looking);
        fVar6 = AP_F4((this->m_looking).m_Matrix.col[2])[0];
        fVar7 = AP_F4((this->m_looking).m_Matrix.col[2])[1];
        fVar8 = AP_F4((this->m_looking).m_Matrix.col[2])[2];
        fVar9 = AP_F4((this->m_looking).m_Matrix.col[2])[3];
        AP_F4((this->m_lookFrom).m_Quaternion)[0] = AP_F4(MVar5.m_Quaternion)[0];
        AP_F4((this->m_lookFrom).m_Quaternion)[1] = AP_F4(MVar5.m_Quaternion)[1];
        AP_F4((this->m_lookFrom).m_Quaternion)[2] = AP_F4(MVar5.m_Quaternion)[2];
        AP_F4((this->m_lookFrom).m_Quaternion)[3] = AP_F4(MVar5.m_Quaternion)[3];
        AP_F4((this->m_lookat).m_Vector)[0] = fVar6;
        AP_F4((this->m_lookat).m_Vector)[1] = fVar7;
        AP_F4((this->m_lookat).m_Vector)[2] = fVar8;
        AP_F4((this->m_lookat).m_Vector)[3] = fVar9;
      }
      else {
        this->Release();
      }
    }
  }
  return;
}

// 0x249148 CLookAt::IsValid
bool CLookAt::IsValid(bool bReset) {
  CTarget *this_00;
  bool bVar1;
  
  this_00 = (this->m_pTarget).m_pPointer;
  if (this_00 == nullptr) {
    bVar1 = false;
  }
  else if (bReset) {
    bVar1 = this_00->IsValid();
    if (bVar1) {
      bVar1 = true;
    }
    else {
      if (this->m_durationFrom < _7CLookAt_s_fZero) {
        return false;
      }
      bVar1 = true;
    }
  }
  else {
    bVar1 = this_00->IsValid();
  }
  return bVar1;
}

