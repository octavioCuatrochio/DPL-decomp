// STATUS: PORTED (retest 2026-12-11: RESULT OK)
// bucket: broken   PS2 file: Projects/Driver4/Ai/AIHelicopter/AIHelicopter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/AIHelicopter/AIHelicopter.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// ---- small helpers (PC glue) -------------------------------------------------------------

static inline float heli_f(uint32_t bits) { float f; memcpy(&f, &bits, 4); return f; }
static inline void heli_ld(float out[4], const __int128 &v) { memcpy(out, &v, 16); }
static inline void heli_st(__int128 &v, const float in[4]) { memcpy(&v, in, 16); }
static inline void heli_set(__int128 &v, float x, float y, float z, float w) {
	float f[4] = {x, y, z, w};
	memcpy(&v, f, 16);
}
static inline void heli_identity(MAm4 &m) {
	heli_set(m.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	heli_set(m.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	heli_set(m.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	heli_set(m.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
}
// VU0 4-lane dot product: ((x*x + y*y) + z*z) + w*w
static inline float heli_dot4(const float v[4]) { return ((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) + v[3] * v[3]; }

#define HELI_PI heli_f(0x40490fdbu)       // 3.14159274f
#define HELI_NEG_PI heli_f(0xc0490fdbu)
#define HELI_TWO_PI heli_f(0x40c90fdbu)   // 6.28318548f

static inline CCharacterCategoryManager *heli_ccm() {
	return (CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager];
}
static inline PropManager *heli_pm() { return (PropManager *)_7hamster_g_aSingletons[ESingletonType_PropManager]; }
static inline CObjectSoundManager *heli_osm() {
	return (CObjectSoundManager *)_7hamster_g_aSingletons[ESingletonType_ObjectSoundManager];
}

// The helicopter's rotation frame: columns m_v4Normal, m_v4Binormal, m_v4Tangent, (0,0,0,1).
static inline void heli_frame(MAm4 &m, const AIHelicopterClass *h) {
	m.m_Matrix.col[0] = h->m_v4Normal.m_Vector;
	m.m_Matrix.col[1] = h->m_v4Binormal.m_Vector;
	m.m_Matrix.col[2] = h->m_v4Tangent.m_Vector;
	heli_set(m.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
}

// col[3] += add (4 lanes), then col[3].w = 1.0f
static inline void heli_translate(MAm4 &m, const MAv4 &add) {
	float c[4], a[4];
	heli_ld(c, m.m_Matrix.col[3]);
	heli_ld(a, add.m_Vector);
	for (int i = 0; i < 4; i++) c[i] = c[i] + a[i];
	c[3] = 1.0f;
	heli_st(m.m_Matrix.col[3], c);
}

// "effect handle still valid" test the PS2 inlines (PARTICLE_EFFECT_HANDLE::IsValid)
static inline bool heli_effect_valid(PARTICLE_EFFECT_HANDLE &h) {
	bool valid = false;
	if (h.m_pEffect != nullptr) {
		uint32_t issue = h.m_pEffect->GetIssueNum();
		valid = (h.m_uiEffectIssueNum == issue);
	}
	return valid;
}

// inlined HamsterRandomClass::asInt32
static inline uint32_t heli_rand(HamsterRandomClass &r) {
	int idx = (r.m_index != 0) ? r.m_index - 1 : 16;
	int other = (idx + 5) % 17;
	r.m_index = idx;
	r.m_state[idx] = (int)((uint32_t)r.m_state[idx] + (uint32_t)r.m_state[other]);
	return (uint32_t)r.m_state[r.m_index];
}

// wrap into [-pi, pi] once, the form the PS2 uses for the rotor / wobble angles:
// if (pi < a) a -= 2pi; else if (!(-pi <= a)) a += 2pi;  (only stores when it changes)
static inline void heli_wrap_store(MAreal &a) {
	float v = a;
	if (HELI_PI < v) {
		a = v - HELI_TWO_PI;
	} else if (!(HELI_NEG_PI <= v)) {
		a = v + HELI_TWO_PI;
	}
}

// inlined SetRotorPositions (UpdateHelicopterMotion)
static inline void heli_step_rotors(AIHelicopterClass *h) {
	float main = h->rMainRotorAngle + heli_f(0x3c9e7b3bu);
	float tail = h->rTailRotorAngle + heli_f(0x3d1e7b3bu);
	h->rMainRotorAngle = main;
	h->rTailRotorAngle = tail;
	heli_wrap_store(h->rMainRotorAngle);
	heli_wrap_store(h->rTailRotorAngle);
}

// 0x148fb0 AIHelicopterClass::AIHelicopterClass
AIHelicopterClass::AIHelicopterClass() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  (this->m_helicopter_prop_handle).m_runtime_prop = nullptr;
  (this->m_helicopter_prop_handle).m_issue_number = 0;
  (this->m_helicopter_mainRotor_prop_handle).m_runtime_prop = nullptr;
  (this->m_helicopter_mainRotor_prop_handle).m_issue_number = 0;
  (this->m_helicopter_TailRotor_prop_handle).m_runtime_prop = nullptr;
  (this->m_helicopter_TailRotor_prop_handle).m_issue_number = 0;

  ((HamsterRandomClass *)(&this->m_randomNumberGenerator))->seed(0x1e22b);
  this->m_rDamageScale = 1.0f;
  this->rHelicopterWobbleHeight = 1.0f;
  this->rHelicopterWobbleDamage = 1.0f;
  AP_SET4((this->m_v4Heading).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_v3Size).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_bCanShoot = true;
  AP_SET4((this->m_v4Position).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_v4DesiredPosition).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_v4PositionSnappedToRoad).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_v4Velocity).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_v4DesiredVelocity).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_v4Tangent).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_v4Normal).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_v4Binormal).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_rXAxisRoll = 0.0f;
  this->m_rZAxisRoll = 0.0f;
  this->m_rWobble_X = 0.0f;
  this->m_rWobble_Y = 0.0f;
  this->m_rWobble_Z = 0.0f;
  this->m_rDesiredHeading = 0.0f;
  this->m_rDamage = 0.0f;
  this->rMainRotorAngle = 0.0f;
  this->rTailRotorAngle = 0.0f;
  this->m_rFallenSoFar = 0.0f;
  (this->m_pParticleEffectManager).m_pPointer = nullptr;
  (this->m_hEngineSmoke).m_pEffect = nullptr;
  (this->m_hEngineSmoke).m_uiEffectIssueNum = 0;
  (this->m_hDustEffect).m_pEffect = nullptr;
  (this->m_hDustEffect).m_uiEffectIssueNum = 0;
  this->m_bDestroyed = false;
  this->m_bFallingFromSky = false;
  (this->m_piVehicleSpecification).m_pPointer = nullptr;
  this->m_i32Tint = 0;
  this->m_ui16FireTimer = 0;
  this->m_ui8BurstFireCount = '\x03';
  this->m_BURST_DELAY_TIME_MEAN = 0xf;
  this->m_BURST_DELAY_TIME_VARIANCE = 7;
  this->m_RELOAD_TIME = 0x168;
  this->m_WEAPON_ACCURACY = 0.75f;
  AP_SET4((this->v4SpotLightTargetPosition).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  this->rDustEffectGroundHeight = 0.0f;
  this->bSpotLightTargetValid = false;
  this->ui8GroundHeightCounter = '\0';
}


