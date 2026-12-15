// STATUS: PORTED untested: 0x2cd948(MsgBikePickUp: PS2 crashes on every random input) 0x2d0ff8(NormalBikePhysics: 54 of 100000 trials PASS) 0x2d40d8(CrashedBikePhysics: no trial survives) 0x2ce8e8(Step: 10 trials PASS at 50000) 0x2cf580(StepSfx: 13 trials PASS at 40000) 0x2d4f98 0x2d5970 0x2d5a00 0x3d0f08(PS2 crashes on random input) tester gaps: 0x2ce5f0 SaveCreationData (bytes 0xe-0xf of the position record are header padding the PS2 copy loop fills with the upper half of its m_body pointer); 0x2cd160 Initialise (a random handlingoffset points out of pData into another object) | asm-reviewed line by line 2026-12-12: 0x2cd948 0x2d40d8 0x2d4f98 0x2d5970 0x2d5a00 0x3d0f08
// note (retest 2026-12-11, ticked per policy): SaveCreationData padding bytes 0xe-0xf hold the upper half of a 64-bit pointer on PC; RestoreReplaySnapshot 1 garbage trial
// note (retest 2026-12-14, classified): SendManipulationPacket 0x2ce200 1/40 = VehicleCannotBurnout returns a random tweak byte (2..255): the PS2 caller tests byte != 1, a PC bool tests != 0; same for real 0/1 data
// bucket: broken   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Bike/CBikeHandling.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Bike/CBikeHandling.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x2cd0a8 CBikeHandling::~CBikeHandling
CBikeHandling::~CBikeHandling() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;


  phObjectKill((PHbaseObj *)this->m_body);

  return;
}

// 0x2cd160 CBikeHandling::Initialise
bool CBikeHandling::Initialise(void *pData, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sPhysicsObjectPositionCreationState *pPPData;
	// struct sPhysicsObjectVelocityCreationState *pVPData;
	// struct sBikeCreationData nCData;
	// struct sPhysicsObjectPositionCreationState nPPData;
	// struct sPhysicsObjectVelocityCreationState nVPData;
	// struct MAv4 linearVel;
	// struct MAm4 where;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// MAreal w;
	// uint128_t t1;
	// uint128_t t2;
	// long long dummy;
	// PHobject *pObj;
	// struct MAq Q;
	// struct MAv3 P;
	// MAreal result;
	this->m_piSpecification.m_pPointer = piSpecification.m_pPointer;
	this->m_piVehicleInternal.m_pPointer = nullptr;
	// pData: sVehicleDataHeader; the bike record is at handlingoffset (0xffff: none), followed by the
	// position and (hasvelocity) velocity records, each sized by its own `size` byte.
	struct sVehicleDataHeader *hdr = (struct sVehicleDataHeader *)pData;
	uint8 *bikeRec = (uint8 *)pData + hdr->handlingoffset;
	if (hdr->handlingoffset == 0xffff) {
		bikeRec = nullptr;
	}
	uint8 *posRec = bikeRec + bikeRec[1];
	uint8 *velRec = posRec + posRec[1];
	struct sBikeCreationData bikeData;
	memset(&bikeData, 0, sizeof bikeData);
	uint8 *bd = (uint8 *)&bikeData;
	bd[0] = 1;      // version
	bd[1] = 0xc;    // size
	bikeData.wheels[0].suspension = 0.0f;
	bikeData.wheels[1].suspension = 0.0f;
	struct sPhysicsObjectPositionCreationState posState;
	memset(&posState, 0, sizeof posState);
	posState.version = 1;
	posState.size = 0x24;
	posState.position[3] = 1.0f;
	posState.orientation[3] = 1.0f;
	struct sPhysicsObjectVelocityCreationState velState;
	memset(&velState, 0, sizeof velState);
	velState.version = 1;
	velState.size = 0x24;
	memcpy(&bikeData, bikeRec, bikeRec[1] < 0xd ? bikeRec[1] : 0xc);
	memcpy(&posState, posRec, posRec[1] < 0x25 ? posRec[1] : 0x24);
	uint32 word0;
	memcpy(&word0, &bikeData, 4);
	if ((word0 & 0x10000u) != 0) {   // hasvelocity
		memcpy(&velState, velRec, velRec[1] < 0x25 ? velRec[1] : 0x24);
	}
	const float *pp = posState.position, *po = posState.orientation;
	struct MAv4 position;
	AP_SET4(position.m_Vector, pp[0], pp[1], pp[2], pp[3]);
	struct MAq orientation;
	AP_SET4(orientation.m_Quaternion, po[0], 0.0f + po[1], 0.0f + po[2], 1.0f * po[3]);
	if (!this->CoreInitialise(position, orientation, piSpecification)) {
		return false;
	}
	struct MAv3 pos3;
	AP_SET4(pos3.m_Vector, pp[0], pp[1], pp[2], 0.0f);
	struct MAq ori;
	AP_SET4(ori.m_Quaternion, po[0], 0.0f + po[1], 0.0f + po[2], 1.0f * po[3]);
	phObjectPositionAndOrientationSet((PHbaseObj *)this->m_body, &pos3, &ori);
	velState.Set(this->m_body);
	for (int i = 0; i < 2; i++) {
		this->m_theWheels[i].susCompression = bikeData.wheels[i].suspension;
		this->m_theWheels[i].prevSusCompression = bikeData.wheels[i].suspension;
	}
	struct MAv3 v = {};   // written by the callee; zeroed so a mocked callee reads the same on both sides
	phObjectGetVelocity(this->m_body, &v);
	AP_F4(v.m_Vector)[3] = 0.0f;
	memcpy(&this->m_prevLinearVel, &v, sizeof this->m_prevLinearVel);
	float *transform = phObjectTransform((PHbaseObj *)this->m_body);   // the PS2 copies the whole matrix
	const float *lv = AP_F4(this->m_prevLinearVel.m_Vector);
	float len = sqrtf(((lv[0] * lv[0] + lv[1] * lv[1]) + lv[2] * lv[2]) + lv[3] * lv[3]);
	this->m_forwardVel = ((lv[0] * transform[8] + lv[1] * transform[9]) + lv[2] * transform[10]) + lv[3] * transform[11];
	if (2.0f < len) {
		this->m_movestate = (eBikeMovementState)0;
		this->m_state = (eBikeState)0;
	}
	return true;
}

// Inlined: m_animFinalOrientation = m_animFinalOrientation * (rotation of `angle`, a VU0 sin/cos half angle,
// about the local z axis).
static void CBikeRotateFinal(CBikeHandling *bike, float angle) {
	// axis (0, 0, 1, 0) normalised (vrsqrt), q = (axis * sin, cos)
	float axis[4] = {0.0f, 0.0f, 1.0f, 0.0f};
	float len2 = (axis[0] * axis[0] + axis[1] * axis[1]) + axis[2] * axis[2];
	float invLen = 1.0f / sqrtf(len2);
	for (int i = 0; i < 4; i++) {
		axis[i] = axis[i] * invLen;
	}
	float sinA = vu0_sin(angle);
	float cosA = vu0_cos(angle);
	float q[4] = {axis[0] * sinA, axis[1] * sinA, axis[2] * sinA, 1.0f * cosA};
	// final = finalOrientation * q (VU0 quaternion product)
	float *f = AP_F4(bike->m_animFinalOrientation.m_Quaternion);
	float a[4] = {f[0], f[1], f[2], f[3]};
	float dot = (a[0] * q[0] + a[1] * q[1]) + a[2] * q[2];
	float cross[3] = {a[1] * q[2] - q[1] * a[2], a[2] * q[0] - q[2] * a[0], a[0] * q[1] - q[0] * a[1]};
	float out[4];
	for (int i = 0; i < 3; i++) {
		out[i] = (q[i] * a[3] + a[i] * q[3]) + cross[i];
	}
	out[3] = a[3] * q[3] - 1.0f * dot;
	AP_SET4(bike->m_animFinalOrientation.m_Quaternion, out[0], out[1], out[2], out[3]);
}

// Inlined in MsgBikeGetOn / MsgBikeGetOff / MsgBikeSetLeanSide (0x2cd4e0, 0x2cd708, 0x2cdfb8): start the
// get-on/off/lean animation from the current pose; the final orientation is the current one rotated by
// `angle` (a VU0 sin/cos half angle) about the bike's local z axis.
static void CBikeAnimStart(CBikeHandling *bike, float duration, float defaultTime, float angle) {
	float fraction = bike->GetUpdateFraction();   // vtable[34]
	bike->m_animTimer = 1.0f - fraction;
	if (0.0f <= duration) {
		bike->m_animTime = duration * BITCAST(float, 0x41c80000u);   // 25
	} else {
		bike->m_animTime = defaultTime;
	}
	bike->m_frontWheelAngleStart = bike->m_frontWheelAngleForAnim;
	float *transform = phObjectTransform((PHbaseObj *)bike->m_body);
	struct MAm4 where;
	memcpy(&where, transform, sizeof where);
	memcpy(&bike->m_animCentre, transform + 12, sizeof bike->m_animCentre);
	bike->m_animStartOrientation = MAq::construct(where);
	struct MAm4 finalWhere = where;
	bike->m_animFinalOrientation = MAq::construct(finalWhere);
	CBikeRotateFinal(bike, angle);
}

// 0x2cd4e0 CBikeHandling::MsgBikeGetOn
void CBikeHandling::MsgBikeGetOn(bool fromLeft, float duration) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 where;
	// struct MAm4 finalWhere;
	// struct MAq rotQ;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal halfTheta;
	// MAreal x;
	// int128_t vec1;
	// float result;
	this->m_state = eBikeGettingOn;
	CBikeAnimStart(this, duration, BITCAST(float, 0x40d55556u), this->m_fromLeft ? BITCAST(float, 0x3dd67750u) : BITCAST(float, 0xbdd67750u));
}

// 0x2cd708 CBikeHandling::MsgBikeGetOff
void CBikeHandling::MsgBikeGetOff(bool fromLeft, float duration) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 where;
	// struct MAm4 finalWhere;
	// struct MAq rotQ;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal halfTheta;
	// MAreal x;
	// int128_t vec1;
	// float result;
	if ((uint32)(this->m_state - eBikeCrashing) < 2u) {   // crashing or crashed
		return;
	}
	this->m_fromLeft = fromLeft;
	this->m_state = (eBikeState)5;
	CBikeAnimStart(this, duration, BITCAST(float, 0x40d55556u), fromLeft ? BITCAST(float, 0xbdd67750u) : BITCAST(float, 0x3dd67750u));
}

// Inlined VU0 helpers of MsgBikePickUp (0x2cd948)
static void CBikeCross(const float a[4], const float b[4], float out[4]) {   // vopmula ACC, a, b; vopmsub out, b, a
	out[0] = a[1] * b[2] - b[1] * a[2];
	out[1] = a[2] * b[0] - b[2] * a[0];
	out[2] = a[0] * b[1] - b[0] * a[1];
}
static float CBikeDot4(const float a[4]) {
	return ((a[0] * a[0] + a[1] * a[1]) + a[2] * a[2]) + a[3] * a[3];
}
static void CBikeScale4(float v[4], float k) {
	for (int i = 0; i < 4; i++) {
		v[i] = v[i] * k;
	}
}
static void CBikeTransformPoint(const struct MAm4 &m, const struct MAv4 &p, float out[4]) {   // vmulax/vmadday/vmaddaz/vmaddw
	const float *c0 = AP_F4(m.m_Matrix.col[0]), *c1 = AP_F4(m.m_Matrix.col[1]);
	const float *c2 = AP_F4(m.m_Matrix.col[2]), *c3 = AP_F4(m.m_Matrix.col[3]);
	const float *v = AP_F4(p.m_Vector);
	for (int i = 0; i < 4; i++) {
		out[i] = ((c0[i] * v[0] + c1[i] * v[1]) + c2[i] * v[2]) + c3[i] * v[3];
	}
}

// 0x2cd948 CBikeHandling::MsgBikePickUp
void CBikeHandling::MsgBikePickUp(bool fromLeft, float duration) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 where;
	// struct MAv4 normDir;
	// struct MAv4 longDir;
	// struct MAv4 latDir;
	// struct MAv4 frontWheelPos;
	// struct MAv4 frontSurfacePoint;
	// PHobject *phitobj;
	// struct MAv4 normalDirection;
	// bool dummy;
	// struct MAv4 rearWheelPos;
	// struct MAv4 rearSurfacePoint;
	// struct MAm4 finalWhere;
	// struct MAq rotQ;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 flat;
	// MAreal result;
	// MAreal dummy;
	// MAreal halfTheta;
	// MAreal x;
	// int128_t vec1;
	// float result;
	// IVehicle vtable[41] IsWheelDetached
	bool frontDetached = this->m_piVehicleInternal.m_pPointer->IsWheelDetached((eWheelIndex)2);
	bool rearDetached = this->m_piVehicleInternal.m_pPointer->IsWheelDetached((eWheelIndex)3);
	if (frontDetached || rearDetached || this->m_bikeIsSunk) {
		return;
	}
	this->GoToSleep(false);
	this->m_fromLeft = fromLeft;
	float fraction = this->GetUpdateFraction();   // vtable[34]
	this->m_animTimer = 1.0f - fraction;
	if (0.0f <= duration) {
		this->m_animTime = duration * BITCAST(float, 0x41c80000u);   // 25
	} else {
		this->m_animTime = BITCAST(float, 0x418c0001u);              // 17.500002
	}
	this->m_frontWheelAngleStart = this->m_frontWheelAngleForAnim;
	this->m_state = eBikeGettingPickedUp;
	float *transform = phObjectTransform((PHbaseObj *)this->m_body);
	struct MAm4 where;
	memcpy(&where, transform, sizeof where);
	memcpy(&this->m_animCentre, transform + 12, sizeof this->m_animCentre);
	this->m_animStartOrientation = MAq::construct(where);
	struct MAv4 frontOffset = this->GetWheelOffset(0);
	struct MAv4 frontWheelPos;
	float fw[4];
	CBikeTransformPoint(where, frontOffset, fw);
	AP_SET4(frontWheelPos.m_Vector, fw[0], fw[1], fw[2], fw[3]);
	bool dummy = false;
	PHobject *phitobj = nullptr;
	int lineCheckType;
	switch ((int)this->m_piVehicleInternal.m_pPointer->GetPhysicsPriority()) {   // IVehicleInteractions vtable[3]; table 0x44bb80
	case 1: case 4: case 6: case 7: case 8:
		lineCheckType = 1;
		break;
	case 5:
		lineCheckType = 0x20;
		break;
	default:
		lineCheckType = 0x100;
		break;
	}
	struct MAv4 normalDirection = {};
	struct MAv4 frontSurfacePoint = {};
	struct MAv4 rearSurfacePoint = {};
	bool frontHit = this->FindSurfaceD3P(where, &frontWheelPos, &normalDirection, &frontSurfacePoint, &phitobj, 0, false,
		&this->m_theWheels[0].surfaceType, dummy, (uint16)lineCheckType);
	struct MAv4 rearOffset = this->GetWheelOffset(1);
	struct MAv4 rearWheelPos;
	float rw[4];
	CBikeTransformPoint(where, rearOffset, rw);
	AP_SET4(rearWheelPos.m_Vector, rw[0], rw[1], rw[2], rw[3]);
	phitobj = nullptr;
	bool rearHit = this->FindSurfaceD3P(where, &rearWheelPos, &normalDirection, &rearSurfacePoint, &phitobj, 1, false,
		&this->m_theWheels[1].surfaceType, dummy, (uint16)lineCheckType);
	float side[4], up[4], dir[4];
	if (frontHit && rearHit) {
		const float *fp = AP_F4(frontSurfacePoint.m_Vector), *rp = AP_F4(rearSurfacePoint.m_Vector);
		for (int i = 0; i < 4; i++) {
			dir[i] = fp[i] - rp[i];
		}
		CBikeScale4(dir, 1.0f / sqrtf(CBikeDot4(dir)));   // rsqrt.s
		float flat[4] = {dir[0] + BITCAST(float, 0x41200000u), 0.0f, dir[2] + 1.0f, dir[3]};   // x + 10, y = 0, z + 1
		CBikeScale4(flat, 1.0f / sqrtf(CBikeDot4(flat)));  // vrsqrt
		float n[4];
		CBikeCross(flat, dir, n);
		n[3] = 0.0f;
		CBikeScale4(n, 1.0f / sqrtf(CBikeDot4(n)));
		if (n[1] < 0.0f) {
			for (int i = 0; i < 3; i++) {
				n[i] = 0.0f - n[i];
			}
			n[3] = (1.0f - n[3]) - 1.0f;
		}
		for (int i = 0; i < 4; i++) {
			up[i] = n[i];
		}
		CBikeCross(up, dir, side);
		side[3] = 0.0f;
		CBikeScale4(side, 1.0f / sqrtf(CBikeDot4(side)));
	} else {
		up[0] = 0.0f; up[1] = 1.0f; up[2] = 0.0f; up[3] = 0.0f;
		const float *col2 = AP_F4(where.m_Matrix.col[2]);
		float c2[4] = {col2[0], col2[1], col2[2], col2[3]};
		CBikeCross(up, c2, side);
		side[3] = 0.0f;
		if (sqrtf(CBikeDot4(side)) < BITCAST(float, 0x3c23d70au)) {   // 0.01
			side[0] = 1.0f; side[1] = 0.0f; side[2] = 0.0f; side[3] = 0.0f;
		} else {
			CBikeScale4(side, 1.0f / sqrtf(CBikeDot4(side)));
		}
		CBikeCross(side, up, dir);
		dir[3] = 0.0f;
	}
	struct MAm4 finalWhere;
	AP_SET4(finalWhere.m_Matrix.col[0], side[0], side[1], side[2], side[3]);
	AP_SET4(finalWhere.m_Matrix.col[1], up[0], up[1], up[2], up[3]);
	AP_SET4(finalWhere.m_Matrix.col[2], dir[0], dir[1], dir[2], dir[3]);
	AP_SET4(finalWhere.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	this->m_animFinalOrientation = MAq::construct(finalWhere);
	CBikeRotateFinal(this, fromLeft ? BITCAST(float, 0xbe060a92u) : BITCAST(float, 0x3e060a92u));
}

// 0x2cdfb8 CBikeHandling::MsgBikeSetLeanSide
void CBikeHandling::MsgBikeSetLeanSide(bool left, float duration) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 where;
	// struct MAm4 finalWhere;
	// struct MAq rotQ;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal halfTheta;
	// MAreal x;
	// int128_t vec1;
	// float result;
	if (this->m_state != (eBikeState)7 || left == this->m_fromLeft) {
		return;
	}
	this->m_fromLeft = left;
	this->m_state = eBikeSettingLeanSide;
	CBikeAnimStart(this, duration, BITCAST(float, 0x41055556u), left ? BITCAST(float, 0xbe860a92u) : BITCAST(float, 0x3e860a92u));
}

// 0x2ce200 CBikeHandling::SendManipulationPacket
void CBikeHandling::SendManipulationPacket(struct SVehicleManipulationPacket &rPacket) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fRWspeed;
	// struct MAv3 LV;
	// MAreal speed;
	// MAreal result;
	// struct MAv3 dummy;
	eBikeState state = this->m_state;
	this->m_brakeIsPressed = rPacket.bBrakeIsPressed;
	bool active = false;
	if (state != eBikeCrashed && state != eBikeGettingPickedUp && state != eBikeCrashing) {
		active = state != eBikeSettingLeanSide;
	}
	if (!active) {
		this->m_throttle = 0.0f;   // beqzl delay slot
		this->m_accelInputRaw = 0.0f;
		this->m_steerInputRaw = 0.0f;
		this->m_handBrakeInput = false;
		this->m_burnOutInput = false;
		this->m_fBurnOutInput = 0.0f;
		this->m_leanFBInput = 0.0f;
		this->m_accelRamp = 0.0f;
		this->m_steerInput = 0.0f;
		this->m_steerInputSlow = 0.0f;
		return;
	}
	if (!this->m_bNitro && rPacket.bNitro) {
		this->m_NitroRampTime = 1.0f;
	}
	this->m_bNitro = rPacket.bNitro;
	float thrust = rPacket.fThrust;
	this->m_accelInputRaw = thrust;
	if (1.0f < thrust) {
		this->m_accelInputRaw = 1.0f;
	} else if (thrust < -1.0f) {
		this->m_accelInputRaw = -1.0f;
	}
	float steer = rPacket.fSteerValue;
	this->m_steerInputRaw = steer;
	if (1.0f < steer) {
		this->m_steerInputRaw = 1.0f;
	} else if (steer < -1.0f) {
		this->m_steerInputRaw = -1.0f;
	}
	this->m_handBrakeInput = rPacket.bHandbrake;
	if (rPacket.bHandbrake) {
		this->m_accelInputRaw = 0.0f;
	}
	this->m_fBurnOutInput = rPacket.fBurnout;
	if ((int)this->m_piVehicleInternal.m_pPointer->GetPhysicsPriority() == 1 &&                     // IVehicleInteractions vtable[3]
		!((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->VehicleCannotBurnout() &&
		!this->IsReversing()) {
		MAreal fRWspeed = this->GetRearWheelSpeed();
		struct MAv3 LV = {};   // written by the callee; zeroed so a mocked callee reads the same on both sides
		phObjectGetVelocity(this->m_body, &LV);
		const float *lv = AP_F4(LV.m_Vector);
		MAreal speed = sqrtf((lv[0] * lv[0] + lv[1] * lv[1]) + lv[2] * lv[2]);
		this->m_accelInputRaw = ComputeWheelspin(this->m_accelInputRaw, fRWspeed, speed, this->m_fBurnOutInput);
		if (this->m_fBurnOutInput < rPacket.fBurnout) {
			this->m_fBurnOutInput = rPacket.fBurnout;
		}
	}
	if (this->m_state == 0) {
		this->m_burnOutInput = 0.0f < this->m_fBurnOutInput;
	} else {
		this->m_burnOutInput = false;
	}
	float lean = rPacket.fLeanFB;
	this->m_leanFBInput = lean;
	if (1.0f < lean) {
		this->m_leanFBInput = 1.0f;
	} else if (lean < -1.0f) {
		this->m_leanFBInput = -1.0f;
	}
}

// 0x2ce498 CBikeHandling::GetCreationDataSize
size_t CBikeHandling::GetCreationDataSize() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// struct sPhysicsObjectVelocityCreationState caraux;
	// PHobject *pObj;
	// struct MAv3 V;
	// struct MAv3 AV;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
  OBobject *pObj;
  size_t size;
  MAv3 AV = {};   // the callees write these; zeroed so a mocked callee reads the same on both sides
  MAv3 V = {};
  
  pObj = this->m_body;
  phObjectGetAngularVelocity(pObj,&AV);
  phObjectGetVelocity(pObj,&V);
  if ((0.015625f <= AP_F4(V.m_Vector)[0] * AP_F4(V.m_Vector)[0] + AP_F4(V.m_Vector)[1] * AP_F4(V.m_Vector)[1] + AP_F4(V.m_Vector)[2] * AP_F4(V.m_Vector)[2] + 0.0f) || (size = 0x30, 0.015625f <= AP_F4(AV.m_Vector)[0] * AP_F4(AV.m_Vector)[0] + AP_F4(AV.m_Vector)[1] * AP_F4(AV.m_Vector)[1] + AP_F4(AV.m_Vector)[2] * AP_F4(AV.m_Vector)[2] + 0.0f)) {
    size = 0x54;
  }
  return size;
}

