// STATUS: PORTED fails: 0x1ba160 CalculateDesiredTurretPosition m_turretStepsToComplete 1 trial of ~125 (PS2 48396620 port 48396608: int from a 3-multiply float chain, PS2 rounds toward zero each op; code matches asm; tester?)
// bucket: manual   PS2 file: Projects/Driver4/Life/Nodes/Vehicle/Ai/Negotiator/LifeNode_VehicleAINegotiator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Vehicle/Ai/Negotiator/LifeNode_VehicleAINegotiator.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x1b9d10 CLifeNode_VehicleAINegotiator::OnInitialise
void CLifeNode_VehicleAINegotiator::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	MAreal rateOfFire;
	CLifePropertyStream *props = propertiesStream.m_pPointer;
	props->GetActor((char *)"Character", this->m_pActor);
	props->GetScalar((char *)"Rate of Fire", rateOfFire);
	props->GetScalar((char *)"Turret Rotation Speed", this->m_turretRotationSpeed);
	this->m_gunPartIndex = -1;
	this->m_turretRotationSpeed = 0.005f;
	this->m_currentPos = 0.0f;
	// PS2 FPU: cvt.w.s saturates
	{
		float r = rateOfFire * 120.0f;
		int ri;
		if (r >= 2147483648.0f) ri = 0x7fffffff;
		else if (r <= -2147483648.0f) ri = (int)0x80000000;
		else ri = (int)r;
		this->m_rateOfFire = ri;
	}
	this->m_desiredPos = 0.0f;
	this->m_increment = 0.0f;
	this->m_turretStepsToComplete = 0;
	this->m_rateOfFireCounter = 0;
	this->m_turretPartIndex = -1;
	this->m_pVehicle.m_pPointer = nullptr;
	IWeaponsStore *store = (IWeaponsStore *)_7hamster_g_aSingletons[ESingletonType_WeaponsStore];
	WeaponData *weaponDataPtr = &store->weaponData((EWeapons)0xd);
	this->m_weapon.CWeapon::Initialise(weaponDataPtr, 999, true, 0);
}

static float ln_fbits(uint32_t u) {
	float f;
	memcpy(&f, &u, 4);
	return f;
}

// column-major 4x4 times vector, VU0 vmulax/vmadday/vmaddaz/vmaddw order
static void ln_xform(const MAm4 &m, const float *v, float *out) {
	for (int j = 0; j < 4; j++) {
		float acc = AP_F4(m.m_Matrix.col[0])[j] * v[0];
		acc = acc + AP_F4(m.m_Matrix.col[1])[j] * v[1];
		acc = acc + AP_F4(m.m_Matrix.col[2])[j] * v[2];
		acc = acc + AP_F4(m.m_Matrix.col[3])[j] * v[3];
		out[j] = acc;
	}
}

