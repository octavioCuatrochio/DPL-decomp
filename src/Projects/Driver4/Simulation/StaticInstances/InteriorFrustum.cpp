// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/StaticInstances/InteriorFrustum.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/StaticInstances/InteriorFrustum.cpp
#include "dpl.h"
#include "ee_fpu.h"   // ee_div: div.s rounds to nearest
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x26d260 InteriorFrustum::InteriorFrustum
InteriorFrustum::InteriorFrustum(struct CAutoPtr_IViewport_int_ viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  MAm4 *rhs;
  float fVar1;
  MAreal MVar2;
  float fVar3;
  MAreal MVar4;
  
  fVar1 = ((CPS2Viewport *)(viewport.m_pPointer))->CPS2Viewport::GetFOV();
  MVar4 = fVar1 * 0.5f;
  MVar2 = maSin(MVar4);
  MVar4 = maCos(MVar4);
  this->m_Xmax = MVar2 / MVar4;
  this->m_Xmin = -(MVar2 / MVar4);
  fVar3 = ((CPS2Viewport *)(viewport.m_pPointer))->CPS2Viewport::GetAspectRatio();
  this->m_nearest_corner = 0.0f;
  fVar3 = this->m_Xmax / fVar3;
  this->m_empty = false;
  fVar1 = this->m_nearest_corner;
  AP_F4((this->m_near_plane).m_Vector)[0] = fVar1;
  AP_F4((this->m_near_plane).m_Vector)[1] = fVar1;
  AP_F4((this->m_near_plane).m_Vector)[2] = 1.0f;
  AP_F4((this->m_near_plane).m_Vector)[3] = fVar1;
  this->m_Ymax = fVar3;
  this->m_Ymin = -fVar3;
  MAm4 &__rvb41cd2 = (((CPS2Viewport *)(viewport.m_pPointer))->CPS2Viewport::GetCameraToWorldTransform());
  rhs = &__rvb41cd2;
  ((MAm4 *)(&this->m_world_to_camera))->MAm4::invertRotateTranslate(*(rhs));
}

// Helpers for the VU0 vector maths used below (every lane op truncates like the VU).
static inline void if_load(float out[4], const MAv4 &v) { memcpy(out, &v.m_Vector, 16); }
static inline void if_store(MAv4 &v, const float in[4]) { memcpy(&v.m_Vector, in, 16); }
// x*y + ... summed x += y, += z, += w (vaddy.x / vaddz.x / vaddw.x)
static inline float if_sum4(const float v[4]) {
  return vu0_add(vu0_add(vu0_add(v[0], v[1]), v[2]), v[3]);
}
// cross product xyz as vopmula/vopmsub: result = a x b (a first)
static inline void if_cross(float out[4], const float a[4], const float b[4]) {
  out[0] = vu0_sub(vu0_mul(a[1], b[2]), vu0_mul(b[1], a[2]));
  out[1] = vu0_sub(vu0_mul(a[2], b[0]), vu0_mul(b[2], a[0]));
  out[2] = vu0_sub(vu0_mul(a[0], b[1]), vu0_mul(b[0], a[1]));
}

