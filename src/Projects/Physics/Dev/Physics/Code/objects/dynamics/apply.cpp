// STATUS: PORTED
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/objects/dynamics/apply.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/objects/dynamics/apply.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x3595c8 dyExplode
void dyExplode(DYdynamics *p1, OBobject *p2, struct MAv3 *p3, float p4, float p5) {
	int type = p1->field_0x144;
	if (type == 0x96 || type == 0x6e || type == 0xa0) {
		return;
	}
	float d[4] = {vu0_sub(p1->field_0x0, AP_F4(p3->m_Vector)[0]), vu0_sub(p1->field_0x4, AP_F4(p3->m_Vector)[1]),
	              vu0_sub(p1->field_0x8, AP_F4(p3->m_Vector)[2]), vu0_sub(p1->field_0xc, AP_F4(p3->m_Vector)[3])};
	float dist = __builtin_sqrtf(vu0_add(vu0_add(vu0_mul(d[0], d[0]), vu0_mul(d[1], d[1])), vu0_mul(d[2], d[2])));
	float halfRadius = p4 * 0.5f;
	d[1] = d[1] + halfRadius; // aim the push upwards
	{
		float sum = vu0_add(vu0_add(vu0_mul(d[0], d[0]), vu0_mul(d[1], d[1])), vu0_mul(d[2], d[2]));
		float q = vu0_rsqrt(1.0f, sum); // vrsqrt Q, vf0w
		for (int i = 0; i < 4; i++) d[i] = vu0_mul(d[i], q);
	}
	if (p4 < dist) {
		return;
	}
	float strength;
	if (halfRadius < dist) {
		strength = (p4 - dist) * ((p5 + p5) / p4);
	}
	else {
		strength = p5;
	}
	float mass = p1->field_0x140;
	// w lanes: the PS2 leaves GPR upper bits there (qmtc2 of an mfc1 value); 0 here
	MAv3 impulse;
	AP_F4(impulse.m_Vector)[0] = vu0_mul(vu0_mul(d[0], strength), mass);
	AP_F4(impulse.m_Vector)[1] = vu0_mul(vu0_mul(d[1], strength), mass);
	AP_F4(impulse.m_Vector)[2] = vu0_mul(vu0_mul(d[2], strength), mass);
	AP_F4(impulse.m_Vector)[3] = 0.0f;
	MAv3 angular;
	for (int i = 0; i < 4; i++) AP_F4(angular.m_Vector)[i] = 0.0f;
	MAv3 axis;
	for (int i = 0; i < 4; i++) AP_F4(axis.m_Vector)[i] = 0.0f;
	if (mmGetLongAxis(p2->field_0xc, &axis) != 0) {
		float ax = AP_F4(axis.m_Vector)[0], ay = AP_F4(axis.m_Vector)[1], az = AP_F4(axis.m_Vector)[2];
		// world axis = rows 0x70/0x80/0x90 of the orientation, ACC starts at 0
		float w[3];
		w[0] = vu0_add(vu0_add(vu0_add(0.0f, vu0_mul(p1->field_0x70, ax)), vu0_mul(p1->field_0x80, ay)), vu0_mul(p1->field_0x90, az));
		w[1] = vu0_add(vu0_add(vu0_add(0.0f, vu0_mul(p1->field_0x74, ax)), vu0_mul(p1->field_0x84, ay)), vu0_mul(p1->field_0x94, az));
		w[2] = vu0_add(vu0_add(vu0_add(0.0f, vu0_mul(p1->field_0x78, ax)), vu0_mul(p1->field_0x88, ay)), vu0_mul(p1->field_0x98, az));
		float dot = vu0_add(vu0_add(vu0_mul(d[0], w[0]), vu0_mul(d[1], w[1])), vu0_mul(d[2], w[2]));
		if (dot < 0.0f) {
			dot = -dot;
			for (int i = 0; i < 3; i++) w[i] = vu0_mul(w[i], -1.0f);
		}
		// vopmula/vopmsub: d x w
		float c[3];
		c[0] = vu0_sub(vu0_mul(d[1], w[2]), vu0_mul(w[1], d[2]));
		c[1] = vu0_sub(vu0_mul(d[2], w[0]), vu0_mul(w[2], d[0]));
		c[2] = vu0_sub(vu0_mul(d[0], w[1]), vu0_mul(w[0], d[1]));
		for (int i = 0; i < 3; i++) {
			AP_F4(angular.m_Vector)[i] = vu0_mul(vu0_mul(vu0_mul(c[i], dot), p5), mass);
		}
	}
	obApplyImpulseAtCOG(p2, &impulse, &angular);
	_func_void_PHbaseObj_ptr_PHbaseObj_ptr_sPHcollisionFrameInfo_ptr_MAv3_ptr *callBack =
	    phEnginePostCollisionCallBack(g_ThePhysicsEngine);
	if (callBack == nullptr) {
		return;
	}
	sPHcollisionFrameInfo info;
	memset(&info, 0, sizeof(info)); // the PS2 leaves pad fields as stack garbage
	const float r0[4] = {1.0f, 0.0f, 0.0f, 0.0f};
	const float r1[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	const float r2[4] = {0.0f, 0.0f, 1.0f, 0.0f};
	for (int i = 0; i < 4; i++) {
		AP_F4(info.frame.worldToFrame.m_Matrix.col[0])[i] = r0[i];
		AP_F4(info.frame.worldToFrame.m_Matrix.col[1])[i] = r1[i];
		AP_F4(info.frame.worldToFrame.m_Matrix.col[2])[i] = r2[i];
		AP_F4(info.frame.frameToWorld.m_Matrix.col[0])[i] = r0[i];
		AP_F4(info.frame.frameToWorld.m_Matrix.col[1])[i] = r1[i];
		AP_F4(info.frame.frameToWorld.m_Matrix.col[2])[i] = r2[i];
	}
	const float vel[4] = {p1->field_0x10, p1->field_0x14, p1->field_0x18, p1->field_0x1c};
	const float angVel[4] = {p1->field_0xd0, p1->field_0xd4, p1->field_0xd8, p1->field_0xdc};
	for (int i = 0; i < 4; i++) {
		AP_F4(info.object[0].velocity.m_Vector)[i] = vel[i];
		AP_F4(info.object[0].angularVelocity.m_Vector)[i] = angVel[i];
		AP_F4(info.object[0].impactPoint.m_Vector)[i] = AP_F4(p3->m_Vector)[i];
		AP_F4(info.object[1].velocity.m_Vector)[i] = 0.0f;
		AP_F4(info.object[1].angularVelocity.m_Vector)[i] = 0.0f;
		AP_F4(info.object[1].impactPoint.m_Vector)[i] = AP_F4(p3->m_Vector)[i];
		AP_F4(info.uInit.m_Vector)[i] = vel[i];
	}
	info.object[0].materialIndex = 0;
	info.object[0].primitive = -1;
	info.object[1].materialIndex = 0;
	info.object[1].primitive = -1;
	info.movingApart = 0;
	info.microCollision = 0;
	info.flags = 1;
	typedef void (*PostCollisionFn)(PHbaseObj *, PHbaseObj *, sPHcollisionFrameInfo *, MAv3 *);
	((PostCollisionFn)callBack)((PHbaseObj *)p2, nullptr, &info, &impulse);
}

// 0x3598e0 dyApplyTorqueCG
void dyApplyTorqueCG(DYdynamics *p1, struct MAv3 *p2) {
  float p2_y;
  float p2_z;
  float p2_w;
  
  p2_y = AP_F4(p2->m_Vector)[1];
  p2_z = AP_F4(p2->m_Vector)[2];
  p2_w = AP_F4(p2->m_Vector)[3];
  p1->field_0x50 = AP_F4(p2->m_Vector)[0];
  p1->field_0x54 = p2_y;
  p1->field_0x58 = p2_z;
  p1->field_0x5c = p2_w;
  _dyWakeUp(p1);
  return;
}

