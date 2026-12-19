// STATUS: PORTED untested: 0x188320(PS2 crashes inside PostCollisionCallbackHandler on 399/400 random inputs; 1 trial PASS; Scrape dir.w = stale GPR bits on PS2, 0 here) | 0x188320 asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Driver4/Life/LifePostCollisionCallback.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifePostCollisionCallback.cpp
#include "dpl.h"
#include "vu0_math.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <math.h>
#include <stdint.h>

static inline bool pcc_spark_material(int m) {
	return m == 0xb || m == 0xe || m == 0x2c || m == 0x2f || m == 9 || m == 0x17 || m == 0x1a || m == 0x16;
}
static inline bool pcc_no_spark_material(int m) {
	if ((unsigned int)(m - 2) < 3u) return true;
	return m == 0x11 || m == 6 || m == 0x27 || m == 0xf || m == 0x30 || m == 10 || m == 0x2b || m == 0x12 || m == 0x33 ||
	       m == 0xc || m == 0x2d || m == 0x1b || m == 0x1c || m == 0x1d;
}

// 0x188320 PostCollisionCB
void PostCollisionCB(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, struct MAv3 *impulse) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IPostCollisionCallbackHandle *objectPostCollisionCallbackHandlePtr;
	// struct IPostCollisionCallbackHandle *collidedObjectPostCollisionCallbackHandlePtr;
	// struct CAutoPtr_IVehicle_int_ objectVehicleAutoPtr;
	// struct CAutoPtr_IVehicle_int_ collidedObjectVehicleAutoPtr;
	// MAreal tango;
	// struct SSpotFX_Collision col;
	// MAint matt1;
	// MAint matt2;
	// MAreal collisionMagnitude;
	// MAreal result;
	// struct MAv3 dummy;
	// MAreal speed;
	// MAreal x;
	// MAreal y;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv3 &rhs;
	// struct IPlayer *piPlayer;
	// struct CAutoPtr_const_CCharacter_int_ playerCharacterPtr;
	// PHbaseObj *pObj;
	// struct MAv3 &v;
	// int material;
	// CVSfxSparks *pSparks;
	// struct MAv3 vel;
	// float str;
	// MAreal dummy;
	// Hand-written from the asm (0x188320).
	PostCollisionCallbackHandler(object, collidedObject, collisionFrameInfo, impulse);
	IPostCollisionCallbackHandle *objectHandle = nullptr;
	IPostCollisionCallbackHandle *collidedHandle = nullptr;
	IVehicle *objectVehicle = nullptr;
	IVehicle *collidedVehicle = nullptr;
	if (object != nullptr) {
		objectHandle = (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData(object);
		if (objectHandle != nullptr) objectVehicle = objectHandle->postCollisionCallbackHandleVehicleAutoPtr().m_pPointer; // vtable[4]
	}
	if (collidedObject != nullptr) {
		collidedHandle = (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData(collidedObject);
		if (collidedHandle != nullptr) collidedVehicle = collidedHandle->postCollisionCallbackHandleVehicleAutoPtr().m_pPointer; // vtable[4]
	}
	IFelonyManager *felony = (IFelonyManager *)_7hamster_g_aSingletons[ESingletonType_FelonyManager];
	if (objectVehicle != nullptr) {
		if (collidedVehicle != nullptr) {
			struct CAutoPtr_IVehicle_int_ a; a.m_pPointer = objectVehicle;
			struct CAutoPtr_IVehicle_int_ b; b.m_pPointer = collidedVehicle;
			felony->VehicleVehicleCollisionCallback(a, b, impulse);
		} else if (collidedHandle == nullptr) {
			struct CAutoPtr_IVehicle_int_ a; a.m_pPointer = objectVehicle;
			felony->VehicleObjectCollisionCallback(a, impulse);
		}
	}
	if (collidedVehicle != nullptr) {
		if (objectVehicle != nullptr) {
			struct CAutoPtr_IVehicle_int_ a; a.m_pPointer = collidedVehicle;
			struct CAutoPtr_IVehicle_int_ b; b.m_pPointer = objectVehicle;
			felony->VehicleVehicleCollisionCallback(a, b, impulse);
		} else if (objectHandle == nullptr) {
			struct CAutoPtr_IVehicle_int_ a; a.m_pPointer = collidedVehicle;
			felony->VehicleObjectCollisionCallback(a, impulse);
		}
	}
	float imp[4];
	memcpy(imp, &impulse->m_Vector, 16);
	bool bCameraEffects = false;
	if (GameCamera::GetInstance()->GetOverrideCamera().m_pPointer == nullptr && !(0 < g_ScriptScreenFadeCount)) {
		if (1.0f <= g_TutSimSpeed) bCameraEffects = true;
	}
	if (bCameraEffects) {
		IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
		if (player != nullptr && !player->GetCharacter().m_pPointer->IsDead()) { // vtable[17], vtable[144]
			IVehicle *playerVehicle = player->GetCharacter().m_pPointer->GetVehicle().m_pPointer; // vtable[17], vtable[70]
			if (playerVehicle != nullptr && (objectVehicle == playerVehicle || collidedVehicle == playerVehicle) && objectVehicle != collidedVehicle) {
				float impulseMag = sqrtf((imp[0] * imp[0] + imp[1] * imp[1]) + imp[2] * imp[2]);
				bool bHardCrash = ((CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings])->m_current.sCamera.bCrashEffects;
				if (bHardCrash && 24000.0f < impulseMag) {
					float speed = 0.0f;
					if (objectVehicle != nullptr) {
						float v[4];
						memcpy(v, &collisionFrameInfo->object[0].velocity.m_Vector, 16);
						speed = sqrtf((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]);
					}
					if (collidedVehicle != nullptr) {
						float v[4];
						memcpy(v, &collisionFrameInfo->object[1].velocity.m_Vector, 16);
						float s2 = sqrtf((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]);
						speed = s2 > speed ? s2 : speed;
					}
					if (22.3f < speed) {
						if (62.58f < speed) speed = 62.58f;
						speed = (speed - 22.3f) * 0.024826216f;
						GameCamera *camera = GameCamera::GetInstance();
						camera->CrashEffect(true, speed * 0.2f + 0.3f, speed * 3.5f + 0.5f, true);
					} else {
						GameCamera *camera = GameCamera::GetInstance();
						camera->CrashEffect(false, 0.3f, 0.5f, true);
					}
				} else {
					tVehicleModelUID type = ((CVehicleSpecification *)playerVehicle->GetSpecification().m_pPointer)->GetVehicleType(); // vtable[25]
					float threshold = (int)type == 0x34 ? 2500.0f : 150.0f;
					if (threshold < impulseMag) {
						struct MAv4 velocity = playerVehicle->GetVelocity();
						float v[4];
						memcpy(v, &velocity, 16);
						if (1.0f < sqrtf(((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) + v[3] * v[3])) {
							GameCamera *camera = GameCamera::GetInstance();
							camera->CrashEffect(false, 0.01f, 1.0f, true);
						}
					}
				}
			}
		}
	}
	((CCollisionWatchList *)_7hamster_g_aSingletons[ESingletonType_CollisionWatchList])->AddCollision(object, collidedObject, impulse, ECollisionWatchType_Normal);
	float uInit[4];
	memcpy(uInit, &collisionFrameInfo->uInit.m_Vector, 16);
	float tangentDen = ((uInit[0] * uInit[0] + uInit[1] * uInit[1]) + 0.0f) + 1.0f;
	float tangent = fabsf(uInit[2] / sqrtf(fabsf(tangentDen)));   // rsqrt.s
	float ip[4];
	PHbaseObj *posObject;
	if (object != nullptr) {
		memcpy(ip, &collisionFrameInfo->object[0].impactPoint.m_Vector, 16);
		posObject = object;
	} else {
		memcpy(ip, &collisionFrameInfo->object[1].impactPoint.m_Vector, 16);
		posObject = collidedObject;
	}
	float f2w[3][4];
	memcpy(f2w, &collisionFrameInfo->frame.frameToWorld, 48);
	float pos[4];
	for (int k = 0; k < 3; k++) pos[k] = (f2w[0][k] * ip[0] + f2w[1][k] * ip[1]) + f2w[2][k] * ip[2];
	pos[3] = 0.0f;
	const float *objPos = phObjectPosition(posObject);
	for (int k = 0; k < 3; k++) pos[k] = pos[k] + objPos[k];
	alignas(16) struct SSpotFX_Collision col;
	memset(&col, 0, sizeof(col));
	col.material1 = collisionFrameInfo->object[0].materialIndex;
	col.material2 = collisionFrameInfo->object[1].materialIndex;
	memcpy(&col.position, pos, 16);
	{
		float ci[4] = {imp[0], imp[1], imp[2], 0.0f};
		memcpy(&col.impulse, ci, 16);
	}
	col.tangent = tangent;
	((CCollisionSoundManager *)_7hamster_g_aSingletons[ESingletonType_CollisionSoundManager])->AddCollision(col);
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	if (lifeSystem != nullptr) {
		IPlayer *player = lifeSystem->GetPlayer(EPlayer1);
		if (player != nullptr) {
			CCharacter *character = player->GetCharacter__c().m_pPointer; // vtable[16]
			if (character != nullptr) {
				IVehicle *vehicle = (IVehicle *)static_cast<ICharacter *>(character)->GetVehicle__c().m_pPointer; // vtable[71]
				if (vehicle != nullptr) {
					PHobject *phys = static_cast<IHandlingInternal *>(vehicle->GetHandling().m_pPointer)->GetPhysicsObject(); // vtable[26], vtable[60]
					if (phys != nullptr && ((PHbaseObj *)phys == object || (PHbaseObj *)phys == collidedObject)) {
						((CRumble *)_7hamster_g_aSingletons[ESingletonType_Rumble])->SetImpact(EPlayer1, sqrtf((imp[0] * imp[0] + imp[1] * imp[1]) + imp[2] * imp[2]));
					}
				}
			}
		}
	}
	int m0 = collisionFrameInfo->object[0].materialIndex;
	int m1 = collisionFrameInfo->object[1].materialIndex;
	if (!pcc_spark_material(m0) && !pcc_spark_material(m1)) return;
	if (pcc_no_spark_material(m0)) return;
	if (pcc_no_spark_material(m1)) return;
	if (!(25.0f <= (uInit[0] * uInit[0] + uInit[1] * uInit[1]) + uInit[2] * uInit[2])) return;
	CVSfxSparks *sparks = ((CISFXServer *)_7hamster_g_aSingletons[ESingletonType_SFXServer])->GetSparksFX();
	if (sparks == nullptr) return;
	if (object == nullptr) return;
	if (!phObjectIsPHobject(object)) return;
	alignas(16) struct MAv3 vel;
	phObjectGetVelocity((OBobject *)object, &vel);
	float v[4];
	memcpy(v, &vel, 16);
	float strength = sqrtf((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) * 0.1f;
	float scale = 0.8f / strength;
	float d[4];
	for (int k = 0; k < 3; k++) d[k] = v[k] * scale + f2w[2][k] * -0.19999999f;
	// PS2: dir.w comes from stale upper GPR bits (not modelled)
	d[3] = 0.0f;
	float q = 1.0f / sqrtf(fabsf((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]));   // vrsqrt
	for (int k = 0; k < 4; k++) d[k] = d[k] * q;
	alignas(16) struct MAv3 posArg, dirArg;
	{
		float pa[4] = {vu0_add(0.0f, pos[0]), vu0_add(0.0f, pos[1]), vu0_add(0.0f, pos[2]), 0.0f};   // vadd.xyz vf0+ (asm 0x188d2c)
		memcpy(&posArg, pa, 16);
		memcpy(&dirArg, d, 16);
	}
	sparks->Scrape(posArg, dirArg, vel, strength);
}

