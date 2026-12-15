// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Shared-D4/Include/SInteriorData.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-D4/Include/SInteriorData.h
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// PS2 pointer arithmetic is 32-bit: (index * 0x40) wraps; as a signed element offset.
static inline int32_t BoxIndex32(uint32_t index) { return (int32_t)(index << 6) >> 6; }

// 0x39b368 SInteriorHeader::ConvertCameraBoxen
void SInteriorHeader::ConvertCameraBoxen() {
	// locals in the PS2 build (incl. inlined callees):
	// int room_index;
	// int c;
	// struct MAm4 oldm;
	// struct MAm4 transpose;
	// struct MAv4 radii;
	// struct MAm4 newm;
	// MAreal result;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal s;
	// MAreal dummy;
  for (int room_index = 1; room_index < (int)m_num_rooms; room_index++) {
    for (int c = 0; c < (int)dpl_ptr32<struct SInteriorRoom>(m_room)[room_index].m_num_camera_boxes; c++) {
      SInteriorCameraBox &box = dpl_ptr32<struct SInteriorCameraBox>(m_camera_box)[BoxIndex32(dpl_ptr32<struct SInteriorRoom>(m_room)[room_index].m_camera_box_offset + c)];
      MAm4 oldm;
      memcpy(&oldm.m_Matrix, &box.m_camerabox_to_unitcell.m_Matrix, sizeof(oldm.m_Matrix));
      MAm4 transpose;
      transpose.getTranspose(oldm);
      float col[3][4];
      memcpy(col, &transpose.m_Matrix, sizeof(col));
      // squared length of columns 0..2 (w lane forced to 0), VU summation order x+y, +z, +w
      float len_sq[3];
      for (int k = 0; k < 3; k++) {
        float sq0 = vu0_mul(col[k][0], col[k][0]);
        float sq1 = vu0_mul(col[k][1], col[k][1]);
        float sq2 = vu0_mul(col[k][2], col[k][2]);
        len_sq[k] = vu0_add(vu0_add(vu0_add(sq0, sq1), sq2), 0.0f);
      }
      float radii[4];
      for (int k = 0; k < 3; k++) {
        // rsqrt.s: 1.0 / sqrt(x)
        radii[k] = vu0_rsqrt(1.0f, (len_sq[k] < 0.0f ? -len_sq[k] : len_sq[k]));
      }
      radii[3] = 1.0f;
      for (int k = 0; k < 3; k++) {
        for (int l = 0; l < 4; l++) {
          col[k][l] = vu0_mul(col[k][l], radii[k]);
        }
      }
      memcpy(&transpose.m_Matrix, col, sizeof(col));
      MAm4 newm;
      newm.getTranspose(transpose);
      // column 0 of the result is overwritten with the radii
      memcpy(&newm.m_Matrix.col[0], radii, sizeof(radii));
      SInteriorCameraBox &dst = dpl_ptr32<struct SInteriorCameraBox>(m_camera_box)[BoxIndex32(dpl_ptr32<struct SInteriorRoom>(m_room)[room_index].m_camera_box_offset + c)];
      memcpy(&dst.m_camerabox_to_unitcell.m_Matrix, &newm.m_Matrix, sizeof(newm.m_Matrix));
    }
  }
}

// 0x3b2878 SInteriorHeader::GetNextRoomPointIsIn
uint32 SInteriorHeader::GetNextRoomPointIsIn(struct MAv4 &point, uint32 current_room) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 radius;
	// uint32 room_index;
	// uint32 c;
	// struct MAm4 toCameraBoxSpace;
	// struct MAv4 &v0;
	// uint128_t t1;
	// uint128_t t2;
	// uint64_t x80000000twice;
	// uint64_t tmp64;
	// uint128_t tmp;
  for (uint32 room_index = current_room + 1; room_index < m_num_rooms; room_index++) {
    if (dpl_ptr32<struct SInteriorRoom>(m_room)[room_index].m_num_camera_boxes == 0) {
      continue;
    }
    float p[4];
    memcpy(p, &point.m_Vector, sizeof(p));
    uint32 c = 0;
    do {
      SInteriorCameraBox &box = dpl_ptr32<struct SInteriorCameraBox>(m_camera_box)[BoxIndex32(dpl_ptr32<struct SInteriorRoom>(m_room)[room_index].m_camera_box_offset + c)];
      float col[4][4];
      memcpy(col, &box.m_camerabox_to_unitcell.m_Matrix, sizeof(col));
      // col0 of the transform = col1 x col2 (xyz), w = 0; the original col0 holds the radii
      float radius[4] = {col[0][0], col[0][1], col[0][2], col[0][3]};
      float cross[4];
      cross[0] = vu0_sub(vu0_mul(col[1][1], col[2][2]), vu0_mul(col[2][1], col[1][2]));
      cross[1] = vu0_sub(vu0_mul(col[1][2], col[2][0]), vu0_mul(col[2][2], col[1][0]));
      cross[2] = vu0_sub(vu0_mul(col[1][0], col[2][1]), vu0_mul(col[2][0], col[1][1]));
      cross[3] = 0.0f;
      float v[4];
      for (int k = 0; k < 4; k++) {
        float acc = vu0_mul(cross[k], p[0]);
        acc = vu0_add(acc, vu0_mul(col[1][k], p[1]));
        acc = vu0_add(acc, vu0_mul(col[2][k], p[2]));
        v[k] = vu0_add(acc, vu0_mul(col[3][k], p[3]));
      }
      // vf1 = vf0 - v (vf0 = {0,0,0,1}); w lane then minus vf0.w
      float neg[4];
      neg[0] = vu0_sub(0.0f, v[0]);
      neg[1] = vu0_sub(0.0f, v[1]);
      neg[2] = vu0_sub(0.0f, v[2]);
      neg[3] = vu0_sub(vu0_sub(1.0f, v[3]), 1.0f);
      uint32 orbits = 0;
      for (int k = 0; k < 4; k++) {
        float mag = (v[k] > neg[k]) ? v[k] : neg[k];
        float diff = vu0_sub(mag, radius[k]);
        float clipped = (0.0f > diff) ? 0.0f : diff;
        orbits |= vu0_bits(clipped);
      }
      if ((orbits & 0x7fffffffu) == 0) {
        return room_index;
      }
      c++;
    } while (c < dpl_ptr32<struct SInteriorRoom>(m_room)[room_index].m_num_camera_boxes);
  }
  return 0;
}

// 0x3b5d00 SInteriorPortal::GetPortalCorners
struct MAm4 SInteriorPortal::GetPortalCorners() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal col0_0;
	// MAreal col1_0;
	// MAreal col2_0;
	// MAreal col3_0;
	// MAreal col0_1;
	// MAreal col1_1;
	// MAreal col2_1;
	// MAreal col3_1;
	// MAreal col0_2;
	// MAreal col1_2;
	// MAreal col2_2;
	// MAreal col3_2;
	// struct MAm4 result;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t2;
	// uint128_t t1;
  MAm4 result;
  float cols[4][4];
  for (int k = 0; k < 4; k++) {
    cols[k][0] = m_corners[k][0];
    cols[k][1] = m_corners[k][1];
    cols[k][2] = m_corners[k][2];
    cols[k][3] = 1.0f;
  }
  memcpy(&result.m_Matrix, cols, sizeof(cols));
  return result;
}
