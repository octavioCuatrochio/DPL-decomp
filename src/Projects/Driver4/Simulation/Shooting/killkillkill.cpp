// STATUS: PORTED untested: 0x273338(PS2 crashes: __terminate oob / null; asm-reviewed 2026-12-12) 0x274838(PS2 crashes: null/terminate; asm-reviewed 2026-12-12) 0x2757a0(PS2 crashes: terminate/null; asm-reviewed 2026-12-12); FAIL notes: 0x3b6c38(suspected tester gap: Handle passed by invisible reference on PS2, tester gives bytes), 0x3b6af8(port crash 11 in ~1-6% trials, garbage region pointer), 0x274688(port crash 6 in ~2-6% trials, cause unknown), 0x275cb8(PS2 reads uninitialised checkResult.hitObj when mocked phLineCollision leaves it; port zero-inits)
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: FindExplodees::AddResult 0x3b6af8 matches asm; 8-byte RuntimeInstRef arg passed in one reg: stored m_instance_ref PS2 {0x1fefe00,0} vs port {0x1044be0,1} (struct-in-register arg mapping, trial 334)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Shooting/killkillkill.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Shooting/killkillkill.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <math.h>
#include <string.h>

// VU0 128-bit registers as float[4], lane by lane
#define V4_GET(dst, vec) memcpy((dst), &(vec), 16)
#define V4_SET(vec, src) memcpy(&(vec), (src), 16)
#define KKK_FAR_DISTANCE 3.4028235e+38f
static inline float kkk_min(float a, float b) { return a < b ? a : b; }
static inline float kkk_max(float a, float b) { return a > b ? a : b; }

// inlined HamsterRandomClass::asInt32 + the unsigned -> float conversion the PS2 code does
// (cvt.s.w, or (v>>1 | v&1) converted and doubled when the top bit is set), times 2^-32
static inline float kkk_rand01(HamsterRandomClass &rng) {
	int idx = rng.m_index;
	int n = (idx != 0) ? (int)((uint32_t)idx - 1u) : 0x10;
	rng.m_index = n;
	rng.m_state[n] = (int)((uint32_t)rng.m_state[n] + (uint32_t)rng.m_state[(n + 5) % 0x11]);
	int v = rng.m_state[rng.m_index];
	float f;
	if (v >= 0) {
		f = (float)v;
	} else {
		uint32_t u = (uint32_t)v;
		f = (float)(int)((u >> 1) | (u & 1));
		f = f + f;
	}
	return f * 2.3283064e-10f;  // 0x2f800000
}

// inlined StaticInstanceManager region walk: which region's instance array holds hitStatic
static bool kkk_find_inst_ref(static_inst__Instance *hitStatic, RuntimeInstRef &ref) {
	StaticInstanceManager *sim = (StaticInstanceManager *)_7hamster_g_aSingletons[0x57];
	fixed_list_node_pointers *end = &sim->m_region.m_end;
	for (fixed_list_node_pointers *n = end->next; n != end; n = n->next) {
		static_inst__Region *region = &((fixed_list_node_static_inst__Region_ *)n)->value;
		InstanceDataHeader *hdr = region->m_config.m_instance_data;
		uint32_t index = (uint32_t)((int32_t)((char *)hitStatic - (char *)dpl_ptr32<static_inst__Instance>(hdr->m_instances)) >> 4);  // subu + sra 4
		if (index < (uint32_t)hdr->m_num_instances) {
			ref.m_region = region;
			ref.m_index = index;
			return true;
		}
	}
	return false;
}

