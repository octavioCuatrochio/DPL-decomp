// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxTracer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxTracer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <math.h>
#include <string.h>

// 0x212d10 CSfxTracer::Initialise
void CSfxTracer::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	PI_MATERIAL_HANDLE hMaterial;
	hMaterial.handle_m = 0x3b0017;
	IRuntimeModelManager *manager = (IRuntimeModelManager *)_7hamster_g_aSingletons[ESingletonType_RuntimeModelManager];
	this->m_RuntimeQuads = manager->CreateRuntimeModelModule((EStripType)4, 1, 0x100, hMaterial);
	for (int i = 0; i < 32; i++) {
		sTracer &tracer = this->m_a_Tracers[i];
		memset((void *)&tracer.vecStart, 0, sizeof(tracer.vecStart));   // vsub vf0 - vf0
		memset((void *)&tracer.vecEnd, 0, sizeof(tracer.vecEnd));
		tracer.fLifeRemaining = 0.0f;
		tracer.fDisplacement = 0.0f;
		tracer.bActive = false;
	}
}

// 0x212da0 CSfxTracer::Draw
void CSfxTracer::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiNumVertsSet;
	// int i;
	// struct MAv4 vecUp;
	// struct MAv4 vecRight;
	// struct MAv4 vecStart;
	// struct MAv4 vecEnd;
	// float fSize;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// MAreal dummy;
	// struct MAm4 matIdent;
	// Hand-written from the asm (0x212da0).
	SStripVertexPNTC *vert = this->m_RuntimeQuads.m_pPointer->GetVertexPointer();
	float fLength = g_fTracerLength;
	float fSizeThin = g_fTracerSize;
	float fSizeFat = g_fTracerSizeFat;
	uint32 uiNumVertsSet = 0;
	for (int i = 0; i < 32; i++) {
		sTracer &tracer = this->m_a_Tracers[i];
		if (!tracer.bActive) continue;
		float start[4], end[4], delta[4], dir[4];
		memcpy(start, &tracer.vecStart, 16);
		memcpy(end, &tracer.vecEnd, 16);
		for (int k = 0; k < 4; k++) delta[k] = end[k] - start[k];
		float displacement = tracer.fDisplacement;
		float len = sqrtf(((delta[0] * delta[0] + delta[1] * delta[1]) + delta[2] * delta[2]) + delta[3] * delta[3]);
		float inv = 1.0f / len;
		for (int k = 0; k < 4; k++) dir[k] = delta[k] * inv;
		// vecRight = dir x (0,1,0) (vopmula/vopmsub), w = 0
		const float upAxis[3] = {0.0f, 1.0f, 0.0f};
		float vecRight[3];
		vecRight[0] = dir[1] * upAxis[2] - upAxis[1] * dir[2];
		vecRight[1] = dir[2] * upAxis[0] - upAxis[2] * dir[0];
		vecRight[2] = dir[0] * upAxis[1] - upAxis[0] * dir[1];
		// vecUp = vecRight x dir, w = 0
		float vecUp[3];
		vecUp[0] = vecRight[1] * dir[2] - dir[1] * vecRight[2];
		vecUp[1] = vecRight[2] * dir[0] - dir[2] * vecRight[0];
		vecUp[2] = vecRight[0] * dir[1] - dir[0] * vecRight[1];
		if (len < displacement) break;
		float vecStart[3], vecEnd[3];
		for (int k = 0; k < 3; k++) vecStart[k] = start[k] + dir[k] * displacement;
		for (int k = 0; k < 3; k++) vecEnd[k] = end[k];
		if (displacement + fLength < len) {
			for (int k = 0; k < 3; k++) vecEnd[k] = vecStart[k] + dir[k] * fLength;
		}
		float fSize = tracer.bFat ? fSizeFat : fSizeThin;
		for (int quad = 0; quad < 2; quad++) {
			const float *side = quad == 0 ? vecRight : vecUp;      // offset direction
			const float *normal = quad == 0 ? vecUp : vecRight;
			SStripVertexPNTC *v = vert + quad * 4;
			for (int k = 0; k < 3; k++) v[0].pos[k] = vecStart[k] - side[k] * fSize;
			for (int k = 0; k < 3; k++) v[1].pos[k] = vecEnd[k] - side[k] * fSize;
			for (int k = 0; k < 3; k++) v[2].pos[k] = vecStart[k] + side[k] * fSize;
			for (int k = 0; k < 3; k++) v[3].pos[k] = vecEnd[k] + side[k] * fSize;
			for (int n = 0; n < 4; n++)
				for (int k = 0; k < 3; k++) v[n].normal[k] = normal[k];
			if (tracer.bFat) {
				v[3].uv[1] = 1.0f;
				v[0].uv[0] = 0.0f; v[0].uv[1] = 0.0f;
				v[1].uv[0] = 1.0f; v[1].uv[1] = 0.0f;
				v[2].uv[0] = 0.0f; v[2].uv[1] = 1.0f;
				v[3].uv[0] = 1.0f;
			} else {
				v[3].uv[0] = 1.0f;
				v[0].uv[0] = 0.33f; v[0].uv[1] = 0.0f;   // 0x3ea8f5c3
				v[1].uv[0] = 1.0f; v[1].uv[1] = 0.0f;
				v[2].uv[0] = 0.33f; v[2].uv[1] = 0.1f;   // 0x3dcccccd
				v[3].uv[1] = 0.1f;
			}
			for (int n = 0; n < 4; n++)
				for (int k = 0; k < 4; k++) v[n].colour[k] = 1.0f;
			if (tracer.bFat) {
				v[3].colour[3] = 0.66f;                  // 0x3f28f5c3
				v[2].colour[3] = 0.66f;
				v[1].colour[3] = 0.66f;
				v[0].colour[3] = 0.66f;
			}
		}
		vert += 8;
		uiNumVertsSet += 8;
	}
	if (uiNumVertsSet != 0) {
		this->m_RuntimeQuads.m_pPointer->UpdateModel(0, uiNumVertsSet);
		MAm4 matIdent;
		float ident[16] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
		memcpy((void *)&matIdent, ident, 64);
		this->m_RuntimeQuads.m_pPointer->DrawModel(0, &matIdent, piViewport, 0);
	}
}