// 0x149128 AIHelicopterClass::~AIHelicopterClass
AIHelicopterClass::~AIHelicopterClass() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle prop_handle;
	// int __in_chrg;
	PropManager *pm = heli_pm();
	pm->DeleteRuntimeProp(m_helicopter_prop_handle, true);
	pm->DeleteRuntimeProp(m_helicopter_mainRotor_prop_handle, true);
	pm->DeleteRuntimeProp(m_helicopter_TailRotor_prop_handle, true);
	if (m_pParticleEffectManager.m_pPointer != nullptr) {
		if (heli_effect_valid(m_hEngineSmoke)) {
			m_pParticleEffectManager.m_pPointer->EndParticleEffect(m_hEngineSmoke);
		}
		if (heli_effect_valid(m_hDustEffect)) {
			m_pParticleEffectManager.m_pPointer->EndParticleEffect(m_hDustEffect);
		}
	}
	heli_osm()->StopChopper();
	((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])
		->Notify_Deletion((void *)this, ETarget_LifeSystemHelicopter);
	((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])
		->Notify_Deletion((void *)this, ETarget_FelonyHelicopter);
	// (base / member vtable resets and the __in_chrg & 1 -> delete are done by C++)
}

// 0x149308 AIHelicopterClass::AIHelicopterInitialise
void AIHelicopterClass::AIHelicopterInitialise(MAv4ref inPosition, MAv4ref inVelocity, MAreal inHeading, bool isGoonHelicopter, bool bHelicopterOnlySpline, bool bIsLanded, bool bDestroyable) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CreationData creationData;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal inHeading;
	// MAreal x;
	// int128_t vec1;
	// float result;
	// uint32 t;
	// int seed;
	// int i;
	// unsigned int nContainerID;
	// unsigned int nId;
	CGadgetHandler *gadgets = (CGadgetHandler *)_7hamster_g_aSingletons[ESingletonType_GadgetHandler];
	uint assetID;
	EHelicopterType type;
	if (heli_ccm()->GetEra() == ECCMEra_Now) {
		if (isGoonHelicopter) { assetID = 0x57; type = Goon; }
		else { assetID = 0x58; type = Police; }
	} else {
		if (isGoonHelicopter) { assetID = 0x5a; type = Goon; }
		else { assetID = 0x5b; type = Police; }
	}
	helicopter_model_handle = gadgets->GetGadgetModelHandle(assetID);
	m_eHelicopterType = type;
	mainrotor_model_handle = gadgets->GetGadgetModelHandle(4);
	tailrotor_model_handle = gadgets->GetGadgetModelHandle(5);

	// m_Weapon = CWeapon(weaponData, 1, true, 0): a temporary is built (inlined ctor + Initialise) and
	// copied field by field into m_Weapon (m_Weapon keeps its own vtable).
	IWeaponsStore *store = (IWeaponsStore *)_7hamster_g_aSingletons[ESingletonType_WeaponsStore];
	EWeapons weaponType = (heli_ccm()->GetEra() == ECCMEra_Now) ? (EWeapons)10 : (EWeapons)4;
	WeaponData *weaponData = &store->weaponData(weaponType);
	{
		alignas(16) unsigned char buf[sizeof(CWeapon)];
		memcpy(buf, (void *)&m_Weapon, sizeof(CWeapon));   // PC vtable pointer of a CWeapon
		CWeapon *tmp = (CWeapon *)buf;
		tmp->m_weaponData = weaponData;
		tmp->m_totalAmmo = 0;
		tmp->m_ammo = 0;
		tmp->m_bInfiniteClips = true;
		tmp->m_fireCounter = 0;
		tmp->m_accuracyCounter = 0;
		tmp->CWeapon::Initialise(weaponData, 1, true, 0);
		m_Weapon.m_weaponData = tmp->m_weaponData;
		m_Weapon.m_totalAmmo = tmp->m_totalAmmo;
		m_Weapon.m_ammo = tmp->m_ammo;
		m_Weapon.m_bInfiniteClips = tmp->m_bInfiniteClips;
		m_Weapon.m_fireCounter = tmp->m_fireCounter;
		m_Weapon.m_accuracyCounter = tmp->m_accuracyCounter;
	}

	heli_set(m_v3Size.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	heli_set(m_v4Tangent.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
	heli_set(m_v4Normal.m_Vector, 1.0f, 0.0f, 0.0f, 0.0f);
	heli_set(m_v4Binormal.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	m_piVehicleSpecification.m_pPointer = nullptr;
	m_i32Tint = 0;
	m_v4Velocity = inVelocity;
	m_v4Position = inPosition;
	m_rXAxisRoll = 0.0f;
	m_rZAxisRoll = 0.0f;
	{
		float heading[4];
		heli_ld(heading, m_v4Heading.m_Vector);
		heading[1] = 0.0f;
		heading[0] = vu0_sin(inHeading);
		heading[2] = vu0_cos(inHeading);
		heli_st(m_v4Heading.m_Vector, heading);   // w unchanged
	}
	if (bHelicopterOnlySpline) {
		m_v4PositionSnappedToRoad = inPosition;
		m_v4DesiredPosition = inPosition;
	} else {
		float p[4];
		heli_ld(p, inPosition.m_Vector);
		p[0] = p[0] + 0.0f;
		p[1] = p[1] + 20.0f;
		p[2] = p[2] + 0.0f;
		p[3] = p[3] + 0.0f;
		heli_st(m_v4PositionSnappedToRoad.m_Vector, p);
		heli_st(m_v4DesiredPosition.m_Vector, p);
	}
	m_v4DesiredVelocity = inVelocity;
	m_rDesiredHeading = inHeading;
	m_rDamage = 0.0f;
	MAreal rFlyAtHeight = 20.0f;
	if (bIsLanded) {
		rFlyAtHeight = m_rDamage;
	}
	SetLandingAltitude(rFlyAtHeight);
	m_pParticleEffectManager.m_pPointer =
		(CParticleEffectManager *)_7hamster_g_aSingletons[ESingletonType_ParticleEffectManager];

	// Inlined HamsterRandomClass reseed from the EE COP0 Count register (a time-based seed: not reproducible).
	// The PS2 subtracts a stack word (sp+0x120) this function never writes; 0 is used here.
	m_randomNumberGenerator.m_index = 0;
	{
		uint32 t = AP_COP0_COUNT() - 0u;
		uint32 seed = (uint32)(int)((float)(int)t * heli_f(0x31690453u) * heli_f(0x4706d900u)) | 1u;
		for (int i = 0; i <= 16; i++) {
			m_randomNumberGenerator.m_state[i] = (int)seed;
			seed = seed * 0x1e0f3u + 0x23ec4eu;
		}
	}
	for (int i = 0x13; i >= 0; i--) {
		m_randomNumberGenerator.asInt32();
	}

	CreationData creationData;
	memset((void *)&creationData, 0, sizeof(creationData));
	creationData.m_model_handle.handle_m = 0xccccccccu;
	creationData.m_overrides.m_prop_flags = 0x13;
	heli_set(creationData.m_ang_velocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	creationData.m_overrides.m_overrides = 1;
	heli_set(creationData.m_velocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	creationData.m_callback_receiver = nullptr;
	creationData.m_user_data = nullptr;
	creationData.m_creation_flags = 0;
	creationData.m_region_id.xz = 0xffffffffu;
	PropManager *pm = heli_pm();

	creationData.m_instance_to_world = this->GetMatrix();
	creationData.m_model_handle.handle_m =
		((uint32)(helicopter_model_handle.handle_m >> 10) << 16) | (helicopter_model_handle.handle_m & 0x3ffu);
	creationData.m_callback_receiver = (prop__ICallbackReceiver *)this;
	m_helicopter_prop_handle = pm->CreateRuntimeProp(creationData);
	SetRotorPositions();

	creationData.m_instance_to_world = GetCurrentMainRotorMatrix();
	creationData.m_model_handle.handle_m =
		((uint32)(mainrotor_model_handle.handle_m >> 10) << 16) | (mainrotor_model_handle.handle_m & 0x3ffu);
	m_helicopter_mainRotor_prop_handle = pm->CreateRuntimeProp(creationData);

	creationData.m_instance_to_world = GetCurrentTailRotorMatrix();
	creationData.m_model_handle.handle_m =
		((uint32)(tailrotor_model_handle.handle_m >> 10) << 16) | (tailrotor_model_handle.handle_m & 0x3ffu);
	m_helicopter_TailRotor_prop_handle = pm->CreateRuntimeProp(creationData);

	pm->SetPropDrawDistance(m_helicopter_prop_handle, 800.0f);
	pm->SetPropDrawDistance(m_helicopter_mainRotor_prop_handle, 800.0f);
	pm->SetPropDrawDistance(m_helicopter_TailRotor_prop_handle, 800.0f);

	CObjectSoundManager *osm = heli_osm();
	MAv4 position = this->GetPosition();
	osm->StartChopper(position);
	m_bPreviousUpdateWasHelicopterOnlySpline = bHelicopterOnlySpline;
	m_bDestroyable = bDestroyable;
}

// 0x149958 AIHelicopterClass::GetCurrentMainRotorMatrix
struct MAm4 AIHelicopterClass::GetCurrentMainRotorMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4WorkingMatrix;
	// MAreal rYRotation;
	// struct MAm4 m4HelicopRotationMatrix;
	// struct MAm4 m4;
	MAm4 m4WorkingMatrix;
	heli_identity(m4WorkingMatrix);
	MAreal rYRotation = rMainRotorAngle - this->GetHeading();
	if (HELI_PI < rYRotation) {
		rYRotation = rYRotation - HELI_TWO_PI;
	} else if (rYRotation < HELI_NEG_PI) {
		rYRotation = rYRotation + HELI_TWO_PI;
	}
	m4WorkingMatrix.setYRotation(rYRotation);
	m4WorkingMatrix.m_Matrix.col[3] = GetMainRotorOffset().m_Vector;
	MAm4 m4HelicopRotationMatrix;
	heli_frame(m4HelicopRotationMatrix, this);
	MAm4 m4 = m4HelicopRotationMatrix * m4WorkingMatrix;
	MAv4 position = this->GetPosition();
	heli_translate(m4, position);
	return m4;
}

// 0x149b08 AIHelicopterClass::GetSpotLightPosition
struct MAv4 AIHelicopterClass::GetSpotLightPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4WorkingMatrix;
	// struct MAm4 m4HelicopRotationMatrix;
	// struct MAm4 m4;
	MAm4 m4WorkingMatrix;
	heli_identity(m4WorkingMatrix);
	MAv4 *offset = (heli_ccm()->GetEra() == ECCMEra_Now) ? &_Q42d46assets6gadget13HelicopterNow_v4SpotLightOffset
	                                                     : &_Q42d46assets6gadget14HelicopterThen_v4SpotLightOffset;
	m4WorkingMatrix.m_Matrix.col[3] = offset->m_Vector;
	MAm4 m4HelicopRotationMatrix;
	heli_frame(m4HelicopRotationMatrix, this);
	MAm4 m4 = m4HelicopRotationMatrix * m4WorkingMatrix;
	heli_translate(m4, m_v4Position);
	MAv4 result;
	result.m_Vector = m4.m_Matrix.col[3];
	return result;
}

// 0x149c18 AIHelicopterClass::GetCurrentTailRotorMatrix
struct MAm4 AIHelicopterClass::GetCurrentTailRotorMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4WorkingMatrix;
	// struct MAm4 m4HelicopRotationMatrix;
	// struct MAm4 m4;
	MAm4 m4WorkingMatrix;
	heli_identity(m4WorkingMatrix);
	m4WorkingMatrix.setXRotation(rTailRotorAngle);
	m4WorkingMatrix.m_Matrix.col[3] = GetTailRotorOffset().m_Vector;
	MAm4 m4HelicopRotationMatrix;
	heli_frame(m4HelicopRotationMatrix, this);
	MAm4 m4 = m4HelicopRotationMatrix * m4WorkingMatrix;
	MAv4 position = this->GetPosition();
	heli_translate(m4, position);
	return m4;
}

// 0x149d60 AIHelicopterClass::GetCurrentEngineSmokeMatrix
struct MAm4 AIHelicopterClass::GetCurrentEngineSmokeMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4WorkingMatrix;
	// struct MAm4 m4HelicopRotationMatrix;
	// struct MAm4 m4;
	MAm4 m4WorkingMatrix;
	heli_identity(m4WorkingMatrix);
	m4WorkingMatrix.m_Matrix.col[3] = GetEngineSmokeOffset().m_Vector;
	MAm4 m4HelicopRotationMatrix;
	heli_frame(m4HelicopRotationMatrix, this);
	MAm4 m4 = m4HelicopRotationMatrix * m4WorkingMatrix;
	MAv4 position = this->GetPosition();
	heli_translate(m4, position);
	return m4;
}

