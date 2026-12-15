// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Sfx/sfx3dDebris.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfx3dDebris.cpp
#include "dpl.h"
#include "ps2_libc.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <cstring>

// PS2 scratchpad RAM (0x70000000) used by CSfx3dDebris::Draw as work memory.
struct DebrisScratchpad {
	SStripVertexPNTC vertices[300];   // 0x0000
	int i;                            // 0x3840
	float colour[4];                  // 0x3844
	float matrix[4][4];               // 0x3860
	float transformed[4][4];          // 0x38a0
	SUpdateModel update;              // 0x38e0
	SRunTimeModelInstance instance;   // 0x38f0
};
static DebrisScratchpad g_debrisScratchpad;

// cvt.w.s: truncate toward zero, saturating on overflow
static inline int ps2CvtWS(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}

// 0x2062f8 CSfx3dDebris::CSfx3dDebris
CSfx3dDebris::CSfx3dDebris() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SRTModel sRuntimeModelContainerData;
	// unsigned int i;
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm (0x2062f8)
	this->m_fGameTime = 0.0f;
	SRTModel sRuntimeModelContainerData;
	sRuntimeModelContainerData.nModelContainerID = 0x431;
	sRuntimeModelContainerData.nNumRTModels = 1;
	sRuntimeModelContainerData.nNumVerticesPerRTModel = 300;
	sRuntimeModelContainerData.hMaterial.handle_m = 0;
	sRuntimeModelContainerData.eType = ST_TRIANGLE_LIST;
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	this->m_pModelContainer = renderer->CreateModelContainer(MC_RUNTIMEGEOM, &sRuntimeModelContainerData);
	this->SetSpinMatrix(&this->m_SpinMatrixTable[0], -5.0f, 7.7f, 2.3f);
	this->SetSpinMatrix(&this->m_SpinMatrixTable[1], 1.1f, -4.3f, 7.0f);
	this->SetSpinMatrix(&this->m_SpinMatrixTable[2], 4.4f, 8.4f, -2.3f);
	this->SetSpinMatrix(&this->m_SpinMatrixTable[3], -7.3f, 4.5f, 3.8f);
	this->SetSpinMatrix(&this->m_SpinMatrixTable[4], 6.4f, 4.0f, -4.3f);
	this->SetSpinMatrix(&this->m_SpinMatrixTable[5], 5.3f, -5.5f, -6.8f);
	this->m_iSpinMatrixTableIndex = 0;
	for (unsigned int i = 0; i < 50; i++) {
		tCSfx3dDebrisInstance &inst = this->m_DebrisInstances[i];
		AP_SET4(inst.mMatrix.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		AP_SET4(inst.mMatrix.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(inst.mMatrix.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(inst.mMatrix.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(inst.vVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		inst.iLife = 0;
		inst.iSpinIndex = 0;
		inst.sColorR = 0;
		inst.sColorG = 0;
		inst.sColorB = 0;
		inst.sState = 0;
	}
	this->m_iDebrisInstancesIndex = 0;
	this->m_iDebrisNumber = 0;
	for (unsigned int i = 0; i < 50; i++) {
		float *v0 = AP_F4(this->m_vDebrisVertices[i * 4].m_Vector);
		float *v1 = AP_F4(this->m_vDebrisVertices[i * 4 + 1].m_Vector);
		float *v2 = AP_F4(this->m_vDebrisVertices[i * 4 + 2].m_Vector);
		float *v3 = AP_F4(this->m_vDebrisVertices[i * 4 + 3].m_Vector);
		v0[0] = -0.05f; v0[1] = -0.2f; v0[2] = 0.0f; v0[3] = 1.0f;
		v1[0] = -0.05f; v1[1] = 0.2f; v1[2] = 0.0f; v1[3] = 1.0f;
		v2[0] = 0.05f; v2[1] = 0.2f; v2[2] = 0.0f; v2[3] = 1.0f;
		v3[0] = 0.05f; v3[1] = -0.2f; v3[2] = 0.0f; v3[3] = 1.0f;
		float scale;
		switch (i % 5) {
		case 1: scale = 0.15f; break;
		case 2: scale = 0.2f; break;
		case 3: scale = 0.25f; break;
		default: scale = 0.3f; break;
		}
		v0[0] = v0[0] * scale; v1[0] = v1[0] * scale; v2[0] = v2[0] * scale; v3[0] = v3[0] * scale;
		v0[1] = v0[1] * scale; v1[1] = v1[1] * scale; v2[1] = v2[1] * scale; v3[1] = v3[1] * scale;
	}
	this->m_fColorR = 0.0f;
	this->m_fColorG = 0.0f;
	this->m_fColorB = 0.0f;
}

// 0x2067b8 CSfx3dDebris::~CSfx3dDebris
CSfx3dDebris::~CSfx3dDebris() {
	// Hand-written from the asm (0x2067b8)
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	this->m_pModelContainer.m_pPointer->UnRegisterData();
	while (!this->m_pModelContainer.m_pPointer->AreYouDoneYet()) {
		renderer->DrawIfReady();
	}
	renderer->DeleteModelContainer(this->m_pModelContainer);
	this->m_pModelContainer.m_pPointer = nullptr;
}

// 0x206880 CSfx3dDebris::Step
void CSfx3dDebris::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
	// struct MAv4 vNewPosition;
	// float fHeightOfGround;
	// Hand-written from the asm (0x206880)
	this->m_fGameTime = this->m_fGameTime + 0.5f;
	while (1.0f <= this->m_fGameTime) {
		if (this->m_iDebrisNumber > 0) {
			this->m_iDebrisNumber = 0;
			for (unsigned int i = 0; i < 50; i++) {
				tCSfx3dDebrisInstance &inst = this->m_DebrisInstances[i];
				if (inst.iLife == 0) continue;
				this->m_iDebrisNumber = this->m_iDebrisNumber + 1;
				if (inst.sState == 1) {
					MAv4 vNewPosition;
					float *np = AP_F4(vNewPosition.m_Vector);
					const float *c3 = AP_F4(inst.mMatrix.m_Matrix.col[3]);
					float *vel = AP_F4(inst.vVelocity.m_Vector);
					for (int l = 0; l < 4; l++) np[l] = c3[l] + vel[l];
					float ground = ((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainHeight(vNewPosition) + 0.04f;
					if (np[1] <= ground) {
						if (-0.0175f < vel[1]) {
							inst.sState = 0;
							inst.iLife = inst.iLife - 1;
							continue;
						}
						AP_F4(inst.mMatrix.m_Matrix.col[3])[1] = ground;   // overwritten below (as on the PS2)
						vel[1] = vel[1] * -0.55f;
					} else {
						vel[1] = vel[1] + -0.003f;
					}
					inst.mMatrix.m_Matrix.col[3] = vNewPosition.m_Vector;
					inst.mMatrix *= this->m_SpinMatrixTable[inst.iSpinIndex];
				}
				inst.iLife = inst.iLife - 1;
			}
		}
		this->m_fGameTime = this->m_fGameTime - 1.0f;
	}
}

// 0x206a78 CSfx3dDebris::Draw
void CSfx3dDebris::Draw(struct CAutoPtr_IViewport_int_ pViewport, float fDrawTimeFraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct tCSfx3dDebrisDraw *pLocals;
	// MAreal dummy;
	// struct MAv4 &v0;
	// Hand-written from the asm (0x206a78): work memory is the PS2 scratchpad
	if (this->m_iDebrisNumber <= 0) return;
	DebrisScratchpad &spr = g_debrisScratchpad;
	memset(spr.vertices, 0, sizeof(spr.vertices));
	for (spr.i = 0; (unsigned int)spr.i < 50; spr.i++) {
		tCSfx3dDebrisInstance &inst = this->m_DebrisInstances[spr.i];
		if (inst.iLife <= 0) continue;
		spr.colour[0] = (float)inst.sColorR * 1.5258789e-05f;
		spr.colour[1] = (float)inst.sColorG * 1.5258789e-05f;
		spr.colour[3] = 1.0f;
		spr.colour[2] = (float)inst.sColorB * 1.5258789e-05f;
		if (inst.iLife < 100) spr.colour[3] = (float)inst.iLife * 0.01f;
		for (int c = 0; c < 4; c++)
			for (int l = 0; l < 4; l++) spr.matrix[c][l] = AP_F4(inst.mMatrix.m_Matrix.col[c])[l];
		if (inst.sState == 1) {
			float t = this->m_fGameTime + fDrawTimeFraction * 0.5f;
			const float *vel = AP_F4(inst.vVelocity.m_Vector);
			for (int l = 0; l < 4; l++) spr.matrix[3][l] = spr.matrix[3][l] + vel[l] * t;
		}
		for (int v = 0; v < 4; v++) {
			const float *src = AP_F4(this->m_vDebrisVertices[spr.i * 4 + v].m_Vector);
			for (int l = 0; l < 4; l++)
				spr.transformed[v][l] = ((spr.matrix[0][l] * src[0] + spr.matrix[1][l] * src[1]) + spr.matrix[2][l] * src[2]) + spr.matrix[3][l] * src[3];
		}
		static const int corner[6] = { 0, 1, 2, 3, 0, 2 };
		for (int k = 0; k < 6; k++) {
			SStripVertexPNTC &vert = spr.vertices[spr.i * 6 + k];
			vert.normal[1] = 1.0f;
			for (int l = 0; l < 4; l++) vert.colour[l] = spr.colour[l];
			vert.pos[0] = spr.transformed[corner[k]][0];
			vert.pos[1] = spr.transformed[corner[k]][1];
			vert.pos[2] = spr.transformed[corner[k]][2];
		}
	}
	spr.update.hModel.handle_m = 0x4310000;
	spr.update.nNumVertices = 300;
	spr.update.pVertices = spr.vertices;
	this->m_pModelContainer.m_pPointer->UpdateModel(&spr.update);
	AP_SET4(spr.instance.mtxWorldTransform.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(spr.instance.mtxWorldTransform.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(spr.instance.mtxWorldTransform.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	spr.instance.hModel.handle_m = 0x4310000;
	spr.instance.nNumVerticesUsed = 300;
	AP_SET4(spr.instance.mtxWorldTransform.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	((CPS2Viewport *)(pViewport.m_pPointer))->AddRunTimeModelInstance(&spr.instance);
}

// 0x207260 CSfx3dDebris::SetSpinMatrix
void CSfx3dDebris::SetSpinMatrix(struct MAm4 *pMatrix, float fX, float fY, float fZ) {
	// locals in the PS2 build (incl. inlined callees):
	// float fRadX;
	// float fRadY;
	// float fRadZ;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// struct MAm4 result;
	// uint128_t t2;
	// uint128_t t1;
	// Hand-written from the asm (0x207260)
	const float degToRad = BITCAST(float, 0x3c8efa36u);   // PS2 bits (0.017453292f rounds to 0x3c8efa35)
	float ax = fX * degToRad, az = fZ * degToRad, ay = fY * degToRad;
	float sx = vu0_sin(ax), cx = vu0_cos(ax);
	float sy = vu0_sin(ay), cy = vu0_cos(ay);
	float sz = vu0_sin(az), cz = vu0_cos(az);
	float sxsy = sx * sy, cxsy = cx * sy;
	float m10 = sxsy * cz - cx * sz;
	float m11 = sxsy * sz + cx * cz;
	float m20 = cxsy * cz + sx * sz;
	float m21 = cxsy * sz - sx * cz;
	AP_SET4(pMatrix->m_Matrix.col[1], m10, m11, sx * cy, 0.0f);
	AP_SET4(pMatrix->m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(pMatrix->m_Matrix.col[2], m20, m21, cx * cy, 0.0f);
	AP_SET4(pMatrix->m_Matrix.col[0], cy * cz, cy * sz, -sy, 0.0f);
}

// 0x2073e0 CSfx3dDebris::SpawnDebris
int CSfx3dDebris::SpawnDebris(float fPosX, float fPosY, float fPosZ, float fDirX, float fDirY, float fDirZ, float fThrowScale, int iNbFlecks, bool bRandomSpray) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  uint uVar5;
  uint rand2;
  MAv4 *vVelocity2;
  unsigned __int128 auVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float vVelocity_w;
  
  if (0 < iNbFlecks) {
    fVar1 = 0.00041514044f;
    fVar2 = 0.00021978022f;
    fVar3 = 65536.0f;
    do {
      iVar4 = this->m_iDebrisInstancesIndex + 1;
      this->m_iDebrisInstancesIndex = iVar4;
      if (0x31 < iVar4) {
        this->m_iDebrisInstancesIndex = 0;
      }
      iVar4 = this->m_iDebrisInstancesIndex;
      AP_SET4(this->m_DebrisInstances[iVar4].mMatrix.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
      AP_SET4(this->m_DebrisInstances[iVar4].mMatrix.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
      AP_SET4(this->m_DebrisInstances[iVar4].mMatrix.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
      AP_SET4(this->m_DebrisInstances[iVar4].mMatrix.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
      iVar4 = this->m_iDebrisInstancesIndex;
      uVar5 = ps2_rand();
      fVar9 = (float)(uVar5 & 0xfff) * 0.087887675f;
      uVar5 = ps2_rand();
      rand2 = ps2_rand();
      this->SetSpinMatrix(&this->m_DebrisInstances[iVar4].mMatrix, fVar9, (float)(uVar5 & 0xfff) * 0.087887675f, (float)(rand2 & 0xfff) * 0.087887675f);
      iVar4 = this->m_iDebrisInstancesIndex;
      auVar8 = ZEXT416((uint)(BITCAST(int,fPosY) >> 0x1f)) << 0x60 |
               ZEXT416((uint)(BITCAST(int,fPosX) >> 0x1f)) << 0x40 |
               ZEXT416(BITCAST(uint,fPosY)) << 0x20 | ZEXT416(BITCAST(uint,fPosX));
      AP_F4(this->m_DebrisInstances[iVar4].mMatrix.m_Matrix.col[3])[0] = AP_LN<0,4>(auVar8);
      AP_F4(this->m_DebrisInstances[iVar4].mMatrix.m_Matrix.col[3])[1] = AP_LN<4,4>(auVar8);
      AP_F4(this->m_DebrisInstances[iVar4].mMatrix.m_Matrix.col[3])[2] = fPosZ;
      AP_F4(this->m_DebrisInstances[iVar4].mMatrix.m_Matrix.col[3])[3] = 1.0f;
      if (bRandomSpray) {
        iVar4 = this->m_iDebrisInstancesIndex;
        uVar5 = ps2_rand();
        fVar10 = (fDirX - 0.85f) + (float)(uVar5 & 0xfff) * fVar1;
        uVar5 = ps2_rand();
        fVar11 = fDirY + 0.7f;
        fVar9 = (float)(uVar5 & 0xfff) * fVar2;
        uVar5 = ps2_rand();
        AP_F4(this->m_DebrisInstances[iVar4].vVelocity.m_Vector)[0] = fVar10;
        AP_F4(this->m_DebrisInstances[iVar4].vVelocity.m_Vector)[1] = fVar11 + fVar9;
        AP_F4(this->m_DebrisInstances[iVar4].vVelocity.m_Vector)[2] =
             (fDirZ - 0.85f) + (float)(uVar5 & 0xfff) * fVar1;
        AP_F4(this->m_DebrisInstances[iVar4].vVelocity.m_Vector)[3] = 1.0f;
      }
      else {
        iVar4 = this->m_iDebrisInstancesIndex;
        AP_SET4(this->m_DebrisInstances[iVar4].vVelocity.m_Vector, fDirX, fDirY, fDirZ, 1.0f);
      }
      iVar4 = this->m_iDebrisInstancesIndex;
      fVar9 = fThrowScale * 5.0f;
      vVelocity2 = &this->m_DebrisInstances[iVar4].vVelocity;
      fVar10 = AP_F4(this->m_DebrisInstances[iVar4].vVelocity.m_Vector)[1];
      fVar11 = AP_F4(this->m_DebrisInstances[iVar4].vVelocity.m_Vector)[2];
      vVelocity_w = AP_F4(this->m_DebrisInstances[iVar4].vVelocity.m_Vector)[3];
      AP_F4(vVelocity2->m_Vector)[0] = AP_F4(vVelocity2->m_Vector)[0] * fVar9;
      AP_F4(this->m_DebrisInstances[iVar4].vVelocity.m_Vector)[1] = fVar10 * fVar9;
      AP_F4(this->m_DebrisInstances[iVar4].vVelocity.m_Vector)[2] = fVar11 * fVar9;
      AP_F4(this->m_DebrisInstances[iVar4].vVelocity.m_Vector)[3] = vVelocity_w * fVar9;
      this->m_DebrisInstances[this->m_iDebrisInstancesIndex].iLife = 500;
      iVar4 = this->m_iSpinMatrixTableIndex;
      this->m_DebrisInstances[this->m_iDebrisInstancesIndex].iSpinIndex = iVar4;
      iVar4 = iVar4 + 1;
      this->m_iSpinMatrixTableIndex = iVar4;
      if (5 < iVar4) {
        this->m_iSpinMatrixTableIndex = 0;
      }
      iNbFlecks = iNbFlecks + -1;
      this->m_DebrisInstances[this->m_iDebrisInstancesIndex].sColorR =
           (unsigned short)ps2CvtWS(this->m_fColorR * fVar3);
      this->m_DebrisInstances[this->m_iDebrisInstancesIndex].sColorG =
           (unsigned short)ps2CvtWS(this->m_fColorG * fVar3);
      this->m_DebrisInstances[this->m_iDebrisInstancesIndex].sColorB =
           (unsigned short)ps2CvtWS(this->m_fColorB * fVar3);
      this->m_DebrisInstances[this->m_iDebrisInstancesIndex].sState = 1;
      this->m_iDebrisNumber = this->m_iDebrisNumber + 1;
    } while (iNbFlecks != 0);
  }
  return 0;
}