// 0x2133e0 CSfxTracer::CSfxTracer
CSfxTracer::CSfxTracer() {
  bool bVar1;
  int iVar2;
  
  iVar2 = 0x1e;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
}

// 0x213410 CSfxTracer::~CSfxTracer
CSfxTracer::~CSfxTracer() {
  this->Shutdown();
  return;
}

// 0x213458 CSfxTracer::Shutdown
void CSfxTracer::Shutdown() {
	IRuntimeModelManager *manager = (IRuntimeModelManager *)_7hamster_g_aSingletons[ESingletonType_RuntimeModelManager];
	manager->DeleteRuntimeModelModule(this->m_RuntimeQuads);
}

// 0x213490 CSfxTracer::AddTracer
void CSfxTracer::AddTracer(struct MAv4 vecStart, struct MAv4 vecEnd, bool bFatTracer) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// MAreal result;
  float vecStart_x;
  float vecStart_y;
  float vecStart_z;
  float vecStart_w;
  float fVar5;
  bool *pbVar6;
  int iVar7;
  int iVar8;
  
  fVar5 = g_fTracerVelocity;
  iVar7 = 0;
  iVar8 = 0;
  if (this->m_a_Tracers[0].bActive != false) {
    pbVar6 = &this->m_a_Tracers[0].bActive;
    iVar7 = 1;
    iVar8 = 0;
    while ((pbVar6 = pbVar6 + 0x30, CONCAT44(iVar8,iVar7) < 0x20 && (*pbVar6 != false))) {
      iVar7 = iVar7 + 1;
      iVar8 = iVar7 >> 0x1f;
    }
  }
  if (CONCAT44(iVar8,iVar7) != 0x20) {
    vecStart_x = AP_F4(vecEnd.m_Vector)[0] - AP_F4(vecStart.m_Vector)[0];
    vecStart_y = AP_F4(vecEnd.m_Vector)[1] - AP_F4(vecStart.m_Vector)[1];
    vecStart_z = AP_F4(vecEnd.m_Vector)[2] - AP_F4(vecStart.m_Vector)[2];
    vecStart_w = AP_F4(vecEnd.m_Vector)[3] - AP_F4(vecStart.m_Vector)[3];
    *&this->m_a_Tracers[iVar7].vecStart.m_Vector = vecStart.m_Vector;
    *&this->m_a_Tracers[iVar7].vecEnd.m_Vector = vecEnd.m_Vector;
    this->m_a_Tracers[iVar7].bFat = bFatTracer;
    this->m_a_Tracers[iVar7].bActive = true;
    this->m_a_Tracers[iVar7].fDisplacement = 0.0f;
    this->m_a_Tracers[iVar7].fLifeRemaining =
         SQRT(vecStart_x * vecStart_x + vecStart_y * vecStart_y + vecStart_z * vecStart_z + vecStart_w * vecStart_w) / fVar5;
  }
  return;
}

// 0x213538 CSfxTracer::Step
void CSfxTracer::Step() {
	const float dt = 0.008333334f;   // 0x3c088889
	for (int i = 0; i < 32; i++) {
		sTracer &tracer = this->m_a_Tracers[i];
		if (!tracer.bActive) continue;
		float life = tracer.fLifeRemaining - dt;
		float displacement = tracer.fDisplacement + g_fTracerVelocity * dt;
		tracer.fLifeRemaining = life;
		tracer.fDisplacement = displacement;
		if (life <= 0.0f) tracer.bActive = false;
	}
}

