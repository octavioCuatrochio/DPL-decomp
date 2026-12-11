// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Maths/PS2/mamatrices.h
// Bodies: python3 -I tools/agent.py body Projects/Maths/PS2/mamatrices.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x3b3a10 MAm3::operator=
struct MAm3 &MAm3::operator=(struct MAq &qIn) {
	// rotation matrix of a unit quaternion, built as 0.5*M, doubled with operator+=, then + identity
	float *q = AP_F4(qIn.m_Quaternion);
	float x = q[0], y = q[1], z = q[2], w = q[3];
	float xx = vu0_mul(x, x), yy = vu0_mul(y, y), zz = vu0_mul(z, z);
	float xw = vu0_mul(x, w), yw = vu0_mul(y, w), zw = vu0_mul(z, w);
	float (*m)[4] = this->m_Matrix.f;
	m[0][0] = vu0_sub(vu0_sub(0.0f, yy), zz);
	m[0][1] = vu0_add(vu0_mul(y, x), zw);
	m[0][2] = vu0_sub(vu0_mul(z, x), yw);
	m[0][3] = 0.0f;
	m[1][0] = vu0_sub(vu0_mul(x, y), zw);
	m[1][1] = vu0_sub(vu0_sub(0.0f, xx), zz);
	m[1][2] = vu0_add(vu0_mul(z, y), xw);
	m[1][3] = 0.0f;
	m[2][0] = vu0_add(vu0_mul(x, z), yw);
	m[2][1] = vu0_sub(vu0_mul(y, z), xw);
	m[2][2] = vu0_sub(vu0_sub(0.0f, xx), yy);
	m[2][3] = 0.0f;
	*this += *this;
	m[0][0] = vu0_add(m[0][0], 1.0f);
	m[1][1] = vu0_add(m[1][1], 1.0f);
	m[2][2] = vu0_add(m[2][2], 1.0f);
	return *this;
}