// 0x149e88 AIHelicopterClass::GetTargetablePosition
struct MAv4 AIHelicopterClass::GetTargetablePosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4WorkingMatrix;
	// struct MAm4 m4HelicopRotationMatrix;
	// struct MAm4 m4;
	// uint128_t t1;
	// uint128_t t2;
	if (heli_ccm()->GetEra() == ECCMEra_Now) {
		return m_v4Position;
	}
	MAm4 m4WorkingMatrix;
	heli_identity(m4WorkingMatrix);
	heli_set(m4WorkingMatrix.m_Matrix.col[3], 0.0f, 1.0f, 1.5f, 1.0f);
	MAm4 m4HelicopRotationMatrix;
	heli_frame(m4HelicopRotationMatrix, this);
	MAm4 m4 = m4HelicopRotationMatrix * m4WorkingMatrix;
	heli_translate(m4, m_v4Position);
	MAv4 result;
	result.m_Vector = m4.m_Matrix.col[3];
	return result;
}

// 0x149f80 AIHelicopterClass::UpdateHelicopterMotion
void AIHelicopterClass::UpdateHelicopterMotion() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 propMatrix;
	// struct MAv4 v4Velocity;
	// struct MAv4 v4Position;
	// struct MAv4 v4NextVelocity;
	// MAreal rFractionalMaximumOffset;
	// struct MAv4 v4VectorToNextPosition_Limited;
	// MAreal rOffsetCompliance;
	// struct MAv4 v4Acceleration;
	// MAreal rWobble_Value;
	// MAreal rWobble_Heading;
	// MAreal rXAxisRollToTarget;
	// MAreal rZAxisRollToTarget;
	// MAreal rCurrentXRoll;
	// MAreal rCurrentZRoll;
	// struct MAm4 m4VehicleMatrix;
	// MAreal rHeading;
	// struct MAm4 m4ZAxisRoll;
	// struct MAm4 m4XAxisRoll;
	// struct MAm4 m4WorldTransformationMatrix;
	// struct MAm4 m4Matrix;
	// MAreal z;
	// MAreal y;
	// MAreal x;
	// uint128_t t2;
	// uint128_t t1;
	// struct Handle prop_handle;
	// MAreal result;
	// MAreal dummy;
	// MAreal s;
	// float result;
	// int128_t vec1;
	// MAreal inHeading;
	// MAreal rInXAxisRoll;
	// MAreal rInZAxisRoll;
	if (m_bDestroyed) {
		return;
	}
	heli_step_rotors(this);
	UpdateDamage();
	heli_osm()->UpdateChopper(m_v4Position);

	// dust under the helicopter
	{
		bool dustValid = heli_effect_valid(m_hDustEffect);
		if (dustValid || m_pParticleEffectManager.m_pPointer != nullptr) {
			MAm4 m4Matrix;
			heli_identity(m4Matrix);
			if (ui8GroundHeightCounter != 0) {
				ui8GroundHeightCounter = (uint8)(ui8GroundHeightCounter - 1);
			} else {
				ui8GroundHeightCounter = 30;
				rDustEffectGroundHeight = GroundHeightCheck(m_v4Position);
			}
			float p[4];
			heli_ld(p, m_v4Position.m_Vector);
			heli_set(m4Matrix.m_Matrix.col[3], p[0], rDustEffectGroundHeight, p[2], 1.0f);
			if (dustValid) {
				m_pParticleEffectManager.m_pPointer->UpdateParticleEffectTransform(m_hDustEffect, m4Matrix);
			} else {
				m_hDustEffect = m_pParticleEffectManager.m_pPointer->AddContinuousParticleEffect((Type)0x168d0a9a, m4Matrix);
			}
		}
	}

	// props follow the helicopter
	PropManager *pm = heli_pm();
	{
		MAm4 propMatrix = this->GetMatrix();
		Handle prop_handle = m_helicopter_prop_handle;
		MAm4 m = propMatrix * prop_handle.m_runtime_prop->m_prop_data.m_inertial_frame_to_model;
		pm->UpdateRuntimeProp(m_helicopter_prop_handle, m);
	}
	{
		MAm4 rotor = GetCurrentMainRotorMatrix();
		Handle prop_handle = m_helicopter_mainRotor_prop_handle;
		MAm4 m = rotor * prop_handle.m_runtime_prop->m_prop_data.m_inertial_frame_to_model;
		pm->UpdateRuntimeProp(m_helicopter_mainRotor_prop_handle, m);
	}
	{
		MAm4 rotor = GetCurrentTailRotorMatrix();
		Handle prop_handle = m_helicopter_TailRotor_prop_handle;
		MAm4 m = rotor * prop_handle.m_runtime_prop->m_prop_data.m_inertial_frame_to_model;
		pm->UpdateRuntimeProp(m_helicopter_TailRotor_prop_handle, m);
	}

	// motion
	float vel[4], desiredVel[4], pos[4], desiredPos[4];
	{
		MAv4 v = this->GetVelocity();
		heli_ld(vel, v.m_Vector);
	}
	heli_ld(desiredVel, m_v4DesiredVelocity.m_Vector);
	{
		MAv4 p = this->GetPosition();
		heli_ld(pos, p.m_Vector);
	}
	float acc[4], toNext[4];
	for (int i = 0; i < 4; i++) acc[i] = desiredVel[i] - vel[i];
	heli_ld(desiredPos, m_v4DesiredPosition.m_Vector);
	for (int i = 0; i < 4; i++) toNext[i] = desiredPos[i] - pos[i];
	float rOffsetCompliance = heli_dot4(toNext) * heli_f(0x3d23d70au);   // 0.04f
	if (1.0f < rOffsetCompliance) {
		float excess = rOffsetCompliance - 1.0f;
		float inv = 1.0f / rOffsetCompliance;
		for (int i = 0; i < 4; i++) {
			float t = (toNext[i] * excess) * inv;
			toNext[i] = toNext[i] - t;
			pos[i] = pos[i] + t;
		}
		rOffsetCompliance = 1.0f;
	}
	rOffsetCompliance = rOffsetCompliance * 1.25f;
	const float k60 = heli_f(0x3c088889u);   // 1/60
	float wobX = m_rWobble_X + k60;
	float wobY = m_rWobble_Y + heli_f(0x3bc30c31u);
	float wobZ = m_rWobble_Z + heli_f(0x3b6a0ea1u);
	float rFractionalMaximumOffset = ((rOffsetCompliance * rOffsetCompliance) * k60) + heli_f(0x3727c5acu);
	float next[4];
	for (int i = 0; i < 4; i++) {
		next[i] = ((acc[i] * k60) * heli_f(0x3e8ccccdu)) + toNext[i] * rFractionalMaximumOffset;
	}
	m_rWobble_Y = wobY;
	m_rWobble_Z = wobZ;
	m_rWobble_X = wobX;
	heli_wrap_store(m_rWobble_X);
	heli_wrap_store(m_rWobble_Y);
	heli_wrap_store(m_rWobble_Z);

	float sx = vu0_sin(m_rWobble_X);
	float sy = vu0_sin(m_rWobble_Y);
	float sz = vu0_sin(m_rWobble_Z);
	float wobbleHeight = rHelicopterWobbleHeight;
	float wobbleDamage = rHelicopterWobbleDamage;
	{
		float w[4] = {sx, sy, sz, 0.0f};
		for (int i = 0; i < 4; i++) {
			float t = w[i] * k60;
			t = t * 0.5f;
			t = t * wobbleHeight;
			t = t * wobbleDamage;
			next[i] = next[i] + t;
		}
	}
	float rWobble_Heading = (((sx + sy) + sz) * (wobbleHeight * heli_f(0x3d99999au))) * wobbleDamage;

	float rHeading;
	if (m_bFallingFromSky) {
		FallFromSky();
		rHeading = __builtin_fabsf(rWobble_Heading) * heli_f(0x3d088889u) + m_rFallenTurned;
	} else {
		rHeading = rWobble_Heading + m_rDesiredHeading;
	}
	m_rFallenTurned = rHeading;
	if (HELI_PI < rHeading) {
		rHeading = rHeading - HELI_TWO_PI;
	} else if (rHeading < HELI_NEG_PI) {
		rHeading = rHeading + HELI_TWO_PI;
	}
	float headingSin = vu0_sin(rHeading);
	float headingCos = vu0_cos(rHeading);
	{
		float h[4];
		heli_ld(h, m_v4Heading.m_Vector);
		h[1] = 0.0f;
		h[0] = headingSin;
		heli_st(m_v4Heading.m_Vector, h);
	}
	float newVel[4];
	for (int i = 0; i < 4; i++) newVel[i] = vel[i] * heli_f(0x3f7f5c29u) + next[i];   // 0.9975f
	float rollX = (newVel[0] * 0.005f + next[0] * 3.5f) * wobbleHeight;
	float rollZ = (newVel[2] * 0.005f + next[2] * 3.5f) * wobbleHeight;
	{
		float p[4];
		for (int i = 0; i < 4; i++) p[i] = pos[i] + newVel[i] * k60;
		heli_st(m_v4Position.m_Vector, p);
	}
	rollX = rollX * wobbleDamage;
	{
		float h[4];
		heli_ld(h, m_v4Heading.m_Vector);
		h[2] = headingCos;
		heli_st(m_v4Heading.m_Vector, h);
	}
	heli_st(m_v4Velocity.m_Vector, newVel);
	rollZ = rollZ * wobbleDamage;
	float rXAxisRollToTarget = maATan(rollX);
	float rZAxisRollToTarget = maATan(rollZ);
	const float rollStep = heli_f(0x3ba8198fu);
	float rCurrentXRoll = m_rXAxisRoll;
	float rCurrentZRoll = m_rZAxisRoll;
	if (rCurrentXRoll < rXAxisRollToTarget) rCurrentXRoll = rCurrentXRoll + rollStep;
	if (rXAxisRollToTarget < rCurrentXRoll) rCurrentXRoll = rCurrentXRoll - rollStep;
	if (rCurrentZRoll < rZAxisRollToTarget) rCurrentZRoll = rCurrentZRoll + rollStep;
	if (rZAxisRollToTarget < rCurrentZRoll) rCurrentZRoll = rCurrentZRoll - rollStep;
	m_rXAxisRoll = rCurrentXRoll;
	m_rZAxisRoll = rCurrentZRoll;

	float negHeading = -this->GetHeading();
	float s = vu0_sin(negHeading);
	float c = vu0_cos(negHeading);
	MAm4 m4VehicleMatrix;
	heli_set(m4VehicleMatrix.m_Matrix.col[0], c, 0.0f, s, 0.0f);
	heli_set(m4VehicleMatrix.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	heli_set(m4VehicleMatrix.m_Matrix.col[2], -s, 0.0f, c, 0.0f);
	heli_set(m4VehicleMatrix.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	MAm4 m4ZAxisRoll;
	heli_identity(m4ZAxisRoll);
	m4ZAxisRoll.setZRotation(-m_rXAxisRoll);
	MAm4 m4XAxisRoll;
	heli_identity(m4XAxisRoll);
	m4XAxisRoll.setXRotation(m_rZAxisRoll);
	MAm4 m4WorldTransformationMatrix = m4ZAxisRoll * m4XAxisRoll;
	MAm4 m4Matrix = m4WorldTransformationMatrix * m4VehicleMatrix;
	m_v4Normal.m_Vector = m4Matrix.m_Matrix.col[0];
	m_v4Tangent.m_Vector = m4Matrix.m_Matrix.col[2];
	m_v4Binormal.m_Vector = m4Matrix.m_Matrix.col[1];
}

// 0x14ab38 AIHelicopterClass::OnRuntimePropCollision
bool AIHelicopterClass::OnRuntimePropCollision(struct Handle handle, struct RuntimeInstSmashData &smash_data, void *pData) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle &rhs;
	smash_data.m_collide = false;
	smash_data.m_smash_result = ESmashResult_Unaffected;
	if (smash_data.m_triggered) {
		return true;
	}
	bool same = false;
	if (m_helicopter_mainRotor_prop_handle.m_runtime_prop == handle.m_runtime_prop) {
		same = (m_helicopter_mainRotor_prop_handle.m_issue_number == handle.m_issue_number);
	}
	if (same) {
		return false;
	}
	if (smash_data.m_bullet_hit) {
		bool tail = false;
		if (m_helicopter_TailRotor_prop_handle.m_runtime_prop == handle.m_runtime_prop) {
			tail = (m_helicopter_TailRotor_prop_handle.m_issue_number == handle.m_issue_number);
		}
		float add = m_rDamageScale * heli_f(0x3ccccccdu);   // 0.025f
		if (tail) {
			add = add + add;
		}
		m_rDamage = m_rDamage + add;
	}
	if (smash_data.m_colliding_object == nullptr) {
		if (1000.0f < smash_data.m_collision_strength) {
			m_rDamage = m_rDamage + m_rDamageScale * 0.75f;
		}
	}
	float damage = m_rDamage;
	if (!(1.0f < damage)) {
		rHelicopterWobbleDamage = damage + damage + 1.0f;
		return false;
	}
	m_rDamage = 1.0f;
	if (!m_bDestroyed) {
		if (!m_bFallingFromSky) {
			bool killed = false;
			if (GetLifeProgression().GetActiveLifeEventID() != 0x1c7 && m_bDestroyable) {
				if ((int)heli_rand(m_randomNumberGenerator) >= 0) {
					KillMe();
					killed = true;
				}
			}
			if (!killed) {
				FallFromSky();
			}
		}
		if (!m_bDestroyed) {
			return false;
		}
	}
	smash_data.m_collide = false;
	smash_data.m_smash_result = ESmashResult_Destroyed;
	return false;
}

