// STATUS: PARTIAL 0x3d0fb0 Get: FAIL only in the phObjectGetMultiBase!=0 branch, AM lanes PS2 ~1e-33 vs port garbage: AV is the out-param of the mocked phObjectGetAngularVelocity and is read uninitialised (tester gap); code matches asm. Set and LinearInterpolate pass.
// bucket: manual   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/VehicleCreationData.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/VehicleCreationData.h
#include "dpl.h"
#include "vu0_math.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// Shared by Set and Get (the PS2 compiler inlined this block into both): angular momentum = (M * I * M^T) * angular velocity
static void svc_angular_momentum_from_velocity(PHobject *pObj, const float *av, float *out) {
	MAm3 M = MAm3::construct(*(MAm4 *)phObjectTransform((PHbaseObj *)pObj));
	float *c0 = AP_F4(M.m_Matrix.col[0]);
	float *c1 = AP_F4(M.m_Matrix.col[1]);
	float *c2 = AP_F4(M.m_Matrix.col[2]);
	MAm3 RoT;
	// transpose off-diagonal is vadd vf0+ (asm 0x3d06c0-0x3d0700 Set, 0x3d1044-0x3d1084 Get)
	AP_SET4(RoT.m_Matrix.col[0], c0[0], vu0_add(0.0f, c1[0]), vu0_add(0.0f, c2[0]), c0[3]);
	AP_SET4(RoT.m_Matrix.col[1], vu0_add(0.0f, c0[1]), c1[1], vu0_add(0.0f, c2[1]), c1[3]);
	AP_SET4(RoT.m_Matrix.col[2], vu0_add(0.0f, c0[2]), vu0_add(0.0f, c1[2]), c2[2], c2[3]);
	MAm3 Ro = M;
	float *tensor = phObjectMassTensor(pObj);
	MAm3 IT;
	AP_SET4(IT.m_Matrix.col[0], tensor[0], 0.0f, 0.0f, 0.0f);
	AP_SET4(IT.m_Matrix.col[1], 0.0f, tensor[1], 0.0f, 0.0f);
	AP_SET4(IT.m_Matrix.col[2], 0.0f, 0.0f, tensor[2], 0.0f);
	Ro.operator*=(IT);
	Ro.operator*=(RoT);
	float *r0 = AP_F4(Ro.m_Matrix.col[0]);
	float *r1 = AP_F4(Ro.m_Matrix.col[1]);
	float *r2 = AP_F4(Ro.m_Matrix.col[2]);
	out[0] = r0[0] * av[0] + r1[0] * av[1] + r2[0] * av[2];
	out[1] = r0[1] * av[0] + r1[1] * av[1] + r2[1] * av[2];
	out[2] = r0[2] * av[0] + r1[2] * av[1] + r2[2] * av[2];
	out[3] = r0[3];
}

// 0x3d0620 sPhysicsObjectVelocityCreationState::Set
void sPhysicsObjectVelocityCreationState::Set(PHobject *pObj) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 V;
	// struct MAv3 AV;
	// struct MAm3 RoT;
	// struct MAm3 Ro;
	// struct MAm3 IT;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal col0_0;
	// MAreal col1_1;
	// MAreal col2_2;
	// struct MAm3 result;
	MAv3 V;
	AP_SET4(V.m_Vector, this->velocity[0], this->velocity[1], this->velocity[2], 0.0f);
	phObjectVelocitySet(pObj, &V);
	MAv3 AV;
	AP_SET4(AV.m_Vector, this->angvel[0], this->angvel[1], this->angvel[2], 0.0f);
	float result[4];
	svc_angular_momentum_from_velocity(pObj, AP_F4(AV.m_Vector), result);
	AP_SET4(AV.m_Vector, result[0], result[1], result[2], result[3]);
	phObjectAngularMomentumSet(pObj, &AV);}

// 0x3d0fb0 sPhysicsObjectPositionVelocitySnapshot::Get
void sPhysicsObjectPositionVelocitySnapshot::Get(PHobject *pObj) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 AV;
	// struct MAm3 RoT;
	// struct MAm3 Ro;
	// struct MAm3 IT;
	// MAreal col0_0;
	// MAreal col1_1;
	// MAreal col2_2;
	// struct MAm3 result;
	// MAreal x;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal y;
	// MAreal z;
	float *pos = phObjectPosition((PHbaseObj *)pObj);
	AP_SET4(this->position.m_Vector, pos[0], pos[1], pos[2], pos[3]);
	float *ori = phObjectOrientation(pObj);
	AP_SET4(this->orientation.m_Quaternion, ori[0], ori[1], ori[2], ori[3]);
	phObjectGetVelocity(pObj, &this->velocity);
	if (phObjectGetMultiBase(pObj) == nullptr) {
		float *am = phObjectAngularMomentum(pObj);
		AP_SET4(this->AM.m_Vector, am[0], am[1], am[2], am[3]);
	} else {
		MAv3 AV;
		phObjectGetAngularVelocity(pObj, &AV);
		float result[4];
		svc_angular_momentum_from_velocity(pObj, AP_F4(AV.m_Vector), result);
		AP_SET4(this->AM.m_Vector, result[0], result[1], result[2], result[3]);
	}}

