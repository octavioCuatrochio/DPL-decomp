// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/LitterManager/detail/largest_face_attractor_collector.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/detail/largest_face_attractor_collector.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x2894b8 litter_manager::largest_face_attractor_collector::AddResult
void litter_manager__largest_face_attractor_collector::AddResult(struct attractor__Base &base, float unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 extents;
	// float extent0_length_sq;
	// float extent1_length_sq;
	// float extent2_length_sq;
	// int shortest_extent;
	// struct MAv4 near_edge_centre;
	// struct MAv4 far_edge_centre;
	// struct MAv4 perpendicular;
	// float sixteenth_area_squared;
	// struct attractor__Base &rhs;
	// int num_litter_elements;
	// MAreal x;
	// int num_litter_elements_in;
	source_quad_container &quads = this->m_source_quads;
	if (quads.m_size == 60) {
		return;
	}
	// the CubeVolume component follows the 8-byte Base
	attractor__CubeVolume *cube = reinterpret_cast<attractor__CubeVolume *>(&base + 1);
	MAm4 extents = cube->GetExtents();
	MAv4 position = base.GetPosition();
	const float *pos = AP_F4(position.m_Vector);
	const float *axis[3] = { AP_F4(extents.m_Matrix.col[0]), AP_F4(extents.m_Matrix.col[1]), AP_F4(extents.m_Matrix.col[2]) };
	float lengthSq[3];
	for (int e = 0; e < 3; e++) {
		float sum = vu0_mul(axis[e][0], axis[e][0]);
		sum = vu0_add(sum, vu0_mul(axis[e][1], axis[e][1]));
		sum = vu0_add(sum, vu0_mul(axis[e][2], axis[e][2]));
		lengthSq[e] = vu0_add(sum, vu0_mul(axis[e][3], axis[e][3]));
	}
	int shortest_extent;
	if (lengthSq[1] < lengthSq[0]) {
		shortest_extent = 1;
		if (lengthSq[2] < lengthSq[1]) shortest_extent = 2;
	} else {
		shortest_extent = 0;
		if (lengthSq[2] < lengthSq[0]) shortest_extent = 2;
	}
	float sixteenth_area_squared;
	const float *edge;
	const float *perp;
	if (shortest_extent == 1) {
		edge = axis[0];
		perp = axis[2];
		sixteenth_area_squared = lengthSq[0] * lengthSq[2];
	} else if (shortest_extent == 0) {
		edge = axis[1];
		perp = axis[2];
		sixteenth_area_squared = lengthSq[1] * lengthSq[2];
	} else {
		edge = axis[0];
		perp = axis[1];
		sixteenth_area_squared = lengthSq[0] * lengthSq[1];
	}
	float far_edge_centre[4], near_edge_centre[4], perpendicular[4];
	for (int l = 0; l < 4; l++) {
		far_edge_centre[l] = vu0_add(pos[l], edge[l]);
		near_edge_centre[l] = vu0_sub(pos[l], edge[l]);
		perpendicular[l] = perp[l];
	}
	float scaled = __builtin_sqrtf(sixteenth_area_squared) * vu0_from_bits(0x3ecccccdu);
	// cvt.w.s: truncate toward zero, saturating
	int32_t num_litter_elements;
	if (scaled >= 2147483648.0f) num_litter_elements = 0x7fffffff;
	else if (scaled <= -2147483648.0f) num_litter_elements = (int32_t)0x80000000;
	else num_litter_elements = (int32_t)scaled;
	if (num_litter_elements == 0) {
		return;
	}
	source_quad_type &out = quads.m_array[quads.m_size];
	float *corner1 = AP_F4(out.quad_t.m_corner1.m_Vector);
	float *corner1_to_2 = AP_F4(out.quad_t.m_corner1_to_2.m_Vector);
	float *corner4_to_3 = AP_F4(out.quad_t.m_corner4_to_3.m_Vector);
	float *corner1_to_4 = AP_F4(out.quad_t.m_corner1_to_4.m_Vector);
	for (int l = 0; l < 4; l++) {
		float nearPlus = vu0_add(near_edge_centre[l], perpendicular[l]);
		float farPlus = vu0_add(far_edge_centre[l], perpendicular[l]);
		float nearMinus = vu0_sub(near_edge_centre[l], perpendicular[l]);
		float farMinus = vu0_sub(far_edge_centre[l], perpendicular[l]);
		corner1[l] = nearMinus;
		corner1_to_2[l] = vu0_sub(farMinus, nearMinus);
		corner4_to_3[l] = vu0_sub(farPlus, nearPlus);
		corner1_to_4[l] = vu0_sub(nearPlus, nearMinus);
	}
	out.distribution = distribution_none;
	out.first_litter_index = 0;
	out.num_litter_elements = num_litter_elements;
	quads.m_size = quads.m_size + 1;
}