// 0x14ad68 AIHelicopterClass::KillMe
void AIHelicopterClass::KillMe() {
	// locals in the PS2 build (incl. inlined callees):
	// struct RuntimeInstSmashData smash_request;
	// uint128_t t1;
	// uint128_t t2;
	m_bDestroyed = true;
	PropManager *pm = heli_pm();
	pm->DeleteRuntimeProp(m_helicopter_mainRotor_prop_handle, false);
	pm->DeleteRuntimeProp(m_helicopter_TailRotor_prop_handle, false);
	RuntimeInstSmashData smash_request;
	memset((void *)&smash_request, 0, sizeof(smash_request));
	heli_set(smash_request.m_collider_velocity.m_Vector, 0.0f, 100.0f, 0.0f, 0.0f);
	heli_set(smash_request.m_impact_point.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
	smash_request.m_collision_strength = heli_f(0x45bb8000u);   // 6000.0f
	smash_request.m_colliding_object = nullptr;
	smash_request.m_region_id.xz = 0xffffffffu;
	smash_request.m_always_break = true;
	smash_request.m_always_break_dislodgeables = false;
	smash_request.m_bullet_hit = false;
	smash_request.m_triggered = true;
	smash_request.m_smash_result = (ESmashResult)0;
	smash_request.m_threshold = 0.0f;
	smash_request.m_collide = true;
	smash_request.m_rtprop_handle = m_helicopter_prop_handle;
	heli_pm()->SmashRuntimeProp(smash_request);
	heli_osm()->StopChopper();
	if (m_pParticleEffectManager.m_pPointer != nullptr) {
		if (heli_effect_valid(m_hEngineSmoke)) {
			m_pParticleEffectManager.m_pPointer->EndParticleEffect(m_hEngineSmoke);
		}
	}
}

// 0x14aef8 AIHelicopterClass::UpdateDamage
void AIHelicopterClass::UpdateDamage() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Matrix;
	if (m_bDestroyed) {
		return;
	}
	if (0.25f < m_rDamage) {
		if (m_pParticleEffectManager.m_pPointer == nullptr) {
			return;
		}
		MAm4 m4Matrix = GetCurrentEngineSmokeMatrix();
		if (heli_effect_valid(m_hEngineSmoke)) {
			m_pParticleEffectManager.m_pPointer->UpdateParticleEffectTransform(m_hEngineSmoke, m4Matrix);
		} else {
			m_hEngineSmoke = m_pParticleEffectManager.m_pPointer->AddContinuousParticleEffect((Type)0x168d0ab7, m4Matrix);
		}
	} else if (m_pParticleEffectManager.m_pPointer != nullptr) {
		if (heli_effect_valid(m_hEngineSmoke)) {
			m_pParticleEffectManager.m_pPointer->EndParticleEffect(m_hEngineSmoke);
		}
	}
}