// 0x1b9e00 CLifeNode_VehicleAINegotiator::OnUpdate
int CLifeNode_VehicleAINegotiator::OnUpdate(bool &unused0, eNodeFireWire &unused1) {
	if (this->m_pVehicle.m_pPointer == nullptr) {
		if (!this->GetVehicle()) {
			return 0x78;
		}
	}
	IVehicle *veh = this->m_pVehicle.m_pPointer;
	MAv4 vehicleHeading = static_cast<IMovingObject *>(veh)->GetHeadingVector();
	int32 index = this->m_turretPartIndex;
	bool haveturret = index != -1;
	IVehicleMovingPart *iMovingPart = nullptr;
	if (haveturret) {
		iMovingPart = veh->GetMovingPart(index);
	}
	if (iMovingPart != nullptr) {
		MAm4 transform = iMovingPart->GetTransform();
		memcpy(&this->m_turretHeadingVector.m_Vector, AP_F4(transform.m_Matrix.col[2]), 16);
		MAm4 vm = static_cast<IMovingObject *>(this->m_pVehicle.m_pPointer)->GetMatrix();
		float hv[4];
		memcpy(hv, AP_F4(this->m_turretHeadingVector.m_Vector), 16);
		float out[4];
		ln_xform(vm, hv, out);
		memcpy(&this->m_turretHeadingVector.m_Vector, out, 16);
	} else {
		this->m_turretHeadingVector = vehicleHeading;
	}
	int calcTimer = CLifeNode_VehicleAINegotiator__OnUpdate__calcTimer;
	if (calcTimer == 0) {
		this->CalculateDesiredTurretPosition(this->m_pVehicle);
		calcTimer = CLifeNode_VehicleAINegotiator__OnUpdate__calcTimer;
	}
	calcTimer = calcTimer + 1;
	CLifeNode_VehicleAINegotiator__OnUpdate__calcTimer = calcTimer;
	if (!(calcTimer < 0x78)) {
		CLifeNode_VehicleAINegotiator__OnUpdate__calcTimer = 0;
	}
	this->MoveTurret(this->m_pVehicle);
	this->MoveGun(this->m_pVehicle);
	if (this->m_rateOfFireCounter < this->m_rateOfFire) {
		this->m_rateOfFireCounter = this->m_rateOfFireCounter + 1;
		return 1;
	}
	if (!(this->m_turretStepsToComplete < 4)) {
		return 1;
	}
	if (!this->m_weapon.CWeapon::CanShoot()) {
		return 1;
	}
	this->m_rateOfFireCounter = 0;
	float rotPos[4];
	if (haveturret) {
		CAutoPtr_const_IVehicleSpecification_int_ spec = this->m_pVehicle.m_pPointer->GetSpecification();
		SNewVehicleHierarchyMovingPart *mp = ((CVehicleSpecification *)spec.m_pPointer)->GetMovingParts();
		mp = mp + this->m_turretPartIndex;
		memcpy(rotPos, AP_F4(mp->m_RotationPos.m_Vector), 16);
	} else {
		rotPos[0] = 0.0f;
		rotPos[1] = 0.0f;
		rotPos[2] = 0.0f;
		rotPos[3] = 1.0f;
	}
	MAm4 transform = static_cast<IMovingObject *>(this->m_pVehicle.m_pPointer)->GetMatrix();
	float pivot[4];
	ln_xform(transform, rotPos, pivot);
	MAv4 fireDir = this->CalculateFireDirection();
	const float *d = AP_F4(fireDir.m_Vector);
	float sumsq = d[0] * d[0];
	sumsq = sumsq + d[1] * d[1];
	sumsq = sumsq + d[2] * d[2];
	sumsq = sumsq + d[3] * d[3];
	// PS2 FPU: vrsqrt of 0 clamps to max
	float q = (sumsq == 0.0f) ? 3.4028235e38f : 1.0f / sqrtf(fabsf(sumsq));
	MAv4 pivotPoint, direction;
	memcpy(&pivotPoint.m_Vector, pivot, 16);
	float dn[4] = {d[0] * q, d[1] * q, d[2] * q, d[3] * q};
	memcpy(&direction.m_Vector, dn, 16);
	this->Fire(pivotPoint, direction);
	return 1;
}