// 0x3d1158 sPhysicsObjectPositionVelocitySnapshot::LinearInterpolate
void sPhysicsObjectPositionVelocitySnapshot::LinearInterpolate(struct sPhysicsObjectPositionVelocitySnapshot &data1, struct sPhysicsObjectPositionVelocitySnapshot &data2, float frac) {
	// locals in the PS2 build (incl. inlined callees):
	// float ifrac;
	// float vl;
	// float al;
	// struct MAv3 &v1;
	// MAreal t;
	// MAreal result;
	// struct MAv3 dummy;
	// MAreal s;
	// MAreal dummy;
	auto *data1__p = &data1;
	auto *data2__p = &data2;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  fVar9 = 1.0f;
  fVar1 = AP_F4((data1__p->position).m_Vector)[1];
  fVar2 = AP_F4((data1__p->position).m_Vector)[2];
  fVar3 = AP_F4((data1__p->position).m_Vector)[3];
  AP_F4((this->position).m_Vector)[0] = AP_F4((data1__p->position).m_Vector)[0];
  AP_F4((this->position).m_Vector)[1] = fVar1;
  AP_F4((this->position).m_Vector)[2] = fVar2;
  AP_F4((this->position).m_Vector)[3] = fVar3;
  fVar1 = AP_F4((data1__p->orientation).m_Quaternion)[1];
  fVar2 = AP_F4((data1__p->orientation).m_Quaternion)[2];
  fVar3 = AP_F4((data1__p->orientation).m_Quaternion)[3];
  AP_F4((this->orientation).m_Quaternion)[0] = AP_F4((data1__p->orientation).m_Quaternion)[0];
  AP_F4((this->orientation).m_Quaternion)[1] = fVar1;
  AP_F4((this->orientation).m_Quaternion)[2] = fVar2;
  AP_F4((this->orientation).m_Quaternion)[3] = fVar3;
  ((MAq *)(&this->orientation))->MAq::slerp(data2__p->orientation, frac);
  fVar4 = AP_F4((data1__p->velocity).m_Vector)[0];
  fVar5 = AP_F4((data1__p->velocity).m_Vector)[1];
  fVar6 = AP_F4((data1__p->velocity).m_Vector)[2];
  fVar7 = AP_F4((data1__p->velocity).m_Vector)[3];
  fVar1 = AP_F4((data2__p->velocity).m_Vector)[0];
  fVar2 = AP_F4((data2__p->velocity).m_Vector)[1];
  fVar3 = AP_F4((data2__p->velocity).m_Vector)[2];
  AP_F4((this->velocity).m_Vector)[0] = fVar4;
  AP_F4((this->velocity).m_Vector)[1] = fVar5;
  AP_F4((this->velocity).m_Vector)[2] = fVar6;
  AP_F4((this->velocity).m_Vector)[3] = fVar7;
  fVar8 = fVar9 / SQRT(fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6);
  AP_F4((this->velocity).m_Vector)[0] = fVar4 * fVar8;
  AP_F4((this->velocity).m_Vector)[1] = fVar5 * fVar8;
  AP_F4((this->velocity).m_Vector)[2] = fVar6 * fVar8;
  AP_F4((this->velocity).m_Vector)[3] = fVar7 * fVar8;
  fVar1 = SQRT(fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6) * (1.0f - frac) +
          SQRT(fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3) * frac;
  AP_F4((this->velocity).m_Vector)[0] = fVar4 * fVar8 * fVar1;
  AP_F4((this->velocity).m_Vector)[1] = fVar5 * fVar8 * fVar1;
  AP_F4((this->velocity).m_Vector)[2] = fVar6 * fVar8 * fVar1;
  AP_F4((this->velocity).m_Vector)[3] = fVar7 * fVar7;
  fVar4 = AP_F4((data1__p->AM).m_Vector)[0];
  fVar5 = AP_F4((data1__p->AM).m_Vector)[1];
  fVar6 = AP_F4((data1__p->AM).m_Vector)[2];
  fVar7 = AP_F4((data1__p->AM).m_Vector)[3];
  fVar1 = AP_F4((data2__p->AM).m_Vector)[0];
  fVar2 = AP_F4((data2__p->AM).m_Vector)[1];
  fVar3 = AP_F4((data2__p->AM).m_Vector)[2];
  AP_F4((this->AM).m_Vector)[0] = fVar4;
  AP_F4((this->AM).m_Vector)[1] = fVar5;
  AP_F4((this->AM).m_Vector)[2] = fVar6;
  AP_F4((this->AM).m_Vector)[3] = fVar7;
  fVar9 = fVar9 / SQRT(fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6);
  AP_F4((this->AM).m_Vector)[0] = fVar4 * fVar9;
  AP_F4((this->AM).m_Vector)[1] = fVar5 * fVar9;
  AP_F4((this->AM).m_Vector)[2] = fVar6 * fVar9;
  AP_F4((this->AM).m_Vector)[3] = fVar7 * fVar9;
  fVar1 = SQRT(fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6) * (1.0f - frac) +
          SQRT(fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3) * frac;
  AP_F4((this->AM).m_Vector)[0] = fVar4 * fVar9 * fVar1;
  AP_F4((this->AM).m_Vector)[1] = fVar5 * fVar9 * fVar1;
  AP_F4((this->AM).m_Vector)[2] = fVar6 * fVar9 * fVar1;
  AP_F4((this->AM).m_Vector)[3] = fVar7 * fVar7;
  return;
}

