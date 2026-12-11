// STATUS: PARTIAL 0x3bc4b8 right_distribution: 1/N trials differ only in m_array[4].model (PS2 0xddca5c00 port other): garbage maRand gives out-of-world model pointer (begin + idx*8 on PS2, PC struct size differs); all else matches
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/LitterManager/detail/generate_litter.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/detail/generate_litter.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// PS2 FPU: sqrt.s of a negative gives sqrt(|x|), hence the ABS below.
// Shared body of the four generate_litter<distribution>::operator() (identical apart from how the
// first uniform coordinate `u` is drawn). maRand() order: r1, v, [extra draw inside draw_u], model index, angle.
template <class T, class DrawU>
static void generate_litter_body(T &self, struct source_quad_type &source, DrawU draw_u) {
  // cvt.w.s: truncate toward zero, saturating
  float scaled = (float)source.num_litter_elements * self.m_density;
  int wanted;
  if (scaled >= 2147483648.0f) {
    wanted = 0x7fffffff;
  } else if (scaled < -2147483648.0f) {
    wanted = (int)0x80000000;
  } else {
    wanted = (int)scaled;
  }
  int remaining = 400 - (int)self.m_litter_container.m_size;
  int count = (remaining < wanted) ? remaining : wanted;
  source.num_litter_elements = count;
  int iter = count - 1;
  source.first_litter_index = (int)self.m_litter_container.m_size;
  if (count == 0) {
    return;
  }
  do {
    float r1 = maRand();
    float v = maRand();
    float u = draw_u(r1);
    uint32_t nmodels = (uint32_t)self.m_num_litter_models;
    float fnum;
    if ((int)nmodels < 0) {
      float half = (float)(int)((nmodels >> 1) | (nmodels & 1));
      fnum = half + half;
    } else {
      fnum = (float)(int)nmodels;
    }
    float rmodel = maRand();
    float prod = rmodel * fnum;
    int model_index;
    if (prod >= 2147483648.0f) {
      model_index = 0x7fffffff;
    } else if (prod < -2147483648.0f) {
      model_index = (int)0x80000000;
    } else {
      model_index = (int)prod;
    }
    // PS2: 32-bit pointer arithmetic (model_index * 8 wraps at 32 bits)
    litter_model_type *model = self.m_litter_models_begin + (((int32_t)((uint32_t)model_index << 3)) >> 3);
    float rangle = maRand();
    float angle = vu0_mul(rangle + rangle, BITCAST(float, 0x40490fdbu));
    float cosv = vu0_cos(angle);
    float sinv = vu0_sin(angle);
    // litter_position = corner1 + corner1_to_4 * u + ((corner1_to_2 - corner1_to_2 * u) + corner4_to_3 * u) * v
    // (lanes x and z are the ones used)
    float c1[4], c12[4], c43[4], c14[4];
    memcpy(c1, &source.quad_t.m_corner1.m_Vector, 16);
    memcpy(c12, &source.quad_t.m_corner1_to_2.m_Vector, 16);
    memcpy(c43, &source.quad_t.m_corner4_to_3.m_Vector, 16);
    memcpy(c14, &source.quad_t.m_corner1_to_4.m_Vector, 16);
    float pos[4];
    for (int k = 0; k < 4; k++) {
      float acc = vu0_sub(c12[k], vu0_mul(c12[k], u));
      float t5 = vu0_add(acc, vu0_mul(c43[k], u));
      float t1 = vu0_add(c1[k], vu0_mul(c14[k], u));
      pos[k] = vu0_add(t1, vu0_mul(t5, v));
    }
    float rot[4] = {cosv, 0.0f, sinv, 0.0f};
    static_litter_type &obj = *(static_litter_type *)&self.m_litter_container.m_array[(uint32)self.m_litter_container.m_size];
    memcpy(&obj.rotation_z.m_Vector, rot, 16);
    obj.x = pos[0];
    obj.z = pos[2];
    obj.model = model;
    self.m_litter_container.m_size = (uint32)self.m_litter_container.m_size + 1;
    iter = iter - 1;
  } while (iter != -1);
}

// 0x3bc070 litter_manager::generate_litter<litter_manager::no_distribution>::operator()
void litter_manager__generate_litter_litter_manager__no_distribution_::operator()(struct source_quad_type &source) {
  generate_litter_body(*this, source, [&](float r1) { return r1; });
}

// 0x3bc280 litter_manager::generate_litter<litter_manager::left_distribution>::operator()
void litter_manager__generate_litter_litter_manager__left_distribution_::operator()(struct source_quad_type &source) {
  generate_litter_body(*this, source, [&](float r) {
    return SQRT(ABS(SQRT(ABS(r)))) * 0.5f;
  });
}

// 0x3bc4b8 litter_manager::generate_litter<litter_manager::right_distribution>::operator()
void litter_manager__generate_litter_litter_manager__right_distribution_::operator()(struct source_quad_type &source) {
  generate_litter_body(*this, source, [&](float r) {
    return 1.0f - SQRT(ABS(SQRT(ABS(r)))) * 0.5f;
  });
}

// 0x3bc700 litter_manager::generate_litter<litter_manager::left_and_right_distribution>::operator()
void litter_manager__generate_litter_litter_manager__left_and_right_distribution_::operator()(struct source_quad_type &source) {
  generate_litter_body(*this, source, [&](float r) {
    float u = SQRT(ABS(SQRT(ABS(r)))) * 0.5f + 0.5f;
    if (maRand() < 0.5f) {
      u = 1.0f - u;
    }
    return u;
  });
}