// 0x14b010 AIHelicopterClass::ShootAtFelon
void AIHelicopterClass::ShootAtFelon(struct CAutoPtr_const_CCharacter_int_ &pTargetCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4HelicopRotationMatrix;
	// struct MAm4 m4WeaponMatrix;
	// struct SCreateFlash MuzzleFlash;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	bSpotLightTargetValid = false;
	if (!m_bCanShoot) return;
	if (m_bDestroyed) return;
	bSpotLightTargetValid = true;
	v4SpotLightTargetPosition = pTargetCharacter.m_pPointer->GetPosition();
	if (pTargetCharacter.m_pPointer->IsDead()) return;
	CWeapon *weapon = &m_Weapon;
	if (weapon->CWeapon::GetAmmo() == 0) {
		if (!weapon->CWeapon::CanReload()) return;
		m_ui16FireTimer = (uint16)m_RELOAD_TIME;
		weapon->CWeapon::Reload();
		return;
	}
	if (m_ui16FireTimer != 0) return;
	if (!weapon->CWeapon::CanShoot()) return;

	uint32_t randomValue;
	if (m_ui8BurstFireCount == 3 && !ClearShot(pTargetCharacter)) {
		randomValue = heli_rand(m_randomNumberGenerator);
	} else {
		MAv4 *offset = (heli_ccm()->GetEra() == ECCMEra_Now) ? &_Q42d46assets6gadget13HelicopterNow_v4WeaponOffset
		                                                     : &_Q42d46assets6gadget14HelicopterThen_v4WeaponOffset;
		float o[4], n[4], b[4], t[4];
		heli_ld(o, offset->m_Vector);
		heli_ld(n, m_v4Normal.m_Vector);
		heli_ld(b, m_v4Binormal.m_Vector);
		heli_ld(t, m_v4Tangent.m_Vector);
		const float one[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		float weaponOffset[4];
		for (int i = 0; i < 4; i++) {
			weaponOffset[i] = ((n[i] * o[0] + b[i] * o[1]) + t[i] * o[2]) + one[i] * o[3];
		}
		float weaponPos[4];
		{
			MAv4 p = this->GetPosition();
			heli_ld(weaponPos, p.m_Vector);
			for (int i = 0; i < 4; i++) weaponPos[i] = weaponPos[i] + weaponOffset[i];
		}
		float dir[4];
		{
			MAv4 target = pTargetCharacter.m_pPointer->GetTargettablePosition();
			float tp[4];
			heli_ld(tp, target.m_Vector);
			for (int i = 0; i < 4; i++) dir[i] = tp[i] - weaponPos[i];
			float q = 1.0f / __builtin_sqrtf(heli_dot4(dir));
			for (int i = 0; i < 4; i++) dir[i] = dir[i] * q;
		}
		AIPedestrianManager *pedestrians = (AIPedestrianManager *)_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager];
		{
			MAv4 targetPosition = pTargetCharacter.m_pPointer->GetPosition();
			pedestrians->RegisterShotFired(targetPosition);
		}
		weapon->CWeapon::Shoot();
		{
			Ikillkillkill *killer = (Ikillkillkill *)_7hamster_g_aSingletons[ESingletonType_killkillkill];
			float from[4];
			for (int i = 0; i < 4; i++) from[i] = weaponPos[i] + dir[i] * 2.0f;
			MAv4 vFrom, vDir;
			heli_st(vFrom.m_Vector, from);
			heli_st(vDir.m_Vector, dir);
			CAutoPtr_IWeapon_int_ piWeapon;
			piWeapon.m_pPointer = weapon;
			CAutoPtr_ICharacter_int_ ignore;
			ignore.m_pPointer = nullptr;
			CAutoPtr_const_BallisticsInfo_int_ info;
			info.m_pPointer = nullptr;
			killer->Shoot(vFrom, vDir, piWeapon, ignore, m_WEAPON_ACCURACY, info);
		}
		// muzzle flash frame
		{
			const float up[4] = {0.0f, 1.0f, 0.0f, 1.0f};
			float fwd[4];
			for (int i = 0; i < 4; i++) fwd[i] = ((i == 3) ? 1.0f : 0.0f) - dir[i];
			fwd[3] = fwd[3] - 1.0f;
			float right[4];
			right[0] = up[1] * fwd[2] - fwd[1] * up[2];
			right[1] = up[2] * fwd[0] - fwd[2] * up[0];
			right[2] = up[0] * fwd[1] - fwd[0] * up[1];
			right[3] = 0.0f;
			float q = 1.0f / __builtin_sqrtf(heli_dot4(right));
			for (int i = 0; i < 4; i++) right[i] = right[i] * q;
			float upv[4];
			upv[0] = fwd[1] * right[2] - right[1] * fwd[2];
			upv[1] = fwd[2] * right[0] - right[2] * fwd[0];
			upv[2] = fwd[0] * right[1] - right[0] * fwd[1];
			upv[3] = 0.0f;
			q = 1.0f / __builtin_sqrtf(heli_dot4(upv));
			for (int i = 0; i < 4; i++) upv[i] = upv[i] * q;
			SCreateFlash MuzzleFlash;
			memset((void *)&MuzzleFlash, 0, sizeof(MuzzleFlash));
			heli_st(MuzzleFlash.m_instance_to_world.m_Matrix.col[0], right);
			heli_st(MuzzleFlash.m_instance_to_world.m_Matrix.col[1], upv);
			heli_st(MuzzleFlash.m_instance_to_world.m_Matrix.col[2], fwd);
			heli_st(MuzzleFlash.m_instance_to_world.m_Matrix.col[3], weaponPos);
			MuzzleFlash.m_nFlash = 1;
			MuzzleFlash.m_bFirstPerson = false;
			void_FragmentManager *fragments = (void_FragmentManager *)_7hamster_g_aSingletons[ESingletonType_FragmentManager];
			fragments->CreateFragmentImpl(MuzzleFlash, fragments->m_flash, nullptr);
		}
		uint8 burst = (uint8)(m_ui8BurstFireCount - 1);
		m_ui8BurstFireCount = burst;
		if (burst != 0) return;
		m_ui8BurstFireCount = 3;
		randomValue = heli_rand(m_randomNumberGenerator);
	}
	uint32_t range = (uint32_t)m_BURST_DELAY_TIME_VARIANCE << 1;
	uint32_t rem = (range != 0) ? randomValue % range : randomValue;   // divu by 0: HI = dividend
	m_ui16FireTimer = (uint16)(rem - (uint32_t)(uint16)m_BURST_DELAY_TIME_VARIANCE + (uint32_t)(uint16)m_BURST_DELAY_TIME_MEAN);
}

