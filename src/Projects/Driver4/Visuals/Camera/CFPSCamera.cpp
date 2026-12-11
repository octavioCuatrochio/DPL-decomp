// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/CFPSCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CFPSCamera.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <cstring>

static inline float fpsBits(uint32_t bits) {
	float f;
	memcpy(&f, &bits, 4);
	return f;
}

static inline float fpsRsqrtQ(float x) {
	double r = 1.0 / __builtin_sqrt(__builtin_fabs((double)x));
	if (r >= 3.4028234663852886e38) return 3.4028234663852886e38f;
	float f = (float)r;
	if (__builtin_fabs((double)f) > r) f = __builtin_nextafterf(f, 0.0f);
	return f;
}

// inlined MAq::setFromAxisAngle: axis normalised (vrsqrt of the xyz dot), xyz = axis * sin(h), w = cos(h)
static inline void fpsAxisAngle(float q[4], const float axisIn[4], float halfAngle) {
	float d = (axisIn[0] * axisIn[0] + axisIn[1] * axisIn[1]) + axisIn[2] * axisIn[2];
	float r = fpsRsqrtQ(d);
	float s = vu0_sin(halfAngle);
	float c = vu0_cos(halfAngle);
	for (int l = 0; l < 3; l++) q[l] = (axisIn[l] * r) * s;
	q[3] = c;
}

// inlined MAq::operator*: xyz = (b*a.w + a*b.w) + a x b, w = a.w*b.w - a.b
static inline void fpsQuatMul(float r[4], const float a[4], const float b[4]) {
	float dot = (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2];
	float cx = a[1] * b[2] - b[1] * a[2];
	float cy = a[2] * b[0] - b[2] * a[0];
	float cz = a[0] * b[1] - b[0] * a[1];
	float x = (b[0] * a[3] + a[0] * b[3]) + cx;
	float y = (b[1] * a[3] + a[1] * b[3]) + cy;
	float z = (b[2] * a[3] + a[2] * b[3]) + cz;
	float w = a[3] * b[3] - dot;
	r[0] = x; r[1] = y; r[2] = z; r[3] = w;
}

// MAm3 * v.xyz, then w = 1
static inline void fpsMulM3(MAv4 &out, const MAm3 &m, const float v[4]) {
	const float *c0 = AP_F4(m.m_Matrix.col[0]);
	const float *c1 = AP_F4(m.m_Matrix.col[1]);
	const float *c2 = AP_F4(m.m_Matrix.col[2]);
	float *o = AP_F4(out.m_Vector);
	for (int l = 0; l < 3; l++) o[l] = (c0[l] * v[0] + c1[l] * v[1]) + c2[l] * v[2];
	o[3] = 1.0f;
}

// MAm4 * v (4 lanes)
static inline void fpsMulM4(float o[4], const MAm4 &m, const float v[4]) {
	const float *c0 = AP_F4(m.m_Matrix.col[0]);
	const float *c1 = AP_F4(m.m_Matrix.col[1]);
	const float *c2 = AP_F4(m.m_Matrix.col[2]);
	const float *c3 = AP_F4(m.m_Matrix.col[3]);
	float r[4];
	for (int l = 0; l < 4; l++) r[l] = ((c0[l] * v[0] + c1[l] * v[1]) + c2[l] * v[2]) + c3[l] * v[3];
	memcpy(o, r, 16);
}