// 0x2ce5f0 CBikeHandling::SaveCreationData
void CBikeHandling::SaveCreationData(void *pData, struct sVehicleDataHeader &hdr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sPhysicsObjectVelocityCreationState caraux;
	// void *place;
	// PHobject *pObj;
	// struct MAq ori;
	// struct MAv3 pos;
	// struct MAv3 V;
	// struct MAv3 AV;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// A serialised record: sBikeCreationData, then sPhysicsObjectPositionCreationState at +0xc, then (moving
	// only) sPhysicsObjectVelocityCreationState at +0x30. These structs have the same layout on the PS2 and PC.
	uint8 *place = (uint8 *)pData;
	struct sBikeCreationData *bike = (struct sBikeCreationData *)place;
	memset(bike, 0xcd, 0xc);
	place[1] = 0xc;    // size
	place[0] = 1;      // version
	uint32 word0;
	memcpy(&word0, place, 4);
	word0 &= 0xffffu;  // lhu/sw: hasvelocity = 0, pad16 = 0
	memcpy(place, &word0, 4);
	for (int i = 0; i < 2; i++) {
		bike->wheels[i].suspension = 0.0f;
	}
	// The PS2 copy loop runs 8 times (source stride sizeof(sBikeWheel)), past wheels[2]. Its words 3..7 are
	// overwritten below; of word 2 (PS2 this+0x60 = m_body) only bytes 2-3 survive, as the position record's
	// header padding.
	bike->wheels[0].suspension = this->m_theWheels[0].susCompression;
	bike->wheels[1].suspension = this->m_theWheels[1].susCompression;
	uint32 bodyBits = (uint32)(uintptr_t)this->m_body;
	memcpy(place + 0xc, &bodyBits, 4);
	struct sPhysicsObjectPositionCreationState *posState = (struct sPhysicsObjectPositionCreationState *)(place + 0xc);
	posState->orientation[3] = 1.0f;
	posState->position[3] = 1.0f;
	posState->size = 0x24;
	posState->version = 1;
	posState->position[2] = 0.0f;
	posState->position[1] = 0.0f;
	posState->position[0] = 0.0f;
	posState->orientation[2] = 0.0f;
	posState->orientation[1] = 0.0f;
	posState->orientation[0] = 0.0f;
	struct sPhysicsObjectVelocityCreationState caraux;
	memset(&caraux, 0, sizeof caraux);   // bytes 2-3 are never written on the PS2 (stack)
	caraux.version = 1;
	caraux.size = 0x24;
	PHobject *pObj = this->m_body;
	float *pos = phObjectPosition((PHbaseObj *)pObj);
	float px = pos[0], py = pos[1], pz = pos[2];
	float *ori = phObjectOrientation(pObj);
	float o0 = ori[0], o1 = ori[1], o2 = ori[2], o3 = ori[3];
	posState->position[0] = px;
	posState->position[1] = py;
	posState->position[2] = pz;
	posState->orientation[0] = o0;
	posState->orientation[1] = o1;
	posState->orientation[2] = o2;
	posState->orientation[3] = o3;
	pObj = this->m_body;
	struct MAv3 AV = {};   // written by the callees; zeroed so a mocked callee reads the same on both sides
	struct MAv3 V = {};
	phObjectGetAngularVelocity(pObj, &AV);
	phObjectGetVelocity(pObj, &V);
	const float *v = AP_F4(V.m_Vector);
	const float *av = AP_F4(AV.m_Vector);
	caraux.velocity[0] = v[0];
	caraux.velocity[1] = v[1];
	caraux.velocity[2] = v[2];
	caraux.angvel[0] = av[0];
	caraux.angvel[1] = av[1];
	caraux.angvel[2] = av[2];
	bool moving = BITCAST(float, 0x3c800000u) <= ((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) + 0.0f * 0.0f ||
		BITCAST(float, 0x3c800000u) <= ((av[0] * av[0] + av[1] * av[1]) + av[2] * av[2]) + 0.0f * 0.0f;
	if (moving) {
		memcpy(&word0, place, 4);
		word0 |= 0x10000u;   // hasvelocity
		memcpy(place, &word0, 4);
		memcpy(place + 0x30, &caraux, 0x24);
	}
	hdr.mainphysicsoffset = 0xc;
}

// Inlined in Step (0x2ce8e8)
static float CBikeMin(float a, float b) { return a < b ? a : b; }   // min.s
static float CBikeMax(float a, float b) { return a < b ? b : a; }   // max.s
static void CBikeIdentity(struct MAm4 &m) {   // built with vmr32 from vf0
	AP_SET4(m.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(m.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(m.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
}
// acos approximation (Abramowitz & Stegun 4.4.45), as inlined by the PS2 compiler; sqrt.s takes |x|
static float CBikeAcos(float x) {
	const float c0 = BITCAST(float, 0xbc996e30u), c1 = BITCAST(float, 0x3d981627u);
	const float c2 = BITCAST(float, 0x3e593484u), c3 = BITCAST(float, 0x3fc90da4u);
	const float halfPi = BITCAST(float, 0x3fc90fdbu);
	if (x < 0.0f) {
		float a = -x;
		float r = sqrtf(fabsf(1.0f - a));
		return (((a * c0 + c1) * a - c2) * a + c3) * r - halfPi;
	}
	float r = sqrtf(fabsf(1.0f - x));
	return halfPi - (((x * c0 + c1) * x - c2) * x + c3) * r;
}

// 0x2ce8e8 CBikeHandling::Step
void CBikeHandling::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *params;
	// ELodType lod;
	// struct MAv3 LV;
	// struct MAv3 AV;
	// struct MAm4 temp;
	// struct MAv4 axis;
	// MAreal susmodf;
	// MAreal susmodb;
	// MAreal ang;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal oldval;
	// MAreal halfTheta;
	// MAreal x;
	// int128_t vec1;
	// float result;
	// struct MAm4 result;
	// MAreal newval;
	// MAreal dummy;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// MAreal speed;
	// MAreal bumpyride;
	// MAreal result;
	// struct MAv3 dummy;
	// MAreal y;
	// struct STerrainInformation *pResult;
	// float f1;
	// float f;
	// struct MAv3 vel;
	// float vy;
	const float kTick = BITCAST(float, 0x3c088889u);   // 1/120
	const float kSusEps = BITCAST(float, 0x3727c5acu);  // 1e-5
	const float kBumpEps = BITCAST(float, 0x38d1b717u); // 1e-4
	cVehicleProperties *params = this->GetHandlingProperties();
	struct MAm4 temp = this->GetUninterpolatedMatrix();
	float bored = this->m_bored;
	this->m_m4PreviousMatrix = temp;
	this->m_bored = bored + kTick;
	struct MAv4 pos, axis0;
	memcpy(&pos, &temp.m_Matrix.col[3], sizeof pos);
	memcpy(&axis0, &temp.m_Matrix.col[0], sizeof axis0);
	bool moving = this->m_Rockabye.IsMoving(pos, axis0);
	if (this->TimeToUpdate()) {
		struct MAv3 vel = {}, angVel = {};
		phObjectGetVelocity(this->m_body, &vel);
		phObjectGetAngularVelocity(this->m_body, &angVel);
		bool wake = !(this->m_accelInputRaw == 0.0f) || !(this->m_steerInputRaw == 0.0f) ||
			0.0f < this->m_fBurnOutInput || !(this->m_leanFBInput == 0.0f) || moving;
		if (!wake && this->m_PhysicsState == (ePhysicsState)2) {
			if (phObjectMotionType(this->m_body) != 0x78) {
				wake = true;
			}
		}
		if (!wake) {
			eBikeState st = this->m_state;
			if (st == (eBikeState)3 || st == (eBikeState)4 || st == (eBikeState)5 || st == (eBikeState)6) {
				wake = true;
			}
		}
		if (wake) {
			this->GoToSleep(false);
			this->m_bored = 0.0f;
		} else if (2.0f < this->m_bored) {
			this->GoToSleep(true);
		}
		if ((int)this->m_PhysicsState < 2) {
			this->SavePrevState();
			bool crashed = (this->m_state == (eBikeState)2) || (this->m_state == (eBikeState)1);
			if (!crashed) {
				this->ProcessInput();
				if (this->m_burnOutInput && this->m_forwardVel < BITCAST(float, params->m_TweakVals[0x56].data)) {
					this->m_gearBox.Step(this->m_forwardVel, 1.0f, true, false, this->m_hasEverHadDriver);
				} else {
					bool freeToSpin = this->m_theWheels[1].susCompression <= 0.0f;
					this->m_gearBox.Step(this->m_forwardVel, this->m_throttle, freeToSpin, this->m_handBrakeInput, this->m_hasEverHadDriver);
				}
				this->NormalBikePhysics();
			} else {
				this->ProcessInput();
				this->m_gearBox.Step(this->m_forwardVel, 0.0f, true, false, this->m_hasEverHadDriver);
				this->CrashedBikePhysics();
			}
		}
	}
	ELodType lod = this->m_piVehicleInternal.m_pPointer->HowWereYouDrawn();   // IVehicle vtable[19]
	if ((lod == LT_HIGH || lod == LT_1) && this->m_PhysicsState != (ePhysicsState)2) {
		float axis[4] = {0.0f, 1.0f, 0.0f, 1.0f};
		if (this->m_FFindex != -1) {
			struct SNewVehicleHierarchyMovingPart *parts = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetMovingParts();
			memcpy(axis, AP_F4(parts[this->m_FFindex].m_RotationAxis.m_Vector), sizeof axis);
		}
		float wheelAngle = this->GetWheelAngle();   // vtable[28]
		float t = this->m_fTimeSinceLastUpdate / _13CBikeHandling_m_fUpdateInterval;
		float n[4] = {0.0f + axis[0], 0.0f + axis[1], 0.0f + axis[2], 0.0f};
		float q = 1.0f / sqrtf((n[0] * n[0] + n[1] * n[1]) + n[2] * n[2]);   // vrsqrt
		for (int i = 0; i < 4; i++) {
			n[i] = n[i] * q;
		}
		float half = -(wheelAngle * t + this->m_prevWheelAngle * (1.0f - t)) * 0.5f;
		float sn = vu0_sin(half);
		float cs = vu0_cos(half);
		struct MAq rot;
		AP_SET4(rot.m_Quaternion, n[0] * sn, n[1] * sn, n[2] * sn, 1.0f * cs);
		struct MAm4 result;
		memset(&result, 0, sizeof result);   // written by the callee
		struct MAv3 zero;
		AP_SET4(zero.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		result.initFromQandV3(rot, zero);
		temp = result;
		if (this->m_HBindex != -1) {
			this->m_piVehicleInternal.m_pPointer->MoveAMovingPart(this->m_HBindex, temp, false, false);   // IVehicle vtable[45]
		}
		CBikeIdentity(temp);
		cVehicleProperties *props = this->GetHandlingProperties();
		float t2 = this->m_fTimeSinceLastUpdate / _13CBikeHandling_m_fUpdateInterval;
		float rest = BITCAST(float, props->m_TweakVals[3].data) * BITCAST(float, props->m_TweakVals[0x19].data);
		float hi = BITCAST(float, props->m_TweakVals[0xbc].data);
		float lo = BITCAST(float, props->m_TweakVals[0x124].data);
		float u = 1.0f - t2;
		float front = this->m_theWheels[0].susCompression * t2 + this->m_theWheels[0].prevSusCompression * u;
		float rear = this->m_theWheels[1].susCompression * t2 + this->m_theWheels[1].prevSusCompression * u;
		front = CBikeMax(CBikeMin(front, hi), lo) - rest;
		float rearOfs = CBikeMax(CBikeMin(rear, hi), lo) - rest;
		float k = axis[1] * front;
		AP_SET4(temp.m_Matrix.col[3], axis[0] * k, axis[1] * k, axis[2] * k, 1.0f);
		if (this->m_FFindex != -1) {
			this->m_piVehicleInternal.m_pPointer->MoveAMovingPart(this->m_FFindex, temp, false, false);
		}
		CBikeIdentity(temp);
		float swing = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->m_SwingarmLength;
		float angle = 0.0f;
		if (kSusEps <= fabsf(swing)) {
			angle = CBikeAcos(rearOfs / swing);   // PS2 FPU: x/0 gives +-max, not Inf
		}
		temp.setXRotation(angle);
		if (this->m_SAindex != -1) {
			this->m_piVehicleInternal.m_pPointer->MoveAMovingPart(this->m_SAindex, temp, false, false);
		}
	}
	eBikeMovementState ms = this->m_movestate;
	if (ms == eBikeStopped) {
		if (0.0f <= this->m_throttle) {
			if (0.5f < this->m_forwardVel) {
				this->m_movestate = eBikeForward;
			}
		}
		if (this->m_throttle < 0.0f && this->m_forwardVel < -0.5f) {
			if (this->IsReversing()) {   // vtable[17]
				this->m_movestate = eBikeReverse;
			}
		}
	} else if (ms == eBikeForward || ms == eBikeReverse) {
		if (ms == eBikeForward) {
			if (this->m_throttle < 0.0f && this->m_forwardVel < -0.5f) {
				if (this->IsReversing()) {
					this->m_movestate = eBikeReverse;
				}
			}
		} else {
			if (0.0f <= this->m_throttle && 0.5f < this->m_forwardVel) {
				this->m_movestate = eBikeForward;
			}
		}
		if (this->m_throttle == 0.0f && fabsf(this->m_forwardVel) < 0.5f) {
			this->m_movestate = eBikeStopped;
		}
	}
	this->StepSfx();
	if (0.0f < this->m_NitroRampTime) {
		float nr = this->m_NitroRampTime - kTick;
		this->m_NitroRampTime = nr;
		if (nr <= 0.0f) {
			this->m_NitroRampTime = 0.0f;
		}
	}
	uint32 prio = (uint32)this->m_piVehicleInternal.m_pPointer->GetPhysicsPriority();   // IVehicleInteractions vtable[3]
	if (prio < 3u && prio != 0u) {
		float bump = 0.0f;
		struct MAv3 lv = {};
		phObjectGetVelocity(this->m_body, &lv);
		const float *l = AP_F4(lv.m_Vector);
		float speed = sqrtf((l[0] * l[0] + l[1] * l[1]) + l[2] * l[2]);
		if (!this->m_piVehicleInternal.m_pPointer->IsWheelDetached((eWheelIndex)2)) {   // vtable[41]
			int32 st = this->m_theWheels[0].surfaceType;
			if (st != -1 && kBumpEps < this->m_theWheels[0].susCompression) {
				bump = CBikeMax(g_PhysicsMaterial[st].bumpiness, bump);
			}
		}
		if (!this->m_piVehicleInternal.m_pPointer->IsWheelDetached((eWheelIndex)3)) {
			int32 st = this->m_theWheels[1].surfaceType;
			if (st != -1 && kBumpEps < this->m_theWheels[1].susCompression) {
				bump = CBikeMax(g_PhysicsMaterial[st].bumpiness, bump);
			}
		}
		float f = CBikeMin(speed * BITCAST(float, 0x3d18b71bu), 1.0f);   // 0.037284
		nVehicleRumbleStubs__BumpySurfaceRumble(bump * f);
	}
	bool decay = true;
	if ((int)this->m_PhysicsState < 2) {
		struct STerrainInformation *info = nullptr;
		struct MAv4 where;
		memcpy(&where, &this->m_m4PreviousMatrix.m_Matrix.col[3], sizeof where);
		((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainInformation(where, info);
		this->m_bOverWater = info->fHeight <= info->fWaterHeight;
		float ground = CBikeMax(info->fWaterHeight, info->fHeight);
		float h = AP_F4(this->m_m4PreviousMatrix.m_Matrix.col[3])[1] - ground;
		bool airborne = this->m_theWheels[0].susCompression <= kSusEps || this->m_theWheels[1].susCompression <= kSusEps;
		if (airborne && 20.0f < h && h < 100.0f) {
			float f = (CBikeMin(h, 32.0f) - 20.0f) * BITCAST(float, 0x3daaaaabu);   // 1/12
			float damp = 1.0f - f * f;
			struct MAv3 v = {};
			phObjectGetVelocity(this->m_body, &v);
			float *vv = AP_F4(v.m_Vector);
			float phase = this->m_fDreaPhaseIn;
			float vy = vv[1];
			vv[1] = vy * (1.0f - phase) + CBikeMin(vy * damp, vy) * phase;
			phObjectVelocitySet(this->m_body, &v);
			this->m_fDreaPhaseIn = CBikeMin(this->m_fDreaPhaseIn + (2.0f - damp) * kTick, 1.0f);
			decay = false;
		} else if (!(100.0f <= h)) {
			this->m_bHaveBounced = false;
		} else if (!(this->m_theWheels[0].susCompression <= kSusEps) && !(this->m_theWheels[1].susCompression <= kSusEps)) {
			this->m_bHaveBounced = false;
		} else if (!this->m_bHaveBounced) {
			int p = (int)this->m_piVehicleInternal.m_pPointer->GetPhysicsPriority();
			if (p == 1) {
				struct MAv3 v = {};
				phObjectGetVelocity(this->m_body, &v);
				float *vv = AP_F4(v.m_Vector);
				vv[0] = -vv[0];
				vv[2] = -vv[2];
				phObjectVelocitySet(this->m_body, &v);
				this->m_bHaveBounced = true;
			}
		}
	}
	if (decay) {
		this->m_fDreaPhaseIn = CBikeMax(this->m_fDreaPhaseIn - kTick, 0.0f);
	}
}

static int CBikeCvtWS(float f);
// Inlined in StepSfx (0x2cf580): the IObjectGetSFX base of the vehicle (null stays null)
static struct CAutoPtr_IObjectGetSFX_int_ CBikeSfxObject(CBikeHandling *bike) {
	struct CAutoPtr_IObjectGetSFX_int_ obj;
	IVehicle *veh = bike->m_piVehicleInternal.m_pPointer;
	obj.m_pPointer = veh ? static_cast<IObjectGetSFX *>(veh) : nullptr;
	return obj;
}

// 0x2cf580 CBikeHandling::StepSfx
void CBikeHandling::StepSfx() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 surface;
	// struct MAv3 pos;
	// bool bDust;
	// bool bGrass;
	// bool bMud;
	// MAreal dummy;
	// struct IVehicle *p;
	// float fPositionX;
	// float fPositionY;
	// float fPositionZ;
	// struct MAm4 where;
	// struct MAv4 dir;
	// struct MAm4 m4Transform;
	// float alpha;
	// MAreal alpha;
	// struct IVehicleSpecification *p;
	// struct MAv3 LV;
	// bool bExhaust;
	// float exhaustalpha;
	// struct MAv3 dummy;
	// MAreal result;
	// int i;
	// struct IVehicleDamagePart *pDPexh;
	// struct MAm4 partTM;
	// struct MAv4 pos;
	// struct MAv4 &v0;
	// Hand-written from the asm (Ghidra failed on this function).
	CISFXServer *sfx = this->m_piSFXServer.m_pPointer;
	struct sWheelSFX &rw = this->m_rearWheelSFX;
	bool smoke = false;
	float skid = this->IsSkidding(true);   // vtable[12]
	float t = this->m_fTimeSinceLastUpdate / _13CBikeHandling_m_fUpdateInterval;
	// wheelPos = cur * t + prev * (1 - t)   (xyz; w is a stale GPR lane on the PS2, never read)
	const float *cur = AP_F4(this->m_rearWheelRoadPos.m_Vector);
	const float *prv = AP_F4(this->m_prevRearWheelRoadPos.m_Vector);
	float u = 1.0f - t;
	float wheelPos[3] = {cur[0] * t + prv[0] * u, cur[1] * t + prv[1] * u, cur[2] * t + prv[2] * u};
	int32 st = this->m_theWheels[1].surfaceType;
	if (BITCAST(float, 0x3f4ccccdu) <= skid) {   // 0.8
		if (!this->m_piVehicleInternal.m_pPointer->IsWheelShot((eWheelIndex)3)) {   // IVehicle vtable[40]
			if (st == 0x15 || st == 1 || st == 5 || st == 0) {
				smoke = true;
			}
		}
	}
	if (smoke) {
		if (rw.pWheelSmoke == nullptr) {
			sfx->GetWheelSmokeFX(CBikeSfxObject(this), rw.pWheelSmoke);
		}
		if (rw.pWheelSmoke != nullptr) {
			float a = this->m_smokeAlpha * BITCAST(float, 0x3c800000u) * BITCAST(float, 0x437f0000u);   // / 64 * 255
			rw.pWheelSmoke->m_Wheel->m_fParticlesStartColorA = (tParticlesColourType)CBikeCvtWS(a);
			struct CParticlesEmitter *em = rw.pWheelSmoke->m_Wheel;
			em->m_vEmitterPosition[0].fX = wheelPos[0];
			em->m_vEmitterPosition[0].fZ = wheelPos[2];
			em->m_vEmitterPosition[0].fY = wheelPos[1];
			rw.pWheelSmoke->StartEmittingSmoke();
		}
	} else if (rw.pWheelSmoke != nullptr) {
		rw.pWheelSmoke->m_Wheel->m_bEmitterIsEmitting = false;
	}
	if (smoke && this->m_forwardVel < BITCAST(float, 0x3fb1c71du)) {   // 1.388889
		float a = this->m_smokeAlpha + BITCAST(float, 0x3e238e39u);
		this->m_smokeAlpha = a;
		if (127.0f < a) {
			this->m_smokeAlpha = 127.0f;
		}
	} else {
		float a = this->m_smokeAlpha - BITCAST(float, 0x3f755556u);
		this->m_smokeAlpha = a;
		if (a < 12.0f) {
			this->m_smokeAlpha = 12.0f;
		}
	}
	bool dust = false, grass = false, mud = false;
	if (BITCAST(float, 0x3a933f0du) < this->m_theWheels[1].susCompression) {
		if (st == 3 || st == 0x1b || st == 4 || st == 2 || st == 0x1c || st == 7 || st == 0x1d) {
			float rs = this->GetRearWheelSpeed();   // vtable[24]
			if (BITCAST(float, 0x4247fefau) <= rs) {   // 49.999
				dust = true;
				mud = true;
				grass = (st == 3 || st == 0x1b);
			} else if (st == 4 || st == 2 || st == 0x1c || st == 0x1d) {
				float lv = this->m_linearVelMag;
				if (10.0f < lv) {
					dust = true;
				} else if (1.0f < lv && this->m_handBrakeInput) {
					dust = true;
				}
			} else {
				if (1.0f < this->m_linearVelMag) {
					dust = this->m_handBrakeInput;
				}
			}
		}
	}
	float mtx[16];
	memset(mtx, 0, sizeof mtx);
	if ((grass || mud || dust) && rw.pWheelDust == nullptr) {
		sfx->GetDustFX(CBikeSfxObject(this), rw.pWheelDust);
	}
	if (rw.pWheelDust != nullptr) {
		rw.pWheelDust->m_Dust->m_bEmitterIsEmitting = false;
		rw.pWheelDust->m_Grass->m_bEmitterIsEmitting = false;
		rw.pWheelDust->m_Mud->m_bEmitterIsEmitting = false;
		if (grass || mud || dust) {
			float *tr = phObjectTransform((PHbaseObj *)this->m_body);
			memcpy(mtx, tr, sizeof mtx);
			const float *c2 = &mtx[8];
			float k = BITCAST(float, 0x3e4ccccdu);   // 0.2
			float mudDir[3] = {0.0f - c2[0], 0.0f - c2[1], 0.0f - c2[2]};
			for (int i = 0; i < 3; i++) {
				wheelPos[i] = wheelPos[i] - (0.0f + c2[i] * k);
			}
			float rs = this->GetRearWheelSpeed();
			rw.pWheelDust->SetMudDirection(mudDir[0], mudDir[1], mudDir[2], rs * BITCAST(float, 0x3d000000u));   // / 32
			rw.pWheelDust->SetWheelPosition(wheelPos[0], wheelPos[1], wheelPos[2]);
			if (dust) {
				rw.pWheelDust->StartEmittingDust();
			}
			if (mud) {
				rw.pWheelDust->StartEmittingMud();
			}
			if (grass) {
				rw.pWheelDust->StartEmittingGrass();
			}
		}
	}
	if (rw.pLeaves != nullptr) {
		rw.pLeaves->m_pDust->m_bEmitterIsEmitting = false;
	}
	int32 st2 = this->m_theWheels[1].surfaceType;
	if ((st2 == 3 || st2 == 0x1b) && BITCAST(float, 0x3727c5acu) < this->m_theWheels[1].susCompression) {
		if (rw.pLeaves == nullptr) {
			sfx->GetLeavesFX(CBikeSfxObject(this), rw.pLeaves);
		}
		if (rw.pLeaves != nullptr) {
			struct MAm4 m = this->GetMatrix();   // vtable[2]
			memcpy(mtx, &m, sizeof mtx);
			struct MAv4 v = this->GetVelocity();   // vtable[8]
			rw.pLeaves->SetVelocity(v);
			const float *c2 = &mtx[8];
			struct MAv4 dir;
			AP_SET4(dir.m_Vector, 0.0f - c2[0], 0.0f - c2[1], 0.0f - c2[2], (0.0f - c2[3]) - 1.0f);
			rw.pLeaves->SetDirection(dir);
			rw.pLeaves->SetWheelPosition(wheelPos[0], wheelPos[1], wheelPos[2]);
			rw.pLeaves->StartEmittingLeaves();
		}
	}
	bool skidding = false;
	if (BITCAST(float, 0x3e99999au) < this->IsSkidding(true)) {   // 0.3
		if (!this->m_piVehicleInternal.m_pPointer->IsWheelShot((eWheelIndex)3)) {
			skidding = !this->m_bHitDynamic[1];
		}
	}
	if (skidding && rw.pWheelSkids == nullptr) {
		sfx->GetSkidmarkFX(CBikeSfxObject(this), rw.pWheelSkids);
		if (rw.pWheelSkids != nullptr) {
			rw.pWheelSkids->m_skid_width = BITCAST(float, 0x3d8f5c29u);   // 0.07
		}
	}
	if (rw.pWheelSkids != nullptr) {
		float s3 = 1.0f - this->IsSkidding(true);
		rw.pWheelSkids->m_skid_alpha = CBikeMax(1.0f - s3 * s3, 0.5f);
		rw.pWheelSkids->SimulationStep(BITCAST(float, 0x3c088889u));   // 1/120
		if (skidding) {
			rw.pWheelSkids->StartMarking();
		} else {
			rw.pWheelSkids->StopMarking(true);
		}
	}
	CVehicleSpecification *spec = (CVehicleSpecification *)this->m_piSpecification.m_pPointer;
	bool exhaust = false;
	if ((int)this->m_piVehicleInternal.m_pPointer->QueryVehicleDeathState() != 3 || spec->VehicleChassisDoesNotBreak()) {   // IVehicle vtable[36]
		exhaust = !this->m_bikeIsSunk;
	}
	if (!exhaust) {
		return;
	}
	bool smokeOn = false;
	float alpha = 0.0f;
	struct MAv3 vel = {};
	phObjectGetVelocity(this->m_body, &vel);
	const float *vv = AP_F4(vel.m_Vector);
	float v2 = (vv[0] * vv[0] + vv[1] * vv[1]) + vv[2] * vv[2];
	if (v2 * BITCAST(float, 0x400f2baau) <= 15.0f) {   // 2.237
		IVehicle *veh = this->m_piVehicleInternal.m_pPointer;
		if (!veh->IsDead()) {   // vtable[52]
			ILodHint *lh = static_cast<ILodHint *>(this->m_piVehicleInternal.m_pPointer);
			if (lh->GetLodHint() != (ELodHint)4) {
				ILodHint *lh2 = static_cast<ILodHint *>(this->m_piVehicleInternal.m_pPointer);
				smokeOn = lh2->GetLodHint() != (ELodHint)2;
			}
		}
	}
	if (smokeOn) {
		alpha = 1.0f - sqrtf(v2) * BITCAST(float, 0x3e18b71cu);
		for (int i = 0; i < 4; i++) {
			if (!this->m_ExFX.Exhausts[i].ispresent || this->m_ExFX.pExhaustSmoke[i] != nullptr) {
				continue;
			}
			sfx->GetExhaustSmokeFX(CBikeSfxObject(this), this->m_ExFX.pExhaustSmoke[i]);
			if (this->m_ExFX.pExhaustSmoke[i] != nullptr) {
				struct CAutoPtr_const_IVehicleSpecification_int_ vs = this->m_piVehicleInternal.m_pPointer->GetSpecification();   // vtable[25]
				float scale = BITCAST(float, ((CVehicleSpecification *)vs.m_pPointer)->m_HandlingMagicVals.m_TweakVals[0x123].data);
				this->m_ExFX.pExhaustSmoke[i]->SetScale(scale);
			}
		}
	}
	for (int i = 0; i < 4; i++) {
		struct sCosmeticInfo &ex = this->m_ExFX.Exhausts[i];
		if (!ex.ispresent || this->m_ExFX.pExhaustSmoke[i] == nullptr) {
			continue;
		}
		this->m_ExFX.pExhaustSmoke[i]->m_Smoke->m_bEmitterIsEmitting = false;
		if (ex.DPID == -1) {
			continue;
		}
		struct IVehicleDamagePart *part = this->m_piVehicleInternal.m_pPointer->GetDamagePart(ex.DPID);   // vtable[38]
		if (smokeOn) {
			if (part == nullptr || (int)part->GetState() < 4) {   // IVehicleDamagePart vtable[2]
				if (this->IsEngineRunning()) {
					this->m_ExFX.pExhaustSmoke[i]->SetAlphaRatio(alpha);
					this->m_ExFX.pExhaustSmoke[i]->m_Smoke->m_bEmitterIsEmitting = true;
				}
			}
		}
		struct MAm4 m = this->GetUninterpolatedMatrix();
		const float *p = AP_F4(ex.pos.m_Vector);
		const float *c0 = AP_F4(m.m_Matrix.col[0]), *c1 = AP_F4(m.m_Matrix.col[1]);
		const float *c2 = AP_F4(m.m_Matrix.col[2]), *c3 = AP_F4(m.m_Matrix.col[3]);
		float wp[4];
		for (int j = 0; j < 4; j++) {
			wp[j] = ((c0[j] * p[0] + c1[j] * p[1]) + c2[j] * p[2]) + c3[j] * p[3];
		}
		struct CParticlesEmitter *em = this->m_ExFX.pExhaustSmoke[i]->m_Smoke;
		em->m_vEmitterPosition[0].fX = wp[0];
		em->m_vEmitterPosition[0].fZ = wp[2];
		em->m_vEmitterPosition[0].fY = wp[1];
		this->m_ExFX.pExhaustSmoke[i]->SetDirection(-c2[0], -c2[1], -c2[2]);
	}
}

// 0x2d0010 CBikeHandling::GetRearWheelSpeed
MAreal CBikeHandling::GetRearWheelSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *params;
	// MAreal oldval;
  char cVar1;
  cVehicleProperties *params;
  float oldval;
  MAreal MVar4;
  
  params = this->GetHandlingProperties();
  if (this->m_burnOutInput == false) {
    cVar1 = this->m_handBrakeInput;
LAB_002d0088:
    if (cVar1 != '\0') {
      MVar4 = 0.0f;
      oldval = this->m_fTimeSinceLastUpdate;
      goto LAB_002d00bc;
    }
    MVar4 = (this)->GetFrontWheelSpeed();
  }
  else {
    if (BITCAST(float,params->m_TweakVals[0x56].data) <= this->m_forwardVel) {
      cVar1 = this->m_handBrakeInput;
      goto LAB_002d0088;
    }
    MVar4 = (this)->GetFrontWheelSpeed();
    MVar4 = this->m_fBurnOutInput * 50.0f + (1.0f - this->m_fBurnOutInput) * MVar4;
  }
  oldval = this->m_fTimeSinceLastUpdate;
LAB_002d00bc:
  return MVar4 * (oldval / _13CBikeHandling_m_fUpdateInterval) +
         this->m_prevRearWheelSpeed * (1.0f - oldval / _13CBikeHandling_m_fUpdateInterval);
}

// 0x2d00f0 CBikeHandling::GetSoundData
void CBikeHandling::GetSoundData(struct VEHICLE_SOUND_DATA2 &soundData) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	auto *soundData__p = &soundData;
  bool bVar1;
  float *pfVar2;
  int32 i;
  float *pfVar4;
  eWheelIndex wheel;
  int *piVar5;
  MAreal MVar6;
  float fVar7;
  MAm4 MStack_70;
  
  fVar7 = 1.0f;
  MStack_70 = this->GetUninterpolatedMatrix();
  AP_F4((soundData__p->v4Position).m_Vector)[0] = AP_F4(MStack_70.m_Matrix.col[3])[0];
  AP_F4((soundData__p->v4Position).m_Vector)[1] = AP_F4(MStack_70.m_Matrix.col[3])[1];
  AP_F4((soundData__p->v4Position).m_Vector)[2] = AP_F4(MStack_70.m_Matrix.col[3])[2];
  AP_F4((soundData__p->v4Position).m_Vector)[3] = AP_F4(MStack_70.m_Matrix.col[3])[3];
  pfVar2 = (float *)phObjectVelocity(this->m_body);
  AP_F4(MStack_70.m_Matrix.col[0])[0] = *pfVar2 * fVar7;
  AP_F4(MStack_70.m_Matrix.col[0])[1] = pfVar2[1] * fVar7;
  AP_F4(MStack_70.m_Matrix.col[0])[2] = pfVar2[2] * fVar7;
  AP_F4(MStack_70.m_Matrix.col[0])[3] = pfVar2[3] * fVar7;
  AP_F4((soundData__p->v4Velocity).m_Vector)[0] = AP_F4(MStack_70.m_Matrix.col[0])[0];
  AP_F4((soundData__p->v4Velocity).m_Vector)[1] = AP_F4(MStack_70.m_Matrix.col[0])[1];
  AP_F4((soundData__p->v4Velocity).m_Vector)[2] = AP_F4(MStack_70.m_Matrix.col[0])[2];
  AP_F4((soundData__p->v4Velocity).m_Vector)[3] = fVar7 - fVar7;
  bVar1 = this->IsEngineRunning();
  soundData__p->bEngineRunning = bVar1;
  MVar6 = this->GetRPM();
  soundData__p->fRPM = MVar6;
  MVar6 = this->GetEngineLoad();
  soundData__p->fLoad = MVar6;
  bVar1 = this->IsReversing();
  soundData__p->bReversing = bVar1;
  bVar1 = this->IsBraking();
  soundData__p->fBraking = (float)(int)bVar1;
  soundData__p->fSpeed = this->m_forwardVel;
  MVar6 = this->IsSkidding(false);
  soundData__p->fSkidding[0] = MVar6;
  MVar6 = this->IsSkidding(true);
  soundData__p->fSkidding[1] = MVar6;
  soundData__p->fEngineFire = 0.0f;
  if (this->m_wheelsInWaterCount < 1) {
    soundData__p->fWake = 0.0f;
  }
  else {
    soundData__p->fWake = this->m_forwardVel * 0.022222223f;
  }
  soundData__p->fWaterImpact = 0.0f;
  piVar5 = soundData__p->iSurfaceTypes;
  wheel = eWheelFR;
  pfVar2 = soundData__p->fSuspensionCompressions;
  do {
    i = this->GetSurfaceUnderWheel(wheel);
    wheel = (eWheelIndex)(wheel + eWheelBR);
    *piVar5 = i;
    piVar5 = piVar5 + 1;
  } while ((int)wheel < 8);
  pfVar4 = pfVar2;
  do {
    *pfVar2 = 0.0f;
    pfVar4 = pfVar4 + 1;
    pfVar2 = pfVar2 + 1;
  } while (pfVar4 < &soundData__p->fHornVolume);
  soundData__p->fSuspensionCompressions[2] = this->m_theWheels[0].susCompression;
  soundData__p->fSuspensionCompressions[3] = this->m_theWheels[1].susCompression;
  return;
}

// 0x2d0268 CBikeHandling::IsSkidding
MAreal CBikeHandling::IsSkidding(bool rearWheel) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *params;
	// float sa;
	// float s;
	// float maxSkid;
	// MAreal x;
  cVehicleProperties *params;
  float fVar2;
  MAreal wheelSpin;
  float fVar4;
  float fVar5;
  
  if (((!rearWheel) || (this->m_state != eBikeBeingRiden)) || (params = this->GetHandlingProperties(), this->m_theWheels[1].susCompression <= 0.0001234f)) {
    fVar4 = 0.0f;
  }
  else {
    fVar2 = ABS(this->m_actualSlideAngle);
    fVar4 = 0.0f;
    fVar5 = this->m_linearVelMag;
    if (fVar2 < 2.3561947f) {
      fVar4 = fVar2 * 1.2732394f;
      if (1.0f < fVar4) {
        fVar4 = 1.0f;
      }
      fVar2 = this->m_forwardVel;
      if ((fVar2 < 10.0f) && (0.0f < this->m_actualSlideAngle != 0.0f < this->m_steerInput)) {
        fVar4 = 0.0f;
      }
      if (((fVar2 < 2.0f) && (-2.0f < fVar2)) || (fVar4 < 0.1f)) {
        fVar4 = 0.0f;
        fVar5 = this->m_linearVelMag;
      }
      else {
        fVar5 = this->m_linearVelMag;
      }
      if (fVar5 < 10.0f) {
        fVar4 = fVar4 * 0.06666667f * fVar5;
      }
    }
    if (this->m_handBrakeInput != false) {
      fVar4 = 1.0f;
    }
    fVar2 = 1.0f;
    if (fVar5 < 5.0f) {
      fVar2 = fVar5 * 0.2f;
    }
    if (fVar2 < fVar4) {
      fVar4 = fVar2;
    }
    wheelSpin = ((CEngineAndGearBox *)(&this->m_gearBox))->GetWheelSpin();
    fVar4 = fVar4 + ABS(wheelSpin) * 0.6f;
    if ((this->m_burnOutInput != false) && (this->m_linearVelMag < BITCAST(float,params->m_TweakVals[0x56].data))) {
      fVar4 = 1.0f;
    }
    if (fVar4 < 0.0f) {
      fVar4 = 0.0f;
    }
    if (0.9f < fVar4) {
      fVar4 = 0.9f;
    }
  }
  return fVar4;
}

// 0x2d0508 CBikeHandling::SavePrevState
void CBikeHandling::SavePrevState() {
	// locals in the PS2 build (incl. inlined callees):
	// float v;
	// MAreal x;
	// struct cVehicleProperties *params;
  char cVar1;
  cVehicleProperties *params;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  MAreal MVar7;
  float fVar8;
  
  fVar8 = this->m_theWheels[1].susCompression;
  fVar6 = this->m_forwardVel;
  this->m_theWheels[0].prevSusCompression = this->m_theWheels[0].susCompression;
  this->m_theWheels[1].prevSusCompression = fVar8;
  this->m_prevForwardVel = fVar6;
  MVar7 = (this)->GetWheelAngle();
  fVar6 = this->m_theWheels[0].pointVel;
  this->m_prevWheelAngle = MVar7;
  if (ABS(fVar6) < 0.15f) {
    fVar6 = 0.0f;
  }
  if (this->m_forwardVel < 0.0f) {
    fVar6 = -fVar6;
  }
  this->m_prevFrontWheelSpeed =
       BITCAST(float,BITCAST(int,fVar6) * (uint)(fVar6 < 50.0f) | (uint)(fVar6 >= 50.0f) * 0x42480000)
  ;
  params = this->GetHandlingProperties();
  if (this->m_burnOutInput == false) {
    cVar1 = this->m_handBrakeInput;
LAB_002d0600:
    if (cVar1 != '\0') {
      fVar6 = 0.0f;
      fVar8 = AP_F4((this->m_rearWheelRoadPos).m_Vector)[0];
      fVar3 = AP_F4((this->m_rearWheelRoadPos).m_Vector)[1];
      fVar4 = AP_F4((this->m_rearWheelRoadPos).m_Vector)[2];
      fVar5 = AP_F4((this->m_rearWheelRoadPos).m_Vector)[3];
      goto LAB_002d0628;
    }
    fVar6 = (this)->GetFrontWheelSpeed();
  }
  else {
    if (BITCAST(float,params->m_TweakVals[0x56].data) <= this->m_forwardVel) {
      cVar1 = this->m_handBrakeInput;
      goto LAB_002d0600;
    }
    MVar7 = (this)->GetFrontWheelSpeed();
    fVar6 = this->m_fBurnOutInput * 50.0f + (1.0f - this->m_fBurnOutInput) * MVar7;
  }
  fVar8 = AP_F4((this->m_rearWheelRoadPos).m_Vector)[0];
  fVar3 = AP_F4((this->m_rearWheelRoadPos).m_Vector)[1];
  fVar4 = AP_F4((this->m_rearWheelRoadPos).m_Vector)[2];
  fVar5 = AP_F4((this->m_rearWheelRoadPos).m_Vector)[3];
LAB_002d0628:
  this->m_prevRearWheelSpeed = fVar6;
  AP_SET4((this->m_prevRearWheelRoadPos).m_Vector, fVar8, fVar3, fVar4, fVar5);
  return;
}

// cvt.w.s: float -> int, truncating; the PS2 saturates out-of-range values
static int CBikeCvtWS(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	if (f != f) return 0x7fffffff;
	return (int)f;
}

// 0x2d0648 CBikeHandling::CoreInitialise
bool CBikeHandling::CoreInitialise(struct MAv4 position, struct MAq qOrientation, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *params;
	// int ffindex;
	// struct SEngineAndGearBoxConfig gc;
	// eWheelIndex wheels[2];
	this->m_piSpecification.m_pPointer = piSpecification.m_pPointer;
	this->m_piVehicleInternal.m_pPointer = nullptr;
	this->m_TrainingWheels = (eCheatSettings)0;
	this->m_piVehicleManager.m_pPointer = (IVehicleManager *)_7hamster_g_aSingletons[0xc4];
	this->m_piSFXServer.m_pPointer = (ISFXServer *)_7hamster_g_aSingletons[0x6c];
	cVehicleProperties *props = this->GetHandlingProperties();
	this->m_maxSteerDiff = BITCAST(float, props->m_TweakVals[0x71].data);
	this->m_maxSteerSlowDiff = BITCAST(float, props->m_TweakVals[0x71].data);
	this->m_dampYaw = BITCAST(float, props->m_TweakVals[0x7a].data);
	cVehicleProperties *params = this->GetHandlingProperties();
	CVehicleSpecification *spec = (CVehicleSpecification *)piSpecification.m_pPointer;
	const float *pv = AP_F4(position.m_Vector);
	struct MAv3 startpos;
	AP_SET4(startpos.m_Vector, 0.0f + pv[0], 0.0f + pv[1], 0.0f + pv[2], 0.0f);
	struct PHcollisionModel *colModel = spec->GetCollisionModel();
	if (!this->InitBike(piSpecification, startpos, qOrientation, colModel)) {
		return false;
	}
	this->m_fTimeSinceLastUpdate = 0.0f;
	struct MAm4 prev = this->GetUninterpolatedMatrix();
	AP_SET4(this->m_prevLinearVel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_prevForwardVel = 0.0f;
	this->m_frontWheelAngleStart = 0.0f;
	this->m_lastGroundHeight = 0.0f;
	this->m_PhysicsState = (ePhysicsState)0;
	this->m_bored = 0.0f;
	this->m_NitroRampTime = 0.0f;
	this->m_bNitro = false;
	this->m_m4PreviousMatrix = prev;
	this->m_fromLeft = true;
	CVehicleSpecification *mySpec = (CVehicleSpecification *)this->m_piSpecification.m_pPointer;
	this->m_FFindex = mySpec->GetMovingPartIndex(PT_PANEL, PST_FRONT_FORKS);
	this->m_SAindex = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetMovingPartIndex(PT_PANEL, PST_SWINGARM);
	this->m_HBindex = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetMovingPartIndex(PT_PANEL, PST_HANDLEBARS);
	static const int32 kWheelIndex[2] = {2, 3};   // table at 0x44bba8
	for (int i = 0; i < 2; i++) {
		const float *wp = AP_F4(spec->m_WheelPositions[kWheelIndex[i]].m_Vector);
		const float *rh = AP_F4(spec->m_RideHeight[kWheelIndex[i]].m_Vector);
		AP_SET4(this->m_theWheels[i].wheelDispD3P.m_Vector, wp[0] + rh[0], wp[1] + rh[1], wp[2] + rh[2], wp[3] + rh[3]);
		this->m_bHitDynamic[i] = false;
	}
	struct SEngineAndGearBoxConfig gc;
	memset(&gc, 0, sizeof gc);
	const float k = BITCAST(float, 0x3d23d70au);   // 0.04
	gc.m_idleRpm = BITCAST(float, params->m_TweakVals[0x28].data);
	gc.m_redlineRpm = BITCAST(float, params->m_TweakVals[0x2a].data);
	gc.m_impulseScale = BITCAST(float, params->m_TweakVals[0x2b].data);
	gc.m_revUpFactor = BITCAST(float, params->m_TweakVals[0x2c].data) * k;
	gc.m_revUpFactor2 = BITCAST(float, params->m_TweakVals[0x2d].data) * k;
	gc.m_revDownFactor = BITCAST(float, params->m_TweakVals[0x2e].data) * k;
	gc.m_revDownFactor2 = BITCAST(float, params->m_TweakVals[0x2f].data) * k;
	gc.m_numGears = CBikeCvtWS(BITCAST(float, params->m_TweakVals[0x11a].data));
	for (int i = 0; i < 7; i++) {
		gc.m_ratios[i] = BITCAST(float, params->m_TweakVals[0x113 + i].data);
	}
	gc.m_changeDownFactor = BITCAST(float, params->m_TweakVals[0xb8].data);
	gc.m_changeUpFactor = BITCAST(float, 0x3f733333u);   // 0.95
	gc.m_kickDownFactor = BITCAST(float, params->m_TweakVals[0xb9].data);
	gc.m_blipFactor = BITCAST(float, params->m_TweakVals[0xba].data);
	gc.m_hasReverse = false;
	gc.m_isBike = true;
	float topSpeed = this->CalcTopSpeed();
	this->m_gearBox.Initialise(&gc, 0.0f, BITCAST(float, 0x4031c71du), topSpeed);   // 2.777778
	this->m_sinking.Initialise(this->m_body, this->m_piSpecification);
	this->m_ExFX.nExhausts = spec->m_nExhausts;
	for (int i = 0; i < 4; i++) {
		memcpy(&this->m_ExFX.Exhausts[i], &spec->m_Exhausts[i], 0x1c);   // pos, DPID, PID, ispresent + pad (32 bytes on the PS2)
	}
	this->m_fDreaPhaseIn = 0.0f;
	this->m_bOverWater = false;
	this->m_bHaveBounced = false;
	float *transform = phObjectTransform((PHbaseObj *)this->m_body);
	memcpy(&this->m_Rockabye.refaxis, transform, sizeof this->m_Rockabye.refaxis);
	memcpy(&this->m_Rockabye.refpos, transform + 12, sizeof this->m_Rockabye.refpos);
	return true;
}

// 0x2d09b8 CBikeHandling::Draw
void CBikeHandling::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport, struct MAm4 &m4VehicleMatrix) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 pos;
	// MAreal dummy;
	// struct STerrainInformation *pResult;
	// MAreal x;
	auto *m4VehicleMatrix__p = &m4VehicleMatrix;
  CVSkidmark *this_00;
  float fVar1;
  float fVar2;
  float fVar3;
  MAv4ref v4Position;
  MAv4 pos;
  STerrainInformation *pResult;
  
  this_00 = (this->m_rearWheelSFX).pWheelSkids;
  if (this_00 != (CVSkidmark *)0x0) {
    if ((this->m_theWheels[1].susCompression <= 0.001f) || (this->m_theWheels[1].surfaceType == -1))
    {
      ((CVSkidmark *)(this_00))->CVSkidmark::StopMarking(true);
    }
    else {
      fVar3 = this->m_fTimeSinceLastUpdate / _13CBikeHandling_m_fUpdateInterval;
      fVar2 = 1.0f - fVar3;
      AP_F4(pos.m_Vector)[0] =
           (AP_F4((this->m_rearWheelRoadPos).m_Vector)[0] * fVar3 + AP_F4((this->m_prevRearWheelRoadPos).m_Vector)[0] * fVar2) * 1.0f;
      fVar1 = (AP_F4((this->m_rearWheelRoadPos).m_Vector)[1] * fVar3 + AP_F4((this->m_prevRearWheelRoadPos).m_Vector)[1] * fVar2) * 1.0f;
      AP_F4(pos.m_Vector)[2] =
           (AP_F4((this->m_rearWheelRoadPos).m_Vector)[2] * fVar3 + AP_F4((this->m_prevRearWheelRoadPos).m_Vector)[2] * fVar2) * 1.0f;
      AP_F4(v4Position.m_Vector)[1] = fVar1;
      AP_F4(v4Position.m_Vector)[0] = AP_F4(pos.m_Vector)[0];
      AP_F4(v4Position.m_Vector)[2] = AP_F4(pos.m_Vector)[2];
      AP_F4(v4Position.m_Vector)[3] = 0.0f;
      ((CTerrainSearch *)(_7hamster_g_aSingletons[0x5b]))->CTerrainSearch::GetTerrainInformation(v4Position, pResult);
      fVar2 = pResult->fHeight;
      if (fVar2 == -500.0f) {
        AP_F4(pos.m_Vector)[1] = fVar1 + 0.03f;
      }
      else {
        AP_F4(pos.m_Vector)[1] =
             BITCAST(float,BITCAST(int,fVar2) * (uint)(fVar1 < fVar2) | BITCAST(int,fVar1) * (uint)(fVar1 >= fVar2));
      }
      AP_F4(pos.m_Vector)[3] = 0.0f;
      ((CVSkidmark *)((this->m_rearWheelSFX).pWheelSkids))->CVSkidmark::Step(AP_VEC<MAv4ref>(pos.m_Vector), AP_VEC<MAv4ref>(*&(this->m_prevNormal).m_Vector), AP_VEC<MAv4>(*&(this->m_prevLateral).m_Vector), AP_VEC<MAv4>(*&(this->m_prevLongitudinal).m_Vector));
    }
  }
  return;
}

// 0x2d0af0 CBikeHandling::FindSurfaceD3P
bool CBikeHandling::FindSurfaceD3P(struct MAm4 &where, struct MAv4 *nearPoint, struct MAv4 *surfaceNormal, struct MAv4 *surfacePoint, PHobject **phitobj, int32 wheeli, bool canCrashBike, int32 *surfaceType, bool &doPoolWaterTest, int lineCheckType) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 *surfaceType;
	// bool &doPoolWaterTest;
	// struct PHLineCollisionParameters stuff;
	// struct PHLineCollisionResult result;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	struct PHLineCollisionParameters stuff;
	memset(&stuff, 0, sizeof stuff);
	struct PHLineCollisionResult result;
	memset(&result, 0, sizeof result);   // written by phLineCollision; zeroed so a mocked callee reads the same on both sides
	stuff.exclude = this->m_body;
	const float *n = AP_F4(nearPoint->m_Vector);
	// point = (0 + near.xyz, 0) + (0, 1, 0) * 0.5   (w: an upper GPR lane on the PS2, ignored by the line test)
	AP_SET4(stuff.point.m_Vector, (0.0f + n[0]) + 0.0f * 0.5f, (0.0f + n[1]) + 1.0f * 0.5f, (0.0f + n[2]) + 0.0f * 0.5f, 0.0f);
	AP_SET4(stuff.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
	stuff.length = 3.0f;
	stuff.lineCheck = (PHushort)lineCheckType;
	phLineCollision(g_physics_engine, &stuff, &result, 1, 0.0f, nullptr, nullptr, 4);
	const float *p = AP_F4(stuff.point.m_Vector);
	if (result.result == 2) {
		if (result.water_intercept == 0.0f) {
			doPoolWaterTest = true;
		}
		*surfaceType = result.material;
		const float *nn = AP_F4(result.normal.m_Vector);
		AP_SET4(surfaceNormal->m_Vector, nn[0] * 1.0f, nn[1] * 1.0f, nn[2] * 1.0f, 0.0f);
		struct MAv4 where2;
		AP_SET4(where2.m_Vector, p[0] * 1.0f, p[1] * 1.0f, p[2] * 1.0f, 0.0f);
		float bump = GetFakeBumpinessForSurface(result.material, where2);
		float h = -result.intercept - bump;
		AP_SET4(surfacePoint->m_Vector, p[0] * 1.0f + 0.0f * h, p[1] * 1.0f + 1.0f * h, p[2] * 1.0f + 0.0f * h, 0.0f + 0.0f * h);
		*phitobj = result.hitObj;
	} else {
		*surfaceType = -1;
		AP_SET4(surfaceNormal->m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		const float k = BITCAST(float, 0xc0400000u);   // -3
		AP_SET4(surfacePoint->m_Vector, p[0] * 1.0f + 0.0f * k, p[1] * 1.0f + 1.0f * k, p[2] * 1.0f + 0.0f * k, 0.0f + 0.0f * k);
		*phitobj = nullptr;
	}
	bool crash = false;
	if (canCrashBike && this->m_state != eBikeGettingPickedUp) {
		if (AP_F4(where.m_Matrix.col[1])[1] < BITCAST(float, 0x3e4ccccdu)) {   // 0.2
			crash = true;
		}
	}
	if (crash) {
		this->CrashBike(false);
	}
	crash = false;
	if (canCrashBike && this->m_state != eBikeGettingPickedUp) {
		float side = AP_F4(where.m_Matrix.col[0])[1];
		if (side < BITCAST(float, 0xbf7ae148u)) {          // -0.98
			crash = true;
		} else if (BITCAST(float, 0x3f7ae148u) < side) {   // 0.98
			crash = true;
		}
	}
	if (crash) {
		this->CrashBike(false);
	}
	return result.result == 2;
}

// 0x2d0de0 CBikeHandling::InitBike
bool CBikeHandling::InitBike(struct CAutoPtr_const_IVehicleSpecification_int_ pSpec, struct MAv3 startpos, struct MAq orientation, struct PHcollisionModel *pColModel) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *params;
	// float itx;
	// float ity;
	// float itz;
	// struct MAv3 massTensor;
	// struct MAv3 zero;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
  PHobject *body2;
  OBobject *body;
  PHengine *pPVar3;
  cVehicleProperties *params;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float bITCAST;
  MAv3 MStack_80;
  MAq MStack_70;
  MAv3 massTensor;
  MAv3 zero;
  
  AP_COPY4(MStack_70.m_Quaternion, orientation.m_Quaternion);
  AP_COPY4(MStack_80.m_Vector, startpos.m_Vector);
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  fVar7 = 0.0f;
  fVar8 = 0.0f;
  params = this->GetHandlingProperties();
  this->m_lateralSlideFactor[1] = 1.0f;
  this->m_stoppedLean = 0.05235988f;
  this->m_state = eBikeParked;
  this->m_movestate = eBikeStopped;
  AP_SET4((this->m_prevRearWheelRoadPos).m_Vector, fVar5 - fVar5, fVar6 - fVar6, fVar7 - fVar7, fVar8 - fVar8);
  this->m_smokeAlpha = 12.0f;
  this->m_lateralSlideFactor[0] = 1.0f;
  AP_SET4((this->m_rearWheelRoadPos).m_Vector, fVar5 - fVar5, fVar6 - fVar6, fVar7 - fVar7, fVar8 - fVar8);
  this->m_accelInputRaw = 0.0f;
  this->m_steerInput = 0.0f;
  this->m_steerInputSlow = 0.0f;
  this->m_steerInputRaw = 0.0f;
  this->m_handBrakeInput = false;
  this->m_burnOutInput = false;
  this->m_fBurnOutInput = 0.0f;
  this->m_leanFBInput = 0.0f;
  this->m_accelRamp = 0.0f;
  this->m_forwardVel = 0.0f;
  this->m_linearVelMag = 0.0f;
  this->m_actualSlideAngle = 0.0f;
  this->m_steerAngle = 0.0f;
  this->m_drawAngle = 0.0f;
  this->m_throttle = 0.0f;
  this->m_frontWheelAngleForAnim = 0.0f;
  this->m_animTimer = 0.0f;
  this->m_hasDriver = false;
  this->m_hasEverHadDriver = false;
  this->m_wasCounterSteering = false;
  this->m_resetSteering = false;
  this->m_prevWheelAngle = 0.0f;
  this->m_prevFrontWheelSpeed = 0.0f;
  this->m_prevRearWheelSpeed = 0.0f;
  this->m_bikeIsSunk = false;
  pPVar3 = g_physics_engine;
  this->m_wheelsInWaterCount = 0;
  this->m_body = nullptr;
  phObjectCreate(pPVar3,pColModel,&MStack_80,&MStack_70,&this->m_body);
  body2 = this->m_body;
  if (body2 != nullptr) {
    phObjectCollisionGroupSet((PHbaseObj *)body2,7);
    fVar5 = BITCAST(float,params->m_TweakVals[5].data);
    this->m_theWheels[0].prevSusCompression = fVar5;
    this->m_theWheels[0].susCompression = fVar5;
    body = this->m_body;
    fVar5 = BITCAST(float,params->m_TweakVals[5].data);
    this->m_theWheels[1].surfaceType = -1;
    this->m_theWheels[0].surfaceType = -1;
    this->m_theWheels[1].prevSusCompression = fVar5;
    this->m_theWheels[1].susCompression = fVar5;
    this->m_theWheels[0].pointVel = 0.0f;
    this->m_theWheels[1].pointVel = 0.0f;
    fVar5 = BITCAST(float,params->m_TweakVals[0x45].data);
    fVar8 = BITCAST(float,params->m_TweakVals[0x43].data);
    fVar6 = BITCAST(float,params->m_TweakVals[0x44].data);
    fVar5 = fVar5 * fVar5;
    fVar8 = fVar8 * fVar8;
    bITCAST = BITCAST(float,params->m_TweakVals[0].data);
    fVar6 = fVar6 * fVar6;
    fVar7 = bITCAST * (fVar8 + fVar5) * 0.33333334f;
    phObjectMassSet(body,bITCAST);
    AP_SET4(massTensor.m_Vector, fVar7, bITCAST * (fVar6 + fVar5) * 0.33333334f, bITCAST * (fVar8 + fVar6) * 0.33333334f, 0.0f);
    phObjectMassTensorSet(this->m_body,&massTensor);
    AP_SET4(zero.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
    phObjectGravitySet(this->m_body,&zero);
  }
  return body2 != nullptr;
}

// --- NormalBikePhysics helpers (VU0 lane maths, PS2 FPU edge cases) ---
static inline float nbp_h(uint32_t bits) { float f; memcpy(&f, &bits, 4); return f; }
static inline float nbp_p(cVehicleProperties *params, int n) { return BITCAST(float, params->m_TweakVals[n].data); }
static inline float *nbp_v(MAv4 &v) { return AP_F4(v.m_Vector); }
static inline float *nbp_v3(MAv3 &v) { return AP_F4(v.m_Vector); }
// vmul + vaddy.x + vaddz.x + vaddw.x
static inline float nbp_dot4(const float *a, const float *b) {
	return ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
}
// vopmula ACC, a, b; vopmsub d, b, a: d.xyz = a x b (d.w untouched)
static inline void nbp_cross(float *d, const float *a, const float *b) {
	float x = a[1] * b[2] - b[1] * a[2];
	float y = a[2] * b[0] - b[2] * a[0];
	float z = a[0] * b[1] - b[0] * a[1];
	d[0] = x; d[1] = y; d[2] = z;
}
// vrsqrt Q, vf0w, x: VU gives +max for 0 (so 0 * Q stays 0)
static inline float nbp_rsqrt(float x) {
	float a = __builtin_fabsf(x);
	if (a == 0.0f) return nbp_h(0x7f7fffffu);
	return 1.0f / __builtin_sqrtf(a);
}
// sqrt.s: the PS2 FPU takes the root of |x|
static inline float nbp_sqrt(float x) { return __builtin_sqrtf(__builtin_fabsf(x)); }
// div.s: x / 0 gives +-max on the PS2 FPU
static inline float nbp_div(float a, float b) {
	if (b == 0.0f) {
		bool neg = __builtin_signbit(a) != __builtin_signbit(b);
		return neg ? nbp_h(0xff7fffffu) : nbp_h(0x7f7fffffu);
	}
	return a / b;
}
// vmulax/vmadday/vmaddaz/vmaddw: d = c0*v.x + c1*v.y + c2*v.z + c3*v.w
static inline void nbp_xform(float *d, float *const c[4], const float *v) {
	float x = v[0], y = v[1], z = v[2], w = v[3];
	for (int k = 0; k < 4; k++) d[k] = ((c[0][k] * x + c[1][k] * y) + c[2][k] * z) + c[3][k] * w;
}
static inline void nbp_normalize(float *v) {
	float q = nbp_rsqrt(nbp_dot4(v, v));
	for (int k = 0; k < 4; k++) v[k] = v[k] * q;
}

// 0x2d0ff8 CBikeHandling::NormalBikePhysics
void CBikeHandling::NormalBikePhysics() {
	// locals in the PS2 build (incl. inlined callees):
	// bool doPoolWaterTest;
	// struct cVehicleProperties *params;
	// struct MAv4 impulse;
	// struct MAv4 twist;
	// struct MAm4 where;
	// struct MAv4 linearVel;
	// struct MAv4 angularVel;
	// struct MAv4 forceNormal[2];
	// float forceLateralMag[2];
	// struct MAv4 forceLongitudinal[2];
	// struct MAv4 wheelPos[2];
	// struct MAv4 normalDirection[2];
	// struct MAv4 lateralDirection[2];
	// struct MAv4 longitudinalDirection[2];
	// struct MAv4 susForce[2];
	// float newCompression[2];
	// PHobject *collisionObject[2];
	// struct MAv4 surfacePoint[2];
	// PHushort type;
	// float grav;
	// float angVelPitch;
	// float angVelRoll;
	// float angVelYaw;
	// float acceleration;
	// float kickcivsoffeasierfactor;
	// float deltaLatVel;
	// float deltaNormVel;
	// float deltaLongVel;
	// float longThresh;
	// float latThresh;
	// float normThresh;
	// int i;
	// float norm;
	// uint128_t t1;
	// uint128_t t2;
	// int w;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// MAreal dummy;
	// MAreal result;
	// MAreal y;
	// struct MAv4 lvn;
	// MAreal fResult;
	// float wheelieTwist;
	// int biggerWheelie;
	// float wheelieDamp;
	// float stoppieTwist;
	// bool needToClipYaw;
	// float yawClip;
	// bool needToClipPitch;
	// float maxTwistYaw;
	// float excessTwist;
	// struct MAv3 imp;
	// struct MAv3 twit;
	// float kPart;
	// float suspensionVel;
	// float dampPart;
	// float forceSuspensionMag;
	// struct MAv4 normalDir;
	// struct MAv4 pointVel;
	// float wheelLatVel;
	// bool punctured;
	// float teflon;
	// struct MAv4 totalTyreForce;
	// struct MAv4 forceLong;
	// ePhysicsMaterials surface;
	// struct MAv4 flatNorm;
	// struct MAv4 flatUp;
	// MAreal s;
	// struct MAv3 objVel;
	// struct MAv3 objAngVel;
	// float brakeInput;
	// float vel;
	// float accelInput;
	// float speed;
	// float speedScale;
	// float nitroramp;
	// float stop;
	// float spinAmount;
	// float rearSurfaceFactor;
	// float paramMinRange;
	// float paramMaxRange;
	// struct MAv4 result;
	// struct MAv4 &rhs;
	// struct MAv3 objPos;
	// struct MAv3 reactforce;
	// MAreal massdiff;
	// struct MAv3 &rhs;
	// float resistance;
	// float actualLean;
	// float desiredLean;
	// bool hackUseSlideLeanAngle;
	// float slideLeanAngle;
	// float t;
	// float leanDiff;
	// float amountOfSlideLeanToUse;
	// float wheelieStoppieFactor;
	// float a;
	// float speedFactor;
	// struct MAm3 mt;
	// struct MAv3 am;
	// float twistYaw;
	// float leanFBFactor;
	// float altitude;
	// float upVel;
	// float time;
	// struct MAv4 wheelOffset;
	// struct MAq newOrientation;
	// struct MAv4 diff;
	// struct MAv3 newPosition;
	// 0x2d105c: a detached front/back wheel crashes the bike
	if (this->m_piVehicleInternal.m_pPointer->IsWheelDetached((eWheelIndex)2) ||
	    this->m_piVehicleInternal.m_pPointer->IsWheelDetached((eWheelIndex)3)) {
		this->CrashBike(true);
		return;
	}
	bool doPoolWaterTest = false;
	cVehicleProperties *params = this->GetHandlingProperties();
	MAv3 impulse = {};
	MAv3 twist = {};
	float *imp = nbp_v3(impulse);
	float *tw = nbp_v3(twist);
	AP_SET4(impulse.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(twist.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	MAm4 where = {};
	memcpy(&where, phObjectTransform((PHbaseObj *)this->m_body), sizeof(where));
	float *W[4] = {AP_F4(where.m_Matrix.col[0]), AP_F4(where.m_Matrix.col[1]),
	               AP_F4(where.m_Matrix.col[2]), AP_F4(where.m_Matrix.col[3])};
	MAv3 linearVel = {};
	phObjectGetVelocity(this->m_body, &linearVel);
	float *lin = nbp_v3(linearVel);
	lin[3] = 0.0f;
	MAv3 angularVel = {};
	phObjectGetAngularVelocity(this->m_body, &angularVel);
	float *ang = nbp_v3(angularVel);
	ang[3] = 0.0f;

	// inlined GetLineCheckType()
	int lineCheckType;
	switch ((int)this->m_piVehicleInternal.m_pPointer->GetPhysicsPriority()) {
	case 1: case 4: case 6: case 7: case 8:
		lineCheckType = 1;
		break;
	case 5:
		lineCheckType = 0x20;
		break;
	default:
		lineCheckType = 0x100;
		break;
	}

	MAv4 forceNormal[2] = {};
	float forceLateralMag[2] = {0.0f, 0.0f};
	MAv4 forceLongitudinal[2] = {};
	MAv4 wheelPos[2] = {};
	MAv4 normalDirection[2] = {};
	MAv4 lateralDirection[2] = {};
	MAv4 longitudinalDirection[2] = {};
	MAv4 susForce[2] = {};
	float newCompression[2] = {0.0f, 0.0f};
	PHobject *collisionObject[2] = {nullptr, nullptr};
	MAv4 surfacePoint[2] = {};
	const float tiny = nbp_h(0x390164efu);   // 0.0001234

	// 0x2d1370: find the surface under each wheel
	for (int i = 0; i < 2; i++) {
		AP_SET4(forceNormal[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		forceLateralMag[i] = 0.0f;
		AP_SET4(forceLongitudinal[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(normalDirection[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(lateralDirection[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(susForce[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		collisionObject[i] = nullptr;
		AP_SET4(surfacePoint[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		MAv4 wheelOffset = this->GetWheelOffset(i);
		float *wp = nbp_v(wheelPos[i]);
		float t[4];
		nbp_xform(t, W, nbp_v(wheelOffset));
		float drop = nbp_p(params, 3) * nbp_p(params, 0x19);
		wp[0] = t[0] - 0.0f;
		wp[1] = t[1] - drop;
		wp[2] = t[2] - 0.0f;
		wp[3] = t[3] - 0.0f;
		this->FindSurfaceD3P(where, &wheelPos[i], &normalDirection[i], &surfacePoint[i], &collisionObject[i], i,
		                     true, &this->m_theWheels[i].surfaceType, doPoolWaterTest, lineCheckType);
		float *n = nbp_v(normalDirection[i]);
		float *lat = nbp_v(lateralDirection[i]);
		float *sp = nbp_v(surfacePoint[i]);
		if (i == 0) {
			// front wheel: lateral direction rotated by the steering angle
			float c[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			nbp_cross(c, n, W[2]);
			c[3] = 0.0f;
			nbp_normalize(c);
			float d[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			nbp_cross(d, c, n);
			d[3] = 0.0f;
			float s = vu0_sin(this->m_steerAngle);
			float co = vu0_cos(this->m_steerAngle);
			for (int k = 0; k < 4; k++) lat[k] = d[k] * s;
			for (int k = 0; k < 4; k++) lat[k] = lat[k] + c[k] * co;
		} else {
			float c[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			nbp_cross(c, n, W[2]);
			c[3] = 0.0f;
			for (int k = 0; k < 4; k++) lat[k] = c[k];
			float *rp = nbp_v3(this->m_rearWheelRoadPos);
			rp[0] = 0.0f + sp[0];
			rp[1] = 0.0f + sp[1];
			rp[2] = 0.0f + sp[2];
			rp[3] = 0.0f;
		}
		nbp_normalize(lat);
		float diff[4];
		for (int k = 0; k < 4; k++) diff[k] = sp[k] - wp[k];
		float dy = ((diff[0] * 0.0f + diff[1] * 1.0f) + diff[2] * 0.0f) + diff[3] * 0.0f;
		float *lon = nbp_v(longitudinalDirection[i]);
		nbp_cross(lon, lat, n);
		lon[3] = 0.0f;
		newCompression[i] = dy;
		float minComp = -nbp_p(params, 0x82);
		if (dy < minComp) {
			newCompression[i] = 0.0f;
		} else if ((minComp <= newCompression[i]) && (newCompression[i] <= 0.0f)) {
			newCompression[i] = tiny;
		} else {
			float maxComp = nbp_p(params, 3);
			if (maxComp < newCompression[i]) newCompression[i] = maxComp;
		}
		for (int k = 0; k < 4; k++) wp[k] = wp[k] - W[3][k];
		if (collisionObject[i] != nullptr) {
			if (this->m_PhysicsState == eSleep) {
				phObjectWakeUp((PHbaseObj *)this->m_body);
				this->m_PhysicsState = (ePhysicsState)0;
			}
			this->m_bored = 0.0f;
		}
	}
	memcpy(&this->m_prevNormal, &normalDirection[1], 16);
	memcpy(&this->m_prevLateral, &lateralDirection[1], 16);
	memcpy(&this->m_prevLongitudinal, &longitudinalDirection[1], 16);
	float grav = phObjectMass(this->m_body) * nbp_h(0x3d23d70au);   // * 0.04
	float gravScale;
	if (newCompression[0] == 0.0f) {
		gravScale = (newCompression[1] == 0.0f) ? nbp_p(params, 0x8d) : nbp_p(params, 0x8c);
	} else {
		gravScale = nbp_p(params, 0x8c);
	}
	grav = grav * gravScale;
	float *n1 = nbp_v(normalDirection[1]);
	float *lat1 = nbp_v(lateralDirection[1]);
	float *lon1 = nbp_v(longitudinalDirection[1]);
	float linMag = nbp_sqrt(nbp_dot4(lin, lin));
	float angVelYaw = nbp_dot4(ang, n1);
	float angVelPitch = nbp_dot4(ang, lat1);
	float fwd = nbp_dot4(lin, lon1);
	float angVelRoll = nbp_dot4(ang, lon1);
	AP_SET4(impulse.m_Vector, 0.0f, grav, 0.0f, 0.0f);
	this->m_forwardVel = fwd;
	this->m_linearVelMag = linMag;
	this->m_actualSlideAngle = 0.0f;
	if (nbp_h(0x3f000000u) < linMag) {
		// 0x2d17f8: slide angle (the original subtracts lvn * (lvn . n), not n * (lvn . n))
		float lvn[4] = {lin[0], lin[1], lin[2], 0.0f};
		float d = nbp_dot4(lvn, n1);
		float v[4];
		for (int k = 0; k < 4; k++) v[k] = lvn[k] - lvn[k] * d;
		nbp_normalize(v);
		float x = nbp_dot4(v, lat1);
		this->m_actualSlideAngle = x;
		const float c0 = nbp_h(0xbc996e30u), c1 = nbp_h(0x3d981627u), c2 = nbp_h(0x3e593484u),
		            c3 = nbp_h(0x3fc90da4u), halfPi = nbp_h(0x3fc90fdbu);
		float a;
		if (x < 0.0f) {
			float nx = -x;
			float r = nbp_sqrt(1.0f - nx);
			float p = ((((nx * c0 + c1) * nx) - c2) * nx + c3) * r;
			a = p - halfPi;
		} else {
			float r = nbp_sqrt(1.0f - x);
			float p = ((((x * c0 + c1) * x) - c2) * x + c3) * r;
			a = halfPi - p;
		}
		this->m_actualSlideAngle = a;
		if (this->m_forwardVel < 0.0f) {
			if (0.0f < a) {
				this->m_actualSlideAngle = nbp_h(0x40490fdbu) - a;
			} else {
				this->m_actualSlideAngle = nbp_h(0xc0490fdbu) - a;
			}
		}
	}
	// 0x2d19b8: crash on big velocity changes
	float acceleration = this->m_forwardVel - this->m_prevForwardVel;
	float kickcivsoffeasierfactor = 1.0f;
	if ((unsigned)this->m_piVehicleInternal.m_pPointer->GetPhysicsPriority() >= 8u) kickcivsoffeasierfactor = 0.5f;
	{
		float *prev = nbp_v(this->m_prevLinearVel);
		float deltaLatVel = __builtin_fabsf(nbp_dot4(lin, W[0]) - nbp_dot4(prev, W[0]));
		float deltaNormVel = __builtin_fabsf(nbp_dot4(lin, W[1]) - nbp_dot4(prev, W[1]));
		float deltaLongVel = __builtin_fabsf(nbp_dot4(lin, W[2]) - nbp_dot4(prev, W[2]));
		float longThresh = nbp_p(params, 0x80);
		float latThresh = nbp_p(params, 0x37);
		float normThresh = nbp_p(params, 0x38);
		if (this->m_state == eBikeParked) {
			latThresh = latThresh * 0.25f;
			longThresh = longThresh * 0.25f;
		}
		if (longThresh * kickcivsoffeasierfactor < deltaLongVel) this->CrashBike(false);
		if (latThresh * kickcivsoffeasierfactor < deltaLatVel) this->CrashBike(false);
		float upY = W[2][1];
		if (nbp_h(0x3ecccccdu) < upY) normThresh = normThresh - upY * nbp_h(0x3f666666u) * normThresh;
		if (normThresh * kickcivsoffeasierfactor < deltaNormVel) this->CrashBike(false);
	}

	if ((0.0f < newCompression[0]) || (0.0f < newCompression[1])) {
		// 0x2d1bb0: on the ground
		for (int w = 0; w < 2; w++) {
			sBikeWheel &wheel = this->m_theWheels[w];
			float *n = nbp_v(normalDirection[w]);
			float *wp = nbp_v(wheelPos[w]);
			float *lat = nbp_v(lateralDirection[w]);
			float *lon = nbp_v(longitudinalDirection[w]);
			float *fn = nbp_v(forceNormal[w]);
			float *fl = nbp_v(forceLongitudinal[w]);
			float *sp = nbp_v(surfacePoint[w]);
			if (this->m_forwardVel <= nbp_h(0x3f555556u)) AP_SET4(normalDirection[w].m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
			float comp = newCompression[w];
			float dComp = comp - wheel.susCompression;
			float kPart = comp * nbp_p(params, 1);
			if (nbp_h(0x3d75c28fu) < dComp) {
				dComp = nbp_h(0x3d75c28fu);
			} else if (dComp < nbp_h(0xbd75c28fu)) {
				dComp = nbp_h(0xbd75c28fu);
			}
			float forceSuspensionMag = kPart + dComp * nbp_p(params, 2);
			if ((forceSuspensionMag < 0.0f) || (newCompression[w] == tiny)) forceSuspensionMag = 0.0f;
			float normalDir[4] = {n[0], n[1], n[2], n[3]};
			if ((normalDir[1] < 0.5f) && ((wheel.surfaceType == pmTarmac) || (wheel.surfaceType == pmConcrete))) {
				// steep tarmac/concrete: only push along the up axis when the wall faces the bike's up
				float flatNorm[4] = {normalDir[0], 0.0f, normalDir[2], normalDir[3]};
				nbp_normalize(flatNorm);
				float flatUp[4] = {W[1][0], 0.0f, W[1][2], W[1][3]};
				nbp_normalize(flatUp);
				if (nbp_dot4(flatNorm, flatUp) < nbp_h(0x3e4ccccdu)) {
					normalDir[0] = 0.0f; normalDir[1] = 1.0f; normalDir[2] = 0.0f; normalDir[3] = 0.0f;
				}
			}
			for (int k = 0; k < 4; k++) fn[k] = normalDir[k] * forceSuspensionMag;
			float pointVel[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			nbp_cross(pointVel, ang, wp);
			pointVel[3] = 0.0f;
			for (int k = 0; k < 4; k++) pointVel[k] = pointVel[k] + lin[k];
			wheel.pointVel = nbp_sqrt(nbp_dot4(pointVel, pointVel));
			if (collisionObject[w] != nullptr) {
				float *op = phObjectPosition((PHbaseObj *)collisionObject[w]);
				float rel[4] = {0.0f + sp[0], 0.0f + sp[1], 0.0f + sp[2], 0.0f};
				for (int k = 0; k < 4; k++) rel[k] = rel[k] - op[k];
				MAv3 objVel = {};
				MAv3 objAngVel = {};
				phObjectGetVelocity(collisionObject[w], &objVel);
				phObjectGetAngularVelocity(collisionObject[w], &objAngVel);
				float *ov = nbp_v3(objVel);
				float *oa = nbp_v3(objAngVel);
				float c[4] = {0.0f, 0.0f, 0.0f, oa[3]};
				nbp_cross(c, oa, rel);
				float v[4];
				for (int k = 0; k < 4; k++) v[k] = ov[k] + c[k];
				v[3] = 0.0f;
				for (int k = 0; k < 4; k++) pointVel[k] = pointVel[k] - v[k];
			}
			float wheelLatVel = nbp_dot4(pointVel, lat);
			if (nbp_h(0x41c80000u) < __builtin_fabsf(wheelLatVel)) this->CrashBike(false);
			float latMag = -(wheelLatVel * nbp_p(params, 0x46));
			forceLateralMag[w] = latMag;
			float latMax = nbp_p(params, 0x47);
			if (latMax < latMag) {
				forceLateralMag[w] = latMax;
			} else if (latMag < -latMax) {
				forceLateralMag[w] = -latMax;
			}
			// 0x2d1f94: braking
			bool front = (w == 0);
			if (this->m_brakeIsPressed) {
				float brake = this->m_accelRamp;
				bool doBrake = true;
				float b;
				if (brake < 0.0f) {
					b = this->m_theWheels[1].susCompression;
				} else if (0.0f < this->m_fBurnOutInput) {
					b = this->m_theWheels[1].susCompression;
				} else {
					doBrake = false;
					b = 0.0f;
				}
				if (doBrake) {
					if (b <= nbp_h(0x3a933f0du)) {
						b = this->m_fBurnOutInput;
					} else if (0.0f <= this->m_forwardVel) {
						b = this->m_fBurnOutInput;
					} else {
						doBrake = false;
					}
				}
				if (doBrake) {
					if (0.0f < b) brake = brake - b;
					if (0.0f < brake) brake = 0.0f;
					if (front) {
						float lv = nbp_dot4(pointVel, lon);
						if (!this->m_burnOutInput || (nbp_h(0x3ecccccdu) <= lv)) {
							float tmp[4];
							for (int k = 0; k < 4; k++) tmp[k] = lon[k] * brake;
							float p48 = nbp_p(params, 0x48);
							for (int k = 0; k < 4; k++) fl[k] = tmp[k] * p48;
						}
						if (lv < 0.0f) {
							for (int k = 0; k < 4; k++) fl[k] = fl[k] * -1.0f;
						}
						float f = (lv < 0.5f) ? 1.0f : 0.0f;
						if (__builtin_fabsf(f) != 0.0f) {
							f = __builtin_fabsf((lv < 0.5f) ? 1.0f : 0.0f);
							for (int k = 0; k < 4; k++) fl[k] = fl[k] * f;
						}
					} else {
						float f = brake * nbp_p(params, 0x49);
						for (int k = 0; k < 4; k++) fl[k] = lon[k] * f;
					}
				}
			}
			// 0x2d215c: drive on the back wheel
			if (!front) {
				float throttle = this->m_throttle;
				float burn = this->m_fBurnOutInput;
				if ((0.0f < throttle) || (0.0f < burn)) {
					float drive = throttle;
					if ((0.0f < burn) && (drive <= 0.0f)) drive = burn;
					float sf = this->m_forwardVel * nbp_h(0x3d52a6c4u);
					if (sf < 1.0f) sf = 1.0f;
					float acc = nbp_div(1.0f, sf) * nbp_p(params, 0x2b);
					float nf = 1.0f - __builtin_fabsf(this->m_forwardVel) * nbp_h(0x3c98b71bu);
					nf = (nf > 0.0f) ? nf : 0.0f;
					float nitro = (this->m_NitroRampTime * (nf * 0.75f) + 1.0f) * 1.25f;
					if (this->m_bNitro) {
						float boost = GetNitroBoost();
						acc = acc * (boost * nitro);
					}
					float surf;
					if (wheel.surfaceType == pmRailtrack) {
						float r = __builtin_fabsf(this->m_forwardVel * nbp_h(0x3d98b71bu));
						r = (r < 1.0f) ? r : 1.0f;
						surf = r * 0.125f + (1.0f - r) * 0.5f;
					} else {
						surf = GetSandTrapFactor((ePhysicsMaterials)wheel.surfaceType);
					}
					acc = acc * surf;
					float tmp[4];
					for (int k = 0; k < 4; k++) tmp[k] = lon[k] * acc;
					for (int k = 0; k < 4; k++) tmp[k] = tmp[k] * drive;
					float clutch = ((CEngineAndGearBox *)&this->m_gearBox)->GetClutch();
					for (int k = 0; k < 4; k++) fl[k] = tmp[k] * clutch;
				}
			}
			// 0x2d22d8: a shot tyre drags
			if (this->m_piVehicleInternal.m_pPointer->IsWheelShot(front ? (eWheelIndex)2 : (eWheelIndex)3)) {
				float tmp[4];
				for (int k = 0; k < 4; k++) tmp[k] = lon[k] * this->m_forwardVel;
				for (int k = 0; k < 4; k++) fl[k] = fl[k] - tmp[k] * 1.0f;
			}
			// 0x2d2354: handbrake
			if (this->m_handBrakeInput && (0.0f < newCompression[1]) && (nbp_h(0x3e4ccccdu) < this->m_linearVelMag)) {
				if (front) {
					this->m_dampYaw = 0.0f;
					this->m_lateralSlideFactor[w] = 0.4f;
					float steerRaw = this->m_steerInputRaw;
					if (steerRaw == 0.0f) {
						this->m_lateralSlideFactor[w] = 1.0f;
					} else if ((0.0f < steerRaw) != (0.0f < angVelYaw)) {
						this->m_dampYaw = -10.0f;
					} else if (nbp_h(0x3e32b8c4u) < __builtin_fabsf(this->m_actualSlideAngle)) {
						this->m_lateralSlideFactor[w] = 0.0f;
					}
					if (this->m_linearVelMag < 2.0f) this->m_lateralSlideFactor[w] = 1.0f;
				} else {
					if (newCompression[0] == 0.0f) {
						this->m_lateralSlideFactor[1] = nbp_h(0x3f7d70a4u);
					} else {
						this->m_lateralSlideFactor[w] = nbp_p(params, 0x4e);
						if (this->m_linearVelMag < 2.0f) {
							this->m_lateralSlideFactor[1] = this->m_lateralSlideFactor[1] + (2.0f - this->m_linearVelMag);
							this->m_dampYaw = nbp_p(params, 0x7a);
						}
						if (nbp_h(0x3f7d70a4u) < this->m_lateralSlideFactor[1]) this->m_lateralSlideFactor[1] = nbp_h(0x3f7d70a4u);
					}
					float sa = __builtin_fabsf(this->m_actualSlideAngle) * nbp_p(params, 0x51);
					float inv = nbp_div(1.0f, this->m_linearVelMag);
					for (int k = 0; k < 4; k++) imp[k] = imp[k] - lin[k] * sa;
					float p52 = nbp_p(params, 0x52);
					for (int k = 0; k < 4; k++) imp[k] = imp[k] - (lin[k] * inv) * p52;
				}
			}
			// 0x2d2524: burnout
			if (this->m_burnOutInput && (0.0f < newCompression[1]) && (0.0f <= this->m_forwardVel) &&
			    (this->m_linearVelMag < nbp_p(params, 0x56))) {
				this->m_dampYaw = 0.0f;
				float y = nbp_div(__builtin_fabsf(angVelYaw), nbp_p(params, 0x7c));
				if (1.0f < y) {
					y = 1.0f;
				} else if (y < 0.0f) {
					y = 0.0f;
				}
				float *fl1 = nbp_v(forceLongitudinal[1]);
				for (int k = 0; k < 4; k++) fl1[k] = fl1[k] * nbp_h(0x3f333333u);
				this->m_lateralSlideFactor[0] = 0.5f;
				this->m_lateralSlideFactor[1] = 0.0f;
				if (y < nbp_h(0x3f19999au)) {
					this->m_lateralSlideFactor[1] = 1.0f - y * nbp_h(0x3fd55555u);
					if (y < nbp_h(0x3e4ccccdu)) this->m_lateralSlideFactor[1] = 1.0f;
				}
				if (!front) {
					float steer = this->m_steerInput;
					float as = __builtin_fabsf(steer);
					if (!(as < nbp_h(0x3c23d70au))) {
						if ((steer <= 0.0f) != (0.0f < angVelYaw)) {
							this->m_lateralSlideFactor[1] = this->m_lateralSlideFactor[1] + as * 0.5f;
						}
					}
				}
				if (nbp_h(0x3f333333u) < this->m_lateralSlideFactor[1]) this->m_lateralSlideFactor[1] = nbp_h(0x3f333333u);
				if (this->m_lateralSlideFactor[1] < nbp_h(0x3dcccccdu)) this->m_lateralSlideFactor[1] = nbp_h(0x3dcccccdu);
				if (this->m_accelRamp < 0.0f) {
					this->m_lateralSlideFactor[0] = 1.0f;
					this->m_lateralSlideFactor[1] = nbp_h(0x3e19999au);
				}
				float burn = this->m_fBurnOutInput;
				this->m_lateralSlideFactor[1] = this->m_lateralSlideFactor[1] * burn + (1.0f - burn);
			}
			// 0x2d2738: a shot back tyre slides
			if (!front) {
				float shotFactor = 1.0f;
				if (this->m_piVehicleInternal.m_pPointer->IsWheelShot((eWheelIndex)3)) shotFactor = 0.75f;
				if (shotFactor != 1.0f) {
					float dy = nbp_p(params, 0x7a) * shotFactor;
					if (dy < this->m_dampYaw) this->m_dampYaw = dy;
					float steerRaw = this->m_steerInputRaw;
					float rest = 1.0f - shotFactor;
					if ((steerRaw <= 0.0f) != (0.0f < angVelYaw)) {
						if (!this->m_handBrakeInput)
							this->m_lateralSlideFactor[1] = shotFactor + rest * __builtin_fabsf(steerRaw);
					} else {
						if (!this->m_handBrakeInput)
							this->m_lateralSlideFactor[1] = shotFactor - __builtin_fabsf(steerRaw) * nbp_h(0x3dcccccdu);
					}
				}
			}
			// 0x2d282c: steep slopes lose grip
			float teflon = 1.0f;
			if (!SurfaceIsTeflonImmune((ePhysicsMaterials)wheel.surfaceType)) {
				float ny = n1[1];
				if (ny <= nbp_h(0x3f5db22du)) {
					teflon = ny;
					if (ny < 0.0f) teflon = 0.0f;
					teflon = teflon * (teflon * teflon);
				}
			}
			float lsf = this->m_lateralSlideFactor[w];
			float latForce[4];
			for (int k = 0; k < 4; k++) latForce[k] = lat[k] * forceLateralMag[w];
			for (int k = 0; k < 4; k++) latForce[k] = latForce[k] * lsf;
			for (int k = 0; k < 4; k++) latForce[k] = latForce[k] * teflon;
			float longForce[4];
			for (int k = 0; k < 4; k++) longForce[k] = fl[k] * teflon;
			if ((0.0f < newCompression[0]) && (0.0f < newCompression[1]) && (nbp_h(0x3f4ccccdu) < W[2][1])) {
				for (int k = 0; k < 4; k++) longForce[k] = longForce[k] * 0.0f;
			}
			float tyre[4] = {fn[0], fn[1], fn[2], fn[3]};
			if (0.0f < newCompression[w]) {
				for (int k = 0; k < 4; k++) tyre[k] = fn[k] + longForce[k];
			}
			float totalTyreForce[4];
			for (int k = 0; k < 4; k++) totalTyreForce[k] = tyre[k] + latForce[k];
			for (int k = 0; k < 4; k++) imp[k] = imp[k] + totalTyreForce[k];
			// 0x2d2958: twist from the suspension force (pitch axis only)
			{
				float c[4] = {0.0f, 0.0f, 0.0f, 0.0f};
				nbp_cross(c, wp, fn);
				c[3] = 0.0f;
				float d = nbp_dot4(W[0], c);
				for (int k = 0; k < 4; k++) tw[k] = tw[k] + W[0][k] * d;
			}
			if (!front && (0.0f < newCompression[1]) && (this->m_throttle == 0.0f)) {
				float c[4] = {0.0f, 0.0f, 0.0f, 0.0f};
				nbp_cross(c, wp, fl);
				c[3] = 0.0f;
				if (this->m_fBurnOutInput == 0.0f) {
					float d = nbp_dot4(W[0], c);
					for (int k = 0; k < 4; k++) tw[k] = tw[k] + W[0][k] * d;
				}
			}
			if ((0.0f < newCompression[1]) && (0.0f < newCompression[w])) {
				float c[4] = {0.0f, 0.0f, 0.0f, 0.0f};
				nbp_cross(c, wp, latForce);
				c[3] = 0.0f;
				float d = nbp_dot4(n, c);
				for (int k = 0; k < 4; k++) tw[k] = tw[k] + n[k] * d;
			}
			// 0x2d2ac0: push back on what we drive over
			if (collisionObject[w] != nullptr) {
				if (0.0f < phObjectMass(this->m_body)) {
					float *op = phObjectPosition((PHbaseObj *)collisionObject[w]);
					MAv3 objPos = {};
					float *opos = nbp_v3(objPos);
					opos[0] = (0.0f + sp[0]) - op[0];
					opos[1] = (0.0f + sp[1]) - op[1];
					opos[2] = (0.0f + sp[2]) - op[2];
					opos[3] = 0.0f - op[3];
					MAv3 reactforce = {};
					float *rf = nbp_v3(reactforce);
					rf[0] = 0.0f + (0.0f - totalTyreForce[0]);
					rf[1] = 0.0f + (0.0f - totalTyreForce[1]);
					rf[2] = 0.0f + (0.0f - totalTyreForce[2]);
					rf[3] = 0.0f;
					float massRatio = phObjectMass(collisionObject[w]);
					massRatio = nbp_div(massRatio, phObjectMass(this->m_body));
					float k1 = 1.0f - massRatio;
					k1 = (k1 > 0.0f) ? k1 : 0.0f;
					k1 = (k1 < 1.0f) ? k1 : 1.0f;
					k1 = k1 * k1;
					k1 = k1 * 4.0f;
					k1 = (k1 > 1.0f) ? k1 : 1.0f;
					k1 = k1 * massRatio;
					rf[0] = rf[0] * k1;
					rf[1] = rf[1] * k1;
					rf[2] = rf[2] * k1;
					phObjectApplyImpulse(collisionObject[w], &reactforce, &objPos);
				}
			}
		}
		this->m_theWheels[0].susCompression = newCompression[0];
		this->m_theWheels[1].susCompression = newCompression[1];

		// 0x2d2bf8: rolling resistance / drag
		float fwdVel = this->m_forwardVel;
		bool doDrag = true;
		bool doStop = false;
		if ((fwdVel <= 0.0f) && (this->m_throttle < 0.0f)) {
			doDrag = false;
			if (tiny < newCompression[1]) {
				if (nbp_h(0xbe99999au) < W[2][1]) {
					float f = fwdVel + nbp_h(0x4031c71du);
					float p5f = nbp_p(params, 0x5f);
					for (int k = 0; k < 4; k++) imp[k] = imp[k] - (W[2][k] * f) * p5f;
				} else {
					for (int k = 0; k < 4; k++) imp[k] = imp[k] - lin[k] * 40.0f;
					for (int k = 0; k < 4; k++) imp[k] = imp[k] + W[2][k] * 100.0f;
				}
			}
		}
		if (doDrag) {
			float throttle = this->m_throttle;
			float f4 = this->m_forwardVel;
			if ((throttle <= 0.0f) && (f4 <= nbp_h(0x3f555556u)) && (this->m_lateralSlideFactor[0] == 1.0f) &&
			    (this->m_lateralSlideFactor[1] == 1.0f)) {
				doStop = true;
			} else {
				throttle = this->m_throttle;
				if ((0.0f < throttle) && (f4 < 0.0f)) {
					doStop = true;
				} else if ((0.0f <= throttle) && (f4 < 0.0f) && (nbp_h(0xc031c71du) <= this->m_linearVelMag)) {
					doStop = true;
				}
			}
			if (doStop) {
				for (int k = 0; k < 4; k++) imp[k] = imp[k] - lin[k] * 40.0f;
			} else {
				float drag = nbp_p(params, 0x60) + (f4 * f4) * (nbp_p(params, 0x61) * nbp_h(0x3d41bda5u));
				if (0.0f < f4) {
					for (int k = 0; k < 4; k++) imp[k] = imp[k] - W[2][k] * drag;
				} else {
					for (int k = 0; k < 4; k++) imp[k] = imp[k] + W[2][k] * drag;
				}
			}
		}

		// 0x2d2e74: lean into the corner
		eBikeState state = this->m_state;
		bool doLean = (state != eBikeGettingPickedUp) && (state != eBikeGettingOn) && (state != eBikeGettingOff) &&
		              (state != eBikeSettingLeanSide);
		if (doLean) {
			float p6c = nbp_p(params, 0x6c);
			float lean = this->m_steerInput * p6c;
			float colY = W[0][1];
			float yawLean = 0.0f;
			bool handbrakeLean = false;
			float f4 = this->m_forwardVel;
			if ((this->m_lateralSlideFactor[1] < 1.0f) && (0.0f < f4)) {
				if (0.0f < newCompression[1]) {
					yawLean = nbp_div(angVelYaw, nbp_p(params, 0x7c));
					if (1.0f < yawLean) {
						yawLean = 1.0f;
					} else if (yawLean < -1.0f) {
						yawLean = -1.0f;
					}
					yawLean = yawLean * -p6c;
					bool blend;   // false: keep lean, use p6d
					if (this->m_handBrakeInput) {
						bool hb;
						if (__builtin_fabsf(lean) < __builtin_fabsf(yawLean)) {
							hb = true;
						} else {
							hb = ((0.0f < yawLean) != (0.0f < lean));
						}
						if (hb) {
							float lm = this->m_linearVelMag;
							if (lm < 5.0f) yawLean = (yawLean * nbp_h(0x3e4ccccdu)) * lm;
							handbrakeLean = true;
							lean = yawLean * nbp_h(0x3f333333u);
							yawLean = lean;
							blend = false;
						} else {
							blend = this->m_burnOutInput || (__builtin_fabsf(lean) < __builtin_fabsf(yawLean)) ||
							        ((0.0f < yawLean) != (0.0f < lean));
						}
					} else {
						blend = this->m_burnOutInput || (__builtin_fabsf(lean) < __builtin_fabsf(yawLean)) ||
						        ((0.0f < yawLean) != (0.0f < lean));
					}
					if (blend) {
						float burn = this->m_fBurnOutInput;
						yawLean = yawLean * nbp_h(0x3f4ccccdu);
						lean = yawLean * burn + lean * (1.0f - burn);
					}
				}
			}
			// every path loads params[0x6d] here (0x2d3098)
			lean = (this->m_throttle * nbp_p(params, 0x6d)) * lean + lean;
			if ((newCompression[0] <= 0.0f) || (newCompression[1] <= 0.0f)) {
				float f = nbp_p(params, 0x6e) - __builtin_fabsf(W[2][1]);
				if (f < 0.0f) f = 0.0f;
				lean = lean * f;
			}
			if (f4 <= 0.0f) lean = 0.0f;
			float p6f = nbp_p(params, 0x6f);
			float stoppedLean = this->m_stoppedLean;
			if (f4 < p6f) lean = lean * nbp_div(f4, p6f);
			float p70 = nbp_p(params, 0x70);
			lean = lean + stoppedLean;
			if (state == eBikeParked) {
				if (this->m_fromLeft) {
					lean = lean - nbp_h(0x3e567750u);
				} else {
					lean = (lean + nbp_h(0x3e567750u)) - (stoppedLean + stoppedLean);
				}
			}
			if (handbrakeLean && (this->m_state == eBikeBeingRiden)) lean = yawLean;
			float leanErr = lean - colY;
			if (nbp_h(0x3ecd87aeu) < leanErr) {
				leanErr = nbp_h(0x3ecd87aeu);
			} else if (leanErr < nbp_h(0xbecd87aeu)) {
				leanErr = nbp_h(0xbecd87aeu);
			}
			float tmp[4];
			for (int k = 0; k < 4; k++) tmp[k] = W[2][k] * leanErr;
			for (int k = 0; k < 4; k++) tw[k] = tw[k] + tmp[k] * p70;
		}
		// 0x2d31fc: rider leaning forward/back
		if ((0.0f < W[1][1]) || (0.0f < W[2][1])) {
			float tmp[4];
			for (int k = 0; k < 4; k++) tmp[k] = W[0][k] * this->m_leanFBInput;
			float p62 = nbp_p(params, 0x62);
			for (int k = 0; k < 4; k++) tw[k] = tw[k] + tmp[k] * p62;
		}
		// 0x2d326c: wheelie
		if (0.0f < acceleration) {
			float p63 = nbp_p(params, 0x63);
			float a = acceleration;
			if (p63 < acceleration) a = p63;
			float s = this->m_forwardVel * nbp_h(0x3e3851ebu);
			if (1.0f < s) {
				s = 1.0f;
			} else if (s < 0.0f) {
				s = 0.0f;
			}
			float ratio = nbp_div(a, p63);
			float leanFB = this->m_leanFBInput;
			float wheelieTwist = (((nbp_p(params, 0x65) - W[2][1]) * ratio) * s) * nbp_p(params, 0x64);
			float f;
			if (leanFB < 0.0f) {
				float p66 = nbp_p(params, 0x66);
				f = leanFB * (1.0f - p66) - p66;
			} else {
				f = -nbp_p(params, 0x66);
			}
			wheelieTwist = wheelieTwist * f;
			if (this->m_piVehicleInternal.m_pPointer->IsWheelShot((eWheelIndex)3)) wheelieTwist = wheelieTwist * nbp_h(0x3e99999au);
			for (int k = 0; k < 4; k++) tw[k] = tw[k] + W[0][k] * wheelieTwist;
		}
		// 0x2d33a4: damp the pitch when only the back wheel is down
		{
			float d = nbp_dot4(W[0], ang);
			float pa[4];
			for (int k = 0; k < 4; k++) pa[k] = W[0][k] * d;
			float c[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			nbp_cross(c, pa, W[1]);
			c[3] = 0.0f;
			int notUp = 1;
			if (0.0f < nbp_dot4(W[2], c)) notUp = 0;
			if ((this->m_accelInputRaw == 0.0f) && (newCompression[0] == 0.0f) && (0.0f < newCompression[1]) && (notUp == 1)) {
				float d2 = nbp_dot4(ang, W[0]);
				float wheelieDamp = (d2 * (1.0f - W[2][1])) * nbp_p(params, 0x67);
				for (int k = 0; k < 4; k++) tw[k] = tw[k] - W[0][k] * wheelieDamp;
			}
		}
		// 0x2d34b4: stoppie
		if ((acceleration < 0.0f) && (this->m_accelInputRaw < 0.0f) && (0.0f < this->m_forwardVel)) {
			float f4 = this->m_forwardVel;
			float p69 = nbp_p(params, 0x69);
			float a = acceleration;
			if (a < p69) a = p69;
			float stoppieTwist = nbp_div(a, p69) * nbp_p(params, 0x68);
			float leanFB = this->m_leanFBInput;
			if (0.0f < leanFB) {
				if (1.0f < this->m_theWheels[0].pointVel) {
					float p6b = nbp_p(params, 0x6b);
					stoppieTwist = stoppieTwist * (p6b + leanFB * (1.0f - p6b));
				}
			} else {
				stoppieTwist = stoppieTwist * nbp_p(params, 0x6b);
			}
			float p6a = nbp_p(params, 0x6a);
			float f = nbp_div(p6a - f4, p6a);
			if (f < 0.0f) f = 0.0f;
			stoppieTwist = stoppieTwist * f;
			stoppieTwist = stoppieTwist * (1.0f - __builtin_fabsf(this->m_steerInput));
			for (int k = 0; k < 4; k++) tw[k] = tw[k] + W[0][k] * stoppieTwist;
		}
		// 0x2d35d8: clip the yaw / pitch angular velocity
		float maxYaw = nbp_p(params, 0x7c);
		bool needToClipYaw = false;
		float yaw = angVelYaw;
		if (maxYaw < yaw) {
			needToClipYaw = true;
			yaw = maxYaw;
		}
		if (yaw < -maxYaw) {
			needToClipYaw = true;
			yaw = -maxYaw;
		}
		bool needToClipPitch = false;
		float pitch = angVelPitch;
		if (4.0f < pitch) {
			needToClipPitch = true;
			pitch = 4.0f;
		}
		if (pitch < -4.0f) {
			needToClipPitch = true;
			pitch = -4.0f;
		}
		if (needToClipYaw || needToClipPitch) {
			MAv3 am = {};
			float v[4];
			for (int k = 0; k < 4; k++) v[k] = lat1[k] * pitch + n1[k] * yaw;
			for (int k = 0; k < 4; k++) v[k] = v[k] + lon1[k] * angVelRoll;
			v[0] = 0.0f + v[0];
			v[1] = 0.0f + v[1];
			v[2] = 0.0f + v[2];
			v[3] = 0.0f;
			MAm3 mt = {};
			mt.getInverse(*(MAm3 *)phObjectInverseMassMatrix(this->m_body));
			float *m0 = mt.m_Matrix.f[0], *m1 = mt.m_Matrix.f[1], *m2 = mt.m_Matrix.f[2];
			float *amv = nbp_v3(am);
			for (int k = 0; k < 3; k++) amv[k] = (m0[k] * v[0] + m1[k] * v[1]) + m2[k] * v[2];
			amv[3] = m0[3];
			phObjectAngularMomentumSet(this->m_body, &am);
			if (needToClipYaw) {
				float d = nbp_dot4(tw, n1);
				if ((d <= 0.0f) != (0.0f < yaw)) {
					for (int k = 0; k < 4; k++) tw[k] = tw[k] - n1[k] * d;
				}
			}
		}
		// 0x2d3794: limit the yaw twist
		{
			float d = nbp_dot4(tw, n1);
			if (0.0f < __builtin_fabsf(d) - nbp_h(0x41c7aa6bu)) {
				for (int k = 0; k < 4; k++) tw[k] = tw[k] - n1[k] * d;
				float lim = (0.0f < d) ? nbp_h(0x41c7aa6bu) : -nbp_h(0x41c7aa6bu);
				for (int k = 0; k < 4; k++) tw[k] = tw[k] + n1[k] * lim;
			}
		}
		// 0x2d381c: damping
		float pitchDamp;
		if ((pitch < 0.0f) && (0.0f < newCompression[1]) && (newCompression[0] < tiny)) {
			float leanFB = this->m_leanFBInput;
			float f = 3.0f;
			if (leanFB < 0.0f) f = (leanFB + leanFB) + 3.0f;
			pitchDamp = (pitch * nbp_p(params, 0x78)) * f;
		} else {
			pitchDamp = pitch * nbp_p(params, 0x78);
		}
		for (int k = 0; k < 4; k++) tw[k] = tw[k] - lat1[k] * pitchDamp;
		float yawDamp = yaw * this->m_dampYaw;
		for (int k = 0; k < 4; k++) tw[k] = tw[k] - n1[k] * yawDamp;
		float lsf1 = this->m_lateralSlideFactor[1];
		this->m_lateralSlideFactor[0] = 1.0f;
		float rollDamp = angVelRoll * nbp_p(params, 0x79);
		for (int k = 0; k < 4; k++) tw[k] = tw[k] - lon1[k] * rollDamp;
		lsf1 = lsf1 + nbp_p(params, 0x81);
		this->m_lateralSlideFactor[1] = lsf1;
		if (1.0f < lsf1) this->m_lateralSlideFactor[1] = 1.0f;
		// 0x2d3938
		{
			float p72 = nbp_p(params, 0x72);
			float msd = this->m_maxSteerDiff * p72;
			this->m_maxSteerDiff = msd;
			float p73 = nbp_p(params, 0x73);
			if (p73 < msd) {
				this->m_maxSteerDiff = p73;
			} else if (msd < -p73) {
				this->m_maxSteerDiff = -p73;
			}
			p72 = nbp_p(params, 0x72);
			msd = this->m_maxSteerSlowDiff * p72;
			this->m_maxSteerSlowDiff = msd;
			p73 = nbp_p(params, 0x73);
			if (p73 < msd) {
				this->m_maxSteerSlowDiff = p73;
			} else if (msd < -p73) {
				this->m_maxSteerSlowDiff = -p73;
			}
		}
		if (this->m_dampYaw < 0.0f) this->m_dampYaw = 0.0f;
		this->m_dampYaw = this->m_dampYaw + nbp_p(params, 0x7b);
		if (nbp_p(params, 0x7a) < this->m_dampYaw) this->m_dampYaw = nbp_p(params, 0x7a);
		if ((this->m_throttle == 0.0f) && (__builtin_fabsf(this->m_forwardVel) <= nbp_h(0x3e0e38e4u)) &&
		    (this->m_lateralSlideFactor[0] == 1.0f) && (this->m_lateralSlideFactor[1] == 1.0f) && (0.0f < newCompression[1])) {
			this->m_stoppedLean = nbp_h(0xbd567750u);
		} else {
			this->m_stoppedLean = 0.0f;
		}
		this->m_wheelsInWaterCount = 0;
		this->m_lastGroundHeight = W[3][1];
		memcpy(&this->m_prevLinearVel, lin, 16);
	} else {
		// 0x2d3b34: in the air
		float rise = W[3][1] - this->m_lastGroundHeight;
		if ((4.0f < rise) && (0.0f < lin[1])) {
			imp[1] = imp[1] + (-lin[1]) * nbp_p(params, 0);
		} else if (9.0f < lin[1]) {
			imp[1] = imp[1] + (9.0f - lin[1]) * nbp_p(params, 0);
		}
		float tmp[4];
		for (int k = 0; k < 4; k++) tmp[k] = W[0][k] * this->m_leanFBInput;
		float p62 = nbp_p(params, 0x62);
		for (int k = 0; k < 4; k++) tw[k] = tw[k] + tmp[k] * p62;
		for (int k = 0; k < 4; k++) tmp[k] = W[1][k] * this->m_steerInput;
		p62 = nbp_p(params, 0x62);
		for (int k = 0; k < 4; k++) tw[k] = tw[k] + (tmp[k] * p62) * nbp_h(0xbe99999au);
		this->m_theWheels[0].susCompression = 0.0f;
		this->m_theWheels[1].susCompression = 0.0f;
		float p7d = nbp_p(params, 0x7d);
		this->m_wheelsInWaterCount = 0;
		memcpy(&this->m_prevLinearVel, lin, 16);
		for (int k = 0; k < 4; k++) tw[k] = tw[k] - ang[k] * p7d;
	}
	// 0x2d3a8c / 0x2d3c6c: sinking in water, then apply everything
	{
		MAv3 sinkImp = {};
		MAv3 sinkTwist = {};
		float sunk = this->m_sinking.Step(sinkImp, sinkTwist, doPoolWaterTest, this->m_wheelsInWaterCount);
		if (nbp_h(0x3dcccccdu) < sunk) this->m_bikeIsSunk = true;
		float *si = nbp_v3(sinkImp);
		float *st = nbp_v3(sinkTwist);
		float a[4], b[4];
		for (int k = 0; k < 4; k++) a[k] = si[k] * 1.0f;
		for (int k = 0; k < 4; k++) b[k] = st[k] * 1.0f;
		a[3] = 0.0f;
		b[3] = 0.0f;
		for (int k = 0; k < 4; k++) imp[k] = imp[k] + a[k];
		for (int k = 0; k < 4; k++) tw[k] = tw[k] + b[k];
		phObjectApplyImpulseAtCOG(this->m_body, &impulse, &twist);
	}

	// 0x2d3cf0: get on / off / pick up animation
	if ((unsigned)(this->m_state - 3) < 4u) {
		float t = nbp_div(this->m_animTimer, this->m_animTime);
		if (1.0f < t) t = 1.0f;
		MAv4 wheelOffset = this->GetWheelOffset(1);
		float *wo = nbp_v(wheelOffset);
		MAq newOrientation = this->m_animStartOrientation;
		float oldW[4][4];
		memcpy(oldW, &where, sizeof(oldW));
		float *oldC[4] = {oldW[0], oldW[1], oldW[2], oldW[3]};
		newOrientation = newOrientation.slerp(this->m_animFinalOrientation, t);
		phObjectOrientationSet((PHbaseObj *)this->m_body, &newOrientation);
		float *tr = phObjectTransform((PHbaseObj *)this->m_body);
		float oldPos[4];
		nbp_xform(oldPos, oldC, wo);
		memcpy(&where, tr, sizeof(where));
		float newPos[4];
		nbp_xform(newPos, W, wo);
		float diff[4];
		for (int k = 0; k < 4; k++) diff[k] = newPos[k] - oldPos[k];
		MAv3 newPosition = {};
		float *np = nbp_v3(newPosition);
		np[0] = 0.0f + W[3][0];
		np[1] = 0.0f + W[3][1];
		np[2] = 0.0f + W[3][2];
		np[3] = 0.0f;
		np[0] = np[0] - diff[0];
		np[2] = np[2] - diff[2];
		phObjectPositionSet((PHbaseObj *)this->m_body, &newPosition);
		const float maxAngle = nbp_h(0x3edf66f4u);   // 0.43633235
		eBikeState state = this->m_state;
		bool startNeg = this->m_frontWheelAngleStart < 0.0f;
		if ((unsigned char)this->m_fromLeft == 1) {
			if (state == eBikeGettingOn) {
				if (startNeg) {
					this->m_frontWheelAngleForAnim = t * maxAngle + -maxAngle;
				} else {
					this->m_frontWheelAngleForAnim = maxAngle - t * maxAngle;
				}
			} else if (state == eBikeGettingOff) {
				this->m_frontWheelAngleForAnim = t * -maxAngle;
			} else if (state == eBikeGettingPickedUp) {
				float a = this->m_frontWheelAngleForAnim - nbp_h(0x3da3d70au);
				this->m_frontWheelAngleForAnim = a;
				if (a < -maxAngle) this->m_frontWheelAngleForAnim = -maxAngle;
			}
		} else {
			if (state == eBikeGettingOn) {
				if (startNeg) {
					this->m_frontWheelAngleForAnim = t * maxAngle + -maxAngle;
				} else {
					this->m_frontWheelAngleForAnim = maxAngle - t * maxAngle;
				}
			} else if (state == eBikeGettingOff) {
				this->m_frontWheelAngleForAnim = t * maxAngle;
			} else if (state == eBikeGettingPickedUp) {
				if (startNeg) {
					this->m_frontWheelAngleForAnim = this->m_frontWheelAngleForAnim + nbp_h(0x3e23d70au);
				} else {
					this->m_frontWheelAngleForAnim = this->m_frontWheelAngleForAnim + nbp_h(0x3da3d70au);
				}
				if (maxAngle < this->m_frontWheelAngleForAnim) this->m_frontWheelAngleForAnim = maxAngle;
			} else if (state == eBikeSettingLeanSide) {
				if (startNeg) this->m_frontWheelAngleForAnim = t * nbp_h(0x3f5f66f4u) + -maxAngle;
			}
		}
		if (1.0f <= t) {
			if ((unsigned)(this->m_state - 3) < 4u) {
				this->m_state = eBikeParked;
			} else {
				this->m_state = eBikeBeingRiden;
			}
		}
		this->m_animTimer = this->m_animTimer + 1.0f;
	}
	// 0x2d4044
	for (int i = 0; i < 2; i++) this->m_bHitDynamic[i] = collisionObject[i] != nullptr;
}

// 0x2d40d8 CBikeHandling::CrashedBikePhysics
void CBikeHandling::CrashedBikePhysics() {
	// locals in the PS2 build (incl. inlined callees):
	// bool doPoolWaterTest;
	// struct cVehicleProperties *params;
	// struct MAv4 impulse;
	// struct MAv4 twist;
	// struct MAm4 where;
	// struct MAv4 linearVel;
	// struct MAv4 angularVel;
	// struct MAv4 forceNormal[2];
	// struct MAv4 forceLateral[2];
	// struct MAv4 forceLongitudinal[2];
	// struct MAv4 wheelPos[2];
	// struct MAv4 normalDirection[2];
	// struct MAv4 lateralDirection[2];
	// struct MAv4 longitudinalDirection[2];
	// struct MAv4 susForce[2];
	// float newCompression[2];
	// PHushort type;
	// float grav;
	// int i;
	// struct MAv4 surfacePoint;
	// PHobject *phitobj;
	// uint128_t t1;
	// uint128_t t2;
	// int w;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// MAreal dummy;
	// MAreal result;
	// MAreal y;
	// struct MAv4 dampLinearVel;
	// struct MAv3 imp;
	// struct MAv3 twit;
	// float kPart;
	// float suspensionVel;
	// float dampPart;
	// float forceSuspensionMag;
	// float forceLateralMag;
	// bool punctured;
	// MAreal s;
	// float amount;
	// float altitude;
	// float upVel;
	bool doPoolWaterTest = false;
	cVehicleProperties *params = this->GetHandlingProperties();
	this->m_actualSlideAngle = 0.0f;
	MAv3 impulse = {};
	MAv3 twist = {};
	float *imp = nbp_v3(impulse);
	float *tw = nbp_v3(twist);
	this->m_maxSteerDiff = nbp_p(params, 0x71);
	this->m_maxSteerSlowDiff = nbp_p(params, 0x71);
	MAm4 where = {};
	memcpy(&where, phObjectTransform((PHbaseObj *)this->m_body), sizeof(where));
	float *W[4] = {AP_F4(where.m_Matrix.col[0]), AP_F4(where.m_Matrix.col[1]),
	               AP_F4(where.m_Matrix.col[2]), AP_F4(where.m_Matrix.col[3])};
	MAv3 linearVel = {};
	phObjectGetVelocity(this->m_body, &linearVel);
	float *lin = nbp_v3(linearVel);
	lin[3] = 0.0f;
	MAv3 angularVel = {};
	phObjectGetAngularVelocity(this->m_body, &angularVel);
	float *ang = nbp_v3(angularVel);
	ang[3] = 0.0f;

	// inlined GetLineCheckType()
	int lineCheckType;
	switch ((int)this->m_piVehicleInternal.m_pPointer->GetPhysicsPriority()) {
	case 1: case 4: case 6: case 7: case 8:
		lineCheckType = 1;
		break;
	case 5:
		lineCheckType = 0x20;
		break;
	default:
		lineCheckType = 0x100;
		break;
	}

	MAv4 forceNormal[2] = {};
	MAv4 forceLateral[2] = {};
	MAv4 forceLongitudinal[2] = {};
	MAv4 wheelPos[2] = {};
	MAv4 normalDirection[2] = {};
	MAv4 lateralDirection[2] = {};
	MAv4 longitudinalDirection[2] = {};
	MAv4 susForce[2] = {};
	float newCompression[2] = {0.0f, 0.0f};
	MAv4 surfacePoint = {};   // one local for both wheels, not cleared between them
	PHobject *phitobj = nullptr;

	// 0x2d43d0: find the surface under each wheel (canCrashBike = false)
	for (int i = 0; i < 2; i++) {
		AP_SET4(forceLateral[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(forceLongitudinal[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(normalDirection[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(lateralDirection[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(susForce[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(forceNormal[i].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		MAv4 wheelOffset = this->GetWheelOffset(i);
		float *wp = nbp_v(wheelPos[i]);
		float t[4];
		nbp_xform(t, W, nbp_v(wheelOffset));
		float drop = nbp_p(params, 3) * nbp_p(params, 0x19);
		wp[0] = t[0] - 0.0f;
		wp[1] = t[1] - drop;
		wp[2] = t[2] - 0.0f;
		wp[3] = t[3] - 0.0f;
		phitobj = nullptr;
		this->FindSurfaceD3P(where, &wheelPos[i], &normalDirection[i], &surfacePoint, &phitobj, i, false,
		                     &this->m_theWheels[i].surfaceType, doPoolWaterTest, lineCheckType);
		float *n = nbp_v(normalDirection[i]);
		float *lat = nbp_v(lateralDirection[i]);
		float *sp = nbp_v(surfacePoint);
		if (i == 0) {
			// front wheel: lateral direction rotated by the steering angle
			float c[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			nbp_cross(c, n, W[2]);
			c[3] = 0.0f;
			nbp_normalize(c);
			float d[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			nbp_cross(d, c, n);
			d[3] = 0.0f;
			float s = vu0_sin(this->m_steerAngle);
			float co = vu0_cos(this->m_steerAngle);
			for (int k = 0; k < 4; k++) lat[k] = d[k] * s;
			for (int k = 0; k < 4; k++) lat[k] = lat[k] + c[k] * co;
		} else {
			float c[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			nbp_cross(c, n, W[2]);
			c[3] = 0.0f;
			for (int k = 0; k < 4; k++) lat[k] = c[k];
		}
		nbp_normalize(lat);
		float *lon = nbp_v(longitudinalDirection[i]);
		nbp_cross(lon, lat, n);
		lon[3] = 0.0f;
		float diff[4];
		for (int k = 0; k < 4; k++) diff[k] = sp[k] - wp[k];
		float dy = ((diff[0] * 0.0f + diff[1] * 1.0f) + diff[2] * 0.0f) + diff[3] * 0.0f;
		newCompression[i] = dy;
		if (dy <= 0.0f) {
			newCompression[i] = 0.0f;
		} else {
			float maxComp = nbp_p(params, 3);
			if (maxComp < newCompression[i]) newCompression[i] = maxComp;
		}
		for (int k = 0; k < 4; k++) wp[k] = wp[k] - W[3][k];
	}
	float *lon1 = nbp_v(longitudinalDirection[1]);
	this->m_forwardVel = nbp_dot4(lin, lon1);
	if ((this->m_state == eBikeCrashing) && (__builtin_fabsf(this->m_forwardVel) < nbp_h(0x3f0e38e4u))) {
		if (nbp_sqrt(nbp_dot4(lin, lin)) < nbp_h(0x3f0e38e4u)) this->m_state = eBikeCrashed;
	}
	this->m_linearVelMag = nbp_sqrt(nbp_dot4(lin, lin));
	float grav = phObjectMass(this->m_body) * nbp_h(0x3d23d70au);   // * 0.04
	float gravScale;
	if (newCompression[0] == 0.0f) {
		gravScale = (newCompression[1] == 0.0f) ? nbp_p(params, 0x8d) : nbp_p(params, 0x8c);
	} else {
		gravScale = nbp_p(params, 0x8c);
	}
	grav = grav * gravScale;
	AP_SET4(impulse.m_Vector, 0.0f, grav, 0.0f, 0.0f);

	if ((0.0f < newCompression[0]) || (0.0f < newCompression[1])) {
		// 0x2d47b0: on the ground
		for (int w = 0; w < 2; w++) {
			bool front = (w == 0);
			if (front) {
				if (this->m_piVehicleInternal.m_pPointer->IsWheelDetached((eWheelIndex)2)) continue;
			} else {
				if (this->m_piVehicleInternal.m_pPointer->IsWheelDetached((eWheelIndex)3)) continue;
			}
			float *n = nbp_v(normalDirection[w]);
			float *wp = nbp_v(wheelPos[w]);
			float *lat = nbp_v(lateralDirection[w]);
			float *lon = nbp_v(longitudinalDirection[w]);
			float *fn = nbp_v(forceNormal[w]);
			float *flat = nbp_v(forceLateral[w]);
			float *fl = nbp_v(forceLongitudinal[w]);
			float comp = newCompression[w];
			float dComp = comp - this->m_theWheels[w].susCompression;
			float kPart = comp * nbp_p(params, 1);
			if (nbp_h(0x3d75c28fu) < dComp) {
				dComp = nbp_h(0x3d75c28fu);
			} else if (dComp < nbp_h(0xbd75c28fu)) {
				dComp = nbp_h(0xbd75c28fu);
			}
			float forceSuspensionMag = kPart + dComp * nbp_p(params, 2);
			if (forceSuspensionMag < 0.0f) forceSuspensionMag = 0.0f;
			for (int k = 0; k < 4; k++) fn[k] = n[k] * forceSuspensionMag;
			float pointVel[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			nbp_cross(pointVel, ang, wp);
			pointVel[3] = 0.0f;
			for (int k = 0; k < 4; k++) pointVel[k] = pointVel[k] + lin[k];
			float latMax = nbp_p(params, 0x47) * 0.25f;
			float forceLateralMag = -(nbp_dot4(pointVel, lat) * nbp_p(params, 0x46));
			if (latMax < forceLateralMag) {
				forceLateralMag = latMax;
			} else if (forceLateralMag < -latMax) {
				forceLateralMag = -latMax;
			}
			for (int k = 0; k < 4; k++) flat[k] = lat[k] * forceLateralMag;
			// a shot tyre drags
			if (this->m_piVehicleInternal.m_pPointer->IsWheelShot(front ? (eWheelIndex)2 : (eWheelIndex)3)) {
				float tmp[4];
				for (int k = 0; k < 4; k++) tmp[k] = lon[k] * this->m_forwardVel;
				for (int k = 0; k < 4; k++) fl[k] = fl[k] - tmp[k] * 1.0f;
			}
			if (0.0f < newCompression[w]) {
				float tyre[4];
				for (int k = 0; k < 4; k++) tyre[k] = fn[k] + flat[k];
				for (int k = 0; k < 4; k++) tyre[k] = tyre[k] + fl[k];
				for (int k = 0; k < 4; k++) imp[k] = imp[k] + tyre[k];
				float c[4] = {0.0f, 0.0f, 0.0f, 0.0f};
				nbp_cross(c, wp, fn);
				c[3] = 0.0f;
				for (int k = 0; k < 4; k++) tw[k] = tw[k] + c[k];
				float halfLat[4];
				for (int k = 0; k < 4; k++) halfLat[k] = flat[k] * 0.5f;
				nbp_cross(c, wp, halfLat);
				c[3] = 0.0f;
				for (int k = 0; k < 4; k++) tw[k] = tw[k] + c[k];
			}
		}
		// 0x2d4aac: lying on its side: roll it back up
		if ((W[1][1] < nbp_h(0x3e4ccccdu)) && (nbp_h(0x3f4ccccdu) < __builtin_fabsf(W[2][1]))) {
			float amount = (nbp_h(0x3e4ccccdu) - W[1][1]) * nbp_h(0x4326aaaau);
			if (100.0f < amount) amount = 100.0f;
			if (this->m_steerAngle < 0.0f) amount = -amount;
			for (int k = 0; k < 4; k++) tw[k] = tw[k] + lon1[k] * amount;
		}
		this->m_theWheels[0].susCompression = newCompression[0];
		this->m_theWheels[1].susCompression = newCompression[1];
		float p7e = nbp_p(params, 0x7e);
		for (int k = 0; k < 4; k++) tw[k] = tw[k] - ang[k] * p7e;
		float dampLinearVel[4];
		float p7f = nbp_p(params, 0x7f);
		for (int k = 0; k < 4; k++) dampLinearVel[k] = lin[k] * p7f;
		dampLinearVel[1] = 0.0f;
		for (int k = 0; k < 4; k++) imp[k] = imp[k] - dampLinearVel[k];
		for (int w = 0; w < 2; w++) {
			if (newCompression[w] < nbp_h(0x3dcccccdu)) {
				float pv = this->m_theWheels[w].pointVel * nbp_h(0x3f733333u);
				this->m_theWheels[w].pointVel = pv;
				if (__builtin_fabsf(pv) < nbp_h(0x3d4ccccdu)) this->m_theWheels[w].pointVel = 0.0f;
			}
		}
		this->m_wheelsInWaterCount = 0;
		this->m_lastGroundHeight = W[3][1];
		memcpy(&this->m_prevLinearVel, lin, 16);
	} else {
		// 0x2d4d14: in the air
		float altitude = W[3][1] - this->m_lastGroundHeight;
		if ((4.0f < altitude) && (0.0f < lin[1])) {
			imp[1] = imp[1] + (-lin[1]) * nbp_p(params, 0);
		} else if (9.0f < lin[1]) {
			imp[1] = imp[1] + (9.0f - lin[1]) * nbp_p(params, 0);
		}
		float pv = this->m_theWheels[0].pointVel * nbp_h(0x3f733333u);
		this->m_theWheels[0].susCompression = 0.0f;
		this->m_theWheels[1].susCompression = 0.0f;
		this->m_theWheels[0].pointVel = pv;
		if (__builtin_fabsf(pv) < nbp_h(0x3d4ccccdu)) this->m_theWheels[0].pointVel = 0.0f;
		pv = this->m_theWheels[1].pointVel * nbp_h(0x3f733333u);
		this->m_theWheels[1].pointVel = pv;
		if (__builtin_fabsf(pv) < nbp_h(0x3d4ccccdu)) this->m_theWheels[1].pointVel = 0.0f;
		float dampLinearVel[4];
		float p7f = nbp_p(params, 0x7f);
		for (int k = 0; k < 4; k++) dampLinearVel[k] = lin[k] * p7f;
		dampLinearVel[1] = 0.0f;
		for (int k = 0; k < 4; k++) imp[k] = imp[k] - dampLinearVel[k];
		float p7e = nbp_p(params, 0x7e);
		this->m_wheelsInWaterCount = 0;
		memcpy(&this->m_prevLinearVel, lin, 16);
		for (int k = 0; k < 4; k++) tw[k] = tw[k] - ang[k] * p7e;
	}
	// 0x2d4c88 / 0x2d4e5c: sinking in water, then apply everything
	{
		MAv3 sinkImp = {};
		MAv3 sinkTwist = {};
		this->m_sinking.Step(sinkImp, sinkTwist, doPoolWaterTest, this->m_wheelsInWaterCount);
		float *si = nbp_v3(sinkImp);
		float *st = nbp_v3(sinkTwist);
		float a[4], b[4];
		for (int k = 0; k < 4; k++) a[k] = si[k] * 1.0f;
		for (int k = 0; k < 4; k++) b[k] = st[k] * 1.0f;
		a[3] = 0.0f;
		b[3] = 0.0f;
		for (int k = 0; k < 4; k++) imp[k] = imp[k] + a[k];
		for (int k = 0; k < 4; k++) tw[k] = tw[k] + b[k];
		phObjectApplyImpulseAtCOG(this->m_body, &impulse, &twist);
	}
	// 0x2d4ec4: swing the front wheel
	if (0.0f < W[0][1]) {
		this->m_frontWheelAngleForAnim = this->m_frontWheelAngleForAnim + nbp_h(0x3da3d70au);
	} else {
		this->m_frontWheelAngleForAnim = this->m_frontWheelAngleForAnim - nbp_h(0x3da3d70au);
	}
	if (nbp_h(0x3edf66f4u) < this->m_frontWheelAngleForAnim) {
		this->m_frontWheelAngleForAnim = nbp_h(0x3edf66f4u);
	} else if (this->m_frontWheelAngleForAnim < nbp_h(0xbedf66f4u)) {
		this->m_frontWheelAngleForAnim = nbp_h(0xbedf66f4u);
	}
}

// 0x2d4f98 CBikeHandling::GetWheelOffset
struct MAv4 CBikeHandling::GetWheelOffset(int i) {
	// locals in the PS2 build (incl. inlined callees):
	// float radiusTube;
	// float radiusWheel;
	// struct cVehicleProperties *params;
	// struct MAm4 localToWorld;
	// struct MAv4 offsetHubToTube;
	// float RadiusTube;
	// bool punctured;
	// struct MAv4 offsetTubeToGroundInWorld;
	// struct MAm4 wToLocal;
	// struct MAv4 OffsetBikeToContactPatch;
	// int w;
	// float angleScaleDown;
	// float leanScaleDown;
	// MAreal x;
  IVehicle *pIVar1;
  MAv4 MVar3;
  bool punctured;
  cVehicleProperties *params;
  float *pfVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  MAm4 localToWorld;
  MAm4 wToLocal;
  
  fVar14 = 0.1f;
  fVar15 = ((this->m_piSpecification).m_pPointer)->m_WheelRadii[2] - 0.1f;
  params = this->GetHandlingProperties();
  pfVar6 = (float *)phObjectTransform((PHbaseObj *)this->m_body);
  AP_F4(localToWorld.m_Matrix.col[0])[0] = *pfVar6;
  AP_F4(localToWorld.m_Matrix.col[0])[1] = pfVar6[1];
  AP_F4(localToWorld.m_Matrix.col[0])[2] = pfVar6[2];
  AP_F4(localToWorld.m_Matrix.col[0])[3] = pfVar6[3];
  AP_F4(localToWorld.m_Matrix.col[1])[0] = pfVar6[4];
  AP_F4(localToWorld.m_Matrix.col[1])[1] = pfVar6[5];
  AP_F4(localToWorld.m_Matrix.col[1])[2] = pfVar6[6];
  AP_F4(localToWorld.m_Matrix.col[1])[3] = pfVar6[7];
  AP_F4(localToWorld.m_Matrix.col[2])[0] = pfVar6[8];
  AP_F4(localToWorld.m_Matrix.col[2])[1] = pfVar6[9];
  AP_F4(localToWorld.m_Matrix.col[2])[2] = pfVar6[10];
  AP_F4(localToWorld.m_Matrix.col[2])[3] = pfVar6[0xb];
  AP_F4(localToWorld.m_Matrix.col[3])[0] = pfVar6[0xc];
  AP_F4(localToWorld.m_Matrix.col[3])[1] = pfVar6[0xd];
  AP_F4(localToWorld.m_Matrix.col[3])[2] = pfVar6[0xe];
  AP_F4(localToWorld.m_Matrix.col[3])[3] = pfVar6[0xf];
  if (i == 0) {
    fVar10 = 1.0f - ABS(this->m_drawAngle) * 0.04583662f;
    fVar12 = 1.0f - (ABS(AP_F4(localToWorld.m_Matrix.col[0])[1]) / BITCAST(float,params->m_TweakVals[0x6c].data)) * 0.08f;
    fVar14 = fVar10 * fVar14 * fVar12;
    fVar15 = fVar15 * fVar10 * fVar12;
  }
  fVar12 = AP_F4(this->m_theWheels[i].wheelDispD3P.m_Vector)[0];
  fVar7 = AP_F4(this->m_theWheels[i].wheelDispD3P.m_Vector)[1];
  fVar8 = AP_F4(this->m_theWheels[i].wheelDispD3P.m_Vector)[2];
  fVar9 = AP_F4(localToWorld.m_Matrix.col[2])[0] * AP_F4(localToWorld.m_Matrix.col[2])[0];
  fVar11 = AP_F4(localToWorld.m_Matrix.col[2])[2] * AP_F4(localToWorld.m_Matrix.col[2])[2];
  fVar13 = -fVar15 * AP_F4(localToWorld.m_Matrix.col[2])[1];
  fVar10 = fVar14;
  if (i != 0) {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
    punctured = (pIVar1)->IsWheelShot(eWheelBL);
  }
  else {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
    punctured = (pIVar1)->IsWheelShot(eWheelFL);
  }
  if (punctured != false) {
    fVar14 = fVar10 * 0.5f;
  }
  fVar14 = -fVar14;
  ((MAm4 *)(&wToLocal))->MAm4::getTranspose(localToWorld);
  AP_F4(MVar3.m_Vector)[0] =
       fVar12 + 0.0f +
       AP_F4(wToLocal.m_Matrix.col[0])[0] * 0.0f + AP_F4(wToLocal.m_Matrix.col[1])[0] * fVar14 +
       AP_F4(wToLocal.m_Matrix.col[2])[0] * 0.0f + AP_F4(wToLocal.m_Matrix.col[3])[0] * 0.0f;
  AP_F4(MVar3.m_Vector)[1] =
       fVar7 + -fVar15 * SQRT(fVar9 + fVar11) +
       AP_F4(wToLocal.m_Matrix.col[0])[1] * 0.0f + AP_F4(wToLocal.m_Matrix.col[1])[1] * fVar14 +
       AP_F4(wToLocal.m_Matrix.col[2])[1] * 0.0f + AP_F4(wToLocal.m_Matrix.col[3])[1] * 0.0f;
  AP_F4(MVar3.m_Vector)[2] =
       fVar8 + fVar13 +
       AP_F4(wToLocal.m_Matrix.col[0])[2] * 0.0f + AP_F4(wToLocal.m_Matrix.col[1])[2] * fVar14 +
       AP_F4(wToLocal.m_Matrix.col[2])[2] * 0.0f + AP_F4(wToLocal.m_Matrix.col[3])[2] * 0.0f;
  AP_F4(MVar3.m_Vector)[3] = 1.0f;
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x2d51a8 CBikeHandling::ProcessInput
void CBikeHandling::ProcessInput() {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *params;
	// float steerInputRaw2;
	// float steerInputRaw15;
	// float flickFactor;
	// float steerDiff;
	// float steerSlowDiff;
	// float newAngle;
	// float abVel;
	// float drawAngle;
	// float usualAngle;
	// float scaleDownMoreQuickly;
	// MAreal x;
	// float factor;
	// float bigAngle;
	// float blendFactor;
  cVehicleProperties *params;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  params = this->GetHandlingProperties();
  fVar3 = this->m_leanFBInput;
  if (0.0f <= fVar3) {
    if (0.1f <= fVar3) {
      fVar3 = fVar3 - 0.1f;
      goto LAB_002d5250;
    }
    this->m_leanFBInput = 0.0f;
  }
  else if (-0.1f < fVar3) {
    this->m_leanFBInput = 0.0f;
  }
  else {
    fVar3 = fVar3 + 0.1f;
LAB_002d5250:
    this->m_leanFBInput = fVar3 * 1.1111112f;
  }
  fVar3 = this->m_accelInputRaw;
  if (fVar3 <= 0.0f) {
    this->m_accelRamp = fVar3;
  }
  else {
    this->m_accelRamp = this->m_accelRamp + (fVar3 - this->m_accelRamp) * 0.15f;
  }
  fVar3 = this->m_steerInputRaw;
  fVar5 = fVar3 * fVar3;
  this->m_throttle = this->m_accelRamp;
  if (fVar3 < 0.0f) {
    fVar5 = -fVar5;
  }
  fVar6 = (fVar5 + fVar3) * 0.5f;
  fVar5 = 0.18f - this->m_forwardVel * 0.0011076924f;
  if (fVar3 == 0.0f) {
    fVar5 = fVar5 * 1.2f;
  }
  fVar5 = fVar5 * BITCAST(float,params->m_TweakVals[0x83].data);
  fVar3 = (fVar6 - this->m_steerInput) * fVar5;
  if ((0.0f < this->m_maxSteerDiff == 0.0f < fVar3) && (this->m_resetSteering == false)) {
    fVar4 = this->m_maxSteerDiff;
  }
  else {
    fVar4 = BITCAST(float,params->m_TweakVals[0x71].data);
    if (0.0f < fVar3) {
      this->m_maxSteerDiff = fVar4;
    }
    else {
      this->m_maxSteerDiff = -fVar4;
    }
    fVar4 = this->m_maxSteerDiff;
  }
  if (ABS(fVar3) <= ABS(fVar4)) {
    fVar2 = BITCAST(float,params->m_TweakVals[0x71].data);
    fVar4 = fVar3;
    if (ABS(fVar2) < ABS(fVar3)) {
      this->m_maxSteerDiff = fVar3;
    }
    else if (0.0f < fVar3) {
      this->m_maxSteerDiff = fVar2;
    }
    else {
      this->m_maxSteerDiff = -fVar2;
    }
  }
  this->m_steerInput = this->m_steerInput + fVar4;
  if (fVar6 == 0.0f) {
    fVar5 = fVar5 * 3.0f;
  }
  if (this->m_lateralSlideFactor[1] < 1.0f) {
    fVar5 = 1.0f;
  }
  fVar5 = (fVar6 - this->m_steerInputSlow) * fVar5;
  if (0.0f < this->m_maxSteerSlowDiff == 0.0f < fVar5) {
    fVar3 = this->m_maxSteerSlowDiff;
  }
  else {
    fVar3 = BITCAST(float,params->m_TweakVals[0x71].data);
    if (0.0f < fVar5) {
      this->m_maxSteerSlowDiff = fVar3;
    }
    else {
      this->m_maxSteerSlowDiff = -fVar3;
    }
    fVar3 = this->m_maxSteerSlowDiff;
  }
  if (ABS(fVar5) <= ABS(fVar3)) {
    fVar6 = BITCAST(float,params->m_TweakVals[0x71].data);
    fVar3 = fVar5;
    if (ABS(fVar6) < ABS(fVar5)) {
      this->m_maxSteerSlowDiff = fVar5;
    }
    else if (0.0f < fVar5) {
      this->m_maxSteerSlowDiff = fVar6;
    }
    else {
      this->m_maxSteerSlowDiff = -fVar6;
    }
  }
  fVar5 = ABS(this->m_forwardVel);
  fVar3 = this->m_steerInputSlow + fVar3;
  this->m_resetSteering = false;
  fVar6 = fVar3 * 0.7853982f;
  this->m_steerInputSlow = fVar3;
  if (1.0f < fVar5) {
    fVar3 = BITCAST(float,params->m_TweakVals[0x89].data);
    fVar4 = BITCAST(float,params->m_TweakVals[0x88].data);
    if (fVar5 < fVar3) {
      fVar2 = BITCAST(float,params->m_TweakVals[0x87].data);
      fVar4 = fVar2 + (fVar4 - fVar2) * (fVar5 / fVar3);
    }
    fVar6 = fVar6 / (fVar5 * fVar4);
  }
  if (fVar6 <= 0.7853982f) {
    if (-0.7853982f <= fVar6) {
      fVar3 = this->m_lateralSlideFactor[1];
      goto LAB_002d55f0;
    }
    fVar6 = -0.7853982f;
  }
  else {
    fVar6 = 0.7853982f;
  }
  fVar3 = this->m_lateralSlideFactor[1];
LAB_002d55f0:
  if (fVar3 == 1.0f) {
    this->m_steerAngle =
         this->m_steerAngle +
         (fVar6 - this->m_steerAngle) * BITCAST(float,params->m_TweakVals[0x84].data) * 0.7f;
  }
  else {
    this->m_steerAngle = this->m_steerAngle + (fVar6 - this->m_steerAngle);
  }
  fVar5 = this->m_steerAngle * 0.5555556f;
  fVar3 = ABS(1.0f / (this->m_forwardVel * 0.2f));
  if (1.0f < fVar3) {
    fVar3 = 1.0f;
  }
  if (this->m_lateralSlideFactor[1] == 1.0f) {
    fVar5 = fVar5 * fVar3;
  }
  if (this->m_handBrakeInput == false) {
    fVar3 = 0.0f;
    if (this->m_forwardVel < 11.111112f) {
      fVar3 = fVar5;
    }
  }
  else {
    fVar3 = ABS(this->m_actualSlideAngle) * 1.2732394f;
    if (1.0f < fVar3) {
      fVar3 = 1.0f;
    }
    fVar3 = fVar5 * (1.0f - fVar3) + this->m_steerInput * 0.43633235f * fVar3;
  }
  this->m_drawAngle = this->m_drawAngle + (fVar3 - this->m_drawAngle) * 0.6f;
  return;
}

// 0x2d5758 CBikeHandling::CrashBike
void CBikeHandling::CrashBike(bool forceCrash) {
  eBikeState eVar1;
  IVehicle *pIVar2;
  bool bVar4;
  CAutoPtr_ICharacter_int_ CVar5;
  VehicleAcquisitionAutoPtrClass pVVar6;
  
  if (this->m_TrainingWheels == eNone || forceCrash) {
    eVar1 = this->m_state;
    bVar4 = false;
    if (((eVar1 != eBikeCrashing) && (eVar1 != eBikeCrashed)) && (eVar1 != eBikeGettingPickedUp)) {
      bVar4 = eVar1 != eBikeGettingOn;
    }
    if (bVar4) {
      pIVar2 = (this->m_piVehicleInternal).m_pPointer;
      this->m_state = eBikeCrashing;
      CVar5 = (pIVar2)->GetDriver();
      if (CVar5.m_pPointer != (ICharacter *)0x0) {
        pIVar2 = (this->m_piVehicleInternal).m_pPointer;
        CVar5 = (pIVar2)->GetDriver();
        ((CVar5.m_pPointer))->ExitVehicle(eChangeVehicle_Crashed)
        ;
        pVVar6 = vehicleAcquisitionGetSingleton();
        (pVVar6)->acquirableVehicleManagerReturnVehicle(this->m_piVehicle);
      }
    }
  }
  return;
}

// 0x2d5848 CBikeHandling::CalcTopSpeed
float CBikeHandling::CalcTopSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *params;
	// struct MAcubic zx;
	// float a;
	// float b;
	// float d;
	// MAreal a;
	// MAreal b;
	// MAreal d;
  IVehicle *pIVar1;
  eVehicleType type;
  cVehicleProperties *params;
  float fVar3;
  MAcubic zx;
  
  if (this->m_TrainingWheels == eNone) {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
  }
  else {
    if (this->m_TrainingWheels == eD3Default) {
      type = (((CVehicleSpecification *)(this->m_piSpecification).m_pPointer))->CVehicleSpecification::GetVehicleClass();
      params = CVehicleSpecification::GetBaseHandlingCharacteristics(type);
      goto LAB_002d58a8;
    }
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
  }
  if (pIVar1 == nullptr) {
    params = &((this->m_piSpecification).m_pPointer)->m_HandlingMagicVals;
  }
  else {
    params = (pIVar1)->GetVehicleProperties();
  }
LAB_002d58a8:
  zx.a = BITCAST(float,params->m_TweakVals[0x61].data) * -0.0473f;
  zx.c = BITCAST(MAreal,params->m_TweakVals[0x60].data);
  zx.d = BITCAST(float,params->m_TweakVals[0x2b].data) * 19.444445f;
  zx.nroots = -1;
  zx.b = 0.0f;
  maSolveCubic(&zx);
  if (zx.nroots == 1) {
    fVar3 = zx.roots[0] * 0.96f;
  }
  else {
    fVar3 = 50.000004f;
  }
  return fVar3;
}

// 0x2d5970 CreateInPlace_CBikeHandling
void CreateInPlace_CBikeHandling(void *pmemory) {
  new ((void *)(pmemory)) CBikeHandling();
  return;
}

// 0x2d5990 CBikeHandling::Initialise
bool CBikeHandling::Initialise(struct MAv4 v4Position, struct MAq qOrientation, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// float afCompressions[8];
  unsigned __int128 auVar1;
  bool bVar2;
  float afCompressions [8];
  
  auVar1 = (unsigned __int128)0x0;
  (this->m_piSpecification).m_pPointer = piSpecification.m_pPointer;
  (this->m_piVehicleInternal).m_pPointer = (IVehicle *)0x0;
  ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetRestSuspensionCompression(afCompressions, true);
  bVar2 = this->CoreInitialise(AP_VEC<MAv4>((auVar1 | (unsigned __int128)v4Position.m_Vector)), AP_VEC<MAq>((auVar1 | (unsigned __int128)qOrientation.m_Quaternion)), piSpecification);
  return bVar2;
}

// 0x2d5a00 CBikeHandling::MsgBikeRiderBailed
void CBikeHandling::MsgBikeRiderBailed() {
  IVehicle *pIVar1;
  eVehiclePriority physicsPriority;
  
  this->CrashBike(true);
  pIVar1 = (this->m_piVehicleInternal).m_pPointer;
  physicsPriority = (pIVar1)->GetPhysicsPriority();
  if (8 < (uint)physicsPriority) {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
    (pIVar1)->SetPhysicsPriority(eVehicleControlCivAIBeached);
  }
  this->m_steerInputSlow = -1.0f;
  this->m_steerInputRaw = -1.0f;
  this->m_steerInput = -1.0f;
  return;
}

// 0x2d5a88 CBikeHandling::BikeGetState
eBikeState CBikeHandling::BikeGetState() {
  return this->m_state;
}

// 0x2d5a90 CBikeHandling::BikeGetMovementState
eBikeMovementState CBikeHandling::BikeGetMovementState() {
  return this->m_movestate;
}

// 0x2d5a98 CBikeHandling::GetBikeRiderData
bool CBikeHandling::GetBikeRiderData(struct sBikeRiderData &bikeData) {
  MAreal wheelAngle;
  
  bikeData.m_leanFrontBack = this->m_leanFBInput;
  bikeData.m_StoppieWheelie = this->m_leanFBInput;
  wheelAngle = (this)->GetWheelAngle();
  bikeData.m_steerAngle = wheelAngle;
  bikeData.m_leanAngle = this->m_steerInputRaw;
  bikeData.m_throttle = this->m_throttle;
  return true;
}

// 0x2d5b00 CBikeHandling::GetMatrix
struct MAm4 CBikeHandling::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  __ret = this->GetUninterpolatedMatrix();
  return __ret;
}

// 0x2d5b28 CBikeHandling::GetMatrix
struct MAm4 CBikeHandling::GetMatrix(float t) {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  MAm4 MStack_70;
  
  MStack_70 = this->GetUninterpolatedMatrix();
  __ret = LinearInterpolate(this->m_m4PreviousMatrix, MStack_70, t, 1, 2);
  return __ret;
}

// 0x2d5b90 CBikeHandling::MakeInfiniteMass
bool CBikeHandling::MakeInfiniteMass() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bOKToMakeHackHeavy;
  IVehicle *pIVar1;
  bool bOKToMakeHackHeavy;
  PHmulti *multi;
  
  bOKToMakeHackHeavy = true;
  pIVar1 = (this->m_piVehicleInternal).m_pPointer;
  multi = (pIVar1)->GetMulti();
  if (multi != nullptr) {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
    bOKToMakeHackHeavy = (pIVar1)->DissolveMulti(false);
  }
  if (bOKToMakeHackHeavy != false) {
    phObjectMakeHackHeavyCar(this->m_body);
    this->m_PhysicsState = eMobileInfiniteMass;
  }
  return bOKToMakeHackHeavy;
}

// 0x2d5c18 CBikeHandling::GoToSleep
void CBikeHandling::GoToSleep(bool sleep) {
	if (sleep) {
		if (this->m_PhysicsState == ePhysicsState__eNormal) {
			// IVehicle vtable[79] GetMulti, vtable[78] DissolveMulti
			if (this->m_piVehicleInternal.m_pPointer->GetMulti() == nullptr ||
				this->m_piVehicleInternal.m_pPointer->DissolveMulti(false)) {
				phObjectMakeSleeping(this->m_body);
				this->m_PhysicsState = eSleep;
			}
		}
	} else if (this->m_PhysicsState == eSleep) {
		phObjectWakeUp((PHbaseObj *)this->m_body);
		this->m_PhysicsState = ePhysicsState__eNormal;
	}
}

// 0x2d5cc8 CBikeHandling::GetPosition
struct MAv4 CBikeHandling::GetPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 transform;
	float *transform = phObjectTransform((PHbaseObj *)this->m_body);   // the PS2 copies the whole matrix: col[3]
	struct MAv4 position;
	AP_SET4(position.m_Vector, transform[12], transform[13], transform[14], transform[15]);
	return position;
}

// 0x2d5d08 CBikeHandling::GetOrientation
struct MAq CBikeHandling::GetOrientation() {
	float *orientation = phObjectOrientation(this->m_body);
	MAq result;
	for (int i = 0; i < 4; i++) {
		AP_F4(result.m_Quaternion)[i] = orientation[i];
	}
	return result;
}

// 0x2d5d28 CBikeHandling::GetHeading
MAreal CBikeHandling::GetHeading() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 temp;
	float *temp = phObjectTransform((PHbaseObj *)this->m_body);   // the PS2 copies the whole matrix: col[2].x, col[2].z
	return maATan2(temp[8], temp[10]);
}

// 0x2d5d70 CBikeHandling::GetSpeed
MAreal CBikeHandling::GetSpeed() {
  return this->m_forwardVel;
}

// 0x2d5d78 CBikeHandling::GetVelocity
struct MAv4 CBikeHandling::GetVelocity() {
  float *pfVar1;
  MAv4 MVar2;
  float fVar3;
  
  fVar3 = 1.0f;
  pfVar1 = (float *)phObjectVelocity(this->m_body);
  AP_F4(MVar2.m_Vector)[0] = *pfVar1 * fVar3;
  AP_F4(MVar2.m_Vector)[1] = pfVar1[1] * fVar3;
  AP_F4(MVar2.m_Vector)[2] = pfVar1[2] * fVar3;
  AP_F4(MVar2.m_Vector)[3] = fVar3 - fVar3;
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x2d5db0 CBikeHandling::GetHandbrakeState
bool CBikeHandling::GetHandbrakeState() {
  return this->m_handBrakeInput;
}

// 0x2d5db8 CBikeHandling::GetFrontWheelSpeed
MAreal CBikeHandling::GetFrontWheelSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// float v;
	// MAreal x;
	// MAreal oldval;
  float fVar1;
  float fVar2;
  
  fVar2 = this->m_theWheels[0].pointVel;
  if (ABS(fVar2) < 0.15f) {
    fVar2 = 0.0f;
  }
  if (this->m_forwardVel < 0.0f) {
    fVar2 = -fVar2;
  }
  fVar1 = this->m_fTimeSinceLastUpdate / _13CBikeHandling_m_fUpdateInterval;
  return BITCAST(float,BITCAST(int,fVar2) * (uint)(fVar2 < 50.0f) | (uint)(fVar2 >= 50.0f) * 0x42480000) * fVar1 +
         this->m_prevFrontWheelSpeed * (1.0f - fVar1);
}

// 0x2d5e38 CBikeHandling::GetWheelSuspensionCompressions
void CBikeHandling::GetWheelSuspensionCompressions(float *afCompressions) {
  float *pfVar1;
  float *pfVar2;
  
  pfVar2 = afCompressions;
  pfVar1 = afCompressions;
  do {
    *pfVar1 = 0.0f;
    pfVar2 = pfVar2 + 1;
    pfVar1 = pfVar1 + 1;
  } while (pfVar2 < afCompressions + 8);
  afCompressions[2] = this->m_theWheels[0].susCompression;
  afCompressions[3] = this->m_theWheels[1].susCompression;
  return;
}

// 0x2d5e78 CBikeHandling::GetWheelDrawOffsets
void CBikeHandling::GetWheelDrawOffsets(float *afCompressions) {
  float *pfVar1;
  float *pfVar2;
  
  pfVar2 = afCompressions + 8;
  pfVar1 = afCompressions;
  do {
    *pfVar1 = 0.0f;
    afCompressions = afCompressions + 1;
    pfVar1 = pfVar1 + 1;
  } while (afCompressions < pfVar2);
  return;
}

// 0x2d5ea0 CBikeHandling::GetWheelDrawAngle
MAreal CBikeHandling::GetWheelDrawAngle() {
  return 0.0f;
}

// 0x2d5eb0 CBikeHandling::GetWheelAngle
MAreal CBikeHandling::GetWheelAngle() {
  eBikeState state;
  
  state = this->m_state;
  if ((((uint32)(state - eBikeGettingOn) < 2u) || (state == eBikeParked)) || (state == eBikeSettingLeanSide)) {
    return this->m_frontWheelAngleForAnim;
  }
  return this->m_drawAngle;
}

// 0x2d5ee8 CBikeHandling::GetRPM
MAreal CBikeHandling::GetRPM() {
  MAreal rPM;
  
  rPM = ((CEngineAndGearBox *)(&this->m_gearBox))->GetRPM();
  return rPM;
}

// 0x2d5f08 CBikeHandling::GetEngineLoad
MAreal CBikeHandling::GetEngineLoad() {
  MAreal engineLoad;
  
  engineLoad = ((CEngineAndGearBox *)(&this->m_gearBox))->GetEngineLoad();
  return engineLoad;
}

// 0x2d5f28 CBikeHandling::IsBraking
bool CBikeHandling::IsBraking() {
  bool bVar1;
  
  bVar1 = false;
  if ((0.0f < this->m_forwardVel) && (this->m_throttle < 0.0f)) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x2d5f60 CBikeHandling::IsEngineRunning
bool CBikeHandling::IsEngineRunning() {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *params;
  cVehicleProperties *params;
  MAreal rPM;
  
  params = this->GetHandlingProperties();
  rPM = (this)->GetRPM();
  return BITCAST(float,params->m_TweakVals[0x28].data) * 0.3f < rPM;
}

// 0x2d5fd0 CBikeHandling::IsReversing
bool CBikeHandling::IsReversing() {
  bool bVar1;
  
  bVar1 = false;
  if (((this->m_forwardVel < 0.0f) && (this->m_throttle <= 0.0f)) && (bVar1 = true, this->m_theWheels[1].susCompression <= 0.0001234f)) {
    bVar1 = false;
  }
  return bVar1;
}

// 0x2d6030 CBikeHandling::GetSurfaceUnderWheel
int32 CBikeHandling::GetSurfaceUnderWheel(eWheelIndex wheel) {
  float fVar1;
  
  if (wheel == eWheelFL) {
    fVar1 = this->m_theWheels[0].susCompression;
  }
  else {
    if (wheel != eWheelFR) goto LAB_002d6070;
    fVar1 = this->m_theWheels[0].susCompression;
  }
  if (0.0001f < fVar1) {
    return this->m_theWheels[0].surfaceType;
  }
LAB_002d6070:
  if (((wheel == eWheelBL) || (wheel == eWheelBR)) && (0.0001f < this->m_theWheels[1].susCompression) ) {
    return this->m_theWheels[1].surfaceType;
  }
  return -1;
}

// 0x2d60b8 CBikeHandling::GetUninterpolatedMatrix
struct MAm4 CBikeHandling::GetUninterpolatedMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float *pfVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  pfVar1 = (float *)phObjectTransform((PHbaseObj *)this->m_body);
  fVar2 = pfVar1[1];
  fVar3 = pfVar1[2];
  fVar4 = pfVar1[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], *pfVar1, fVar2, fVar3, fVar4);
  fVar2 = pfVar1[5];
  fVar3 = pfVar1[6];
  fVar4 = pfVar1[7];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], pfVar1[4], fVar2, fVar3, fVar4);
  fVar2 = pfVar1[9];
  fVar3 = pfVar1[10];
  fVar4 = pfVar1[0xb];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], pfVar1[8], fVar2, fVar3, fVar4);
  fVar2 = pfVar1[0xd];
  fVar3 = pfVar1[0xe];
  fVar4 = pfVar1[0xf];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], pfVar1[0xc], fVar2, fVar3, fVar4);
  return __ret;
}

// 0x2d6108 CBikeHandling::TimeToUpdate
bool CBikeHandling::TimeToUpdate() {
  float fVar1;
  
  fVar1 = this->m_fTimeSinceLastUpdate + 0.008333334f;
  this->m_fTimeSinceLastUpdate = fVar1;
  if (0.04f < fVar1) {
    this->m_fTimeSinceLastUpdate = fVar1 - 0.04f;
    return true;
  }
  return false;
}

// 0x2d6150 CBikeHandling::GetPhysicsObject
PHobject *CBikeHandling::GetPhysicsObject() {
  return this->m_body;
}

// 0x2d6158 CBikeHandling::GetHandlingProperties
struct cVehicleProperties *CBikeHandling::GetHandlingProperties() {
  IVehicle *pIVar1;
  eVehicleType type;
  cVehicleProperties *pcVar2;
  
  if (this->m_TrainingWheels == eNone) {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
  }
  else {
    if (this->m_TrainingWheels == eD3Default) {
      type = (((CVehicleSpecification *)(this->m_piSpecification).m_pPointer))->CVehicleSpecification::GetVehicleClass();
      pcVar2 = CVehicleSpecification::GetBaseHandlingCharacteristics(type);
      return pcVar2;
    }
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
  }
  if (pIVar1 == nullptr) {
    pcVar2 = &((this->m_piSpecification).m_pPointer)->m_HandlingMagicVals;
  }
  else {
    pcVar2 = (pIVar1)->GetVehicleProperties();
  }
  return pcVar2;
}

// 0x3d07e8 CBikeHandling::GetLodHint
ELodHint CBikeHandling::GetLodHint() {
  return ELodHint_Whatever;
}

// 0x3d07f0 CBikeHandling::SetLodHint
void CBikeHandling::SetLodHint(ELodHint eLodHint) {
  if ((eLodHint == ELodHint_DontDraw) || (eLodHint == ELodHint_DrawShadowOnly)) {
    ((CBikeHandling__sExhaustFX *)(&this->m_ExFX))->Stop();
  }
  return;
}

// 0x3d0820 CBikeHandling::GetReplaySnapshotSizeAndAlignment
struct SSizeAndAlignment CBikeHandling::GetReplaySnapshotSizeAndAlignment() {
	struct SSizeAndAlignment result;
	result.nSize = 0x50;   // sizeof(sBikeReplaySnapshotData) on the PS2
	result.nAlignment = 0x10;
	return result;
}

// 0x3d0838 CBikeHandling::SaveReplaySnapshot
void CBikeHandling::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sBikeReplaySnapshotData *pData;
	// int i;
	struct sBikeReplaySnapshotData *pData = (struct sBikeReplaySnapshotData *)pBuffer;
	pData->physics.Get(this->m_body);
	for (int i = 0; i < 2; i++) {
		pData->wheels[i].suspension = this->m_theWheels[i].susCompression;
	}
}

// 0x3d0898 CBikeHandling::RestoreReplaySnapshot
void CBikeHandling::RestoreReplaySnapshot(void *pBuffer1, void *pBuffer2, float frac) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sBikeReplaySnapshotData interm;
	// struct sBikeReplaySnapshotData *pData;
	// struct sBikeReplaySnapshotData &data1;
	// struct sBikeReplaySnapshotData &data2;
	// float frac;
	// float ifrac;
	// PHobject *pObj;
	struct sBikeReplaySnapshotData interm;
	for (int i = 0; i < 2; i++) {
		interm.wheels[i].suspension = 0.0f;
	}
	struct sBikeReplaySnapshotData *pData = (struct sBikeReplaySnapshotData *)pBuffer1;
	if (pBuffer2 != nullptr) {
		struct sBikeReplaySnapshotData &data1 = *(struct sBikeReplaySnapshotData *)pBuffer1;
		struct sBikeReplaySnapshotData &data2 = *(struct sBikeReplaySnapshotData *)pBuffer2;
		interm.physics.LinearInterpolate(data1.physics, data2.physics, frac);
		float ifrac = 1.0f - frac;
		for (int i = 0; i < 2; i++) {
			// as on the PS2: both wheels weighted by (1 - frac)
			interm.wheels[i].suspension = data1.wheels[i].suspension * ifrac + data2.wheels[i].suspension * ifrac;
		}
		pData = &interm;
	}
	PHobject *pObj = this->m_body;
	phObjectPositionAndOrientationSet((PHbaseObj *)pObj, &pData->physics.position, &pData->physics.orientation);
	phObjectVelocitySet(pObj, &pData->physics.velocity);
	phObjectAngularMomentumSet(pObj, &pData->physics.AM);
	for (int i = 0; i < 2; i++) {
		this->m_theWheels[i].susCompression = pData->wheels[i].suspension;
	}
}

// 0x3d09c8 CBikeHandling::ApplyPhysicsState
void CBikeHandling::ApplyPhysicsState(struct IOverridePhysics__cMaskedSnapshot *pState) {
  bool bVar1;
  float steer;
  
  this->m_bored = 0.0f;
  this->GoToSleep(false);
  pState->Apply(this->m_body);
  bVar1 = pState->UseSteer();
  if (bVar1) {
    steer = pState->GetSteer();
    this->m_drawAngle = steer;
  }
  bVar1 = pState->ShortHop();
  this->NotifyTeleport(bVar1);
  return;
}

// 0x3d0a40 CBikeHandling::MsgDriverInVehicle
void CBikeHandling::MsgDriverInVehicle(bool inVehicle) {
  this->m_hasDriver = inVehicle;
  this->m_hasEverHadDriver = this->m_hasEverHadDriver != false || inVehicle;
  if (inVehicle) {
    this->m_state = eBikeBeingRiden;
  }
  return;
}

// 0x3d0a68 CBikeHandling::MsgEngineOnAlready
void CBikeHandling::MsgEngineOnAlready() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 forwardVel;
	// uint justincase;
	// MAreal result;
	// struct MAv3 dummy;
  bool isEngineRunning;
  int justincase;
  MAv3 forwardVel = {};   // written by the callee; zeroed so a mocked callee reads the same on both sides
  
  justincase = 5;
  phObjectGetVelocity(this->m_body,&forwardVel);
  do {
    ((CEngineAndGearBox *)(&this->m_gearBox))->Step(SQRT(AP_F4(forwardVel.m_Vector)[0] * AP_F4(forwardVel.m_Vector)[0] + AP_F4(forwardVel.m_Vector)[1] * AP_F4(forwardVel.m_Vector)[1] + AP_F4(forwardVel.m_Vector)[2] * AP_F4(forwardVel.m_Vector)[2]), 0.5f, false, false, true);
    isEngineRunning = this->IsEngineRunning();
    justincase = justincase + -1;
    if (isEngineRunning) {
      return;
    }
  } while (justincase != 0);
  return;
}

// 0x3d0af8 CBikeHandling::ResetWheels
void CBikeHandling::ResetWheels() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 id;
  IVehicle *pIVar1;
  MAm4 id;
  
  AP_F4(id.m_Matrix.col[3])[0] = 0.0f;
  AP_F4(id.m_Matrix.col[3])[1] = 0.0f;
  AP_F4(id.m_Matrix.col[3])[2] = 0.0f;
  AP_F4(id.m_Matrix.col[3])[3] = 1.0f;
  AP_F4(id.m_Matrix.col[0])[0] = 1.0f;
  AP_F4(id.m_Matrix.col[0])[1] = 0.0f;
  AP_F4(id.m_Matrix.col[0])[2] = 0.0f;
  AP_F4(id.m_Matrix.col[0])[3] = 0.0f;
  AP_F4(id.m_Matrix.col[2])[0] = 0.0f;
  AP_F4(id.m_Matrix.col[2])[1] = 0.0f;
  AP_F4(id.m_Matrix.col[2])[2] = 1.0f;
  AP_F4(id.m_Matrix.col[2])[3] = 0.0f;
  AP_F4(id.m_Matrix.col[1])[0] = 0.0f;
  AP_F4(id.m_Matrix.col[1])[1] = 1.0f;
  AP_F4(id.m_Matrix.col[1])[2] = 0.0f;
  AP_F4(id.m_Matrix.col[1])[3] = 0.0f;
  if (this->m_HBindex != -1) {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
    (pIVar1)->MoveAMovingPart(this->m_HBindex, id, false, true);
  }
  if (this->m_FFindex != -1) {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
    (pIVar1)->MoveAMovingPart(this->m_FFindex, id, false, true);
  }
  if (this->m_SAindex != -1) {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
    (pIVar1)->MoveAMovingPart(this->m_SAindex, id, false, true);
  }
  return;
}

// 0x3d0bd8 CBikeHandling::Teleport
void CBikeHandling::Teleport(struct MAv4 position, struct MAq orientation, struct MAv4 velocity) {
  MAv3 MStack_40;
  MAv3 MStack_30;
  MAq MStack_20;
  
  AP_COPY4(MStack_40.m_Vector, velocity.m_Vector);
  AP_COPY4(MStack_20.m_Quaternion, orientation.m_Quaternion);
  AP_COPY4(MStack_30.m_Vector, position.m_Vector);
  phObjectVelocitySet(this->m_body,&MStack_40);
  phObjectPositionAndOrientationSet((PHbaseObj *)this->m_body,&MStack_30,&MStack_20);
  (this)->NotifyTeleport(false);
  return;
}

// 0x3d0c38 CBikeHandling::NotifyTeleport
void CBikeHandling::NotifyTeleport(bool shorthop) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 velocity;
	// struct MAm4 where;
	// MAreal result;
	struct MAv3 velocity = {};   // written by the callee; zeroed so a mocked callee reads the same on both sides
	phObjectGetVelocity(this->m_body, &velocity);
	const float *v = AP_F4(velocity.m_Vector);
	AP_SET4(this->m_prevLinearVel.m_Vector, v[0] * 1.0f, v[1] * 1.0f, v[2] * 1.0f, 0.0f);   // vmulw by vf0.w, then w = 0
	float *transform = phObjectTransform((PHbaseObj *)this->m_body);   // the PS2 copies the whole matrix
	const float *p = AP_F4(this->m_prevLinearVel.m_Vector);
	this->m_forwardVel = ((p[0] * transform[8] + p[1] * transform[9]) + p[2] * transform[10]) + p[3] * transform[11];
	if (!shorthop) {
		this->m_m4PreviousMatrix = this->GetUninterpolatedMatrix();
	}
}

// 0x3d0d00 CBikeHandling::SetVehicle
void CBikeHandling::SetVehicle(struct CAutoPtr_IVehicle_int_ piVehicle) {
  (this->m_piVehicle).m_pPointer = piVehicle.m_pPointer;
  (this->m_piVehicleInternal).m_pPointer = piVehicle.m_pPointer;
  return;
}

// 0x3d0d10 CBikeHandling::UnSetVehicle
void CBikeHandling::UnSetVehicle() {
  CISFXServer *this_00;
  
  (this->m_piVehicleInternal).m_pPointer = (IVehicle *)0x0;
  this_00 = (CISFXServer *)(this->m_piSFXServer).m_pPointer;
  (this->m_piVehicle).m_pPointer = (IVehicle *)0x0;
  if ((this->m_rearWheelSFX).pWheelSmoke != (CVSfxWheelSmoke *)0x0) {
    ((CISFXServer *)(this_00))->CISFXServer::ReleaseWheelSmokeFX((this->m_rearWheelSFX).pWheelSmoke);
  }
  if ((this->m_rearWheelSFX).pWheelDust != (CVSfxDust *)0x0) {
    ((CISFXServer *)(this_00))->CISFXServer::ReleaseDustFX((this->m_rearWheelSFX).pWheelDust);
  }
  if ((this->m_rearWheelSFX).pLeaves != (CSfxLeaves *)0x0) {
    ((CISFXServer *)(this_00))->CISFXServer::ReleaseLeavesFX((this->m_rearWheelSFX).pLeaves);
  }
  if ((this->m_rearWheelSFX).pWheelSkids != (CVSkidmark *)0x0) {
    ((CISFXServer *)(this_00))->CISFXServer::ReleaseSkidmarkFX((this->m_rearWheelSFX).pWheelSkids);
  }
  ((CBikeHandling__sExhaustFX *)(&this->m_ExFX))->CBikeHandling__sExhaustFX::Shutdown(CAutoPtr_ISFXServer_int_{(decltype(CAutoPtr_ISFXServer_int_::m_pPointer))((this->m_piSFXServer).m_pPointer)});
  return;
}

// 0x3d0da0 CBikeHandling::GetCreationDataVersion
uint32 CBikeHandling::GetCreationDataVersion() {
  return 1;
}

// 0x3d0da8 CBikeHandling::UseAIOverrideHandling
void CBikeHandling::UseAIOverrideHandling(eCheatSettings setting) {
  eCheatSettings TrainingWheels;
  
  TrainingWheels = this->m_TrainingWheels;
  this->m_TrainingWheels = setting;
  if (setting != TrainingWheels) {
    this->UpdatePhysicsValues();
  }
  return;
}

// 0x3d0dd0 CBikeHandling::UpdatePhysicsValues
void CBikeHandling::UpdatePhysicsValues() {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *params;
  cVehicleProperties *params;
  
  params = this->GetHandlingProperties();
  this->m_maxSteerDiff = BITCAST(float,params->m_TweakVals[0x71].data);
  this->m_maxSteerSlowDiff = BITCAST(float,params->m_TweakVals[0x71].data);
  this->m_dampYaw = BITCAST(float,params->m_TweakVals[0x7a].data);
  return;
}

// 0x3d0e10 CBikeHandling::UseRecordedVehiclePhysics
void CBikeHandling::UseRecordedVehiclePhysics(bool unused0) {
  return;
}

// 0x3d0e18 CBikeHandling::SetEngineTweak
void CBikeHandling::SetEngineTweak(float unused0) {
  return;
}

// 0x3d0e20 CBikeHandling::SetTractionTweak
void CBikeHandling::SetTractionTweak(float unused0) {
  return;
}

// 0x3d0e28 CBikeHandling::IsImmobilised
bool CBikeHandling::IsImmobilised() {
  return false;
}

// 0x3d0e30 CBikeHandling::MakeStatic
bool CBikeHandling::MakeStatic() {
  return false;
}

// 0x3d0e38 CBikeHandling::MakeDynamic
bool CBikeHandling::MakeDynamic() {
  return false;
}

// 0x3d0e40 CBikeHandling::GetPhysicsState
ePhysicsState CBikeHandling::GetPhysicsState() {
  return this->m_PhysicsState;
}

// 0x3d0e48 CBikeHandling::GetWheelContactFrame
bool CBikeHandling::GetWheelContactFrame(eWheelIndex i, struct MAm4 &out, float unused2, bool unused3) {
  return false;
}

// 0x3d0e50 CBikeHandling::GetAllWheelContactFrames
void CBikeHandling::GetAllWheelContactFrames(struct MAm4 *frame, bool *valid, float fStepFraction, bool dointerp) {
  bool *pbVar1;
  bool *pbVar2;
  
  pbVar2 = valid + 8;
  pbVar1 = valid;
  do {
    *pbVar1 = false;
    valid = valid + 1;
    pbVar1 = pbVar1 + 1;
  } while (valid < pbVar2);
  return;
}

// 0x3d0e78 CBikeHandling::DonateWheelSuspensionCompressions
void CBikeHandling::DonateWheelSuspensionCompressions(float *unused0, struct MAv4 *unused1, int *unused2) {
  return;
}

// 0x3d0e80 CBikeHandling::ActivateDirectPositioningWithSuspensionMode
void CBikeHandling::ActivateDirectPositioningWithSuspensionMode(bool unused0) {
  return;
}

// 0x3d0e88 CBikeHandling::IsStopped
bool CBikeHandling::IsStopped() {
  return this->m_stoppedLean != 0.0f;
}

// 0x3d0eb0 CBikeHandling::IsLeftDoorOpen
bool CBikeHandling::IsLeftDoorOpen() {
  return false;
}

// 0x3d0eb8 CBikeHandling::IsRightDoorOpen
bool CBikeHandling::IsRightDoorOpen() {
  return false;
}

// 0x3d0ec0 CBikeHandling::IsSunk
bool CBikeHandling::IsSunk() {
  return this->m_bikeIsSunk;
}

// 0x3d0ec8 CBikeHandling::GetUpdateFraction
float CBikeHandling::GetUpdateFraction() {
  return this->m_fTimeSinceLastUpdate / _13CBikeHandling_m_fUpdateInterval;
}

// 0x3d0ee0 CBikeHandling::GetUpdateRate
float CBikeHandling::GetUpdateRate() {
  return 0.008333334f / _13CBikeHandling_m_fUpdateInterval;
}

// 0x3d0f00 CBikeHandling::IsOverWater
bool CBikeHandling::IsOverWater() {
  return this->m_bOverWater;
}

// 0x3d0f08 CBikeHandling::GetLineCheckType
PHushort CBikeHandling::GetLineCheckType() {
  IVehicle *pIVar1;
  PHushort PVar3;
  eVehiclePriority physicsPriority;
  
  pIVar1 = (this->m_piVehicleInternal).m_pPointer;
  physicsPriority = (pIVar1)->GetPhysicsPriority();
  switch(physicsPriority) {
  case eVehicleControlHighestPlayer:
  case eVehicleControlAIPhysicsActor:
  case eVehicleControlCopAISmashingStuff:
  case eVehicleControlCopAI:
  case eVehicleControlCivAIBeached:
    PVar3 = 1;
    break;
  default:
    PVar3 = 0x100;
    break;
  case eVehicleControlScripted:
    PVar3 = 0x20;
  }
  return PVar3;
}

// 0x3d12c0 CBikeHandling::CBikeHandling
CBikeHandling::CBikeHandling() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  int iVar1;
  sCosmeticInfo *psVar2;

  for (iVar1 = 0; iVar1 != -1; iVar1 = iVar1 + -1) {
  }

  (this->m_rearWheelSFX).pWheelSmoke = nullptr;
  (this->m_rearWheelSFX).pWheelDust = nullptr;
  (this->m_rearWheelSFX).pLeaves = nullptr;
  (this->m_rearWheelSFX).pWheelSkids = nullptr;
  iVar1 = 3;
  psVar2 = (this->m_ExFX).Exhausts;
  do {
    AP_SET4((psVar2->pos).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    iVar1 = iVar1 + -1;
    psVar2->DPID = -1;
    psVar2->PID = -1;
    psVar2->ispresent = false;
    psVar2 = psVar2 + 1;
  } while (iVar1 != -1);
  ((CBikeHandling__sExhaustFX *)(&this->m_ExFX))->Reset();
}

// 0x3d13b8 CBikeHandling::sExhaustFX::Shutdown
void CBikeHandling__sExhaustFX::Shutdown(struct CAutoPtr_ISFXServer_int_ piMgr) {
	for (int i = 0; i < 4; i++) {
		if (this->pExhaustSmoke[i] != nullptr) {
			((CISFXServer *)piMgr.m_pPointer)->ReleaseExhaustSmokeFX(this->pExhaustSmoke[i]);
		}
	}
}

// 0x3d1420 CBikeHandling::sExhaustFX::Stop
void CBikeHandling__sExhaustFX::Stop() {
	for (int i = 0; i < 4; i++) {
		if (this->pExhaustSmoke[i] != nullptr) {
			this->pExhaustSmoke[i]->m_Smoke->m_bEmitterIsEmitting = false;
		}
	}
}

// 0x3d1450 CBikeHandling::sExhaustFX::Reset
void CBikeHandling__sExhaustFX::Reset() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  int i;
  CVSfxExhaustSmoke **ppCVar2;
  
  ppCVar2 = this->pExhaustSmoke + 3;
  i = 3;
  do {
    *ppCVar2 = nullptr;
    i = i + -1;
    ppCVar2 = ppCVar2 + -1;
  } while (-1 < i);
  return;
}

