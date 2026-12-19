// STATUS: PORTED untested: 0x29a3a8 0x29a428 0x29a5f0(PS2 crashed on every input; compared line by line with the asm 2026-12-12) 0x29b290(PS2 FPU specials)
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/CChaseCameraLookAround.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CChaseCameraLookAround.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <new>
#include <string.h>
#include <math.h>
#include "vu0_math.h"

// Contained objects live in raw buffers (CContainedNonHamsterObject).
static inline CVehicleChaseCamera *la_chase(CChaseCamera_LookAround *t) { return reinterpret_cast<CVehicleChaseCamera *>(&t->m_chaseCamera); }
static inline CCatchUp_MAv4_ *la_theta(CChaseCamera_LookAround *t) { return reinterpret_cast<CCatchUp_MAv4_ *>(&t->m_thetaCatchUp); }
static inline CCatchUp_float_ *la_periscope(CChaseCamera_LookAround *t) { return reinterpret_cast<CCatchUp_float_ *>(&t->m_periscope); }
static inline CLookAround *la_look(CChaseCamera_LookAround *t) { return reinterpret_cast<CLookAround *>(&t->m_lookaround); }
static inline CCameraCollision *la_coll(CChaseCamera_LookAround *t) { return reinterpret_cast<CCameraCollision *>(&t->m_cCollision); }
// VU0: (v.xyz, 0) * rsqrt(x*x + y*y + z*z)
static inline void la_axis(const float *vin, float *out) {
	// PS2 copies the axis with vadd.xyz vf0+v first (-0 -> +0; asm 0x29a760, 0x29a8a0, 0x29a8c0)
	const float v[3] = {vu0_add(0.0f, vin[0]), vu0_add(0.0f, vin[1]), vu0_add(0.0f, vin[2])};
	float s = (v[0] * v[0] + v[1] * v[1]) + v[2] * v[2];
	float q = 1.0f / sqrtf(fabsf(s));
	out[0] = v[0] * q;
	out[1] = v[1] * q;
	out[2] = v[2] * q;
	out[3] = 0.0f * q;
}
// VU0 vmulax/vmadday/vmaddaz/vmaddw: m * v
static inline void la_mulv(struct MAm4 &m, const float *v, float *out) {
	const float *c0 = AP_F4(m.m_Matrix.col[0]), *c1 = AP_F4(m.m_Matrix.col[1]);
	const float *c2 = AP_F4(m.m_Matrix.col[2]), *c3 = AP_F4(m.m_Matrix.col[3]);
	float r[4];
	for (int l = 0; l < 4; l++)
		r[l] = ((c0[l] * v[0] + c1[l] * v[1]) + c2[l] * v[2]) + c3[l] * v[3];
	memcpy(out, r, 16);
}

// 0x29a3a8 CChaseCamera_LookAround::~CChaseCamera_LookAround
CChaseCamera_LookAround::~CChaseCamera_LookAround() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
	// PS2 vtable store has no PC equivalent.
	void_hamster__SHamsterDelete d;
	d(this->m_piInputMap.m_pPointer);
	// PS2: virtual destructor (vtable[1], flag 2) of the contained CVehicleChaseCamera.
	la_chase(this)->~CVehicleChaseCamera();
}

