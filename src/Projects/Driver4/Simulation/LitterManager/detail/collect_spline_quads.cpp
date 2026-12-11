// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/LitterManager/detail/collect_spline_quads.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/detail/collect_spline_quads.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x288f30 litter_manager::collect_spline_quads::operator()
void litter_manager__collect_spline_quads::operator()(struct AI__Spline__Class &spline) {
	// locals in the PS2 build (incl. inlined callees):
	// float spline_length;
	// float parameter_increment;
	// struct outside_circle test_circle;
	// MAv2ref centre;
	// float radius;
	// float parameter;
	// float end_parameter;
	// struct MAv4 section_start_pos;
	// struct MAv4 section_end_pos;
	// MAreal result;
	// MAreal dummy;
	// struct MAv4 result;
	// struct MAv2 dir;
	// struct MAv2 result;
	// int num_litter_elements;
	// distribution_enum distribution_in;
	// int num_litter_elements_in;
	source_quad_container &quads = m_source_quads;
	if (quads.m_size == 0x3c) {
		return;
	}
	float spline_length = spline.m_length;
	float radius = m_search_radius;
	float radius_sq = radius * radius;
	float parameter_increment = m_road_diameter / spline_length;
	float parameter = 0.01f;  // 0x3c23d70a
	float end_unclamped = parameter + parameter_increment;
	for (;;) {
		float end_parameter = (0.99f < end_unclamped) ? 0.99f : end_unclamped;  // 0x3f7d70a4
		float sp[4], ep[4];
		MAv4 t = spline.position(parameter);
		memcpy(sp, &t, 16);
		t = spline.position(end_parameter);
		memcpy(ep, &t, 16);
		float d0 = vu0_sub(sp[0], ep[0]), d1 = vu0_sub(sp[1], ep[1]);
		float d2 = vu0_sub(sp[2], ep[2]), d3 = vu0_sub(sp[3], ep[3]);
		float sq0 = vu0_mul(d0, d0), sq1 = vu0_mul(d1, d1), sq2 = vu0_mul(d2, d2), sq3 = vu0_mul(d3, d3);
		float dist_sq = vu0_add(vu0_add(vu0_add(sq0, sq1), sq2), sq3);
		bool degenerate = dist_sq < vu0_from_bits(0x2edbe6feu);
		if (!degenerate) {
			float half = m_road_diameter * 0.5f;
			float n0[4], n1[4];
			t = spline.normalDirectionUnit(parameter);
			memcpy(n0, &t, 16);
			float h0[4], h1[4];
			for (int i = 0; i < 4; i++) h0[i] = vu0_mul(n0[i], half);
			t = spline.normalDirectionUnit(end_parameter);
			memcpy(n1, &t, 16);
			float half1 = m_road_diameter * 0.5f;
			for (int i = 0; i < 4; i++) h1[i] = vu0_mul(n1[i], half1);
			float dx = sp[0] - m_spool_centre.m_Vector.v[0];
			float dz = sp[2] - m_spool_centre.m_Vector.v[1];
			float dist2d = dx * dx + dz * dz;
			if (!(radius_sq < dist2d)) {
				int num_litter_elements = (int)(m_road_diameter * (spline_length * vu0_from_bits(0x3b449ba6u)));
				if (num_litter_elements != 0) {
					float c3[4], e3[4], c1[4], c12[4], c43[4], c14[4];
					for (int i = 0; i < 4; i++) {
						c3[i] = vu0_add(sp[i], h0[i]);
						e3[i] = vu0_add(ep[i], h1[i]);
						c43[i] = vu0_sub(e3[i], c3[i]);
						c1[i] = vu0_sub(sp[i], h0[i]);
						c14[i] = vu0_sub(c3[i], c1[i]);
						c12[i] = vu0_sub(vu0_sub(ep[i], h1[i]), c1[i]);
					}
					source_quad_type &q = quads.m_array[quads.m_size];
					memcpy(&q.quad_t.m_corner1, c1, 16);
					memcpy(&q.quad_t.m_corner1_to_2, c12, 16);
					memcpy(&q.quad_t.m_corner4_to_3, c43, 16);
					memcpy(&q.quad_t.m_corner1_to_4, c14, 16);
					q.distribution = m_distribution;
					q.first_litter_index = 0;
					q.num_litter_elements = num_litter_elements;
					quads.m_size = quads.m_size + 1;
				}
				if (quads.m_size == 0x3c) {
					return;
				}
			}
		}
		parameter = end_unclamped;
		if (!(parameter < 0.99f)) {
			return;
		}
		end_unclamped = parameter + parameter_increment;
	}
}