// 0x14b478 AIHelicopterClass::ClearShot
bool AIHelicopterClass::ClearShot(struct CAutoPtr_const_CCharacter_int_ &pTargetCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4TargetPosition;
	// MAreal result;
	// struct MAv4 dontCareVectorToPed;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AICopCharacterListIterator;
	if (pTargetCharacter.m_pPointer == nullptr) return false;
	if (pTargetCharacter.m_pPointer->IsDead()) return false;
	MAv4 v4TargetPosition = pTargetCharacter.m_pPointer->GetPosition();
	float tp[4];
	heli_ld(tp, v4TargetPosition.m_Vector);
	{
		MAv4 myPosition = this->GetPosition();
		float mp[4], d[4];
		heli_ld(mp, myPosition.m_Vector);
		for (int i = 0; i < 4; i++) d[i] = tp[i] - mp[i];
		if (!(heli_dot4(d) < 3500.0f)) return false;
	}
	if (m_eHelicopterType == Goon) return true;
	fixed_list_node_pointers *end = &_Q22AI3Cop_manager.m_characterList.m_end;
	for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
		CCharacter *cop = static_cast<fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *>(node)->value.m_cCharacterPtr;
		MAv4 copPosition = cop->GetPosition();
		float cp[4], d[4];
		heli_ld(cp, copPosition.m_Vector);
		for (int i = 0; i < 4; i++) d[i] = cp[i] - tp[i];
		if (heli_dot4(d) < 25.0f) return false;
	}
	AIPedestrianManager *pedestrians = (AIPedestrianManager *)_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager];
	if (pedestrians->GetRandomMAreal() < heli_f(0x3dcccccdu)) return true;   // 0.1f
	MAv4 dontCareVectorToPed;
	CAutoPtr_PedestrianClass_int_ exclude;
	exclude.m_pPointer = nullptr;
	bool anyPedestrians = pedestrians->CheckForAnyPedestrians(v4TargetPosition, 25.0f, exclude, dontCareVectorToPed, true, false);
	return !anyPedestrians;
}

