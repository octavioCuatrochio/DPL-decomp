// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Vehicles/Dev/Vehicles/fx/cCameraSpaceInstanceTrail.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/fx/cCameraSpaceInstanceTrail.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x2cca48 cCameraSpaceInstanceTrail::Push
void cCameraSpaceInstanceTrail::Push(struct MAm4 &mtxworld, struct MAm4 &mtxIcam, float unused2) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sCameraSpaceInstanceState &_Val;
	// int index;
	// struct MAm4 &mtxworld;
	// struct MAm4 &mtxicam;
	// uint dtrail;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	if (!(this->m_trail.m_size < 8)) {
		this->m_trail.m_size = this->m_trail.m_size - 1;
		this->m_dtrail.m_size = this->m_dtrail.m_size - 1;
	}
	// push_front on the trail queue (the new entry is filled with the product below; the PS2 first copies an
	// uninitialised stack matrix into it)
	int newFirst = (this->m_trail.m_first - 1) & 7;
	this->m_trail.m_size = this->m_trail.m_size + 1;
	this->m_trail.m_first = newFirst;
	// push_front on the distance queue
	int newDFirst = (this->m_dtrail.m_first - 1) & 7;
	this->m_dtrail.m_first = newDFirst;
	this->m_dtrail.m_size = this->m_dtrail.m_size + 1;
	this->m_dtrail.m_Queue[newDFirst] = 0;
	int front = this->m_trail.m_first & 7;
	this->m_trail.m_Queue[front].mtx = mtxIcam * mtxworld;
	if (this->m_trail.m_size >= 2) {
		float radius = this->m_Radius;
		float length = this->m_Length;
		int first = this->m_trail.m_first;
		const struct MAm4 &newest = this->m_trail.m_Queue[first & 7].mtx;
		const struct MAm4 &older = this->m_trail.m_Queue[(first + 1) & 7].mtx;
		// transform (radius, 0, 0, 1) by each matrix (VU0: ACC = col0*x; += col1*y; += col2*z; col3*w)
		float vx[4] = { radius, 0.0f, 0.0f, 1.0f };
		float res[2][4];
		const struct MAm4 *mats[2] = { &older, &newest };
		for (int m = 0; m < 2; m++) {
			const float *c0 = AP_F4(mats[m]->m_Matrix.col[0]);
			const float *c1 = AP_F4(mats[m]->m_Matrix.col[1]);
			const float *c2 = AP_F4(mats[m]->m_Matrix.col[2]);
			const float *c3 = AP_F4(mats[m]->m_Matrix.col[3]);
			for (int l = 0; l < 4; l++) {
				float acc = vu0_mul(c0[l], vx[0]);
				acc = vu0_add(acc, vu0_mul(c1[l], vx[1]));
				acc = vu0_add(acc, vu0_mul(c2[l], vx[2]));
				res[m][l] = vu0_add(acc, vu0_mul(c3[l], vx[3]));
			}
		}
		float d[4];
		for (int l = 0; l < 3; l++) d[l] = vu0_sub(res[0][l], res[1][l]);
		d[3] = 0.0f;
		float sq[4];
		for (int l = 0; l < 4; l++) sq[l] = vu0_mul(d[l], d[l]);
		float sum = vu0_add(sq[0], sq[1]);
		sum = vu0_add(sum, sq[2]);
		sum = vu0_add(sum, sq[3]);
		float step = length * vu0_from_bits(0x3c800000u);
		float q = __builtin_sqrtf(sum) / step;
		// cvt.w.s: truncate toward zero, saturating
		int32_t iv;
		if (q >= 2147483648.0f) iv = 0x7fffffff;
		else if (q <= -2147483648.0f) iv = (int32_t)0x80000000;
		else iv = (int32_t)q;
		uint32 v = (uint32)iv;
		if (v != 0) v = v - 1;
		this->m_dtrail.m_Queue[this->m_dtrail.m_first & 7] = v;
	}
}