// 0x1ba088 CLifeNode_VehicleAINegotiator::CalculateFireDirection
struct MAv4 CLifeNode_VehicleAINegotiator::CalculateFireDirection() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 turretToTargetDirection;
	// struct MAv2 turretToTargetDirection2d;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
  float fVar1;
  float fVar2;
  float fVar3;
  MAv4 MVar4;
  MAv4 MVar5;
  MAreal MVar6;
  MAreal MVar7;
  float fVar8;
  float x;
  
  fVar1 = AP_F4((this->m_turretRotationPos).m_Vector)[0];
  fVar8 = AP_F4((this->m_turretRotationPos).m_Vector)[1];
  fVar2 = AP_F4((this->m_turretRotationPos).m_Vector)[2];
  fVar3 = AP_F4((this->m_turretRotationPos).m_Vector)[3];
  MVar4 = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayerPosition();
  fVar1 = AP_F4(MVar4.m_Vector)[0] - fVar1;
  fVar8 = AP_F4(MVar4.m_Vector)[1] - fVar8;
  fVar2 = AP_F4(MVar4.m_Vector)[2] - fVar2;
  x = SQRT(fVar1 * fVar1 + fVar2 * fVar2);
  MVar6 = maATan2(fVar8,x);
  if (MVar6 < wjm_maxElev) {
    MVar6 = wjm_maxElev;
    MVar7 = maSin(wjm_maxElev);
    MVar6 = maCos(MVar6);
    fVar8 = x * (MVar7 / MVar6);
  }
  AP_F4(MVar5.m_Vector)[1] = fVar8;
  AP_F4(MVar5.m_Vector)[0] = fVar1;
  AP_F4(MVar5.m_Vector)[2] = fVar2;
  AP_F4(MVar5.m_Vector)[3] = AP_F4(MVar4.m_Vector)[3] - fVar3;
  return AP_VEC<MAv4>(MVar5.m_Vector);
}

// 0x1ba160 CLifeNode_VehicleAINegotiator::CalculateDesiredTurretPosition
void CLifeNode_VehicleAINegotiator::CalculateDesiredTurretPosition(struct CAutoPtr_IVehicle_int_ pVehicle) {
	MAv4 playerPosV = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayerPosition();
	MAv4 headingV = static_cast<IMovingObject *>(pVehicle.m_pPointer)->GetHeadingVector();
	const float *playerPos = AP_F4(playerPosV.m_Vector);
	const float *h = AP_F4(headingV.m_Vector);
	float rotPos[4];
	if (this->m_turretPartIndex == -1) {
		rotPos[0] = 0.0f;
		rotPos[1] = 0.0f;
		rotPos[2] = 0.0f;
		rotPos[3] = 1.0f;
	} else {
		CAutoPtr_const_IVehicleSpecification_int_ spec = pVehicle.m_pPointer->GetSpecification();
		SNewVehicleHierarchyMovingPart *mp = ((CVehicleSpecification *)spec.m_pPointer)->GetMovingParts();
		mp = mp + this->m_turretPartIndex;
		memcpy(rotPos, AP_F4(mp->m_RotationPos.m_Vector), 16);
	}
	MAm4 m = static_cast<IMovingObject *>(pVehicle.m_pPointer)->GetMatrix();
	float rotated[4];
	ln_xform(m, rotPos, rotated);
	float diff[4];
	for (int i = 0; i < 4; i++) {
		diff[i] = playerPos[i] - rotated[i];
	}
	diff[1] = 0.0f;
	memcpy(&this->m_turretRotationPos.m_Vector, rotated, 16);
	float sumsq = diff[0] * diff[0];
	sumsq = sumsq + diff[1] * diff[1];
	sumsq = sumsq + diff[2] * diff[2];
	sumsq = sumsq + diff[3] * diff[3];
	// PS2 FPU: vrsqrt of 0 clamps to max
	float q = (sumsq == 0.0f) ? 3.4028235e38f : 1.0f / sqrtf(fabsf(sumsq));
	float n[4];
	for (int i = 0; i < 4; i++) {
		n[i] = diff[i] * q;
	}
	float dot = h[0] * n[0];
	dot = dot + h[1] * n[1];
	dot = dot + h[2] * n[2];
	dot = dot + h[3] * n[3];
	// second dot: (hz, hy, -hx, 1) . n
	float cross = h[2] * n[0];
	cross = cross + h[1] * n[1];
	cross = cross + (-h[0]) * n[2];
	cross = cross + 1.0f * n[3];
	float a = dot < 0.0f ? -dot : dot;
	float poly = a * ln_fbits(0xbc996e30);
	poly = poly + ln_fbits(0x3d981627);
	poly = poly * a;
	poly = poly - ln_fbits(0x3e593484);
	poly = poly * a;
	poly = poly + ln_fbits(0x3fc90da4);
	// PS2 FPU: sqrt of a negative gives sqrt(|x|)
	float root = sqrtf(fabsf(1.0f - a));
	float ang = poly * root;
	if (dot < 0.0f) {
		ang = ln_fbits(0x40490fdb) - ang;
	}
	float desired = ang * ln_fbits(0x3f7fdec7);
	this->m_desiredPos = desired;
	if (cross < 0.0f) {
		this->m_desiredPos = -desired;
	}
	float cur = this->m_currentPos;
	float des = this->m_desiredPos;
	float delta = des - cur;
	this->m_turretStepsToComplete = 0x78;
	if (2.0f < fabsf(delta)) {
		float s = (2.0f - fabsf(cur)) + (2.0f - fabsf(des));
		if (cur < 0.0f) {
			s = -s;
		}
		delta = s;
	}
	float f = this->m_turretRotationSpeed * (fabsf(delta) * 500.0f);
	f = f * 120.0f;
	int steps;
	// PS2 FPU: cvt.w.s saturates
	if (f >= 2147483648.0f) steps = 0x7fffffff;
	else if (f <= -2147483648.0f) steps = (int)0x80000000;
	else steps = (int)f;
	this->m_turretStepsToComplete = steps;
	float fs = (float)(uint32_t)steps;
	float inc;
	if (fs == 0.0f) {
		// PS2 FPU: division by zero clamps to +-max
		inc = (delta < 0.0f) ? -3.4028235e38f : 3.4028235e38f;
	} else {
		inc = delta / fs;
	}
	this->m_increment = inc;
}