// 0x14b638 AIHelicopterClass::Draw
void AIHelicopterClass::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4SpotLightPosition;
	// struct CAutoPtr_IFlareManager_int_ piFlares;
	// struct MAv4 hlfcol;
	// struct MAv4 v4UnitVectorToTarget;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	if (!bSpotLightTargetValid) return;
	float d[4], a[4], b[4];
	heli_ld(a, v4SpotLightTargetPosition.m_Vector);
	heli_ld(b, m_v4Position.m_Vector);
	for (int i = 0; i < 4; i++) d[i] = a[i] - b[i];
	bSpotLightTargetValid = false;
	if (7000.0f < heli_dot4(d)) return;
	MAv4 v4SpotLightPosition = GetSpotLightPosition();
	CAutoPtr_IFlareManager_int_ piFlares =
		((CISFXServer *)_7hamster_g_aSingletons[ESingletonType_SFXServer])->GetFlareManager();
	MAv4 hlfcol;
	heli_set(hlfcol.m_Vector, 1.0f, 0.8f, 0.8f, 1.0f);
	if (heli_ccm()->GetEra() == ECCMEra_Now) {
		heli_set(hlfcol.m_Vector, 0.8f, 0.8f, 1.0f, 1.0f);
	}
	float q = 1.0f / __builtin_sqrtf((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]);
	float u[4];
	for (int i = 0; i < 4; i++) u[i] = d[i] * q;
	MAv4 v4UnitVectorToTarget;
	heli_st(v4UnitVectorToTarget.m_Vector, u);
	((CIFlareManager *)piFlares.m_pPointer)->AddDirectionalFlare(v4SpotLightPosition, v4UnitVectorToTarget, 3.5f, 1.0f, hlfcol);
}