// 0x2ccd40 cCameraSpaceInstanceTrail::Draw
uint cCameraSpaceInstanceTrail::Draw(struct sGhostInstance *insts, uint skip) {
	// locals in the PS2 build (incl. inlined callees):
	// uint numdrawn;
	// uint sskip;
	// uint ntrail;
	// uint itrail;
	// float dfitrail;
	// float fitrail;
	// int index;
  uint uVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  uint uVar6;
  float fVar7;
  sCameraSpaceInstanceState *psVar8;
  uint uVar9;
  uint *puVar10;
  uint *puVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  float fVar15;
  float ratio;
  MAm4 MStack_c0;
  uint uStack_80;
  
  uVar14 = 0;
  if ((this->m_trail).m_size < 2) {
    uVar14 = 0;
  }
  else {
    iVar13 = 0;
    for (uVar1 = (this->m_dtrail).m_first; (int)uVar1 < 0; uVar1 = uVar1 + 8) {
    }
    uVar1 = (this->m_dtrail).m_Queue[uVar1 & 7] + 1;
    fVar15 = 1.0f / (float)uVar1;
                    /* inlined from z:/Projects/Vehicles/Dev/Vehicles/cFixedQueue.h */
                    /* end of inlined section */
    if (1 < (this->m_trail).m_size) {
      ratio = fVar15;
      puVar10 = &insts[-1].key;
      uStack_80 = skip;
      do {
        puVar11 = puVar10 + 0x14;
        uVar14 = uVar14 + 1;
        iVar12 = uStack_80 + 1;
        *puVar11 = 0;
        if (ratio < 1.0f) {
          iVar2 = (this->m_trail).m_first;
          for (uVar6 = iVar2 + iVar13; (int)uVar6 < 0; uVar6 = uVar6 + 8) {
          }
          for (uVar9 = iVar2 + iVar13 + 1; (int)uVar9 < 0; uVar9 = uVar9 + 8) {
          }
          MStack_c0 = LinearInterpolate((this->m_trail).m_Queue[uVar6 & 7].mtx, (this->m_trail).m_Queue[uVar9 & 7].mtx, ratio, 1, 2);
          puVar10[4] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[0])[0]);
          puVar10[5] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[0])[1]);
          puVar10[6] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[0])[2]);
          puVar10[7] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[0])[3]);
          puVar10[8] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[1])[0]);
          puVar10[9] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[1])[1]);
          puVar10[10] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[1])[2]);
          puVar10[0xb] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[1])[3]);
          puVar10[0xc] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[2])[0]);
          puVar10[0xd] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[2])[1]);
          puVar10[0xe] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[2])[2]);
          puVar10[0xf] = BITCAST(uint,AP_F4(MStack_c0.m_Matrix.col[2])[3]);
          fVar3 = AP_F4(MStack_c0.m_Matrix.col[3])[2];
          fVar4 = AP_F4(MStack_c0.m_Matrix.col[3])[3];
          fVar5 = AP_F4(MStack_c0.m_Matrix.col[3])[0];
          fVar7 = AP_F4(MStack_c0.m_Matrix.col[3])[1];
        }
        else {
          for (uVar6 = (this->m_trail).m_first + iVar13 + 1; (int)uVar6 < 0; uVar6 = uVar6 + 8) {
          }
          psVar8 = (this->m_trail).m_Queue + (uVar6 & 7);
          fVar3 = AP_F4((psVar8->mtx).m_Matrix.col[0])[1];
          fVar4 = AP_F4((psVar8->mtx).m_Matrix.col[0])[2];
          fVar5 = AP_F4((psVar8->mtx).m_Matrix.col[0])[3];
          puVar10[4] = BITCAST(uint,AP_F4((psVar8->mtx).m_Matrix.col[0])[0]);
          puVar10[5] = BITCAST(uint,fVar3);
          puVar10[6] = BITCAST(uint,fVar4);
          puVar10[7] = BITCAST(uint,fVar5);
          fVar3 = AP_F4((psVar8->mtx).m_Matrix.col[1])[1];
          fVar4 = AP_F4((psVar8->mtx).m_Matrix.col[1])[2];
          fVar5 = AP_F4((psVar8->mtx).m_Matrix.col[1])[3];
          puVar10[8] = BITCAST(uint,AP_F4((psVar8->mtx).m_Matrix.col[1])[0]);
          puVar10[9] = BITCAST(uint,fVar3);
          puVar10[10] = BITCAST(uint,fVar4);
          puVar10[0xb] = BITCAST(uint,fVar5);
          fVar3 = AP_F4((psVar8->mtx).m_Matrix.col[2])[1];
          fVar4 = AP_F4((psVar8->mtx).m_Matrix.col[2])[2];
          fVar5 = AP_F4((psVar8->mtx).m_Matrix.col[2])[3];
          puVar10[0xc] = BITCAST(uint,AP_F4((psVar8->mtx).m_Matrix.col[2])[0]);
          puVar10[0xd] = BITCAST(uint,fVar3);
          puVar10[0xe] = BITCAST(uint,fVar4);
          puVar10[0xf] = BITCAST(uint,fVar5);
          fVar3 = AP_F4((psVar8->mtx).m_Matrix.col[3])[2];
          fVar4 = AP_F4((psVar8->mtx).m_Matrix.col[3])[3];
          fVar5 = AP_F4((psVar8->mtx).m_Matrix.col[3])[0];
          fVar7 = AP_F4((psVar8->mtx).m_Matrix.col[3])[1];
        }
        iVar2 = iVar13 + 1;
        puVar10[0x10] = BITCAST(uint,fVar5);
        puVar10[0x11] = BITCAST(uint,fVar7);
        puVar10[0x12] = BITCAST(uint,fVar3);
        puVar10[0x13] = BITCAST(uint,fVar4);
        do {
          uVar1 = uVar1 - 1;
          if (uVar1 == 0) {
            *puVar11 = 1;
            for (uVar1 = (this->m_dtrail).m_first + iVar2; (int)uVar1 < 0; uVar1 = uVar1 + 8) {
            }
            uVar1 = (this->m_dtrail).m_Queue[uVar1 & 7] + 1;
            fVar15 = 1.0f / (float)uVar1;
            ratio = fVar15;
            iVar13 = iVar2;
          }
          else {
            ratio = ratio + fVar15;
          }
          iVar12 = iVar12 + -1;
          iVar2 = iVar13 + 1;
        } while ((iVar12 != 0) && (iVar2 < (this->m_trail).m_size));
      } while ((uVar14 < 8) && (puVar10 = puVar11, iVar13 + 1 < (this->m_trail).m_size));
    }
  }
  return uVar14;
}