// 0x1ba4c8 CLifeNode_VehicleAINegotiator::GetVehicle
bool CLifeNode_VehicleAINegotiator::GetVehicle() {
  IVehicle *pIVar1;
  CAutoPtr_IVehicle_int_ iVehiclePtr;
  CAutoPtr_const_IVehicleSpecification_int_ CVar4;
  int32 iVar5;
  
  iVehiclePtr = (((CLifeActor_Character *)(this->m_pActor).m_pPointer))->CLifeActor_Character::IVehiclePtr();
  (this->m_pVehicle).m_pPointer = iVehiclePtr.m_pPointer;
  if (iVehiclePtr.m_pPointer != nullptr) {
    CVar4 = ((iVehiclePtr.m_pPointer))->GetSpecification();
    iVar5 = (((CVehicleSpecification *)CVar4.m_pPointer))->CVehicleSpecification::GetMovingPartIndex(PT_PANEL, PST_HANDLEBARS);
    this->m_turretPartIndex = iVar5;
    if (iVar5 == -1) {
      pIVar1 = (this->m_pVehicle).m_pPointer;
      CVar4 = (pIVar1)->GetSpecification();
      iVar5 = (((CVehicleSpecification *)CVar4.m_pPointer))->CVehicleSpecification::GetMovingPartIndex(PT_PANEL, PST_TURRET);
      this->m_turretPartIndex = iVar5;
    }
    pIVar1 = (this->m_pVehicle).m_pPointer;
    CVar4 = (pIVar1)->GetSpecification();
    iVar5 = (((CVehicleSpecification *)CVar4.m_pPointer))->CVehicleSpecification::GetMovingPartIndex(PT_PANEL, PST_FRONT_FORKS);
    this->m_gunPartIndex = iVar5;
    if (iVar5 == -1) {
      pIVar1 = (this->m_pVehicle).m_pPointer;
      CVar4 = (pIVar1)->GetSpecification();
      iVar5 = (((CVehicleSpecification *)CVar4.m_pPointer))->CVehicleSpecification::GetMovingPartIndex(PT_PANEL, PST_GUN);
      this->m_gunPartIndex = iVar5;
    }
  }
  return (this->m_pVehicle).m_pPointer != nullptr;
}