// 0x26d348 InteriorFrustum::InteriorFrustum
InteriorFrustum::InteriorFrustum(struct InteriorFrustum &frustum, struct MAm4 &portal_corners) {
	// locals in the PS2 build (incl. inlined callees):
	// float nearest_corner;
	// float furtherest_corner;
	// struct MAv4 plane[5];
	// uint32 num_in_points;
	// uint32 num_out_points;
	// struct MAv4 *points;
	// struct MAv4 *in_points;
	// struct MAv4 *out_points;
	// float Xmin;
	// float Xmax;
	// float Ymin;
	// float Ymax;
	// uint32 i;
	// MAreal result;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// MAreal y;
  // The initial min/max z sentinels are the data floats at 0x441d90 (0x7f7fffff) / 0x441d94 (0xff7fffff)
  // of the PS2 image (read from the ELF): FLT_MAX / -FLT_MAX.
  const float kZMinInit = vu0_from_bits(0x7f7fffffu);
  const float kZMaxInit = vu0_from_bits(0xff7fffffu);
  float cam[4][4];
  memcpy(cam, &frustum.m_world_to_camera.m_Matrix, sizeof(cam));
  float corners[4][4];
  memcpy(corners, &portal_corners.m_Matrix, sizeof(corners));
  // transform the four portal corners into camera space (z negated)
  for (int i = 0; i < 4; i++) {
    float r[4];
    for (int k = 0; k < 4; k++) {
      float acc = vu0_mul(cam[0][k], corners[i][0]);
      acc = vu0_add(acc, vu0_mul(cam[1][k], corners[i][1]));
      acc = vu0_add(acc, vu0_mul(cam[2][k], corners[i][2]));
      r[k] = vu0_add(acc, vu0_mul(cam[3][k], corners[i][3]));
    }
    if_store(portal1[i], r);
    float z = -r[2];
    memcpy(&portal1[i].m_Vector, r, 16);
    float stored[4] = {r[0], r[1], z, r[3]};
    if_store(portal1[i], stored);
  }
  float p[4][4];
  for (int i = 0; i < 4; i++) {
    if_load(p[i], portal1[i]);
  }
  // facing test: dot(p0.xyz, p2 x p1)
  float cr[4];
  if_cross(cr, p[2], p[1]);
  cr[3] = 0.0f;
  float prod[4];
  for (int k = 0; k < 4; k++) prod[k] = vu0_mul(p[0][k], cr[k]);
  float facing = if_sum4(prod);
  if (facing < 0.0f) {
    m_empty = true;
    return;
  }
  float max_z = kZMaxInit;
  float min_z = kZMinInit;
  for (int i = 0; i < 4; i++) {
    float z = p[i][2];
    if (max_z < z) max_z = z;
    if (z < min_z) min_z = z;
  }
  if (max_z < frustum.m_nearest_corner) {
    m_empty = true;
    return;
  }
  // near plane through the first three corners
  float a[4], b[4];
  for (int k = 0; k < 4; k++) {
    a[k] = vu0_sub(p[0][k], p[1][k]);
    b[k] = vu0_sub(p[2][k], p[1][k]);
  }
  float n[4];
  if_cross(n, a, b);
  n[3] = 0.0f;
  if_store(m_near_plane, n);
  float sq[4];
  for (int k = 0; k < 4; k++) sq[k] = vu0_mul(n[k], n[k]);
  float len_sq = if_sum4(sq);
  float q = vu0_rsqrt(1.0f, (len_sq < 0.0f ? -len_sq : len_sq));
  for (int k = 0; k < 4; k++) n[k] = vu0_mul(n[k], q);
  if_store(m_near_plane, n);
  float dp[4];
  for (int k = 0; k < 4; k++) dp[k] = vu0_mul(n[k], p[0][k]);
  float dist = if_sum4(dp);
  float with_w[4] = {n[0], n[1], n[2], -dist};
  if_store(m_near_plane, with_w);
  // frustum side planes + parent near plane
  MAv4 plane[5];
  float pl[5][4];
  pl[0][0] = -1.0f; pl[0][1] = 0.0f; pl[0][2] = frustum.m_Xmax; pl[0][3] = 0.0f;
  pl[1][0] = 1.0f; pl[1][1] = 0.0f; pl[1][2] = -frustum.m_Xmin; pl[1][3] = 0.0f;
  pl[2][0] = 0.0f; pl[2][1] = -1.0f; pl[2][2] = frustum.m_Ymax; pl[2][3] = 0.0f;
  pl[3][0] = 0.0f; pl[3][1] = 1.0f; pl[3][2] = -frustum.m_Ymin; pl[3][3] = 0.0f;
  if_load(pl[4], frustum.m_near_plane);
  for (int i = 0; i < 5; i++) if_store(plane[i], pl[i]);
  uint32 num_out_points = 0;
  uint32 num_in_points = 4;
  MAv4 *in_points = portal1;
  MAv4 *out_points = portal2;
  MAv4 *points = portal2;
  for (int i = 0; i < 5; i++) {
    ClipPolyToPlane(plane[i], in_points, num_in_points, out_points, num_out_points);
    points = out_points;
    num_in_points = num_out_points;
    MAv4 *swap = in_points;
    in_points = out_points;
    out_points = swap;
  }
  float x_max = frustum.m_Xmin;
  float x_min = frustum.m_Xmax;
  float y_max = frustum.m_Ymin;
  float y_min = frustum.m_Ymax;
  float xmin_old = frustum.m_Xmin;
  for (uint32 i = 0; i < num_out_points; i++) {
    float v[4];
    if_load(v, points[i]);
    float x = ee_div(v[0], v[2]);   // div.s (asm 0x26d644)
    float y = ee_div(v[1], v[2]);   // div.s (asm 0x26d654)
    if (x_max < x) x_max = x;
    if (x < x_min) x_min = x;
    if (y_max < y) y_max = y;
    if (y < y_min) y_min = y;
  }
  m_Xmin = (xmin_old < x_min) ? x_min : xmin_old;
  m_Xmax = (frustum.m_Xmax < x_max) ? frustum.m_Xmax : x_max;
  m_Ymin = (frustum.m_Ymin < y_min) ? y_min : frustum.m_Ymin;
  m_Ymax = (frustum.m_Ymax < y_max) ? frustum.m_Ymax : y_max;
  if (m_Xmax <= m_Xmin || m_Ymax <= m_Ymin) {
    m_empty = true;
  } else {
    m_empty = false;
  }
  m_nearest_corner = min_z;
  memcpy(&m_world_to_camera.m_Matrix, &frustum.m_world_to_camera.m_Matrix, sizeof(cam));
}