// 0x29a428 CChaseCamera_LookAround::Initialise
struct IVehicleCamera *CChaseCamera_LookAround::Initialise(struct CAutoPtr_const_ICharacter_int_ piCharacter, GAMEPAD_ID ePadID, float fRotation) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_IVehicle_int_ piConstVehicle;
	// void *place;
	// MAreal y;
	// MAreal x;
	// struct MAv2 result;
	// creator_function_return_type p;
	this->m_piCharacter.m_pPointer = piCharacter.m_pPointer;
	struct CAutoPtr_const_IVehicle_int_ piInterest = piCharacter.m_pPointer->GetVehicle__c();   // vtable[71]
	struct MAm4 vehicleMatrix = static_cast<IMovingObject *>(piInterest.m_pPointer)->GetMatrix();
	PHobject *ignore = static_cast<IHandlingInternal *>(piInterest.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	CCatchUp_MAv4_ *theta = la_theta(this);
	theta->m_target.m_Vector = vehicleMatrix.m_Matrix.col[2];
	theta->m_value.m_Vector = vehicleMatrix.m_Matrix.col[2];
	theta->m_fFactor = BITCAST(float, 0x3d06594bu);
	CCatchUp_float_ *periscope = la_periscope(this);
	periscope->m_fFactor = BITCAST(float, 0x3c088889u);
	this->m_peridebounce = 0.0f;
	periscope->m_value = 0.0f;
	periscope->m_target = 0.0f;
	this->m_ignore = ignore;
	CVehicleChaseCamera *chase = new ((void *)&this->m_chaseCamera) CVehicleChaseCamera(CAutoPtr_IVehicle_int_{piInterest.m_pPointer});
	struct MAm4 &rmatCamera = chase->GetMatrix();
	float fDistance = chase->m_settings.defaultSettings.fDistance;
	float fLookAt = chase->m_settings.defaultSettings.fLookAtOffset;
	new ((void *)&this->m_cCollision) CCameraCollision(rmatCamera, sqrtf(fDistance * fDistance + fLookAt * fLookAt));
	if ((int)ePadID == -1) {
		this->m_piInputMap.m_pPointer = nullptr;
	} else {
		IRegisterInputMap *map = (IRegisterInputMap *)hamster__CreateObject(EFactoryType_InputMap);
		hamster__GetFactoryName(EFactoryType_InputMap);
		this->m_piInputMap.m_pPointer = map;
		map->Initialise(ePadID, EFactoryType_InputMap_ChaseCamera);
	}
	this->m_fRotationPerFrame = fRotation;
	this->m_fShootBlendH = 0.0f;
	this->m_fShootBlendV = 0.0f;
	this->m_fRotation = (float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * -fRotation;
	new ((void *)&this->m_lookaround) CLookAround(this->m_piInputMap.m_pPointer);
	return static_cast<IVehicleCamera *>(this);
}

// 0x29a5f0 CChaseCamera_LookAround::Step
void CChaseCamera_LookAround::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m;
	// struct sGetCameraRotationOffset msg;
	// struct MAq QR1;
	// struct MAm4 rotate;
	// struct MAm4 matCam;
	// bool periscopevalid;
	// int periscopevalidcounter;
	// struct MAv4 vecVehi;
	// struct MAv4 vecChar;
	// struct MAv4 vecTarget;
	// struct MAm4 matOld;
	// float fDist;
	// struct IVehicle *p;
	// struct IVehicle *from;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal halfTheta;
	// MAreal x;
	// int128_t vec1;
	// float result;
	// struct MAm4 result;
	// struct MAm4 rotateHE;
	// MAreal theta;
	// struct PHLineCollisionResult collision_result;
	// struct PHLineCollisionParameters params;
	// struct MAv4 chasepos;
	// struct MAv4 forward;
	// MAreal vspeed;
	// MAreal vmul;
	// MAreal target;
	// MAreal result;
	// struct MAv3 dummy;
	// struct STerrainInformation *pResult;
	// MAreal fT;
	// MAreal testval;
	// MAreal maxheight;
	// MAreal s;
	// float suspense[8];
	// MAreal y;
	// struct MAv2 result;
	// Hand-written from the asm (0x29a5f0).
	float rot = this->m_fRotation - this->m_fRotationPerFrame;
	this->m_fRotation = rot;
	if (rot < 0.0f)
		this->m_fRotation = rot + BITCAST(float, 0x40c90fdbu);   // 2 pi
	IRegisterInputMap *map = this->m_piInputMap.m_pPointer;
	if (map != nullptr) {
		map->Step();
		map = this->m_piInputMap.m_pPointer;
	}
	la_look(this)->Step(map);
	CVehicleChaseCamera *chase = la_chase(this);
	struct MAm4 m = static_cast<IMovingObject *>(chase->m_piInterest.m_pPointer)->GetMatrix();
	if (-1.0f < AP_F4(m.m_Matrix.col[1])[1]) {
		CCatchUp_MAv4_ *theta = la_theta(this);
		float factor = theta->m_fFactor;
		float *value = AP_F4(theta->m_value.m_Vector);
		const float *target = AP_F4(m.m_Matrix.col[2]);
		float nv[4];
		for (int l = 0; l < 4; l++)
			nv[l] = value[l] - (value[l] - target[l]) * factor;
		theta->m_target.m_Vector = m.m_Matrix.col[2];
		memcpy(value, nv, 16);
	}
	struct sGetCameraRotationOffset msg;
	msg.data.Hoffset = 0.0f;
	msg.data.Eoffset = 0.0f;
	msg.msgid = eMsgGetCameraRotationOffset;
	AP_SET4(msg.data.LAPoffset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	chase->m_piInterest.m_pPointer->SendVehicleMessage(*(IVehicleMessage *)&msg);   // vtable[24]
	float half = (la_look(this)->m_fHeading.m_value.m_fAngle + this->m_fRotation) * 0.5f;
	float axis[4];
	la_axis(AP_F4(m.m_Matrix.col[1]), axis);
	struct MAq QR1;
	{
		float sn = vu0_sin(half), cs = vu0_cos(half);
		AP_SET4(QR1.m_Quaternion, axis[0] * sn, axis[1] * sn, axis[2] * sn, cs);
	}
	struct MAv3 zero;
	AP_SET4(zero.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	struct MAm4 rotate;
	rotate.initFromQandV3(QR1, zero);
	struct MAv4 heading;
	la_mulv(rotate, AP_F4(la_theta(this)->m_value.m_Vector), AP_F4(heading.m_Vector));
	chase->SetHeading(heading);
	chase->Step();
	struct MAm4 matCam = chase->GetMatrix();
	if (BITCAST(float, 0x3727c5acu) < fabsf(msg.data.Eoffset) || BITCAST(float, 0x3727c5acu) < fabsf(msg.data.Hoffset)) {
		float n1[4], n0[4], q1[4], q2[4];
		la_axis(AP_F4(m.m_Matrix.col[1]), n1);
		la_axis(AP_F4(m.m_Matrix.col[0]), n0);
		float h = msg.data.Hoffset * 0.5f;
		float sh = vu0_sin(h), ch = vu0_cos(h);
		float e = msg.data.Eoffset * 0.5f;
		float se = vu0_sin(e), ce = vu0_cos(e);
		for (int l = 0; l < 3; l++) {
			q1[l] = n1[l] * sh;
			q2[l] = n0[l] * se;
		}
		q1[3] = ch;
		q2[3] = ce;
		struct MAq q;
		float *qq = AP_F4(q.m_Quaternion);
		float cr[3] = {q1[1] * q2[2] - q1[2] * q2[1], q1[2] * q2[0] - q1[0] * q2[2], q1[0] * q2[1] - q1[1] * q2[0]};
		for (int l = 0; l < 3; l++)
			qq[l] = (q2[l] * q1[3] + q1[l] * q2[3]) + cr[l];
		qq[3] = q1[3] * q2[3] - ((q1[0] * q2[0] + q1[1] * q2[1]) + q1[2] * q2[2]);
		struct MAm4 M2;
		M2.initFromQandV3(q, zero);
		float oldPos[4];
		memcpy(oldPos, AP_F4(matCam.m_Matrix.col[3]), 16);
		AP_SET4(matCam.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		matCam = M2 * matCam;
		struct MAm4 V = static_cast<IMovingObject *>(chase->m_piInterest.m_pPointer)->GetMatrix();
		float lap[4], P[4], d[4], r[4];
		memcpy(lap, AP_F4(msg.data.LAPoffset.m_Vector), 16);
		for (int l = 0; l < 3; l++)
			lap[l] = vu0_add(0.0f, lap[l]);   // vadd.xyz vf0+ (asm 0x29aa50)
		lap[3] = 1.0f;
		la_mulv(V, lap, P);
		P[3] = 1.0f;
		for (int l = 0; l < 4; l++)
			d[l] = oldPos[l] - P[l];
		la_mulv(M2, d, r);
		float *c3 = AP_F4(matCam.m_Matrix.col[3]);
		for (int l = 0; l < 4; l++)
			c3[l] = r[l] + P[l];
	}
	CChaseCamera_LookAround__Step__periscopevalidcounter = CChaseCamera_LookAround__Step__periscopevalidcounter + 1;
	if (!(CChaseCamera_LookAround__Step__periscopevalidcounter < 10)) {
		struct PHLineCollisionParameters params;
		AP_SET4(params.direction.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		params.length = 6.0f;
		params.lineCheck = 2;
		params.exclude = this->m_ignore;
		CChaseCamera_LookAround__Step__periscopevalidcounter = 0;
		struct MAm4 vm = static_cast<IMovingObject *>(chase->m_piInterest.m_pPointer)->GetMatrix();
		const float *vp = AP_F4(vm.m_Matrix.col[3]);
		AP_SET4(params.point.m_Vector, vu0_add(0.0f, vp[0]), vu0_add(0.0f, vp[1]), vu0_add(0.0f, vp[2]), 0.0f);   // vadd.xyz vf0+ (asm 0x29ab48)
		struct PHLineCollisionResult results[6];
		phLineCollision(g_physics_engine, &params, results, 6, BITCAST(float, 0x3e4ccccdu), nullptr, nullptr, 4);
		CChaseCamera_LookAround__Step__periscopevalid = !(results[0].result == 2);
	}
	CCatchUp_float_ *periscope = la_periscope(this);
	if (!CChaseCamera_LookAround__Step__periscopevalid) {
		float v = periscope->m_value;
		periscope->m_target = 0.0f;
		periscope->m_value = v - v * periscope->m_fFactor;
	} else {
		IVehicle *interest = chase->m_piInterest.m_pPointer;
		float target = 0.0f;
		struct MAv4 chasepos = static_cast<IMovingObject *>(interest)->GetPosition();
		struct MAv4 velocity = static_cast<IMovingObject *>(interest)->GetVelocity();
		float vel[4];
		memcpy(vel, AP_F4(velocity.m_Vector), 16);
		for (int l = 0; l < 3; l++)
			vel[l] = vu0_add(0.0f, vel[l]);   // vadd.xyz vf0+ (asm 0x29abf0)
		vel[3] = 0.0f;
		float speed = sqrtf(fabsf((vel[0] * vel[0] + vel[1] * vel[1]) + vel[2] * vel[2]));
		if (5.0f < speed) {
			float ahead = speed * BITCAST(float, 0x3c83126fu);   // 0.016
			float inv = 1.0f / sqrtf(fabsf((vel[0] * vel[0] + vel[1] * vel[1]) + vel[2] * vel[2]));
			ahead = ahead * 60.0f;
			const float *cp = AP_F4(chasepos.m_Vector);
			struct MAv4 forward;
			AP_SET4(forward.m_Vector, cp[0] + (vel[0] * inv) * ahead, cp[1] + (vel[1] * inv) * ahead, cp[2] + (vel[2] * inv) * ahead, 1.0f);
			struct STerrainInformation *pResult;
			((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainInformation(forward, pResult);
			float above = 0.0f;
			if (pResult->MaterialIndex != 0xffffffffu)
				above = AP_F4(forward.m_Vector)[1] - pResult->fHeight;
			float limit = 1.0f;
			if (cp[1] < pResult->fHeight) {
				limit = BITCAST(float, 0x3fb33333u);   // 1.4
			} else {
				if (BITCAST(float, 0x3f7f7ceeu) < fabsf(AP_F4(pResult->v4Normal.m_Vector)[1]))
					above = 0.0f;
				if (6.0f < above)
					above = 0.0f;
			}
			const float k08 = BITCAST(float, 0x3f4ccccdu);
			if (k08 < above) {
				float susp[8];
				memset(susp, 0, 0x20);
				interest->GetHandling().m_pPointer->GetWheelSuspensionCompressions(susp);
				const float k001 = BITCAST(float, 0x3c23d70au);
				if (k001 <= susp[0] || k001 <= susp[1] || k001 <= susp[2] || k001 <= susp[3]) {
					above = above - k08;
					if (limit < above)
						above = limit;
					target = above;
				}
			}
		}
		float v = periscope->m_value;
		periscope->m_target = target;
		periscope->m_value = v - (v - target) * periscope->m_fFactor;
	}
	ICharacter *character = this->m_piCharacter.m_pPointer;
	if (character->IsWeaponDrawn() || this->m_piCharacter.m_pPointer->IsWeaponRequested()) {
		float v = this->m_fShootBlendV, hb = this->m_fShootBlendH;
		const float k08 = BITCAST(float, 0x3f4ccccdu);
		this->m_fShootBlendV = v + (k08 - v) * BITCAST(float, 0x3c75c28fu);
		this->m_fShootBlendH = hb + (k08 - hb) * BITCAST(float, 0x3ca3d70au);
	} else {
		float hb = this->m_fShootBlendH, v = this->m_fShootBlendV;
		this->m_fShootBlendH = hb + -hb * BITCAST(float, 0x3ca3d70au);
		this->m_fShootBlendV = v + -v * BITCAST(float, 0x3c75c28fu);
	}
	struct MAv4 vehiclePos = static_cast<IMovingObject *>(this->m_piCharacter.m_pPointer->GetVehicle__c().m_pPointer)->GetPosition();
	struct MAv4 shootPos = this->m_piCharacter.m_pPointer->GetShootPosition(1.0f);
	struct CAutoPtr_const_IVehicleSpecification_int_ spec = this->m_piCharacter.m_pPointer->GetVehicle__c().m_pPointer->GetSpecification();
	if (static_cast<CVehicleSpecification *>(spec.m_pPointer)->GetHandlingType() != (EFactoryType)0x13e) {
		float *c3 = AP_F4(matCam.m_Matrix.col[3]);
		const float *sp4 = AP_F4(shootPos.m_Vector), *vp4 = AP_F4(vehiclePos.m_Vector);
		c3[0] = c3[0] + (sp4[0] - vp4[0]) * this->m_fShootBlendH;
		c3[2] = c3[2] + (sp4[2] - vp4[2]) * this->m_fShootBlendH;
	}
	float fd = chase->m_settings.defaultSettings.fDistance, fl = chase->m_settings.defaultSettings.fLookAtOffset;
	float interestDist = sqrtf(fd * fd + fl * fl);
	float poi = chase->GetPOIAdjust();
	interestDist = interestDist * poi;
	const float *col2 = AP_F4(matCam.m_Matrix.col[2]), *col3 = AP_F4(matCam.m_Matrix.col[3]);
	struct MAv4 base;
	float *b = AP_F4(base.m_Vector);
	for (int l = 0; l < 4; l++)
		b[l] = col3[l] - col2[l] * interestDist;
	b[1] = b[1] + la_periscope(this)->m_value;
	struct MAm4 forced = matCam;
	fd = chase->m_settings.defaultSettings.fDistance;
	fl = chase->m_settings.defaultSettings.fLookAtOffset;
	float ignoreRadius = chase->m_settings.defaultSettings.fIgnoreRadius;
	float fDist;
	la_coll(this)->Step(matCam, sqrtf(fd * fd + fl * fl), this->m_ignore, ignoreRadius, &fDist, nullptr, false);
	if (fDist < 0.5f)
		fDist = 0.5f;
	{
		const float *fc2 = AP_F4(forced.m_Matrix.col[2]);
		float *fc3 = AP_F4(forced.m_Matrix.col[3]);
		for (int l = 0; l < 4; l++)
			fc3[l] = b[l] + fc2[l] * fDist;
	}
	la_coll(this)->ForceCameraMatrix(forced, base);
	if (la_look(this)->m_bSwitch) {
		struct MAv4 vel = static_cast<IMovingObject *>(chase->m_piInterest.m_pPointer)->GetVelocity();
		la_coll(this)->ResetPrevious(vel);
	}
}

// 0x29b208 CChaseCamera_LookAround::GetMatrix
struct MAm4 CChaseCamera_LookAround::GetMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 result;
	struct MAm4 &chaseMatrix = la_chase(this)->GetMatrix();
	struct MAm4 result = chaseMatrix;
	la_coll(this)->AdjustMatrix(result);
	return result;
}

// 0x29b290 CChaseCamera_LookAround::Draw
void CChaseCamera_LookAround::Draw(struct SCameraDrawData &rCameraDraw) {
	auto *rCameraDraw__p = &rCameraDraw;
  MAreal MVar1;
  
  ((CCameraCollision *)((CCameraCollision *)&this->m_cCollision))->CCameraCollision::Draw(*(rCameraDraw__p));
  MVar1 = ((CVehicleChaseCamera *)((CVehicleChaseCamera *)&this->m_chaseCamera))->CVehicleChaseCamera::GetFOVAdjust();
  rCameraDraw__p->fov = rCameraDraw__p->fov + MVar1;
  return;
}