// 0x14b768 AIHelicopterClass::GroundHeightCheck
MAreal AIHelicopterClass::GroundHeightCheck(struct MAv4 v4CheckPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterCollisionParams collisionParams;
	// struct PHCharacterWorldCollisionResult returnPHCharacterWorldCollisionResult;
	// MAreal result;
  SCharacterCollisionParams collisionParams;
  PHCharacterWorldCollisionResult returnPHCharacterWorldCollisionResult;
  memset((void *)&collisionParams, 0, sizeof(collisionParams));
  memset((void *)&returnPHCharacterWorldCollisionResult, 0, sizeof(returnPHCharacterWorldCollisionResult));
  AP_F4(collisionParams.m_collision_params.m_in.point.m_Vector)[0] = AP_F4(v4CheckPosition.m_Vector)[0] + 0.0f;
  AP_F4(collisionParams.m_collision_params.m_in.point.m_Vector)[2] = AP_F4(v4CheckPosition.m_Vector)[2] + 0.0f;
  AP_F4(collisionParams.m_collision_params.m_in.direction.m_Vector)[0] = 0.0f;
  AP_F4(collisionParams.m_collision_params.m_in.point.m_Vector)[3] = 0.0f;
  collisionParams.m_collision_params.m_object_types = ePHOTAll;
  AP_F4(collisionParams.m_collision_params.m_in.point.m_Vector)[1] =
       (AP_F4(v4CheckPosition.m_Vector)[1] + 0.0f) - 2.0f;
  collisionParams.m_collision_type = ccmLINE_CHECK_ONLY;
  AP_F4(collisionParams.m_collision_params.m_in.direction.m_Vector)[1] = -1.0f;
  collisionParams.m_collision_params.m_in.length = 100.0f;
  collisionParams.m_collision_params.m_in.lineCheck = 0x20;
  collisionParams.m_collision_params.m_collision_quality = eCheapCollision;
  collisionParams.m_collision_params.m_exclude = nullptr;
  collisionParams.m_collision_params.m_iMaxResults = 0;
  collisionParams.m_ballistic_collision = false;
  collisionParams.m_collision_params.m_in.exclude = nullptr;
  AP_F4(collisionParams.m_collision_params.m_in.direction.m_Vector)[2] = 0.0f;
  phLineCollision(g_physics_engine,&collisionParams.m_collision_params.m_in, &returnPHCharacterWorldCollisionResult.m_out,1,0.0f,(BPStaticOverlaps *)0x0, (BPStaticOverlaps *)0x0,4);
  return (AP_F4(v4CheckPosition.m_Vector)[1] - 2.0f) - returnPHCharacterWorldCollisionResult.m_out.intercept
  ;
}

// 0x14bd18 AIHelicopterClass::SetLandingAltitude
void AIHelicopterClass::SetLandingAltitude(MAreal rFlyAtHeight) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal rWobbleScale;
	const float minHeight = heli_f(0x3febd73du);   // 1.842506f
	if (rFlyAtHeight < minHeight) {
		rFlyAtHeight = minHeight;
	}
	MAreal rWobbleScale = (rFlyAtHeight - minHeight) * heli_f(0x3dfb0eb9u);
	if (1.0f < rWobbleScale) {
		rWobbleScale = 1.0f;
	}
	rHelicopterWobbleHeight = rWobbleScale;
}

// 0x14bd70 AIHelicopterClass::SetRotorPositions
void AIHelicopterClass::SetRotorPositions() {
	heli_step_rotors(this);
}

// 0x14be88 AIHelicopterClass::FallFromSky
void AIHelicopterClass::FallFromSky() {
	if (!m_bFallingFromSky) {
		m_bFallingFromSky = true;
		m_rDamage = 1.0f;
		rHelicopterWobbleDamage = 5.0f;
	}
	float fallen = m_rFallenSoFar + heli_f(0x3ce147afu);   // 0.0275f
	m_rFallenSoFar = fallen;
	if (m_bDestroyable && 15.0f < fallen) {
		if (GetLifeProgression().GetActiveLifeEventID() != 0x1c7) {
			KillMe();
		}
	}
}

// 0x14bf38 AIHelicopterClass::StepHelicopterWeapon
void AIHelicopterClass::StepHelicopterWeapon() {
  ((CWeapon *)(&this->m_Weapon))->CWeapon::Step();
  if (this->m_ui16FireTimer != 0) {
    this->m_ui16FireTimer = this->m_ui16FireTimer + -1;
  }
  return;
}

// 0x14bf70 AIHelicopterClass::GetPhysicsObject
PHobject *AIHelicopterClass::GetPhysicsObject() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle prop_handle;
  Handle prop_handle;
  
  prop_handle.m_runtime_prop = (this->m_helicopter_prop_handle).m_runtime_prop;
  return (prop_handle.m_runtime_prop)->m_physics_object;
}

// 0x396a20 AIHelicopterClass::GetMainRotorOffset
struct MAv4 AIHelicopterClass::GetMainRotorOffset() {
  ECCMEra EVar1;
  MAv4 *pMVar2;
  
  EVar1 = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[0x72]))->CCharacterCategoryManager::GetEra();
  if (EVar1 == ECCMEra_Now) {
    pMVar2 = &_Q42d46assets6gadget13HelicopterNow_v4MainRotorOffset;
  }
  else {
    pMVar2 = &_Q42d46assets6gadget14HelicopterThen_v4MainRotorOffset;
  }
  return AP_VEC<MAv4>(*&pMVar2->m_Vector);
}

// 0x396a80 AIHelicopterClass::GetTailRotorOffset
struct MAv4 AIHelicopterClass::GetTailRotorOffset() {
  ECCMEra EVar1;
  MAv4 *pMVar2;
  
  EVar1 = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[0x72]))->CCharacterCategoryManager::GetEra();
  if (EVar1 == ECCMEra_Now) {
    pMVar2 = &_Q42d46assets6gadget13HelicopterNow_v4TailRotorOffset;
  }
  else {
    pMVar2 = &_Q42d46assets6gadget14HelicopterThen_v4TailRotorOffset;
  }
  return AP_VEC<MAv4>(*&pMVar2->m_Vector);
}

// 0x396ac8 AIHelicopterClass::GetEngineSmokeOffset
struct MAv4 AIHelicopterClass::GetEngineSmokeOffset() {
  ECCMEra EVar1;
  MAv4 *pMVar2;
  
  EVar1 = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[0x72]))->CCharacterCategoryManager::GetEra();
  if (EVar1 == ECCMEra_Now) {
    pMVar2 = &_Q42d46assets6gadget13HelicopterNow_v4EngineSmokeOffset;
  }
  else {
    pMVar2 = &_Q42d46assets6gadget14HelicopterThen_v4EngineSmokeOffset;
  }
  return AP_VEC<MAv4>(*&pMVar2->m_Vector);
}