// 0x26d718 InteriorFrustum::ClipPolyToPlane
void InteriorFrustum::ClipPolyToPlane(struct MAv4 &plane, struct MAv4 *in_points, uint32 num_in_points, struct MAv4 *out_points, uint32 &num_out_points) {
	// locals in the PS2 build (incl. inlined callees):
	// float distance[20];
	// uint32 start;
	// uint32 end;
	// uint32 i;
	// MAreal result;
	// MAreal dummy;
  float distance[20];
  float pl[4];
  if_load(pl, plane);
  num_out_points = 0;
  for (uint32 i = 0; i < num_in_points; i++) {
    float v[4], prod[4];
    if_load(v, in_points[i]);
    for (int k = 0; k < 4; k++) prod[k] = vu0_mul(pl[k], v[k]);
    distance[i] = if_sum4(prod);
  }
  if (num_in_points == 0) {
    return;
  }
  uint32 prev = num_in_points - 1;
  for (uint32 i = 0; i < num_in_points; i++) {
    float d_prev = distance[prev];
    float d_cur = distance[i];
    bool cross_point = false;
    bool keep_current = false;
    if (d_prev < 0.0f) {
      if (!(d_cur < 0.0f)) {
        cross_point = true;
        keep_current = true;
      }
    } else if (d_cur < 0.0f) {
      cross_point = true;
    } else {
      keep_current = true;
    }
    if (cross_point) {
      float t = ee_div(1.0f, vu0_sub(d_prev, d_cur));   // div.s (asm 0x26d7f0 / 0x26d874)
      float a[4], b[4], r[4];
      if_load(a, in_points[i]);
      if_load(b, in_points[prev]);
      for (int k = 0; k < 4; k++) {
        float diff = vu0_sub(vu0_mul(a[k], d_prev), vu0_mul(b[k], d_cur));
        r[k] = vu0_mul(diff, t);
      }
      if_store(out_points[num_out_points], r);
      num_out_points = num_out_points + 1;
    }
    if (keep_current) {
      out_points[num_out_points] = in_points[i];
      num_out_points = num_out_points + 1;
    }
    prev = i;
  }
}