// 0x1ba5c8 CLifeNode_VehicleAINegotiator::MoveTurret
void CLifeNode_VehicleAINegotiator::MoveTurret(struct CAutoPtr_IVehicle_int_ pVehicle) {
	int iVar1 = this->m_turretStepsToComplete;
	if (iVar1 < 1) {
		return;
	}
	float fsteps = (float)iVar1;
	float cur = this->m_currentPos;
	float desired = this->m_desiredPos;
	float lim = (fsteps < 4.0f) ? fsteps : 4.0f;
	this->m_turretStepsToComplete = iVar1 - (int)lim;
	if (desired + ln_fbits(0x4048f5c3) < cur) {
		this->m_currentPos = cur - ln_fbits(0x40c8f5c3);
	} else if (cur < desired - ln_fbits(0x4048f5c3)) {
		this->m_currentPos = cur + ln_fbits(0x40c8f5c3);
	}
	float speed = this->m_turretRotationSpeed;
	cur = this->m_currentPos;
	desired = this->m_desiredPos;
	if (cur - speed < desired && desired < cur + speed) {
		this->m_currentPos = desired;
	} else if (cur < desired) {
		this->m_currentPos = cur + speed;
	} else if (desired < cur) {
		this->m_currentPos = cur - speed;
	}
	cur = this->m_currentPos;
	float halfBase = cur + (this->m_desiredPos - cur) * ln_fbits(0x3cf5c28f);
	this->m_currentPos = halfBase;
	float half = halfBase * 0.5f;
	float s = vu0_sin(half);
	float c = vu0_cos(half);
	MAq quat;
	float *qf = AP_F4(quat.m_Quaternion);
	qf[0] = 0.0f * s;
	qf[1] = 1.0f * s;
	qf[2] = 0.0f * s;
	qf[3] = c;
	MAm4 moveMatrix;
	MAv3 zero;
	memset(&zero, 0, sizeof(zero));
	moveMatrix.initFromQandV3(quat, zero);
	pVehicle.m_pPointer->MoveAMovingPart(this->m_turretPartIndex, moveMatrix, false, false);
}

// 0x1ba800 CLifeNode_VehicleAINegotiator::Fire
void CLifeNode_VehicleAINegotiator::Fire(MAv4ref pivotPoint, MAv4ref direction) {
	const float *p = AP_F4(pivotPoint.m_Vector);
	const float *d = AP_F4(direction.m_Vector);
	float off = wjm_offset;
	float from[4];
	for (int i = 0; i < 4; i++) {
		from[i] = p[i] + d[i] * off;
	}
	CAutoPtr_ICharacter_int_ driver;
	driver.m_pPointer = nullptr;
	if (this->m_pVehicle.m_pPointer != nullptr) {
		driver = this->m_pVehicle.m_pPointer->GetDriver();
	}
	float force = wjm_force;
	float dir[4];
	for (int i = 0; i < 4; i++) {
		dir[i] = d[i] * force;
	}
	MAv4 vFrom, vDir;
	memcpy(&vFrom.m_Vector, from, 16);
	memcpy(&vDir.m_Vector, dir, 16);
	CAutoPtr_IWeapon_int_ piWeapon;
	piWeapon.m_pPointer = static_cast<IWeapon *>(&this->m_weapon);
	CAutoPtr_const_BallisticsInfo_int_ info;
	info.m_pPointer = nullptr;
	Ikillkillkill *killer = (Ikillkillkill *)_7hamster_g_aSingletons[ESingletonType_killkillkill];
	killer->Shoot(vFrom, vDir, piWeapon, driver, 0.0f, info);
}

// 0x1baa00 CLifeNode_VehicleAINegotiator::OnEnable
void CLifeNode_VehicleAINegotiator::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  bool isEnabled;
  
  isEnabled = (this)->IsEnabled();
  if (!isEnabled) {
    this->GetVehicle();
  }
  return;
}

// 0x1baa48 CLifeNode_VehicleAINegotiator::OnDisable
void CLifeNode_VehicleAINegotiator::OnDisable() {
  return;
}

// 0x1baa50 CLifeNode_VehicleAINegotiator::MoveGun
void CLifeNode_VehicleAINegotiator::MoveGun(struct CAutoPtr_IVehicle_int_ pVehicle) {
  return;
}

