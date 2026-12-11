// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/DrawHelper.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/DrawHelper.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cmath>
#include <cstring>

// 0x21a4f8 SDrawHelper::SDrawHelper
SDrawHelper::SDrawHelper(MAm4ref camera_to_world, struct CAutoPtr_IViewport_int_ viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal tan_FOV_aspect_adj;
	// MAreal result;
	// MAreal dummy;
  CPS2Viewport *this_00;
  float fVar1;
  float fVar2;
  float fVar3;
  bool bVar4;
  MAv4 *pMVar5;
  float fVar6;
  float fVar7;
  MAreal MVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  MAreal MVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  
  fVar19 = 1.0f;
  fVar21 = 0.0f;
  fVar20 = 0.0f;
  fVar18 = 0.0f;
  fVar7 = AP_F4((camera_to_world.m_Matrix).col[0])[1];
  fVar14 = AP_F4((camera_to_world.m_Matrix).col[0])[2];
  fVar15 = AP_F4((camera_to_world.m_Matrix).col[0])[3];
  AP_F4((this->m_camera_to_world).m_Matrix.col[0])[0] = AP_F4((camera_to_world.m_Matrix).col[0])[0];
  AP_F4((this->m_camera_to_world).m_Matrix.col[0])[1] = fVar7;
  AP_F4((this->m_camera_to_world).m_Matrix.col[0])[2] = fVar14;
  AP_F4((this->m_camera_to_world).m_Matrix.col[0])[3] = fVar15;
  fVar7 = AP_F4((camera_to_world.m_Matrix).col[1])[1];
  fVar14 = AP_F4((camera_to_world.m_Matrix).col[1])[2];
  fVar15 = AP_F4((camera_to_world.m_Matrix).col[1])[3];
  AP_F4((this->m_camera_to_world).m_Matrix.col[1])[0] = AP_F4((camera_to_world.m_Matrix).col[1])[0];
  AP_F4((this->m_camera_to_world).m_Matrix.col[1])[1] = fVar7;
  AP_F4((this->m_camera_to_world).m_Matrix.col[1])[2] = fVar14;
  AP_F4((this->m_camera_to_world).m_Matrix.col[1])[3] = fVar15;
  fVar7 = AP_F4((camera_to_world.m_Matrix).col[2])[1];
  fVar14 = AP_F4((camera_to_world.m_Matrix).col[2])[2];
  fVar15 = AP_F4((camera_to_world.m_Matrix).col[2])[3];
  AP_F4((this->m_camera_to_world).m_Matrix.col[2])[0] = AP_F4((camera_to_world.m_Matrix).col[2])[0];
  AP_F4((this->m_camera_to_world).m_Matrix.col[2])[1] = fVar7;
  AP_F4((this->m_camera_to_world).m_Matrix.col[2])[2] = fVar14;
  AP_F4((this->m_camera_to_world).m_Matrix.col[2])[3] = fVar15;
  fVar7 = AP_F4((camera_to_world.m_Matrix).col[3])[1];
  fVar14 = AP_F4((camera_to_world.m_Matrix).col[3])[2];
  fVar15 = AP_F4((camera_to_world.m_Matrix).col[3])[3];
  AP_F4((this->m_camera_to_world).m_Matrix.col[3])[0] = AP_F4((camera_to_world.m_Matrix).col[3])[0];
  AP_F4((this->m_camera_to_world).m_Matrix.col[3])[1] = fVar7;
  AP_F4((this->m_camera_to_world).m_Matrix.col[3])[2] = fVar14;
  AP_F4((this->m_camera_to_world).m_Matrix.col[3])[3] = fVar15;
  fVar7 = AP_F4((camera_to_world.m_Matrix).col[2])[0];
  fVar14 = AP_F4((camera_to_world.m_Matrix).col[2])[2];
  (this->m_viewport).m_pPointer = viewport.m_pPointer;
  AP_F4((this->m_camera_forward).m_Vector)[0] = fVar7;
  AP_F4((this->m_camera_forward).m_Vector)[1] = 0.0f;
  AP_F4((this->m_camera_forward).m_Vector)[2] = fVar14;
  AP_F4((this->m_camera_forward).m_Vector)[3] = 0.0f;
  fVar7 = ((CPS2Viewport *)(viewport.m_pPointer))->CPS2Viewport::GetFOV();
  MVar13 = fVar7 * 0.5f;
  MVar8 = maSin(MVar13);
  MVar13 = maCos(MVar13);
  this_00 = (this->m_viewport).m_pPointer;
  this->m_tan_FOV = MVar8 / MVar13;
  fVar9 = ((CPS2Viewport *)(this_00))->CPS2Viewport::GetAspectRatio();
  fVar7 = AP_F4((this->m_camera_forward).m_Vector)[0];
  fVar14 = AP_F4((this->m_camera_forward).m_Vector)[1];
  fVar15 = AP_F4((this->m_camera_forward).m_Vector)[2];
  fVar11 = AP_F4((this->m_camera_forward).m_Vector)[3];
  this->m_aspect = fVar9;
  fVar12 = SQRT(fVar7 * fVar7 + fVar14 * fVar14 + fVar15 * fVar15 + (fVar19 - fVar19) * (fVar19 - fVar19));
  fVar9 = SQRT(1.0f / (fVar9 * fVar9) + 1.0f);
  if (0.05f < fVar12) {
    fVar10 = 1.0f / fVar12;
    fVar6 = this->m_tan_FOV;
    fVar7 = fVar7 * fVar10;
    fVar14 = fVar14 * fVar10;
    fVar15 = fVar15 * fVar10;
    fVar11 = fVar11 * fVar10;
    fVar10 = fVar14 * 0.0f - fVar15 * 1.0f;
    fVar16 = fVar15 * 0.0f - fVar7 * 0.0f;
    fVar17 = fVar7 * 1.0f - fVar14 * 0.0f;
    AP_F4((this->m_camera_forward).m_Vector)[0] = fVar7;
    AP_F4((this->m_camera_forward).m_Vector)[1] = fVar14;
    AP_F4((this->m_camera_forward).m_Vector)[2] = fVar15;
    AP_F4((this->m_camera_forward).m_Vector)[3] = fVar11;
    fVar12 = (fVar6 * fVar9) / fVar12;
    fVar11 = fVar11 * fVar12;
    fVar6 = fVar10 - fVar7 * fVar12;
    fVar1 = fVar16 - fVar14 * fVar12;
    fVar2 = fVar17 - fVar15 * fVar12;
    fVar3 = (fVar19 - fVar19) - fVar11;
    fVar7 = (fVar18 - fVar10) - fVar7 * fVar12;
    fVar14 = (fVar20 - fVar16) - fVar14 * fVar12;
    fVar15 = (fVar21 - fVar17) - fVar15 * fVar12;
    fVar11 = ((fVar19 - (fVar19 - fVar19)) - fVar19) - fVar11;
    AP_F4((this->m_frustum_left).m_Vector)[0] = fVar7;
    AP_F4((this->m_frustum_left).m_Vector)[1] = fVar14;
    AP_F4((this->m_frustum_left).m_Vector)[2] = fVar15;
    AP_F4((this->m_frustum_left).m_Vector)[3] = fVar11;
    AP_F4((this->m_frustum_right).m_Vector)[0] = fVar6;
    AP_F4((this->m_frustum_right).m_Vector)[1] = fVar1;
    AP_F4((this->m_frustum_right).m_Vector)[2] = fVar2;
    AP_F4((this->m_frustum_right).m_Vector)[3] = fVar3;
    fVar18 = fVar19 / SQRT(fVar7 * fVar7 + fVar14 * fVar14 + fVar15 * fVar15);
    fVar19 = fVar19 / SQRT(fVar6 * fVar6 + fVar1 * fVar1 + fVar2 * fVar2);
    AP_F4((this->m_frustum_left).m_Vector)[0] = fVar7 * fVar18;
    AP_F4((this->m_frustum_left).m_Vector)[1] = fVar14 * fVar18;
    AP_F4((this->m_frustum_left).m_Vector)[2] = fVar15 * fVar18;
    AP_F4((this->m_frustum_left).m_Vector)[3] = fVar11 * fVar18;
    AP_F4((this->m_frustum_right).m_Vector)[0] = fVar6 * fVar19;
    AP_F4((this->m_frustum_right).m_Vector)[1] = fVar1 * fVar19;
    AP_F4((this->m_frustum_right).m_Vector)[2] = fVar2 * fVar19;
    AP_F4((this->m_frustum_right).m_Vector)[3] = fVar3 * fVar19;
    this->m_tan_FOV = fVar12;
  }
  else {
    fVar10 = AP_F4((this->m_camera_to_world).m_Matrix.col[0])[0];
    fVar16 = AP_F4((this->m_camera_to_world).m_Matrix.col[0])[1];
    fVar17 = AP_F4((this->m_camera_to_world).m_Matrix.col[0])[2];
    fVar6 = AP_F4((this->m_camera_to_world).m_Matrix.col[0])[3];
    fVar11 = this->m_tan_FOV;
    fVar7 = AP_F4((this->m_camera_to_world).m_Matrix.col[1])[0] * fVar11;
    fVar14 = AP_F4((this->m_camera_to_world).m_Matrix.col[1])[1] * fVar11;
    fVar15 = AP_F4((this->m_camera_to_world).m_Matrix.col[1])[2] * fVar11;
    fVar11 = AP_F4((this->m_camera_to_world).m_Matrix.col[1])[3] * fVar11;
    fVar12 = (fVar18 - fVar10) - fVar7;
    fVar18 = (fVar20 - fVar16) - fVar14;
    fVar20 = (fVar21 - fVar17) - fVar15;
    fVar21 = ((fVar19 - fVar6) - fVar19) - fVar11;
    fVar10 = fVar10 - fVar7;
    fVar16 = fVar16 - fVar14;
    fVar17 = fVar17 - fVar15;
    fVar6 = fVar6 - fVar11;
    AP_F4((this->m_frustum_left).m_Vector)[0] = fVar12;
    AP_F4((this->m_frustum_left).m_Vector)[1] = fVar18;
    AP_F4((this->m_frustum_left).m_Vector)[2] = fVar20;
    AP_F4((this->m_frustum_left).m_Vector)[3] = fVar21;
    AP_F4((this->m_frustum_right).m_Vector)[0] = fVar10;
    AP_F4((this->m_frustum_right).m_Vector)[1] = fVar16;
    AP_F4((this->m_frustum_right).m_Vector)[2] = fVar17;
    AP_F4((this->m_frustum_right).m_Vector)[3] = fVar6;
    fVar7 = fVar19 / SQRT(fVar12 * fVar12 + fVar18 * fVar18 + fVar20 * fVar20);
    fVar19 = fVar19 / SQRT(fVar10 * fVar10 + fVar16 * fVar16 + fVar17 * fVar17);
    AP_F4((this->m_frustum_left).m_Vector)[0] = fVar12 * fVar7;
    AP_F4((this->m_frustum_left).m_Vector)[1] = fVar18 * fVar7;
    AP_F4((this->m_frustum_left).m_Vector)[2] = fVar20 * fVar7;
    AP_F4((this->m_frustum_left).m_Vector)[3] = fVar21 * fVar7;
    AP_F4((this->m_frustum_right).m_Vector)[0] = fVar10 * fVar19;
    AP_F4((this->m_frustum_right).m_Vector)[1] = fVar16 * fVar19;
    AP_F4((this->m_frustum_right).m_Vector)[2] = fVar17 * fVar19;
    AP_F4((this->m_frustum_right).m_Vector)[3] = fVar6 * fVar19;
  }
  fVar7 = this->m_tan_FOV / (fVar9 * 0.767327f);
  this->m_lod_multiplier =
       BITCAST(MAreal,(uint)(1.0f < fVar7) * 0x3f800000 | BITCAST(int,fVar7) * (uint)(1.0f >= fVar7));
  bVar4 = ((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->CLifeEnvironment::IsNightTime();
  MAv4 &__rv0bf43e = (((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->CLifeEnvironment::GetShadowDirection());
  pMVar5 = &__rv0bf43e;
  fVar7 = AP_F4(pMVar5->m_Vector)[1];
  fVar14 = AP_F4(pMVar5->m_Vector)[2];
  fVar15 = AP_F4(pMVar5->m_Vector)[3];
  AP_F4((this->m_shadow_direction).m_Vector)[0] = AP_F4(pMVar5->m_Vector)[0];
  AP_F4((this->m_shadow_direction).m_Vector)[1] = fVar7;
  AP_F4((this->m_shadow_direction).m_Vector)[2] = fVar14;
  AP_F4((this->m_shadow_direction).m_Vector)[3] = fVar15;
  fVar7 = AP_F4((this->m_shadow_direction).m_Vector)[1];
  this->m_night_time_lod = bVar4;
  fVar7 = ABS(fVar7);
  this->m_shadow_lod = !bVar4;
  this->m_include_shadows = !bVar4;
  this->m_shadow_ratio =
       2.0f / BITCAST(float,(uint)(fVar7 < 0.01f) * 0x3c23d70a | BITCAST(int,fVar7) * (uint)(fVar7 >= 0.01f));
}

// 0x21a7f0 SDrawHelper::IsInFrustumCamRel
bool SDrawHelper::IsInFrustumCamRel(struct MAv4 cr_position, MAreal bounding_radius, MAreal draw_distance, ELodType &lod, MAreal &nearest_distance) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dist_to_cameraSq;
	// MAreal dist_infront_cam;
	// MAreal distance_to_camera;
	// MAreal result;
	// ELodType &lhs;
	// MAreal x;
	auto *lod__p = &lod;
	auto *nearest_distance__p = &nearest_distance;
  ELodType EVar1;
  float fVar2;
  float fVar3;
  float fStack_40;
  float fStack_38;
  
  fStack_40 = AP_F4(cr_position.m_Vector)[0];
  fVar3 = AP_F4(cr_position.m_Vector)[1];
  fStack_38 = AP_F4(cr_position.m_Vector)[2];
  if (this->m_include_shadows != false) {
    fVar2 = bounding_radius * this->m_shadow_ratio;
    fVar2 = BITCAST(float,(uint)(30.0f < fVar2) * 0x41f00000 | BITCAST(int,fVar2) * (uint)(30.0f >= fVar2));
    bounding_radius = bounding_radius + fVar2;
    fStack_38 = fStack_38 + AP_F4((this->m_shadow_direction).m_Vector)[2] * fVar2 * 0.5f;
    fStack_40 = fStack_40 + AP_F4((this->m_shadow_direction).m_Vector)[0] * fVar2 * 0.5f;
  }
  fVar2 = fStack_40 * fStack_40 + fVar3 * fVar3 + fStack_38 * fStack_38;
  if (fVar2 < bounding_radius * bounding_radius) {
    *lod__p = LT_1;
    if (this->m_night_time_lod != false) {
      *lod__p = (ELodType)(LT_NIGHT|LT_1);
    }
    if (this->m_shadow_lod == false) {
      *nearest_distance__p = 0.0f;
    }
    else {
      *lod__p = (ELodType)(*lod__p | LT_SHADOW);
      *nearest_distance__p = 0.0f;
    }
  }
  else {
    if (-(fStack_40 * AP_F4((this->m_camera_forward).m_Vector)[0] + fVar3 * AP_F4((this->m_camera_forward).m_Vector)[1] + fStack_38 * AP_F4((this->m_camera_forward).m_Vector)[2]) < 0.0f) {
      return false;
    }
    if (AP_F4((this->m_frustum_left).m_Vector)[0] * fStack_40 + AP_F4((this->m_frustum_left).m_Vector)[1] * fVar3 + AP_F4((this->m_frustum_left).m_Vector)[2] * fStack_38 < -bounding_radius) {
      return false;
    }
    if (AP_F4((this->m_frustum_right).m_Vector)[0] * fStack_40 + AP_F4((this->m_frustum_right).m_Vector)[1] * fVar3 + AP_F4((this->m_frustum_right).m_Vector)[2] * fStack_38 < -bounding_radius) {
      return false;
    }
    fVar3 = draw_distance / this->m_lod_multiplier;
    fVar2 = SQRT(fVar2) - bounding_radius;
    if (fVar3 <= fVar2) {
      return false;
    }
    EVar1 = GetLod(fVar2,fVar3);
    *lod__p = EVar1;
    if (this->m_night_time_lod != false) {
      *lod__p = (ELodType)(EVar1 | LT_NIGHT);
    }
    if (this->m_shadow_lod == false) {
      *nearest_distance__p = fVar2;
    }
    else {
      *lod__p = (ELodType)(*lod__p | LT_SHADOW);
      *nearest_distance__p = fVar2;
    }
  }
  return true;
}

// 0x21aa10 SDrawHelper::GetBoundingRadius
MAreal SDrawHelper::GetBoundingRadius(PI_MODEL_HANDLE model_handle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 bounds[8];
	// float max_distSq;
	// int i;
	// MAreal result;
	// MAreal x;
	MAv4 bounds[8];
	memset(bounds, 0, sizeof(bounds)); // PS2 zero-fills the array first
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	renderer->GetBoundingBox(model_handle, bounds);
	float max_distSq = 0.0f;
	for (int i = 0; i < 8; i++) {
		const float *b = AP_F4(bounds[i].m_Vector);
		float distSq = (b[0] * b[0] + b[1] * b[1]) + b[2] * b[2];
		if (max_distSq < distSq) max_distSq = distSq;
	}
	return sqrtf(max_distSq);
}

// 0x21aac8 SDrawHelper::GetCutoffDistance
MAreal SDrawHelper::GetCutoffDistance(MAreal bounding_radius) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal bounding_radius;
  int iVar1;
  
  if (bounding_radius < _11SDrawHelper_m_max_small_object_size) {
    iVar1 = 0;
  }
  else {
    iVar1 = 1;
    if (_11SDrawHelper_m_min_large_object_size < bounding_radius) {
      iVar1 = 2;
    }
  }
  return m_draw_distance[iVar1];
}

// 0x21ab18 SDrawHelper::GetLod
ELodType SDrawHelper::GetLod(MAreal distance_to_camera, MAreal cutoff_distance) {
	// locals in the PS2 build (incl. inlined callees):
	// float ratio;
  ELodType EVar1;
  
  if (_11SDrawHelper_m_lod_boundary[0] <= distance_to_camera / cutoff_distance) {
    EVar1 = LT_HIGH;
    if (_11SDrawHelper_m_lod_boundary[1] <= distance_to_camera / cutoff_distance) {
      return LT_LOW;
    }
  }
  else {
    EVar1 = LT_1;
  }
  return EVar1;
}