// PedBloodImpact one-shot effect at an identity-rotation matrix positioned at pos
static void kkk_blood(const float pos[4]) {
	MAm4 m4Transform;
	const float c0[4] = {1.0f, 0.0f, 0.0f, 0.0f};
	const float c1[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	const float c2[4] = {0.0f, 0.0f, 1.0f, 0.0f};
	V4_SET(m4Transform.m_Matrix.col[0], c0);
	V4_SET(m4Transform.m_Matrix.col[1], c1);
	V4_SET(m4Transform.m_Matrix.col[2], c2);
	V4_SET(m4Transform.m_Matrix.col[3], pos);
	((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->AddOneShotParticleEffect(PedBloodImpact, m4Transform);
}

// the shotgun / bullpup spread: (dir + 0.045 * (rx, ry, rz, 0)) normalised (vrsqrt / rsqrt.s)
static inline void kkk_spread(HamsterRandomClass &rng, const float dir[4], float out[4]) {
	float rx = kkk_rand01(rng);
	rx = (rx + rx) - 1.0f;
	float ry = kkk_rand01(rng);
	ry = (ry + ry) - 1.0f;
	float rz = kkk_rand01(rng);
	rz = (rz + rz) - 1.0f;
	float r[4] = {rx * 0.045f, ry * 0.045f, rz * 0.045f, 0.0f * 0.045f};
	float v[4] = {dir[0] + r[0], dir[1] + r[1], dir[2] + r[2], dir[3] + r[3]};
	float lenSq = ((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) + v[3] * v[3];
	float q = 1.0f / sqrtf(lenSq);
	for (int i = 0; i < 4; i++) {
		out[i] = v[i] * q;
	}
}

// 0x272600 Ckillkillkill::FakeShoot
void Ckillkillkill::FakeShoot(struct MAv4 from, struct MAv4 realDirection, EWeapons weapon, struct CAutoPtr_const_ICharacter_int_ ignore) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 direction;
	// int numBulletThings;
	// int bulletThing;
	// float rx;
	// float ry;
	// float rz;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// MAreal result;
  int iVar1;
  uint uVar2;
  bool bVar3;
  float fVar4;
  int iVar5;
  unsigned __int128 auVar6;
  float fVar7;
  unsigned __int128 auVar8;
  int *piVar9;
  HamsterRandomClass *pHVar10;
  uint uVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  MAv4 direction;
  
  auVar6 = (unsigned __int128)0x0;
  ((CGunSoundManager *)(_7hamster_g_aSingletons[99]))->CGunSoundManager::Gunshot(AP_VEC<MAv4ref>(from.m_Vector), weapon);
  AIManagerSetWeaponDischarged(AP_VEC<MAv4ref>((auVar6 | (unsigned __int128)from.m_Vector)),AP_VEC<MAv4ref>(realDirection.m_Vector));
  ((AIPedestrianManager *)(_7hamster_g_aSingletons[0x26]))->AIPedestrianManager::RegisterShotFired(AP_VEC<MAv4>((auVar6 | (unsigned __int128)from.m_Vector)));
  if ((weapon != eWeapon70_GrenadeLauncher) && (weapon != eWeapon00_HK69)) {
    uVar11 = 1;
    if ((weapon == eWeapon70_Shotgun) || (weapon == eWeapon00_Bullpup)) {
      uVar11 = 5;
    }
    if (uVar11 != 0) {
      fVar7 = 2.3283064e-10f;
      bVar3 = 1 < uVar11;
      do {
        direction.m_Vector = realDirection.m_Vector;
        if (bVar3) {
          iVar1 = (this->m_piRandomNumberGenerator).m_index;
          iVar5 = 0x10;
          if (iVar1 != 0) {
            iVar5 = iVar1 + -1;
          }
          (this->m_piRandomNumberGenerator).m_index = iVar5;
          piVar9 = (this->m_piRandomNumberGenerator).m_state + iVar5;
          *piVar9 = *piVar9 + (this->m_piRandomNumberGenerator).m_state[(iVar5 + 5) % 0x11];
          uVar2 = (this->m_piRandomNumberGenerator).m_state
                  [(this->m_piRandomNumberGenerator).m_index];
          pHVar10 = &this->m_piRandomNumberGenerator;
          if ((int)uVar2 < 0) {
            iVar1 = (this->m_piRandomNumberGenerator).m_index;
          }
          else {
            iVar1 = (this->m_piRandomNumberGenerator).m_index;
          }
          fVar12 = (float)uVar2 * fVar7;
          iVar5 = 0x10;
          if (iVar1 != 0) {
            iVar5 = iVar1 + -1;
          }
          pHVar10->m_index = iVar5;
          piVar9 = (this->m_piRandomNumberGenerator).m_state + iVar5;
          *piVar9 = *piVar9 + (this->m_piRandomNumberGenerator).m_state[(iVar5 + 5) % 0x11];
          uVar2 = (this->m_piRandomNumberGenerator).m_state[pHVar10->m_index];
          fVar12 = (fVar12 + fVar12) - 1.0f;
          if ((int)uVar2 < 0) {
            iVar1 = (this->m_piRandomNumberGenerator).m_index;
          }
          else {
            iVar1 = (this->m_piRandomNumberGenerator).m_index;
          }
          fVar13 = (float)uVar2 * fVar7;
          iVar5 = 0x10;
          if (iVar1 != 0) {
            iVar5 = iVar1 + -1;
          }
          pHVar10->m_index = iVar5;
          piVar9 = (this->m_piRandomNumberGenerator).m_state + iVar5;
          *piVar9 = *piVar9 + (this->m_piRandomNumberGenerator).m_state[(iVar5 + 5) % 0x11];
          fVar13 = (fVar13 + fVar13) - 1.0f;
          fVar14 = (float)(uint)(this->m_piRandomNumberGenerator).m_state[pHVar10->m_index] * fVar7;
          auVar8 = ZEXT416((uint)(BITCAST(int,fVar13) >> 0x1f)) << 0x60 |
                   ZEXT416((uint)(BITCAST(int,fVar12) >> 0x1f)) << 0x40 |
                   ZEXT416(BITCAST(uint,fVar13)) << 0x20 | ZEXT416(BITCAST(uint,fVar12));
          fVar12 = AP_F4(realDirection.m_Vector)[0] + AP_LN<0,4>(auVar8) * 0.045f;
          fVar13 = AP_F4(realDirection.m_Vector)[1] + AP_LN<4,4>(auVar8) * 0.045f;
          fVar14 = AP_F4(realDirection.m_Vector)[2] + ((fVar14 + fVar14) - 1.0f) * 0.045f;
          fVar4 = AP_F4(realDirection.m_Vector)[3] + 0.0f;
          fVar15 = vu0_rsqrt(1.0f, fVar12 * fVar12 + fVar13 * fVar13 + fVar14 * fVar14 + fVar4 * fVar4);
          AP_F4(direction.m_Vector)[1] = fVar13 * fVar15;
          AP_F4(direction.m_Vector)[0] = fVar12 * fVar15;
          AP_F4(direction.m_Vector)[2] = fVar14 * fVar15;
          AP_F4(direction.m_Vector)[3] = fVar4 * fVar15;
        }
        this->FakeShot(AP_VEC<MAv4>((auVar6 | (unsigned __int128)from.m_Vector)), direction, weapon);
        uVar11 = uVar11 - 1;
      } while (uVar11 != 0);
    }
  }
  return;
}

// 0x272958 Ckillkillkill::FakeShot
void Ckillkillkill::FakeShot(struct MAv4 from, struct MAv4 direction, EWeapons weapon) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PHLineCollisionParameters checkParams;
	// struct PHLineCollisionResult checkResult;
	// struct MAv3 vecInter3;
	// struct MAv3 where;
	// MAreal dummy;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	float dir[4], src[4];
	V4_GET(dir, direction.m_Vector);
	V4_GET(src, from.m_Vector);
	// vadd.xyz with vf0: 0 + v; the direction gets w = 0, the point w = 0
	float d[4] = {0.0f + dir[0], 0.0f + dir[1], 0.0f + dir[2], 0.0f};
	float p[4] = {0.0f + src[0], 0.0f + src[1], 0.0f + src[2], 0.0f};

	PHLineCollisionParameters checkParams;
	PHLineCollisionResult checkResult;
	memset(&checkResult, 0, sizeof(checkResult));  // filled by phLineCollision
	float range = ((IWeaponsStore *)_7hamster_g_aSingletons[0x6a])->GetRange(weapon);  // vtable[4]
	checkParams.lineCheck = 0x80;
	checkParams.length = range;
	V4_SET(checkParams.direction.m_Vector, d);
	checkParams.exclude = nullptr;
	V4_SET(checkParams.point.m_Vector, p);
	CSfxTracer *tracer = ((CISFXServer *)_7hamster_g_aSingletons[0x6c])->GetTracerFX();
	phLineCollision(g_physics_engine, &checkParams, &checkResult, (int)(checkParams.length * 0.1f) + 1, 0.0f,
	                nullptr, nullptr, 4);
	if (checkResult.result == 2) {
		float t = checkResult.intercept;
		float hit[4] = {p[0] + d[0] * t, p[1] + d[1] * t, p[2] + d[2] * t, 1.0f};
		float start[4] = {p[0], p[1], p[2], 1.0f};
		MAv4 vecStart, vecEnd;
		V4_SET(vecStart.m_Vector, start);
		V4_SET(vecEnd.m_Vector, hit);
		tracer->AddTracer(vecStart, vecEnd, false);
		t = checkResult.intercept;
		// vmulw by vf0w (1.0), then w = 1.0
		float pos[4] = {(p[0] + d[0] * t) * 1.0f, (p[1] + d[1] * t) * 1.0f, (p[2] + d[2] * t) * 1.0f, 1.0f};
		MAv4 position;
		V4_SET(position.m_Vector, pos);
		((CGunSoundManager *)_7hamster_g_aSingletons[99])->Bullet(position, weapon, checkResult.material);
		t = checkResult.intercept;
		// w lane: 0 + whatever the high half of the GPR held on the PS2 (not reproducible); 0 here
		float w[4] = {p[0] + d[0] * t, p[1] + d[1] * t, p[2] + d[2] * t, 0.0f};
		MAv3 where;
		V4_SET(where.m_Vector, w);
		BulletImpactFX(where, checkResult, checkParams);
	} else {
		float len = checkParams.length;
		float end[4] = {p[0] + d[0] * len, p[1] + d[1] * len, p[2] + d[2] * len, 1.0f};
		float start[4] = {p[0], p[1], p[2], 1.0f};
		MAv4 vecStart, vecEnd;
		V4_SET(vecStart.m_Vector, start);
		V4_SET(vecEnd.m_Vector, end);
		tracer->AddTracer(vecStart, vecEnd, false);
	}
}

// 0x272c18 Ckillkillkill::Shoot
void Ckillkillkill::Shoot(struct MAv4 from, struct MAv4 realDirection, struct CAutoPtr_IWeapon_int_ piWeapon, struct CAutoPtr_ICharacter_int_ ignore, float fAngularDeviation, struct CAutoPtr_const_BallisticsInfo_int_ info) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 direction;
	// struct MAv4 vecShooterVelocity;
	// EWeapons weapon;
	// uint32 uiBloodMask;
	// int numBulletThings;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// float rUp;
	// float rRight;
	// MAreal s;
	// MAreal result;
	// int bulletThing;
	// float rx;
	// float ry;
	// float rz;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	float dir[4];
	V4_GET(dir, realDirection.m_Vector);
	float vel[4] = {0.0f, 0.0f, 0.0f, 0.0f};  // vecShooterVelocity
	EWeapons weapon = piWeapon.m_pPointer->GetWeaponType();  // vtable[14]
	((CGunSoundManager *)_7hamster_g_aSingletons[99])->Gunshot(from, weapon);
	if (ignore.m_pPointer != nullptr && ignore.m_pPointer->GetRole() == eCharacterRole_Player) {  // vtable[150]
		((CRumble *)_7hamster_g_aSingletons[0x70])->SetShoot(EPlayer1);
		MAv4 v;
		if (ignore.m_pPointer->GetVehicle().m_pPointer != nullptr) {  // vtable[70]
			v = ignore.m_pPointer->GetVehicle().m_pPointer->GetVelocity();  // IMovingObject vtable[8]
		} else {
			v = ignore.m_pPointer->GetVelocity();  // vtable[8]
		}
		V4_GET(vel, v.m_Vector);
	}
	AIManagerSetWeaponDischarged(from, realDirection);
	((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->RegisterShotFired(from);
	weapon = piWeapon.m_pPointer->GetWeaponType();
	if (weapon == eWeapon70_GrenadeLauncher) {
		float g[4];
		for (int i = 0; i < 4; i++) {
			g[i] = vel[i] + dir[i] * 15.0f;
		}
		MAv4 velocity;
		V4_SET(velocity.m_Vector, g);
		ShootGrenade(from, velocity);
		CAutoPtr_const_ICharacter_int_ perpetrator;
		perpetrator.m_pPointer = ignore.m_pPointer;
		((IFelonyManager *)_7hamster_g_aSingletons[0x2b])->ShootGrenadeCallback(perpetrator);  // vtable[88]
		return;
	}
	if (weapon == eWeapon00_HK69) {
		float r[4];
		for (int i = 0; i < 4; i++) {
			r[i] = vel[i] + dir[i] * 25.0f;
		}
		MAv4 velocity;
		V4_SET(velocity.m_Vector, r);
		if (ignore.m_pPointer != nullptr) {
			CAutoPtr_IVehicle_int_ vehicle = ignore.m_pPointer->GetVehicle();
			ShootRocket(from, velocity, ignore, vehicle);  // vtable[5]
		} else {
			CAutoPtr_ICharacter_int_ noChar;
			noChar.m_pPointer = nullptr;
			CAutoPtr_IVehicle_int_ noVeh;
			noVeh.m_pPointer = nullptr;
			ShootRocket(from, velocity, noChar, noVeh);
		}
		return;
	}
	float deviation = fAngularDeviation + piWeapon.m_pPointer->GetCurrentDeviation();  // vtable[24]
	if (!(deviation == 0.0f)) {
		// right = dir x (0,1,0), up = right x dir (vopmula / vopmsub), w = 0
		float right[4] = {dir[1] * 0.0f - 1.0f * dir[2], dir[2] * 0.0f - 0.0f * dir[0], dir[0] * 1.0f - 0.0f * dir[1], 0.0f};
		float up[4] = {right[1] * dir[2] - dir[1] * right[2], right[2] * dir[0] - dir[2] * right[0],
		               right[0] * dir[1] - dir[0] * right[1], 0.0f};
		float rUp = maRand();
		rUp = (rUp + rUp) - 1.0f;
		float rRight = maRand();
		rRight = (rRight + rRight) - 1.0f;
		float s = maRand();
		s = s * deviation;
		rRight = rRight * s;
		rUp = rUp * s;
		float nd[4];
		for (int i = 0; i < 4; i++) {
			float off = up[i] * rUp + right[i] * rRight;
			nd[i] = dir[i] + off;
		}
		float lenSq = ((nd[0] * nd[0] + nd[1] * nd[1]) + nd[2] * nd[2]) + nd[3] * nd[3];
		float q = 1.0f / sqrtf(lenSq);  // rsqrt.s
		for (int i = 0; i < 4; i++) {
			dir[i] = nd[i] * q;
		}
	}
	uint32 uiBloodMask;
	if ((uint32_t)(weapon - 3) < 2 || weapon == eWeapon00_MP7 || weapon == eWeapon00_P90 || weapon == eWeapon00_Styer) {
		uiBloodMask = 1;
	} else {
		uiBloodMask = (weapon == eWeapon00_MiniGun) ? 3 : 0;
	}
	int numBulletThings = 1;
	if (weapon == eWeapon70_Shotgun || weapon == eWeapon00_Bullpup) {
		numBulletThings = 5;
	}
	bool bFatTracers = !(numBulletThings < 2);
	for (int bulletThing = numBulletThings; bulletThing != 0; bulletThing--) {
		float bd[4] = {dir[0], dir[1], dir[2], dir[3]};
		if (bFatTracers) {
			kkk_spread(m_piRandomNumberGenerator, dir, bd);
		}
		MAv4 direction;
		V4_SET(direction.m_Vector, bd);
		uint32 ammo = piWeapon.m_pPointer->GetAmmo();  // vtable[12]
		if ((ammo & uiBloodMask) == 0) {
			ShootOneBulletShot(from, direction, weapon, ignore, info, true, bFatTracers);
		} else {
			ShootOneBulletShot(from, direction, weapon, ignore, info, false, bFatTracers);
		}
	}
}

// 0x273338 Ckillkillkill::ShootOneBulletShot
void Ckillkillkill::ShootOneBulletShot(struct MAv4 from, struct MAv4 direction, EWeapons weapon, struct CAutoPtr_ICharacter_int_ ignore, struct CAutoPtr_const_BallisticsInfo_int_ info, bool bCreateBlood, bool bFatTracers) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PHLineCollisionParameters checkParams;
	// struct PHLineCollisionResult checkResult;
	// struct ICharacter *hitCharacter;
	// float hitCharacterDistance;
	// bool hitCharacterHeadShot;
	// bool b_NoBulletHoles;
	// bool b_smashprop;
	// struct CAutoPtr_const_IVehicle_int_ ignoreVehicle;
	// struct IWeaponsStore *pi_WeaponStore;
	// float range;
	// struct CCharacterManager *p_iCharacterManager;
	// ECharacterRoles characterRole;
	// struct CAutoPtr_IVehicle_int_ piHitVehicle;
	// struct MAv3 vecInter3;
	// struct MAv3 where;
	// float seaHeight;
	// bool bBulletHitWater;
	// struct MAv4 splashPos;
	// struct fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters;
	// struct CAutoPtr_ICharacter_int_ *p;
	// size_t index;
	// struct CAutoPtr_ICharacter_int_ &lhs;
	// bool wasHitInHead;
	// bool bIgnore;
	// float distance;
	// struct CAutoPtr_ICharacter_int_ &rcpToCopy;
	// struct CAutoPtr_ICharacter_int_ &from;
	// MAint callbackdata;
	// MAreal dummy;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm4 m4Transform;
	// float angle;
	// EHitSide side;
	// struct ICharacter *pToCopy;
	// struct ICharacter *from;
	// struct ICharacter *p;
	// struct MAv4 &rhs;
	// float t;
	// struct MAv3 v3splashPos;
	// struct MAv2 v2splashPos;
	// float fWaterHeight;
	// MAreal s;
	// CVSfxBulletImpact *pPuff;
	// struct RuntimeInstRef inst_ref;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ r;
	// uint32_t inst_index;
	// float fakeMom;
	// struct StaticInstSmashData smash_data;
	// struct MAv4 pos;
	// struct STerrainInformation *terrain_info;
	// uint32_t instance_index;
	// uint32_t index;
	// struct MAv3 v3Temp;
	// void *precallbackdata;
	// struct MAv4 v4where;
	// MAreal damageThroughVehicle;
	// struct CollisionInstance inst;
	// struct SmashBase smash_data;
	// struct MAv3 impulse;
	// float fakeMass;
	(void)info;  // not read by the PS2 code
	const float kMiss = -6.66e+06f;
	IWeaponsStore *pi_WeaponStore = (IWeaponsStore *)_7hamster_g_aSingletons[0x6a];
	bool hitCharacterHeadShot = false;
	bool b_NoBulletHoles = false;
	bool b_smashprop = true;
	float range = pi_WeaponStore->GetRange(weapon);  // vtable[4]
	IVehicle *ignoreVehicle = nullptr;
	if (ignore.m_pPointer != nullptr) {
		ignoreVehicle = ignore.m_pPointer->GetVehicle().m_pPointer;  // vtable[70]
		if (ignoreVehicle == nullptr) {
			if (ignore.m_pPointer->IsStandingOnMissionTruck()) {  // vtable[106]
				ignoreVehicle = ignore.m_pPointer->StandingOnVehicle().m_pPointer;  // vtable[102]
			}
		}
	}
	PHobject *exclude = nullptr;
	if (ignoreVehicle != nullptr) {
		exclude = ((IHandlingInternal *)ignoreVehicle->GetHandling().m_pPointer)->GetPhysicsObject();  // vtable[26], [60]
	}
	float f[4], d[4];
	V4_GET(f, from.m_Vector);
	V4_GET(d, direction.m_Vector);
	float pt[4] = {0.0f + f[0], 0.0f + f[1], 0.0f + f[2], 0.0f};
	float dr[4] = {0.0f + d[0], 0.0f + d[1], 0.0f + d[2], 0.0f};
	PHLineCollisionParameters checkParams;
	PHLineCollisionResult checkResult;
	memset(&checkResult, 0, sizeof(checkResult));  // filled by phLineCollision
	checkParams.exclude = exclude;
	V4_SET(checkParams.point.m_Vector, pt);
	V4_SET(checkParams.direction.m_Vector, dr);
	checkParams.lineCheck = 0x80;
	checkParams.length = range;
	((AIManagerClass *)_7hamster_g_aSingletons[0x29])->DevirtualiseVVAtRiskOfBeingShot(from, direction);
	float hitCharacterDistance = checkParams.length + 1.0f;
	CCharacterManager *p_iCharacterManager = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
	ICharacter *hitCharacter = nullptr;
	for (int role = 0; role < 6; role++) {
		fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters =
		    p_iCharacterManager->GetCharacters((ECharacterRoles)role);
		CAutoPtr_ICharacter_int_ *p = &vp_iCharacters.m_array[0];
		while (p != &vp_iCharacters.m_array[0] + vp_iCharacters.m_size) {
			ICharacter *c = p->m_pPointer;
			p++;
			if (c == ignore.m_pPointer) {
				continue;
			}
			bool wasHitInHead = false;
			float distance = kMiss;
			bool bIgnore = false;
			if (ignoreVehicle != nullptr) {
				bIgnore = c->GetVehicle().m_pPointer == ignoreVehicle;
			}
			if (!bIgnore) {
				CAutoPtr_const_ICharacter_int_ cc;
				cc.m_pPointer = c;
				distance = HitCharacter(from, direction, cc, true, wasHitInHead);
			}
			if (distance == kMiss) {
				continue;
			}
			bool simpleTest = true;
			if (hitCharacter != nullptr) {
				bool notDriving;
				if (c->GetVehicle().m_pPointer == nullptr) {
					notDriving = true;
				} else {
					notDriving = c->GetEmbarkationState() != EDriverEmbarkationState_Driving;  // vtable[119]
				}
				if (!notDriving) {
					IVehicle *a = hitCharacter->GetVehicle().m_pPointer;
					IVehicle *b = c->GetVehicle().m_pPointer;
					if (a == b) {
						simpleTest = false;
					}
				}
			}
			if (simpleTest) {
				if (!(distance < checkParams.length)) {
					continue;
				}
				if (!(distance < hitCharacterDistance)) {
					continue;
				}
			} else {
				if (!(distance <= checkParams.length)) {
					continue;
				}
				if (!(distance <= hitCharacterDistance)) {
					continue;
				}
				if (c->IsDead()) {
					continue;
				}
				int doorNew = (int)c->GetVehicleDoor();  // vtable[125]
				int doorOld = (int)hitCharacter->GetVehicleDoor();
				if (!(doorNew < doorOld)) {
					if (!hitCharacter->IsDead()) {
						continue;
					}
				}
			}
			hitCharacterDistance = distance;
			hitCharacter = c;
			hitCharacterHeadShot = wasHitInHead;
			checkParams.length = hitCharacterDistance;
		}
	}
	phLineCollision(g_physics_engine, &checkParams, &checkResult, (int)(checkParams.length * 0.1f) + 1, 0.0f,
	                nullptr, nullptr, 4);
	IVehicle *piHitVehicle = nullptr;
	if (checkResult.hitObj != nullptr) {
		IPostCollisionCallbackHandle *callbackdata =
		    (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData((PHbaseObj *)checkResult.hitObj);
		if (callbackdata != nullptr) {
			piHitVehicle = callbackdata->postCollisionCallbackHandleVehicleAutoPtr().m_pPointer;  // vtable[4]
			if (piHitVehicle == ignoreVehicle) {
				piHitVehicle = nullptr;
			}
			if (ignore.m_pPointer != nullptr) {
				if (ignore.m_pPointer->IsStandingOnMissionTruck()) {
					if (ignore.m_pPointer->StandingOnVehicle().m_pPointer == piHitVehicle) {
						piHitVehicle = nullptr;
					}
				}
			}
		}
	}
	float t = checkResult.intercept;
	float inter[4] = {pt[0] + dr[0] * t, pt[1] + dr[1] * t, pt[2] + dr[2] * t, 1.0f};
	MAv4 vecStart, vecEnd;
	{
		float s4[4] = {pt[0], pt[1], pt[2], 1.0f};
		V4_SET(vecStart.m_Vector, s4);
		V4_SET(vecEnd.m_Vector, inter);
	}
	IFelonyManager *felony = (IFelonyManager *)_7hamster_g_aSingletons[0x2b];
	CAutoPtr_const_ICharacter_int_ perpetrator;
	perpetrator.m_pPointer = ignore.m_pPointer;

	if (piHitVehicle == nullptr && hitCharacterDistance <= t) {
		// the bullet hit a character first
		float damage = pi_WeaponStore->GetDamage(weapon, hitCharacterDistance);  // vtable[5]
		hitCharacter->TakeDamage(damage, &from, &weapon, hitCharacterHeadShot, ignore);  // vtable[148]
		if (bCreateBlood) {
			kkk_blood(inter);
		}
		if (hitCharacter->GetRole() == eCharacterRole_Player) {
			float angle = maATan2(d[0], d[2]);
			angle = angle - hitCharacter->GetHeading();  // vtable[5]
			if (3.1415927f < angle) {
				angle = angle - 6.2831855f;
			}
			if (angle < -3.1415927f) {
				angle = angle + 6.2831855f;
			}
			EHitSide side;
			if (-2.3561945f < angle && angle <= -0.78539819f) {
				side = EHitSide_Left;
			} else if (-0.78539819f < angle && angle <= 0.78539819f) {
				side = EHitSide_Bottom;
			} else if (0.78539819f < angle && angle <= 2.3561945f) {
				side = EHitSide_Right;
			} else {
				side = EHitSide_Top;
			}
			((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->RegisterHit(side);
		}
		if (ignore.m_pPointer != nullptr) {
			if (hitCharacter->GetVehicle().m_pPointer == nullptr) {
				((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->RegisterBeingShot(hitCharacter, ignore);
			}
		}
		CAutoPtr_const_ICharacter_int_ victim;
		victim.m_pPointer = hitCharacter;
		felony->ShootPedCallback(perpetrator, victim);  // vtable[86]
		CCharacterSoundManager *snd = (CCharacterSoundManager *)_7hamster_g_aSingletons[0x60];
		snd->Shot(hitCharacter->GetPosition());
		ShootEffects(weapon, ignore, vecStart, vecEnd, bFatTracers);
		return;
	}

	// where: w lane is 0 + the high half of a GPR on the PS2 (not reproducible); 0 here
	float wh[4] = {pt[0] + dr[0] * t, pt[1] + dr[1] * t, pt[2] + dr[2] * t, 0.0f};
	MAv3 where;
	V4_SET(where.m_Vector, wh);
	CWaterManager *water = (CWaterManager *)_7hamster_g_aSingletons[0x41];
	float seaHeight = water->GetSeaLevel();
	bool bBulletHitWater = false;
	float splash[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	float seaTop = seaHeight + 0.125f;
	if (0.0f < checkResult.water_intercept) {
		float wi = checkResult.water_intercept;
		for (int i = 0; i < 4; i++) {
			splash[i] = f[i] + d[i] * wi;
		}
		bBulletHitWater = true;
	} else if (d[1] < 0.0f) {
		float ts = (f[1] - seaTop) / -d[1];
		if (0.0f < ts && ts < range && (checkResult.result == 1 || ts < checkResult.intercept)) {
			float v3[3] = {pt[0] + dr[0] * ts, pt[1] + dr[1] * ts, pt[2] + dr[2] * ts};
			float fWaterHeight = 0.0f;
			MAv2 v2splashPos;
			v2splashPos.m_Vector.v[0] = v3[0];
			v2splashPos.m_Vector.v[1] = v3[2];
			if (water->IsWaterPresent(v2splashPos, fWaterHeight)) {
				bBulletHitWater = true;
				splash[0] = v3[0] * 1.0f;
				splash[1] = v3[1] * 1.0f;
				splash[2] = v3[2] * 1.0f;
				splash[3] = 1.0f;
			}
		}
	}
	if (bBulletHitWater) {
		MAv4 splashPos;
		V4_SET(splashPos.m_Vector, splash);
		((CGunSoundManager *)_7hamster_g_aSingletons[99])->Bullet(splashPos, weapon, 0x11);
		CVSfxBulletImpact *pPuff = ((CISFXServer *)_7hamster_g_aSingletons[0x6c])->GetBulletImpactFX();
		if (pPuff != nullptr) {
			pPuff->SetImpactColor(CSFXBULLETIMPACT_WHITE);
			pPuff->Booom(splash[0], splash[1], splash[2], 0.0f, 1.0f, 0.0f);
		}
		b_NoBulletHoles = true;
	} else if (checkResult.result == 2) {
		float ti = checkResult.intercept;
		float ps[4] = {(pt[0] + dr[0] * ti) * 1.0f, (pt[1] + dr[1] * ti) * 1.0f, (pt[2] + dr[2] * ti) * 1.0f, 1.0f};
		MAv4 position;
		V4_SET(position.m_Vector, ps);
		((CGunSoundManager *)_7hamster_g_aSingletons[99])->Bullet(position, weapon, checkResult.material);
		BulletImpactFX(where, checkResult, checkParams);
	}
	if (checkResult.hitStatic != nullptr) {
		RuntimeInstRef inst_ref;
		if (kkk_find_inst_ref(checkResult.hitStatic, inst_ref)) {
			b_smashprop = false;
			float vel[4];
			for (int i = 0; i < 4; i++) {
				vel[i] = d[i] * 10.0f;
			}
			float fakeMom = pi_WeaponStore->GetDamage(weapon, checkResult.intercept);
			StaticInstSmashData smash_data;
			memset(&smash_data, 0, sizeof(smash_data));
			smash_data.m_region_id.xz = 0xffffffffu;
			smash_data.m_threshold = 0.0f;
			smash_data.m_colliding_object = nullptr;
			smash_data.m_smash_result = ESmashResult_Unaffected;
			smash_data.m_collide = true;
			smash_data.m_collision_strength = fakeMom;
			smash_data.m_bullet_hit = true;
			V4_SET(smash_data.m_collider_velocity.m_Vector, vel);
			smash_data.m_instance_ref = inst_ref;
			((PropManager *)_7hamster_g_aSingletons[0x58])->SmashStaticInstance(smash_data);
		}
		felony->ShootSceneryCallback(perpetrator);  // vtable[84]
	}
	if (checkResult.result == 2 && checkResult.hitObj == nullptr && !b_NoBulletHoles) {
		if (checkResult.hitStatic == nullptr) {
			float wp[4] = {wh[0] * 1.0f, wh[1] * 1.0f, wh[2] * 1.0f, 0.0f};
			MAv4 pos;
			V4_SET(pos.m_Vector, wp);
			STerrainInformation *terrain_info = nullptr;
			((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainInformation(pos, terrain_info);
			float *py = (float *)&pos.m_Vector;
			py[1] = terrain_info->fHeight;
			((CISFXServer *)_7hamster_g_aSingletons[0x6c])->AddBulletHole(pos, terrain_info->v4Normal, 0.07f);
		} else {
			RuntimeInstRef inst_ref;
			if (kkk_find_inst_ref(checkResult.hitStatic, inst_ref)) {
				InstanceDataHeader *hdr = inst_ref.m_region->m_config.m_instance_data;
				uint32_t index = inst_ref.m_index;
				bool ok = index < (uint32_t)hdr->m_anim_static ||
				          (!(index < (uint32_t)hdr->m_non_physical) && index < (uint32_t)hdr->m_anim_non_physical);
				if (ok) {
					float n[4];
					V4_GET(n, checkResult.normal.m_Vector);
					float wp[4] = {wh[0] * 1.0f, wh[1] * 1.0f, wh[2] * 1.0f, 0.0f};
					float np[4] = {n[0] * 1.0f, n[1] * 1.0f, n[2] * 1.0f, 0.0f};
					MAv4 v4where, v3Temp;
					V4_SET(v4where.m_Vector, wp);
					V4_SET(v3Temp.m_Vector, np);
					((CISFXServer *)_7hamster_g_aSingletons[0x6c])->AddBulletHole(v4where, v3Temp, 0.07f);
				}
			}
		}
	}
	if (checkResult.hitObj == nullptr) {
		felony->ShootWeaponCallback(perpetrator);  // vtable[83]
		ShootEffects(weapon, ignore, vecStart, vecEnd, bFatTracers);
		return;
	}
	{
		MAv3 zeroImpulse;
		const float z4[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		V4_SET(zeroImpulse.m_Vector, z4);
		CCollisionWatchList *watch = (CCollisionWatchList *)_7hamster_g_aSingletons[0xb4];
		if (watch != nullptr) {
			watch->AddCollision((PHbaseObj *)checkResult.hitObj, nullptr, &zeroImpulse, ECollisionWatchType_Bullet);
		}
	}
	if (piHitVehicle != nullptr) {
		if (!b_NoBulletHoles) {
			float n[4];
			V4_GET(n, checkResult.normal.m_Vector);
			float wp[4] = {wh[0] * 1.0f, wh[1] * 1.0f, wh[2] * 1.0f, 1.0f};
			float np[4] = {n[0] * 1.0f, n[1] * 1.0f, n[2] * 1.0f, 0.0f};
			MAv4 v4where, hitnorm;
			V4_SET(v4where.m_Vector, wp);
			V4_SET(hitnorm.m_Vector, np);
			bool damageThroughVehicle = piHitVehicle->RegisterBulletHit(v4where, hitnorm, checkResult.intercept, 0.0f, 0.0f, 0.0f);  // vtable[53]
			if (hitCharacter != nullptr) {
				checkParams.exclude = checkResult.hitObj;
				checkParams.length = hitCharacterDistance;
				phLineCollision(g_physics_engine, &checkParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);
				if (hitCharacterDistance <= checkResult.intercept && hitCharacter->GetVehicle().m_pPointer == piHitVehicle) {
					CAutoPtr_const_ICharacter_int_ victim;
					victim.m_pPointer = hitCharacter;
					if (damageThroughVehicle) {
						float damage = pi_WeaponStore->GetDamage(weapon, hitCharacterDistance);
						hitCharacter->TakeDamage(damage, &from, &weapon, hitCharacterHeadShot, ignore);
						if (bCreateBlood) {
							kkk_blood(inter);
						}
					} else {
						float s = piHitVehicle->QueryVehicleDamage(true);  // vtable[35]
						if (1.0f <= s) {
							if (piHitVehicle->QueryVehicleDeathState() == eVDSAlive) {  // vtable[36]
								s = 0.875f;
							}
						}
						float damage = pi_WeaponStore->GetDamage(weapon, hitCharacterDistance);
						hitCharacter->TakeDamage(s * damage, &from, &weapon, false, ignore);
					}
					felony->ShootPedCallback(perpetrator, victim);
				}
			}
		}
		CAutoPtr_const_IVehicle_int_ victimVehicle;
		victimVehicle.m_pPointer = piHitVehicle;
		felony->ShootVehicleCallback(perpetrator, victimVehicle);  // vtable[85]
		ShootEffects(weapon, ignore, vecStart, vecEnd, bFatTracers);
		return;
	}
	void *precallbackdata = phObjectPreCollisionCallBackData((PHbaseObj *)checkResult.hitObj);
	if (precallbackdata != nullptr) {
		PropManager *propManager = (PropManager *)_7hamster_g_aSingletons[0x58];
		CollisionInstance inst = GetPhysicsObjectInstanceType(precallbackdata);
		if (propManager->IsSmashableInstanceType(inst.m_type)) {
			float strength = 0.0f;
			float vel[4];
			for (int i = 0; i < 4; i++) {
				vel[i] = d[i] * 10.0f;
			}
			if (b_smashprop) {
				strength = pi_WeaponStore->GetDamage(weapon, checkResult.intercept);
			}
			SmashBase smash_data;
			memset(&smash_data, 0, sizeof(smash_data));
			V4_SET(smash_data.m_collider_velocity.m_Vector, vel);
			smash_data.m_threshold = 0.0f;
			smash_data.m_region_id.xz = 0xffffffffu;
			smash_data.m_collision_strength = strength;
			smash_data.m_bullet_hit = true;
			smash_data.m_colliding_object = nullptr;
			smash_data.m_always_break = false;
			smash_data.m_always_break_dislodgeables = false;
			smash_data.m_triggered = false;
			smash_data.m_smash_result = ESmashResult_Unaffected;
			smash_data.m_collide = true;
			propManager->SmashCollisionInstance(inst, smash_data);
			if (smash_data.m_smash_result != ESmashResult_Unaffected) {
				checkResult.hitObj = nullptr;
			}
		}
	}
	if (checkResult.hitObj != nullptr) {
		float fakeMass = phObjectMass(checkResult.hitObj) * 8.0f;
		fakeMass = fakeMass * pi_WeaponStore->GetDamage(weapon, checkResult.intercept);
		if (300.0f < fakeMass) {
			fakeMass = 300.0f;
		}
		// impulse.w: GPR high half on the PS2; 0 here
		float imp[4] = {(0.0f + d[0]) * fakeMass, (0.0f + d[1]) * fakeMass, (0.0f + d[2]) * fakeMass, 0.0f};
		MAv3 impulse;
		V4_SET(impulse.m_Vector, imp);
		float *objPos = phObjectPosition((PHbaseObj *)checkResult.hitObj);
		float op[4];
		memcpy(op, objPos, 16);
		float rel[4] = {wh[0] - op[0], wh[1] - op[1], wh[2] - op[2], wh[3] - op[3]};
		V4_SET(where.m_Vector, rel);
		phObjectApplyImpulse(checkResult.hitObj, &impulse, &where);
	}
	felony->ShootSceneryCallback(perpetrator);  // vtable[84]
	felony->ShootWeaponCallback(perpetrator);   // vtable[83]
	ShootEffects(weapon, ignore, vecStart, vecEnd, bFatTracers);
}

// 0x274688 Ckillkillkill::BulletImpactFX
void Ckillkillkill::BulletImpactFX(struct MAv3 &where, struct PHLineCollisionResult &checkResult, struct PHLineCollisionParameters &checkparams) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bKickDust;
	// CVSfxBulletImpact *pPuff;
	// struct MAv3 where2;
	// MAreal dummy;
	// struct MAm4 matDust;
	if (0.0f <= checkResult.water_intercept) {
		CVSfxBulletImpact *pPuff = ((CISFXServer *)_7hamster_g_aSingletons[0x6c])->GetBulletImpactFX();
		if (pPuff != nullptr) {
			float t = checkResult.water_intercept;
			float pt[4], dir[4];
			V4_GET(pt, checkparams.point.m_Vector);
			V4_GET(dir, checkparams.direction.m_Vector);
			float where2[3] = {pt[0] + dir[0] * t, pt[1] + dir[1] * t, pt[2] + dir[2] * t};
			pPuff->SetImpactColor(CSFXBULLETIMPACT_WHITE);
			pPuff->Booom(where2[0], where2[1], where2[2], 0.0f, 1.0f, 0.0f);
		}
	}
	bool bKickDust = false;
	switch ((uint32_t)checkResult.material) {  // sltiu 0x16 + jump table at 0x442040
	case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
	case 0xc: case 0x10: case 0x15:
		bKickDust = true;
		break;
	default:
		break;
	}
	if (bKickDust) {
		float w[4];
		V4_GET(w, where.m_Vector);
		float n[4];
		V4_GET(n, checkResult.normal.m_Vector);
		MAm4 matDust;
		const float c0[4] = {1.0f, 0.0f, 0.0f, 0.0f};
		const float c1[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		const float c2[4] = {0.0f, 0.0f, 1.0f, 0.0f};
		float c3[4] = {w[0] + n[0] * 0.1f, w[1] + n[1] * 0.1f, w[2] + n[2] * 0.1f, 1.0f};
		V4_SET(matDust.m_Matrix.col[0], c0);
		V4_SET(matDust.m_Matrix.col[1], c1);
		V4_SET(matDust.m_Matrix.col[2], c2);
		V4_SET(matDust.m_Matrix.col[3], c3);
		((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->AddOneShotParticleEffect(SfxBulletImpact, matDust);
	}
}

// 0x274838 Ckillkillkill::Explosion
void Ckillkillkill::Explosion(struct MAv3 position, float explosionImpulseScale, float explosionRange, EWeapons weapontype, tCSfxExplosionType explosiontype, struct CAutoPtr_const_IVehicle_int_ pIgnoreVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DynamicLightSettings light_settings;
	// struct CCharacterManager *p_iCharacterManager;
	// ECharacterRoles characterRole;
	// struct FindExplodees explodees;
	// struct MAv3 &rhs;
	// struct MAv4 mav4position;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// CVSfxExplosion *explosionFx;
	// struct CSfx3dDebris *p3ddebris;
	// float fPosY;
	// float fPosZ;
	// struct fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters;
	// struct CAutoPtr_ICharacter_int_ *p;
	// size_t index;
	// struct MAv3 dummy;
	// MAreal result;
	// float strength;
	// MAreal dummy;
	// struct Explodee *i;
	// struct MAv4 relative_position;
	// float fakeMom;
	// uint32_t instance_index;
	// uint32_t index;
	// struct Handle prop_handle;
	// struct StaticInstSmashData smash_data;
	// struct RuntimeInstSmashData smash_data;
	// struct CAutoPtr_IVehicle_int_ vehicles[8];
	// uint nvehicles;
	// uint i;
	// struct MAv4 diff;
	// struct MAv4 carpos;
	// float fDirY;
	// float fDirZ;
	// size_t size;
	(void)weapontype;  // the PS2 code passes eWeapon70_Grenade to Gunshot instead
	float pos[4];
	V4_GET(pos, position.m_Vector);
	// vmulw by vf0w (1.0), w cleared
	float pos0[4] = {pos[0] * 1.0f, pos[1] * 1.0f, pos[2] * 1.0f, 0.0f};
	MAv4 position0;
	V4_SET(position0.m_Vector, pos0);
	((CGunSoundManager *)_7hamster_g_aSingletons[99])->Gunshot(position0, eWeapon70_Grenade);
	if (GameCamera::GetInstance() != nullptr) {
		float mp[4] = {pos[0], pos[1], pos[2], 1.0f};
		MAv4 mav4position;
		V4_SET(mav4position.m_Vector, mp);
		GameCamera::GetInstance()->ExplosionEffect(true, &mav4position, 1.0f, true, 0.5f);
	}
	((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->RegisterExplosion(position0);
	phSetExplosion(g_physics_engine, &position, explosionRange, explosionImpulseScale * 3.0f);
	{
		DynamicLightSettings light_settings;
		const float colour[4] = {1.0f, 0.87f, 0.0f, 1.0f};
		V4_SET(light_settings.m_position.m_Vector, pos0);
		V4_SET(light_settings.m_colour.m_Vector, colour);
		light_settings.m_power = 10.0f;
		light_settings.m_radius = 30.0f;
		light_settings.m_decay_time = 1.5f;
		((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->CreateLight(light_settings);
	}
	CISFXServer *sfxServer = (CISFXServer *)_7hamster_g_aSingletons[0x6c];
	if (sfxServer != nullptr) {
		CVSfxExplosion *explosionFx = sfxServer->GetExplosionFX();
		if (explosionFx != nullptr) {
			explosionFx->SetType(explosiontype);
			explosionFx->Booom(pos[0], pos[1], pos[2]);
		}
		CSfx3dDebris *p3ddebris = sfxServer->Get3dDebrisFX();
		if (p3ddebris != nullptr) {
			p3ddebris->SpawnDebris(pos[0], pos[1], pos[2], 0.0f, 0.125f, 0.0f, 0.015f, 5, true);
		}
	}
	CCharacterManager *p_iCharacterManager = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
	for (int role = 0; role < 6; role++) {
		fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters =
		    p_iCharacterManager->GetCharacters((ECharacterRoles)role);
		CAutoPtr_ICharacter_int_ *p = &vp_iCharacters.m_array[0];
		while (p != &vp_iCharacters.m_array[0] + vp_iCharacters.m_size) {
			ICharacter *c = p->m_pPointer;
			MAv4 cp = c->GetPosition();  // vtable[3]
			float cpos[4];
			V4_GET(cpos, cp.m_Vector);
			float rel[4] = {(0.0f + cpos[0]) - pos[0], (0.0f + cpos[1]) - pos[1], (0.0f + cpos[2]) - pos[2], 0.0f - pos[3]};
			float distSq = (rel[0] * rel[0] + rel[1] * rel[1]) + rel[2] * rel[2];
			if (distSq < explosionRange * explosionRange) {
				float dist = sqrtf(distSq);
				float inv = 1.0f / dist;
				float strength = ((explosionRange - dist) / explosionRange) * explosionImpulseScale;
				if (1.0f < strength) {
					strength = 1.0f;
				}
				float dir[4] = {rel[0] * inv * 1.0f, rel[1] * inv * 1.0f, rel[2] * inv * 1.0f, 0.0f};
				MAv4 direction;
				V4_SET(direction.m_Vector, dir);
				c->Explode(direction, strength);  // vtable[149]
			}
			p++;
		}
	}
	float where[4] = {pos[0] * 1.0f, pos[1] * 1.0f, pos[2] * 1.0f, 1.0f};
	MAv4 whereV;
	V4_SET(whereV.m_Vector, where);
	// FindExplodees lives on the stack, inlined ctor/dtor: no PC destructor call
	alignas(16) unsigned char explodeesStorage[sizeof(FindExplodees)];
	FindExplodees *explodees = new (explodeesStorage) FindExplodees;
	explodees->m_instances.m_size = 0;
	((StaticInstanceManager *)_7hamster_g_aSingletons[0x57])->FindInstances(whereV, explosionRange,
	                                                                        *(static_inst__IFindInstances *)explodees);
	((PropManager *)_7hamster_g_aSingletons[0x58])->FindRuntimeProps(whereV, explosionRange,
	                                                                 *(prop__IFindRuntimeProps *)explodees);
	Explodee *it = &explodees->m_instances.m_array[0];
	Explodee *end = it + explodees->m_instances.m_size;
	for (; it != end; it++) {
		float tp[4];
		if (!it->m_is_rtprop) {
			static_inst__Instance *inst =
			    &dpl_ptr32<static_inst__Instance>(it->m_instance_ref.m_region->m_config.m_instance_data->m_instances)[it->m_instance_ref.m_index];
			int ix = (int)((inst->m_position_x & 0xfffff) - 0x5a000u);
			int iy = (int)((inst->m_position_y & 0xffff) - 0x3200u);
			int iz = (int)((inst->m_position_z & 0xfffff) - 0x5a000u);
			tp[0] = (float)ix * 0.015625f;
			tp[1] = (float)iy * 0.0078125f;
			tp[2] = (float)iz * 0.015625f;
			tp[3] = 1.0f;
		} else {
			Handle prop_handle = it->m_rtprop;
			MAm4ref m = prop_handle.m_runtime_prop->GetPropToWorld();
			V4_GET(tp, m.m_Matrix.col[3]);
		}
		float diff[4] = {tp[0] - where[0], tp[1] - where[1], tp[2] - where[2], tp[3] - where[3]};
		float dist = sqrtf(((diff[0] * diff[0] + diff[1] * diff[1]) + diff[2] * diff[2]) + 0.0f * 0.0f);
		float f = dist / explosionRange;
		float inv = 1.0f / dist;
		float scale = (1.0f - f) * 10.0f;
		float vel[4];
		for (int i = 0; i < 4; i++) {
			vel[i] = (diff[i] * inv) * scale;
		}
		if (!(dist < explosionRange)) {
			continue;
		}
		if (!it->m_is_rtprop) {
			StaticInstSmashData smash_data;
			memset(&smash_data, 0, sizeof(smash_data));
			V4_SET(smash_data.m_collider_velocity.m_Vector, vel);
			smash_data.m_collision_strength = 6000.0f;
			smash_data.m_colliding_object = nullptr;
			smash_data.m_region_id.xz = 0xffffffffu;
			smash_data.m_always_break = false;
			smash_data.m_always_break_dislodgeables = false;
			smash_data.m_bullet_hit = false;
			smash_data.m_triggered = false;
			smash_data.m_smash_result = ESmashResult_Unaffected;
			smash_data.m_threshold = 0.0f;
			smash_data.m_collide = true;
			smash_data.m_instance_ref = it->m_instance_ref;
			((PropManager *)_7hamster_g_aSingletons[0x58])->SmashStaticInstance(smash_data);
		} else {
			RuntimeInstSmashData smash_data;
			memset(&smash_data, 0, sizeof(smash_data));
			V4_SET(smash_data.m_collider_velocity.m_Vector, vel);
			smash_data.m_collision_strength = 6000.0f;
			smash_data.m_colliding_object = nullptr;
			smash_data.m_region_id.xz = 0xffffffffu;
			smash_data.m_always_break = false;
			smash_data.m_always_break_dislodgeables = false;
			smash_data.m_bullet_hit = false;
			smash_data.m_triggered = false;
			smash_data.m_smash_result = ESmashResult_Unaffected;
			smash_data.m_threshold = 0.0f;
			smash_data.m_collide = true;
			smash_data.m_rtprop_handle = it->m_rtprop;
			((PropManager *)_7hamster_g_aSingletons[0x58])->SmashRuntimeProp(smash_data);
		}
	}
	CAutoPtr_IVehicle_int_ vehicles[8];
	memset(vehicles, 0, sizeof(vehicles));  // the PS2 leaves them as stack contents
	unsigned int nvehicles =
	    ((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->GetNearbyVehicles(position0, vehicles, 8, 10.0f);
	for (unsigned int i = 0; i < nvehicles; i++) {
		IVehicle *v = vehicles[i].m_pPointer;
		if (v == pIgnoreVehicle.m_pPointer) {
			continue;
		}
		MAv4 vp = ((IMovingObject *)v)->GetPosition();  // IMovingObject vtable[3]
		float vpos[4];
		V4_GET(vpos, vp.m_Vector);
		float diff[4] = {vpos[0] - pos0[0], vpos[1] - pos0[1], vpos[2] - pos0[2], vpos[3] - pos0[3]};
		float dsq = ((diff[0] * diff[0] + diff[1] * diff[1]) + diff[2] * diff[2]) + diff[3] * diff[3];
		if (dsq < 12.25f) {
			v->Explode();  // vtable[54]
			MAv4 carposV = ((IMovingObject *)v)->GetPosition();
			float carpos[4];
			V4_GET(carpos, carposV.m_Vector);
			for (int k = 0; k < 4; k++) {
				diff[k] = diff[k] * 0.0625f;
			}
			if (sfxServer != nullptr) {
				CSfx3dDebris *p3ddebris = sfxServer->Get3dDebrisFX();
				if (p3ddebris != nullptr) {
					p3ddebris->SpawnDebris(carpos[0], carpos[1], carpos[2], diff[0], diff[1], diff[2], 0.015f, 0xf, true);
				}
			}
		}
		IHandlingInternal *h = (IHandlingInternal *)v->GetHandling().m_pPointer;  // vtable[26]
		if (h->GetPhysicsState() == eMobileInfiniteMass) {                     // vtable[59]
			IHandlingInternal *h2 = (IHandlingInternal *)v->GetHandling().m_pPointer;
			PHobject *pObj = h2->GetPhysicsObject();  // vtable[60]
			FakeExplosionCallback(pObj, &position, explosionRange, explosionImpulseScale * 3.0f);
		}
	}
}

// 0x2751b8 Ckillkillkill::HitCharacter
float Ckillkillkill::HitCharacter(struct MAv4 from, struct MAv4 direction, struct CAutoPtr_const_ICharacter_int_ character, bool generousAiming, bool &wasHitInHead) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 PedCentre;
	// float distance;
	// struct MAv4 CloseDisplacement;
	// float HeightDiff;
	// float HorizontalDiff;
	// MAreal s;
	// MAreal dummy;
	// float fHeadDepth;
	// float fHeadHeight;
	// float fCharacterHeight;
	// float fCharacterRadius;
	(void)generousAiming;  // not read by the PS2 code
	const float kMiss = -6.66e+06f;  // 0xcacb3f40
	ICharacter *pChar = character.m_pPointer;
	if (pChar->IsDead()) {
		if (pChar->IsDecomposing()) {
			return kMiss;
		}
	}
	MAm4 m = pChar->GetMatrix();
	float pedOrig[4];
	V4_GET(pedOrig, m.m_Matrix.col[3]);
	float ped[4] = {pedOrig[0], pedOrig[1], pedOrig[2], pedOrig[3]};
	float centreOffset;
	if (pChar->GetVehicle__c().m_pPointer != nullptr) {
		centreOffset = 0.55f;
	} else if (pChar->IsDead()) {
		centreOffset = 0.125f;
	} else if (pChar->GetCrouchState() == eCrouchState_crouched) {
		centreOffset = 0.4f;
	} else {
		centreOffset = 0.75f;
	}
	ped[1] = ped[1] + centreOffset;
	float f[4], d[4];
	V4_GET(f, from.m_Vector);
	V4_GET(d, direction.m_Vector);
	float prod[4] = {(ped[0] - f[0]) * d[0], (ped[1] - f[1]) * d[1], (ped[2] - f[2]) * d[2], (ped[3] - f[3]) * d[3]};
	float distance = ((prod[0] + prod[1]) + prod[2]) + prod[3];
	if (distance <= 0.0f) {
		return kMiss;
	}
	float closest[4] = {f[0] + d[0] * distance, f[1] + d[1] * distance, f[2] + d[2] * distance, f[3] + d[3] * distance};
	// CloseDisplacement against the matrix position (without the centre offset)
	float disp[4] = {closest[0] - pedOrig[0], closest[1] - pedOrig[1], closest[2] - pedOrig[2], closest[3] - pedOrig[3]};
	float horizSq = disp[0] * disp[0] + disp[2] * disp[2];
	float heightDiff = disp[1];
	float limit;
	if (pChar->GetVehicle__c().m_pPointer == nullptr) {
		float fHeadLow = 1.45f;
		float fHeadHigh = 1.7f;
		float fCharacterHeight = 1.5f;
		float fCharacterRadius = 0.3f;
		if (pChar->IsDead()) {
			fHeadHigh = 0.25f;
			fCharacterRadius = 0.4f;
			fHeadLow = 0.25f;
			fCharacterHeight = 0.25f;
		} else if (pChar->GetCrouchState() == eCrouchState_crouched) {
			fHeadLow = 0.65f;
			fHeadHigh = 0.9f;
			fCharacterHeight = 0.8f;
			fCharacterRadius = 0.4f;
		}
		if (distance < 30.0f && fHeadLow < heightDiff && heightDiff < fHeadHigh && horizSq < 0.0225f) {
			wasHitInHead = true;
			return distance;
		}
		wasHitInHead = false;
		if (heightDiff < 0.0f) {
			return kMiss;
		}
		if (fCharacterHeight < heightDiff) {
			return kMiss;
		}
		limit = fCharacterRadius * fCharacterRadius;
	} else {
		CCharacterRendering &rendering = pChar->GetRenderingInfo();
		if (rendering.m_bBonesEvaluatedLastDraw) {
			float chest[4];
			V4_GET(chest, rendering.m_vecChestLocal.m_Vector);
			MAm4 mat = pChar->GetMatrix();
			float c0[4], c1[4], c2[4], c3[4];
			V4_GET(c0, mat.m_Matrix.col[0]);
			V4_GET(c1, mat.m_Matrix.col[1]);
			V4_GET(c2, mat.m_Matrix.col[2]);
			V4_GET(c3, mat.m_Matrix.col[3]);
			float chestWorld[4];
			for (int i = 0; i < 4; i++) {
				chestWorld[i] = c0[i] * chest[0] + c1[i] * chest[1] + c2[i] * chest[2] + c3[i] * chest[3];
			}
			pChar->GetMatrix();  // the PS2 calls it a second time and ignores the result
			float dd[4] = {closest[0] - chestWorld[0], closest[1] - chestWorld[1], closest[2] - chestWorld[2],
			               closest[3] - chestWorld[3]};
			wasHitInHead = false;
			float dy = dd[1];
			float hsq = dd[0] * dd[0] + dd[2] * dd[2];
			if (dy < -0.5f) {
				return kMiss;
			}
			if (0.5f < dy) {
				return kMiss;
			}
			if (0.16000001f < hsq) {
				return kMiss;
			}
			return distance;
		}
		if (distance < 30.0f && 0.8f < heightDiff && heightDiff < 1.05f && horizSq < 0.0225f) {
			wasHitInHead = true;
			return distance;
		}
		wasHitInHead = false;
		if (heightDiff < -0.3f) {
			return kMiss;
		}
		if (1.1f < heightDiff) {
			return kMiss;
		}
		limit = 0.09f;
	}
	if (limit < horizSq) {
		return kMiss;
	}
	return distance;
}

// 0x275708 Ckillkillkill::ShootGrenade
void Ckillkillkill::ShootGrenade(struct MAv4 from, struct MAv4 velocity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCreateGrenade frag;
	SCreateGrenade frag;
	frag.m_position = from;
	frag.m_velocity = velocity;
	frag.m_iGrenadeFuseTime = 0x4b;
	if (_7hamster_g_aSingletons[0xa8] != nullptr) {
		IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
		CAutoPtr_CCharacter_int_ character = player->GetCharacter();
		if (character.m_pPointer->IsStandingOnMissionTruck()) {
			frag.m_iGrenadeFuseTime = 0xf;
		}
	}
	void_FragmentManager *fragmentManager = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
	fragmentManager->CreateFragmentImpl(frag, fragmentManager->m_grenade, nullptr);
}

// 0x2757a0 Ckillkillkill::LineToCharactersCollision
float Ckillkillkill::LineToCharactersCollision(struct MAv4 from, struct MAv4 to, struct CAutoPtr_ICharacter_int_ p_ignore) {
	// locals in the PS2 build (incl. inlined callees):
	// float fDistance;
	// bool bHeadShotRef;
	// struct MAv4 vecMin;
	// struct MAv4 vecMax;
	// struct CCharacterManager *p_iCharacterManager;
	// ECharacterRoles characterRole;
	// int i;
	// MAint i;
	// MAreal x;
	// MAreal y;
	// struct fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters;
	// struct CAutoPtr_ICharacter_int_ *p;
	// size_t index;
	// struct CAutoPtr_ICharacter_int_ &lhs;
	// struct MAv4 vecChar;
	// float fDist;
	// struct CAutoPtr_ICharacter_int_ &rcpToCopy;
	// struct CAutoPtr_ICharacter_int_ &from;
	float f[4], t[4];
	V4_GET(f, from.m_Vector);
	V4_GET(t, to.m_Vector);
	float diff[4] = {t[0] - f[0], t[1] - f[1], t[2] - f[2], t[3] - f[3]};
	float lenSq = ((diff[0] * diff[0] + diff[1] * diff[1]) + diff[2] * diff[2]) + diff[3] * diff[3];
	float q = 1.0f / sqrtf(lenSq);  // vrsqrt
	float dir[4] = {diff[0] * q, diff[1] * q, diff[2] * q, diff[3] * q};
	MAv4 direction;
	V4_SET(direction.m_Vector, dir);
	float fDistance = KKK_FAR_DISTANCE;  // .rodata 0x442098
	float vecMin[3], vecMax[3];
	for (int i = 0; i < 3; i++) {
		vecMin[i] = kkk_min(t[i], f[i]);  // min.s
		vecMax[i] = kkk_max(t[i], f[i]);  // max.s
	}
	vecMin[0] = vecMin[0] - 0.3f;
	vecMin[1] = vecMin[1] - 1.7f;
	vecMin[2] = vecMin[2] - 0.3f;
	vecMax[0] = vecMax[0] + 0.3f;
	vecMax[2] = vecMax[2] + 0.3f;
	CCharacterManager *p_iCharacterManager = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
	for (int role = 0; role < 6; role++) {
		fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters =
		    p_iCharacterManager->GetCharacters((ECharacterRoles)role);
		CAutoPtr_ICharacter_int_ *p = &vp_iCharacters.m_array[0];
		while (p != &vp_iCharacters.m_array[0] + vp_iCharacters.m_size) {
			ICharacter *c = p->m_pPointer;
			if (c != p_ignore.m_pPointer) {
				MAv4 posv = c->GetPosition();  // vtable[3]
				float pos[4];
				V4_GET(pos, posv.m_Vector);
				if (vecMin[0] <= pos[0] && pos[0] <= vecMax[0] && vecMin[1] <= pos[1] && pos[1] <= vecMax[1] &&
				    vecMin[2] <= pos[2] && pos[2] <= vecMax[2]) {
					bool bHeadShotRef = false;
					CAutoPtr_const_ICharacter_int_ cc;
					cc.m_pPointer = c;
					float fDist = HitCharacter(from, direction, cc, false, bHeadShotRef);
					if (!(fDist == -6.66e+06f)) {
						if (fDist < fDistance) {
							fDistance = fDist;
						}
					}
				}
			}
			p++;
		}
	}
	return fDistance;
}

// 0x275a58 FakeExplosionCallback
void FakeExplosionCallback(PHobject *pObj, struct MAv3 *position, MAreal range, MAreal strength) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 dir;
	// MAreal dist;
	// struct MAv3 impulse;
	// struct MAv3 &rhs;
	// struct MAv3 &v;
	// MAreal result;
	// struct MAv3 dummy;
	// MAreal s;
	// MAreal dummy;
	// PHpostCollisionCB callBack;
	// PHcollisionFrameInfo cfInfo;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm3 result;
	float *objPos = phObjectPosition((PHbaseObj *)pObj);
	float op[4], pp[4];
	memcpy(op, objPos, 16);
	V4_GET(pp, position->m_Vector);
	float dir[4] = {op[0] - pp[0], op[1] - pp[1], op[2] - pp[2], op[3] - pp[3]};
	float halfRange = range * 0.5f;
	float dist = sqrtf((dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2]);
	dir[1] = dir[1] + halfRange;
	float q = 1.0f / sqrtf((dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2]);  // vrsqrt
	for (int i = 0; i < 4; i++) {
		dir[i] = dir[i] * q;
	}
	if (range < dist) {
		return;
	}
	float s = strength;
	if (halfRange < dist) {
		s = (range - dist) * ((strength + strength) / range);
	}
	// impulse.w: the PS2 leaves the high lane of a GPR there (not reproducible); 0 here
	float imp[4] = {dir[0] * s, dir[1] * s, dir[2] * s, 0.0f};
	float mass = phObjectMass(pObj);
	imp[0] = imp[0] * mass;
	imp[1] = imp[1] * mass;
	imp[2] = imp[2] * mass;
	MAv3 impulse;
	V4_SET(impulse.m_Vector, imp);
	_func_void_PHbaseObj_ptr_PHbaseObj_ptr_sPHcollisionFrameInfo_ptr_MAv3_ptr *callBack =
	    phEnginePostCollisionCallBack(g_physics_engine);
	if (callBack == nullptr) {
		return;
	}
	PHcollisionFrameInfo cfInfo;
	memset(&cfInfo, 0, sizeof(cfInfo));  // the PS2 leaves the unwritten fields as stack garbage
	cfInfo.flags = 0;
	cfInfo.movingApart = 0;
	cfInfo.microCollision = 0;
	phObjectGetVelocity(pObj, &cfInfo.uInit);
	phObjectGetVelocity(pObj, &cfInfo.object[0].velocity);
	phObjectGetAngularVelocity(pObj, &cfInfo.object[0].angularVelocity);
	const float r0[4] = {1.0f, 0.0f, 0.0f, 0.0f};
	const float r1[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	const float r2[4] = {0.0f, 0.0f, 1.0f, 0.0f};
	const float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	V4_SET(cfInfo.frame.worldToFrame.m_Matrix.col[0], r0);
	V4_SET(cfInfo.frame.worldToFrame.m_Matrix.col[1], r1);
	V4_SET(cfInfo.frame.worldToFrame.m_Matrix.col[2], r2);
	V4_SET(cfInfo.frame.frameToWorld.m_Matrix.col[0], r0);
	V4_SET(cfInfo.frame.frameToWorld.m_Matrix.col[1], r1);
	V4_SET(cfInfo.frame.frameToWorld.m_Matrix.col[2], r2);
	cfInfo.object[0].impactPoint = *position;
	cfInfo.object[0].materialIndex = 0;
	cfInfo.object[0].primitive = -1;
	V4_SET(cfInfo.object[1].velocity.m_Vector, zero);
	V4_SET(cfInfo.object[1].angularVelocity.m_Vector, zero);
	cfInfo.object[1].impactPoint = *position;
	cfInfo.object[1].materialIndex = 0;
	cfInfo.object[1].primitive = -1;
	cfInfo.flags = 1;
	typedef void (*PostCollisionFn)(PHbaseObj *, PHbaseObj *, sPHcollisionFrameInfo *, MAv3 *);
	((PostCollisionFn)callBack)((PHbaseObj *)pObj, nullptr, &cfInfo, &impulse);
}

// 0x275cb8 Ckillkillkill::LineCheckOnRoleType
bool Ckillkillkill::LineCheckOnRoleType(struct MAv4 from, struct MAv4 direction, struct MAv4 &positionHit, float distanceToCheckFor, EWeapons weapon, struct CAutoPtr_ICharacter_int_ ignore, ECharacterRoles RoleToCheck) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PHLineCollisionParameters checkParams;
	// struct PHLineCollisionResult checkResult;
	// struct ICharacter *hitCharacter;
	// float hitCharacterDistance;
	// struct CAutoPtr_const_IVehicle_int_ ignoreVehicle;
	// float range;
	// struct fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters;
	// struct MAv3 vecInter3;
	// struct CAutoPtr_ICharacter_int_ *p;
	// size_t index;
	// struct CAutoPtr_ICharacter_int_ &lhs;
	// bool wasHitInHead;
	// bool bIgnore;
	// float distance;
	// struct CAutoPtr_ICharacter_int_ &rcpToCopy;
	// struct CAutoPtr_ICharacter_int_ &from;
	// MAint callbackdata;
	// MAreal dummy;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal s;
	const float kMiss = -6.66e+06f;
	float range = ((IWeaponsStore *)_7hamster_g_aSingletons[0x6a])->GetRange(weapon);  // vtable[4]
	IVehicle *ignoreVehicle = nullptr;
	if (ignore.m_pPointer != nullptr) {
		ignoreVehicle = ignore.m_pPointer->GetVehicle().m_pPointer;  // vtable[70]
	}
	PHobject *exclude = nullptr;
	if (ignoreVehicle != nullptr) {
		exclude = ((IHandlingInternal *)ignoreVehicle->GetHandling().m_pPointer)->GetPhysicsObject();  // vtable[26], [60]
	}
	float f[4], d[4];
	V4_GET(f, from.m_Vector);
	V4_GET(d, direction.m_Vector);
	float pt[4] = {0.0f + f[0], 0.0f + f[1], 0.0f + f[2], 0.0f};
	float dr[4] = {0.0f + d[0], 0.0f + d[1], 0.0f + d[2], 0.0f};
	PHLineCollisionParameters checkParams;
	PHLineCollisionResult checkResult;
	memset(&checkResult, 0, sizeof(checkResult));  // filled by phLineCollision
	checkParams.exclude = exclude;
	V4_SET(checkParams.point.m_Vector, pt);
	V4_SET(checkParams.direction.m_Vector, dr);
	checkParams.length = range;
	checkParams.lineCheck = 0x80;
	((AIManagerClass *)_7hamster_g_aSingletons[0x29])->DevirtualiseVVAtRiskOfBeingShot(from, direction);
	float hitCharacterDistance = checkParams.length + 1.0f;
	fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters =
	    ((CCharacterManager *)_7hamster_g_aSingletons[0x71])->GetCharacters(RoleToCheck);
	ICharacter *hitCharacter = nullptr;
	CAutoPtr_ICharacter_int_ *p = &vp_iCharacters.m_array[0];
	while (p != &vp_iCharacters.m_array[0] + vp_iCharacters.m_size) {
		ICharacter *c = p->m_pPointer;
		p++;
		if (c == ignore.m_pPointer) {
			continue;
		}
		bool wasHitInHead = false;
		float distance = kMiss;
		bool bIgnore = false;
		if (ignoreVehicle != nullptr) {
			bIgnore = c->GetVehicle().m_pPointer == ignoreVehicle;
		}
		if (!bIgnore) {
			CAutoPtr_const_ICharacter_int_ cc;
			cc.m_pPointer = c;
			distance = HitCharacter(from, direction, cc, true, wasHitInHead);
		}
		if (distance == kMiss) {
			continue;
		}
		bool simpleTest = true;
		if (hitCharacter != nullptr) {
			bool notDriving;
			if (c->GetVehicle().m_pPointer == nullptr) {
				notDriving = true;
			} else {
				notDriving = c->GetEmbarkationState() != EDriverEmbarkationState_Driving;  // vtable[119]
			}
			if (!notDriving) {
				IVehicle *a = hitCharacter->GetVehicle().m_pPointer;
				IVehicle *b = c->GetVehicle().m_pPointer;
				if (a == b) {
					simpleTest = false;
				}
			}
		}
		if (simpleTest) {
			if (!(distance < checkParams.length)) {
				continue;
			}
			if (!(distance < hitCharacterDistance)) {
				continue;
			}
		} else {
			// both in the same vehicle, the new one driving
			if (!(distance <= checkParams.length)) {
				continue;
			}
			if (!(distance <= hitCharacterDistance)) {
				continue;
			}
			if (c->IsDead()) {
				continue;
			}
			int doorNew = (int)c->GetVehicleDoor();               // vtable[125]
			int doorOld = (int)hitCharacter->GetVehicleDoor();
			if (!(doorNew < doorOld)) {
				if (!hitCharacter->IsDead()) {
					continue;
				}
			}
		}
		hitCharacterDistance = distance;
		hitCharacter = c;
		checkParams.length = hitCharacterDistance;
	}
	phLineCollision(g_physics_engine, &checkParams, &checkResult, (int)(checkParams.length * 0.1f) + 1, 0.0f,
	                nullptr, nullptr, 4);
	if (checkResult.hitObj != nullptr) {
		IPostCollisionCallbackHandle *callbackdata =
		    (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData((PHbaseObj *)checkResult.hitObj);
		if (callbackdata != nullptr) {
			callbackdata->postCollisionCallbackHandleVehicleAutoPtr();  // vtable[4], result unused
		}
	}
	float t = checkResult.intercept;
	if (hitCharacterDistance < distanceToCheckFor) {
		float r[4];
		for (int i = 0; i < 4; i++) {
			r[i] = f[i] + d[i] * hitCharacterDistance;
		}
		V4_SET(positionHit.m_Vector, r);
		return true;
	}
	float hit[4] = {pt[0] + dr[0] * t, pt[1] + dr[1] * t, pt[2] + dr[2] * t, 1.0f};
	V4_SET(positionHit.m_Vector, hit);
	return false;
}

// 0x276290 Ckillkillkill::~Ckillkillkill
Ckillkillkill::~Ckillkillkill() {

  return;
}

// 0x2762c0 Ckillkillkill::ShootRocket
void Ckillkillkill::ShootRocket(MAv4ref from, struct MAv4 velocity, struct CAutoPtr_ICharacter_int_ charIgnore, struct CAutoPtr_IVehicle_int_ vehIgnore) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCreateRocket frag;
	// MAreal result;
	SCreateRocket frag;
	float v[4];
	memcpy(v, &velocity.m_Vector, 16);
	// vmul + vaddy/vaddz/vaddw: ((x*x + y*y) + z*z) + w*w, then sqrt.s
	float lenSq = v[0] * v[0] + v[1] * v[1];
	lenSq = lenSq + v[2] * v[2];
	lenSq = lenSq + v[3] * v[3];
	float speed = sqrtf(lenSq);
	frag.m_position = from;
	frag.m_velocity = velocity;
	frag.m_max_range = 200.0f;
	frag.m_acceleration = 0.0f;
	frag.m_max_velocity = speed;
	if (speed < 25.0f) {
		frag.m_max_velocity = 25.0f;
		frag.m_acceleration = 5.0f;
	}
	frag.m_p_charIgnore = charIgnore;
	frag.m_p_vehIgnore = vehIgnore;
	void_FragmentManager *fragmentManager = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
	fragmentManager->CreateFragmentImpl(frag, fragmentManager->m_rocket, nullptr);
}

// 0x276370 Ckillkillkill::ShootEffects
void Ckillkillkill::ShootEffects(EWeapons weapon, struct CAutoPtr_ICharacter_int_ p_character, struct MAv4 vecBulletStart, struct MAv4 vecBulletEnd, bool bFatTracers) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matCharacter;
  unsigned __int128 auVar1;
  CCharacterRendering *pCVar2;
  CSfxTracer *this_00;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  MAm4 matCharacter;
  
  auVar1 = (unsigned __int128)0x0;
  if (p_character.m_pPointer != (ICharacter *)0x0) {
    matCharacter = ((p_character.m_pPointer))->GetMatrix();
    pCVar2 = &((p_character.m_pPointer))->GetRenderingInfo();
    fVar3 = AP_F4((pCVar2->m_vecMuzzleLocal).m_Vector)[0];
    fVar4 = AP_F4((pCVar2->m_vecMuzzleLocal).m_Vector)[1];
    fVar5 = AP_F4((pCVar2->m_vecMuzzleLocal).m_Vector)[2];
    fVar6 = AP_F4((pCVar2->m_vecMuzzleLocal).m_Vector)[3];
    AP_F4(vecBulletStart.m_Vector)[1] =
         AP_F4(matCharacter.m_Matrix.col[0])[1] * fVar3 + AP_F4(matCharacter.m_Matrix.col[1])[1] * fVar4 +
         AP_F4(matCharacter.m_Matrix.col[2])[1] * fVar5 + AP_F4(matCharacter.m_Matrix.col[3])[1] * fVar6;
    AP_F4(vecBulletStart.m_Vector)[0] =
         AP_F4(matCharacter.m_Matrix.col[0])[0] * fVar3 + AP_F4(matCharacter.m_Matrix.col[1])[0] * fVar4 +
         AP_F4(matCharacter.m_Matrix.col[2])[0] * fVar5 + AP_F4(matCharacter.m_Matrix.col[3])[0] * fVar6;
    AP_F4(vecBulletStart.m_Vector)[2] =
         AP_F4(matCharacter.m_Matrix.col[0])[2] * fVar3 + AP_F4(matCharacter.m_Matrix.col[1])[2] * fVar4 +
         AP_F4(matCharacter.m_Matrix.col[2])[2] * fVar5 + AP_F4(matCharacter.m_Matrix.col[3])[2] * fVar6;
    AP_F4(vecBulletStart.m_Vector)[3] =
         AP_F4(matCharacter.m_Matrix.col[0])[3] * fVar3 + AP_F4(matCharacter.m_Matrix.col[1])[3] * fVar4 +
         AP_F4(matCharacter.m_Matrix.col[2])[3] * fVar5 + AP_F4(matCharacter.m_Matrix.col[3])[3] * fVar6;
  }
  this_00 = ((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::GetTracerFX();
  ((CSfxTracer *)(this_00))->CSfxTracer::AddTracer(vecBulletStart, AP_VEC<MAv4>((auVar1 | (unsigned __int128)vecBulletEnd.m_Vector)), bFatTracers);
  return;
}

// 0x3b6a60 FindExplodees::~FindExplodees
FindExplodees::~FindExplodees() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// int __in_chrg;
  size_t sVar1;
  int iVar2;
  
  sVar1 = (this->m_instances).m_size;

  if (sVar1 != 0) {
    for (iVar2 = sVar1 - 2; iVar2 != -1; iVar2 = iVar2 + -1) {
    }
  }

  return;
}

// 0x3b6af8 FindExplodees::AddResult
bool FindExplodees::AddResult(struct RuntimeInstRef inst_ref, float unused1, MAreal dist_sq) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t instance_index;
	// unsigned int bit;
	// struct Explodee explodee;
	// size_t index;
	(void)dist_sq;
	if (m_instances.m_size == 200) {
		return false;
	}
	uint32_t instance_index = inst_ref.m_index;
	if ((inst_ref.m_region->m_instance_state.m_disabled.m_bits[instance_index >> 5] >> (instance_index & 0x1f)) & 1) {
		return true;
	}
	Explodee explodee;
	memset(&explodee, 0, sizeof(explodee));
	explodee.m_instance_ref = inst_ref;
	explodee.m_rtprop = _4prop_InvalidHandle;
	// the asm stores the FIRST float argument ($f12, 'unused1' in dpl.h) as the distance
	explodee.m_distance_sq = unused1;
	m_instances.m_array[m_instances.m_size] = explodee;
	m_instances.m_size = m_instances.m_size + 1;
	return true;
}

// 0x3b6c38 FindExplodees::AddResult
bool FindExplodees::AddResult(struct Handle rtprop_handle, MAreal dist_sq) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Explodee explodee;
	// size_t index;
	if (m_instances.m_size == 200) {
		return false;
	}
	Explodee explodee;
	memset(&explodee, 0, sizeof(explodee));
	memset(&explodee.m_instance_ref, 0, sizeof(explodee.m_instance_ref));
	explodee.m_rtprop = rtprop_handle;
	explodee.m_distance_sq = dist_sq;
	explodee.m_is_rtprop = true;
	m_instances.m_array[m_instances.m_size] = explodee;
	m_instances.m_size = m_instances.m_size + 1;
	return true;
}