// 0x29be90 CFPSCamera::~CFPSCamera
CFPSCamera::~CFPSCamera() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CCharacterWeapons_int_ gunBelt;
	// uint32 noOfGrenades;
	// uint32 noOfRockets;
	// struct MAv4 characterVelocity;
	// struct IRegisterInputMap *piObject;
	// struct CAutoPtr_IWeapon_int_ aWeapon;
	// int i;
	// int __in_chrg;
	// Hand-written from the asm (0x29be90). The PS2 vtable stores have no PC equivalent; m_target's
	// destructor (CTarget::~CTarget) runs after this body, as on the PS2.
	CCharacter *pCharacter = this->piCharacter.m_pPointer;
	pCharacter->AllowVehicleExit(true);
	if (this->piCharacter.m_pPointer->GetCrouchState() == 0) {
		this->piCharacter.m_pPointer->ExitVehicle(eChangeVehicle_ForcedExit);
	} else {
		MAv4 characterVelocity = this->piCharacter.m_pPointer->GetVelocity();
		CCharacter *pResetCharacter = this->piCharacter.m_pPointer;
		MAv4 position = pResetCharacter->GetPosition();
		MAreal fHeading = this->piCharacter.m_pPointer->GetHeading();
		ECharacterType characterType = this->piCharacter.m_pPointer->GetCharacterType();
		eAnimCondition eCondition = this->piCharacter.m_pPointer->GetAnimationCondition();
		ECharacterRoles eRole = this->piCharacter.m_pPointer->GetRole();
		bool strafe = this->piCharacter.m_pPointer->IsStrafing();
		CAutoPtr_IWeapon_int_ aWeapon = this->piCharacter.m_pPointer->GetWeapon__c();   // vtable[40]: the non-const overload
		MAreal health = this->piCharacter.m_pPointer->GetHealth();
		pResetCharacter->Reset(position, fHeading, characterType, (EnumAnimCondition)eCondition, eRole, &characterVelocity, strafe, aWeapon, nullptr, CAutoPtr_ICharacter_int_{nullptr}, true, health, false);
	}
	uint32 noOfGrenades = 0;
	uint32 noOfRockets = 0;
	((CISFXServer *)_7hamster_g_aSingletons[0x6c])->GetReticuleFX()->m_bRenderingEnabled = true;
	void_hamster__SHamsterDelete deleter;
	g_drawBackOfTruckCursor = false;
	deleter.operator()(this->m_piInputMap);
	CAutoPtr_IPlayerDriverBehaviour_int_ driver = this->piPlayer.m_pPointer->GetDriverBehaviour();
	CAutoPtr_CCharacterWeapons_int_ gunBelt = driver.m_pPointer->GetGunBelt();
	this->piCharacter.m_pPointer->HolsterWeapon();
	if ((int)((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra() == 0) {
		CAutoPtr_IWeapon_int_ grenade = gunBelt.m_pPointer->FindSpecificWeapon(eWeapon70_GrenadeLauncher);
		noOfGrenades = grenade.m_pPointer->totalAmmo();
	} else {
		CAutoPtr_IWeapon_int_ rocket = gunBelt.m_pPointer->FindSpecificWeapon(eWeapon00_HK69);
		noOfRockets = rocket.m_pPointer->totalAmmo();
	}
	gunBelt.m_pPointer->ClearAllWeapons();
	for (int i = 0; i < 15; i++) {
		if (this->m_hadWeaponAtStart[i]) gunBelt.m_pPointer->AddWeapon((EWeapons)i, this->m_weaponAmmoAtStart[i], false);
	}
	if ((int)((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra() == 0) {
		gunBelt.m_pPointer->AddWeapon(eWeapon70_GrenadeLauncher, noOfGrenades, false);
	} else {
		gunBelt.m_pPointer->AddWeapon(eWeapon00_HK69, noOfRockets, false);
	}
}

// 0x29c258 CFPSCamera::Initialise
bool CFPSCamera::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 vehicleMatrix;
	// struct CAutoPtr_CCharacterWeapons_int_ gunBelt;
	// uint128_t t2;
	// uint128_t t1;
	// struct MAq result;
	// creator_function_return_type p;
	// int i;
	// struct CAutoPtr_IWeapon_int_ aWeapon;
	// Hand-written from the asm (0x29c258)
	if (_7hamster_g_aSingletons[0xa8] == nullptr) return false;
	IPlayer *pPlayer = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	this->piPlayer.m_pPointer = pPlayer;
	if (pPlayer == nullptr) return false;
	CAutoPtr_CCharacter_int_ character = pPlayer->GetCharacter();
	this->piCharacter.m_pPointer = character.m_pPointer;
	if (character.m_pPointer == nullptr) return false;
	if (!character.m_pPointer->IsStandingOnMissionTruck()) return false;
	this->piCharacter.m_pPointer->AllowVehicleExit(false);
	MAv4 from;
	AP_SET4(from.m_Vector, 0.0f, 10.0f, 0.0f, 1.0f);
	MAv4 to;
	AP_SET4(to.m_Vector, 0.0f, 10.0f, 50.0f, 1.0f);
	MAv4 normal;
	AP_SET4(normal.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	MAm4 vehicleMatrix = CreateLookAtMatrix(from, to, normal);
	this->m_current_matrix = vehicleMatrix;
	this->m_previous_matrix = vehicleMatrix;
	CAutoPtr_const_IGetMatrix_int_ attached = this->piCharacter.m_pPointer->GetAttached();
	vehicleMatrix = attached.m_pPointer->GetMatrix();
	MAm3 rotation = MAm3::construct(vehicleMatrix);
	MAq result;
	result = rotation;
	this->m_lastVehicleRotation = result;
	g_previousCameraPosition = from;
	g_backOfTruckCursorPosition = from;
	g_drawBackOfTruckCursor = true;
	this->m_targetXRotation = 0.0f;
	this->m_cameraXRotation = 0.0f;
	this->m_targetYRotation = 180.0f;
	this->m_targetSpeed = 0.15f;
	this->m_cameraYRotation = 180.0f;
	AP_SET4(this->m_cameraOffset.m_Vector, -0.65f, 1.3f, -2.0f, 1.0f);
	IRegisterInputMap *pInputMap = (IRegisterInputMap *)hamster__CreateObject(EFactoryType_InputMap);
	hamster__GetFactoryName(EFactoryType_InputMap);
	this->m_piInputMap = pInputMap;
	pInputMap->Initialise(GAMEPAD1, EFactoryType_InputMap_Character);
	((CISFXServer *)_7hamster_g_aSingletons[0x6c])->GetReticuleFX()->m_bRenderingEnabled = false;
	CAutoPtr_IPlayerDriverBehaviour_int_ driver = this->piPlayer.m_pPointer->GetDriverBehaviour();
	CAutoPtr_CCharacterWeapons_int_ gunBelt = driver.m_pPointer->GetGunBelt();
	for (int i = 0; i < 15; i++) {
		CAutoPtr_IWeapon_int_ aWeapon = gunBelt.m_pPointer->FindSpecificWeapon((EWeapons)i);
		if (aWeapon.m_pPointer == nullptr) {
			this->m_hadWeaponAtStart[i] = false;
			this->m_weaponAmmoAtStart[i] = 0;
		} else {
			this->m_hadWeaponAtStart[i] = true;
			this->m_weaponAmmoAtStart[i] = aWeapon.m_pPointer->totalAmmo();
		}
	}
	this->piCharacter.m_pPointer->HolsterWeapon();
	gunBelt.m_pPointer->ClearAllWeapons();
	if ((int)((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra() == 0) {
		gunBelt.m_pPointer->AddWeapon(eWeapon70_AR10, 2, true);
		gunBelt.m_pPointer->AddWeapon(eWeapon70_GrenadeLauncher, 10, false);
		return true;
	}
	gunBelt.m_pPointer->AddWeapon(eWeapon00_Styer, 2, true);
	gunBelt.m_pPointer->AddWeapon(eWeapon00_HK69, 10, false);
	return true;
}

// 0x29c618 CFPSCamera::Step
void CFPSCamera::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float centredX;
	// struct MAm4 vehicleMatrix;
	// struct MAq currentVehicleRotation;
	// struct MAq vtq;
	// float rad_yRotation;
	// float rad_xRotation;
	// float rad_yTargetRotation;
	// float rad_xTargetRotation;
	// struct MAq cq;
	// struct MAq ctq;
	// struct MAm3 cm;
	// struct MAm3 ctm;
	// struct MAv4 tempCameraOffset;
	// struct MAv4 tempLookVector;
	// struct MAv4 tempTargetPos;
	// struct PHLineCollisionParameters checkParams;
	// struct PHLineCollisionResult checkResult;
	// struct CAutoPtr_const_IVehicle_int_ myVehicle;
	// struct MAm4 charMatrix;
	// MAreal yDeflection;
	// MAreal xDeflection;
	// float pullin;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal z;
	// struct MAq result;
	// struct MAm4 result;
	// MAreal theta;
	// MAreal halfTheta;
	// MAreal x;
	// int128_t vec1;
	// float result;
	// struct MAm3 result;
	// struct IVehicle *result;
	// MAreal dummy;
	// Hand-written from the asm (0x29c618)
	if (!this->piCharacter.m_pPointer->IsStandingOnMissionTruck()) return;
	if (!this->piCharacter.m_pPointer->IsDead()) {
		float xInput = this->m_piInputMap->GetValue((EInputAction)0x44);
		float yInput = this->m_piInputMap->GetValue((EInputAction)0x45);
		if (!((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->m_current.sController.bInvertY) yInput = -yInput;
		if (xInput == 0.0f && yInput == 0.0f) {
			this->m_targetSpeed = 0.15f;
		} else if (this->m_targetSpeed < 0.7f) {
			this->m_targetSpeed = this->m_targetSpeed + 0.012f;
		}
		float speed = this->m_targetSpeed;
		this->m_targetXRotation = this->m_targetXRotation + yInput * speed;
		float targetY = this->m_targetYRotation + xInput * -speed;
		this->m_targetYRotation = targetY;
		if (360.0f <= targetY) {
			float y = targetY - 360.0f;
			while (360.0f <= y) y = y - 360.0f;
			this->m_targetYRotation = y;
		}
		if (this->m_targetYRotation < 0.0f) {
			float y = this->m_targetYRotation;
			float r;
			do {
				r = y + 360.0f;
				y = r;
			} while (r < 0.0f);
			this->m_targetYRotation = r;
		}
		float tY = this->m_targetYRotation;
		float cY = this->m_cameraYRotation;
		if (cY < tY - 8.0f && tY - 180.0f < cY) {
			this->m_cameraYRotation = tY - 8.0f;
		} else if (tY + 22.0f < cY && cY < tY + 180.0f) {
			this->m_cameraYRotation = tY + 22.0f;
		} else if (cY - 360.0f < tY - 8.0f && tY - 180.0f < cY - 360.0f) {
			this->m_cameraYRotation = tY - 8.0f;
		} else if (tY + 22.0f < cY + 360.0f && cY + 360.0f < tY + 180.0f) {
			this->m_cameraYRotation = tY + 22.0f;
		}
		float tX = this->m_targetXRotation;
		if (20.0f < tX) this->m_targetXRotation = 20.0f;
		else if (tX < -40.0f) this->m_targetXRotation = -40.0f;
		tX = this->m_targetXRotation;
		float xDeflection = this->m_cameraXRotation - tX;
		g_truckCharacterPitch = tX * fpsBits(0x3c8fb824);
		if (13.0f < xDeflection) this->m_cameraXRotation = tX + 13.0f;
		else if (xDeflection < -15.0f) this->m_cameraXRotation = tX + -15.0f;
	}
	float cX = this->m_cameraXRotation;
	if (cX < 0.0f) {
		float pullin = -cX * 0.035f;
		if (1.8f < pullin) pullin = 1.8f;
		AP_SET4(this->m_cameraOffset.m_Vector, -0.65f + pullin, 1.3f + 0.0f, -2.0f + 0.0f, 1.0f + 0.0f);
	} else {
		AP_SET4(this->m_cameraOffset.m_Vector, -0.65f, 1.3f, -2.0f, 1.0f);
	}
	float centredX = this->m_cameraXRotation + (this->m_targetXRotation - this->m_cameraXRotation) * 0.02f;
	if (centredX < -25.0f) centredX = -25.0f;
	else if (7.0f < centredX) centredX = 7.0f;
	this->m_cameraXRotation = centredX;
	this->m_cameraYRotation = this->m_cameraYRotation + (this->m_targetYRotation - this->m_cameraYRotation) * 0.02f;

	CAutoPtr_const_IGetMatrix_int_ attached = this->piCharacter.m_pPointer->GetAttached();
	MAm4 vehicleMatrix = attached.m_pPointer->GetMatrix();
	MAm4 attachedMatrix = this->piCharacter.m_pPointer->GetAttachedMatrix(1.0f);
	float vehiclePos[4];
	memcpy(vehiclePos, AP_F4(attachedMatrix.m_Matrix.col[3]), 16);
	MAm3 vehicleRotation = MAm3::construct(vehicleMatrix);
	MAq currentVehicleRotation;
	currentVehicleRotation = vehicleRotation;
	MAq endRotation = currentVehicleRotation;
	MAq vtq = this->m_lastVehicleRotation.slerp(endRotation, 0.06f);
	MAv3 v;
	AP_SET4(v.m_Vector, vehiclePos[0], vehiclePos[1], vehiclePos[2], 0.0f);
	MAm4 smoothMatrix;
	smoothMatrix.initFromQandV3(vtq, v);
	const float k = fpsBits(0x3c8efef4);
	float rad_yRotation = this->m_cameraYRotation * k;
	float rad_yTargetRotation = this->m_targetYRotation * k;
	float rad_xTargetRotation = this->m_targetXRotation * k;
	float rad_xRotation = this->m_cameraXRotation * k;
	this->m_lastVehicleRotation = vtq;
	const float yAxis[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	const float xAxis[4] = {1.0f, 0.0f, 0.0f, 0.0f};
	float qy[4], qx[4], qty[4], qtx[4];
	fpsAxisAngle(qy, yAxis, rad_yRotation * 0.5f);
	fpsAxisAngle(qx, xAxis, rad_xRotation * 0.5f);
	fpsAxisAngle(qty, yAxis, rad_yTargetRotation * 0.5f);
	fpsAxisAngle(qtx, xAxis, rad_xTargetRotation * 0.5f);
	MAq cq, ctq;
	fpsQuatMul(AP_F4(cq.m_Quaternion), qy, qx);
	fpsQuatMul(AP_F4(ctq.m_Quaternion), qty, qtx);
	MAm3 cm, ctm;
	cm = cq;
	ctm = ctq;
	const float *offset = AP_F4(this->m_cameraOffset.m_Vector);
	float off3[4] = {offset[0], offset[1], offset[2], 0.0f};
	float look[4] = {offset[0] + 0.0f, offset[1] + 0.0f, offset[2] + 100.0f, 0.0f + 0.0f};
	MAv4 tempCameraOffset, tempLookVector, tempTargetPos;
	fpsMulM3(tempCameraOffset, cm, off3);
	fpsMulM3(tempLookVector, cm, look);
	fpsMulM4(AP_F4(tempCameraOffset.m_Vector), smoothMatrix, AP_F4(tempCameraOffset.m_Vector));
	fpsMulM4(AP_F4(tempLookVector.m_Vector), smoothMatrix, AP_F4(tempLookVector.m_Vector));
	this->BuildMatrix(tempCameraOffset, tempLookVector);
	fpsMulM3(tempTargetPos, ctm, look);
	float prev[4];
	memcpy(prev, AP_F4(g_previousCameraPosition.m_Vector), 16);
	fpsMulM4(AP_F4(tempTargetPos.m_Vector), smoothMatrix, AP_F4(tempTargetPos.m_Vector));
	g_backOfTruckCursorPosition = tempTargetPos;
	const float *target = AP_F4(tempTargetPos.m_Vector);
	float dir[4];
	for (int l = 0; l < 4; l++) dir[l] = target[l] - prev[l];
	float d4 = ((dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2]) + dir[3] * dir[3];
	float q = fpsRsqrtQ(d4);
	for (int l = 0; l < 4; l++) dir[l] = dir[l] * q;
	CAutoPtr_const_IGetMatrix_int_ attached2 = this->piCharacter.m_pPointer->GetAttached();
	CAutoPtr_const_IVehicle_int_ myVehicle;
	myVehicle.m_pPointer = attached2.m_pPointer == nullptr ? nullptr : static_cast<IVehicle *>(static_cast<IMovingObject *>(attached2.m_pPointer));
	PHLineCollisionParameters checkParams;
	AP_SET4(checkParams.point.m_Vector, prev[0], prev[1], prev[2], 0.0f);
	AP_SET4(checkParams.direction.m_Vector, dir[0], dir[1], dir[2], 0.0f);
	CAutoPtr_IHandling_int_ handling = myVehicle.m_pPointer->GetHandling();
	checkParams.exclude = (PHobject *)static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject();
	checkParams.lineCheck = 0x1ff;
	checkParams.length = 100.0f;
	PHLineCollisionResult checkResult;
	phLineCollision(g_physics_engine, &checkParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);
	if (100.0f < checkResult.intercept) checkResult.intercept = 100.0f;
	else if (checkResult.intercept < 2.5f) checkResult.intercept = 2.5f;
	float d = checkResult.intercept;
	MAv4 targetPos;
	AP_SET4(targetPos.m_Vector, prev[0] + dir[0] * d, prev[1] + dir[1] * d, prev[2] + dir[2] * d, 1.0f);
	this->m_target.SetAsPosition(targetPos);
	this->m_target.m_p_targetNext.m_pPointer = nullptr;
	this->m_target.m_p_targetPrev.m_pPointer = nullptr;
	this->piCharacter.m_pPointer->SetTarget(CAutoPtr_CTarget_int_{&this->m_target});   // vtable[53]
	MAm4 charMatrix;
	AP_SET4(charMatrix.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(charMatrix.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(charMatrix.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(charMatrix.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	const float *smoothZ = AP_F4(smoothMatrix.m_Matrix.col[2]);
	float yDeflection = maATan2(smoothZ[0], smoothZ[2]);
	charMatrix.setYRotation(this->m_targetYRotation * fpsBits(0x3c8efa36) + yDeflection);
	charMatrix.m_Matrix.col[3] = this->piCharacter.m_pPointer->GetPosition().m_Vector;
	AP_F4(charMatrix.m_Matrix.col[3])[3] = 1.0f;
	this->piCharacter.m_pPointer->SetMatrix(charMatrix);
}

// 0x29d4a8 CFPSCamera::Draw
void CFPSCamera::Draw(struct SCameraDrawData &rDrawData) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 test;
	auto *rDrawData__p = &rDrawData;
  MAm4 MStack_60;
  
                    /* end of inlined section */
  MStack_60 = LinearInterpolate(this->m_previous_matrix, this->m_current_matrix, *(MAreal *)_7hamster_g_aSingletons[0x25], 1, 2);
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[0] = AP_F4(MStack_60.m_Matrix.col[0])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[1] = AP_F4(MStack_60.m_Matrix.col[0])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[2] = AP_F4(MStack_60.m_Matrix.col[0])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[3] = AP_F4(MStack_60.m_Matrix.col[0])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[0] = AP_F4(MStack_60.m_Matrix.col[1])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[1] = AP_F4(MStack_60.m_Matrix.col[1])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[2] = AP_F4(MStack_60.m_Matrix.col[1])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[3] = AP_F4(MStack_60.m_Matrix.col[1])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[0] = AP_F4(MStack_60.m_Matrix.col[2])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[1] = AP_F4(MStack_60.m_Matrix.col[2])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[2] = AP_F4(MStack_60.m_Matrix.col[2])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[3] = AP_F4(MStack_60.m_Matrix.col[2])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[0] = AP_F4(MStack_60.m_Matrix.col[3])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[1] = AP_F4(MStack_60.m_Matrix.col[3])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[2] = AP_F4(MStack_60.m_Matrix.col[3])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[3] = 1.0f;
  AP_F4(g_previousCameraPosition.m_Vector)[0] = AP_F4(MStack_60.m_Matrix.col[3])[0];
  AP_F4(g_previousCameraPosition.m_Vector)[1] = AP_F4(MStack_60.m_Matrix.col[3])[1];
  AP_F4(g_previousCameraPosition.m_Vector)[2] = AP_F4(MStack_60.m_Matrix.col[3])[2];
  AP_F4(g_previousCameraPosition.m_Vector)[3] = 1.0f;
  return;
}

// 0x29d530 CFPSCamera::GetMatrix
struct MAm4 CFPSCamera::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_current_matrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_current_matrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_current_matrix).m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->m_current_matrix).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_current_matrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_current_matrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_current_matrix).m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->m_current_matrix).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_current_matrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_current_matrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_current_matrix).m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->m_current_matrix).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_current_matrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_current_matrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_current_matrix).m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->m_current_matrix).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

// 0x29d558 CFPSCamera::BuildMatrix
void CFPSCamera::BuildMatrix(struct MAv4 p_Pos, struct MAv4 p_Target) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  ulong uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  MAv4ref normal;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  MAm4 MStack_50;
  
  fVar10 = AP_F4((this->m_current_matrix).m_Matrix.col[0])[1];
  fVar11 = AP_F4((this->m_current_matrix).m_Matrix.col[0])[2];
  fVar12 = AP_F4((this->m_current_matrix).m_Matrix.col[0])[3];
  uVar1 = SUB168(ZEXT416(0x3f800000),0) << 0x20;
  fVar13 = AP_F4((this->m_current_matrix).m_Matrix.col[1])[0];
  fVar14 = AP_F4((this->m_current_matrix).m_Matrix.col[1])[1];
  fVar15 = AP_F4((this->m_current_matrix).m_Matrix.col[1])[2];
  fVar16 = AP_F4((this->m_current_matrix).m_Matrix.col[1])[3];
  fVar6 = AP_F4((this->m_current_matrix).m_Matrix.col[2])[0];
  fVar7 = AP_F4((this->m_current_matrix).m_Matrix.col[2])[1];
  fVar8 = AP_F4((this->m_current_matrix).m_Matrix.col[2])[2];
  fVar9 = AP_F4((this->m_current_matrix).m_Matrix.col[2])[3];
  AP_F4(normal.m_Vector)[2] = 0.0f;
  AP_F4(normal.m_Vector)[3] = 0.0f;
  AP_F4(normal.m_Vector)[0] = BITCAST(float,(int)uVar1);
  AP_F4(normal.m_Vector)[1] = BITCAST(float,(int)(uVar1 >> 0x20));
  fVar2 = AP_F4((this->m_current_matrix).m_Matrix.col[3])[0];
  fVar3 = AP_F4((this->m_current_matrix).m_Matrix.col[3])[1];
  fVar4 = AP_F4((this->m_current_matrix).m_Matrix.col[3])[2];
  fVar5 = AP_F4((this->m_current_matrix).m_Matrix.col[3])[3];
  AP_F4((this->m_previous_matrix).m_Matrix.col[0])[0] = AP_F4((this->m_current_matrix).m_Matrix.col[0])[0];
  AP_F4((this->m_previous_matrix).m_Matrix.col[0])[1] = fVar10;
  AP_F4((this->m_previous_matrix).m_Matrix.col[0])[2] = fVar11;
  AP_F4((this->m_previous_matrix).m_Matrix.col[0])[3] = fVar12;
  AP_F4((this->m_previous_matrix).m_Matrix.col[1])[0] = fVar13;
  AP_F4((this->m_previous_matrix).m_Matrix.col[1])[1] = fVar14;
  AP_F4((this->m_previous_matrix).m_Matrix.col[1])[2] = fVar15;
  AP_F4((this->m_previous_matrix).m_Matrix.col[1])[3] = fVar16;
  AP_F4((this->m_previous_matrix).m_Matrix.col[2])[0] = fVar6;
  AP_F4((this->m_previous_matrix).m_Matrix.col[2])[1] = fVar7;
  AP_F4((this->m_previous_matrix).m_Matrix.col[2])[2] = fVar8;
  AP_F4((this->m_previous_matrix).m_Matrix.col[2])[3] = fVar9;
  AP_F4((this->m_previous_matrix).m_Matrix.col[3])[0] = fVar2;
  AP_F4((this->m_previous_matrix).m_Matrix.col[3])[1] = fVar3;
  AP_F4((this->m_previous_matrix).m_Matrix.col[3])[2] = fVar4;
  AP_F4((this->m_previous_matrix).m_Matrix.col[3])[3] = fVar5;
  MStack_50 = CreateLookAtMatrix(AP_VEC<MAv4ref>(p_Pos.m_Vector), AP_VEC<MAv4ref>(p_Target.m_Vector), normal);
  AP_F4((this->m_current_matrix).m_Matrix.col[0])[0] = AP_F4(MStack_50.m_Matrix.col[0])[0];
  AP_F4((this->m_current_matrix).m_Matrix.col[0])[1] = AP_F4(MStack_50.m_Matrix.col[0])[1];
  AP_F4((this->m_current_matrix).m_Matrix.col[0])[2] = AP_F4(MStack_50.m_Matrix.col[0])[2];
  AP_F4((this->m_current_matrix).m_Matrix.col[0])[3] = AP_F4(MStack_50.m_Matrix.col[0])[3];
  AP_F4((this->m_current_matrix).m_Matrix.col[3])[0] = AP_F4(MStack_50.m_Matrix.col[3])[0];
  AP_F4((this->m_current_matrix).m_Matrix.col[3])[1] = AP_F4(MStack_50.m_Matrix.col[3])[1];
  AP_F4((this->m_current_matrix).m_Matrix.col[3])[2] = AP_F4(MStack_50.m_Matrix.col[3])[2];
  AP_F4((this->m_current_matrix).m_Matrix.col[3])[3] = AP_F4(MStack_50.m_Matrix.col[3])[3];
  AP_F4((this->m_current_matrix).m_Matrix.col[1])[0] = AP_F4(MStack_50.m_Matrix.col[1])[0];
  AP_F4((this->m_current_matrix).m_Matrix.col[1])[1] = AP_F4(MStack_50.m_Matrix.col[1])[1];
  AP_F4((this->m_current_matrix).m_Matrix.col[1])[2] = AP_F4(MStack_50.m_Matrix.col[1])[2];
  AP_F4((this->m_current_matrix).m_Matrix.col[1])[3] = AP_F4(MStack_50.m_Matrix.col[1])[3];
  AP_F4((this->m_current_matrix).m_Matrix.col[2])[0] = AP_F4(MStack_50.m_Matrix.col[2])[0];
  AP_F4((this->m_current_matrix).m_Matrix.col[2])[1] = AP_F4(MStack_50.m_Matrix.col[2])[1];
  AP_F4((this->m_current_matrix).m_Matrix.col[2])[2] = AP_F4(MStack_50.m_Matrix.col[2])[2];
  AP_F4((this->m_current_matrix).m_Matrix.col[2])[3] = AP_F4(MStack_50.m_Matrix.col[2])[3];
  return;
}

