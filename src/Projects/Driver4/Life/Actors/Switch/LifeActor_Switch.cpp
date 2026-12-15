// STATUS: PORTED; tester gap: Create 0x19b7a0 and Delete 0x19b7d8 (port crash 4 on every trial calling m_pOwner->m_debug.AddActorLogMessage, same as RestartPoint); Update and Initialise PASS
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Actors/Switch/LifeActor_Switch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Switch/LifeActor_Switch.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "vu0_math.h"
#include <string.h>

// VU0 vrsqrt: Q = 1 / sqrt(x); sqrt of a negative takes |x|, division by zero gives the largest float.
static inline float sw_vu_rsqrt(float x) {
	float ax = __builtin_fabsf(x);
	if (ax == 0.0f) return vu0_from_bits(0x7f7fffffu);
	return vu0_rsqrt(1.0f, ax);
}
// VU0 vaddy.x / vaddz.x / vaddw.x chain on a product vector.
static inline float sw_vu_sum4(const float a[4], const float b[4]) {
	float x = vu0_mul(a[0], b[0]), y = vu0_mul(a[1], b[1]), z = vu0_mul(a[2], b[2]), w = vu0_mul(a[3], b[3]);
	x = vu0_add(x, y);
	x = vu0_add(x, z);
	return vu0_add(x, w);
}

#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x19b418 CLifeActor_Switch::Update
int CLifeActor_Switch::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// int updateRate;
	// struct MAv4 playerHeading;
	// struct MAv4 playerPosition;
	// float dx;
	// float dz;
	// MAreal x;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// struct CLifeActor_Switch *pToCopy;
	// struct CLifeActor_Switch *from;
	// struct CLifeActor_Switch *p;
	bool pressedNow = this->m_input.input_.m_pPointer->IsPressed();
	bool edge = false;
	if (pressedNow) {
		edge = (this->m_input.was_pressed_ == false);
	}
	if (edge && this->m_bPressed == false) {
		ICharacter *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayerCharacter();
		MAv4 playerHeading = player->GetHeadingVector();
		MAv4 playerPosition = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayerPosition();
		float pos[4], head[4], col2[4], col3[4];
		memcpy(pos, &playerPosition, 16);
		memcpy(head, &playerHeading, 16);
		memcpy(col2, &this->m_matrix.m_Matrix.col[2], 16);
		memcpy(col3, &this->m_matrix.m_Matrix.col[3], 16);
		float d[4] = {col3[0] - pos[0], 0.0f, col3[2] - pos[2], 0.0f};
		if (sw_vu_sum4(d, d) < 1.0f) {
			float v[4];
			for (int i = 0; i < 4; ++i) v[i] = vu0_sub(col3[i], pos[i]);
			float q = sw_vu_rsqrt(sw_vu_sum4(v, v));
			for (int i = 0; i < 4; ++i) v[i] = vu0_mul(v[i], q);
			float dotHeading = sw_vu_sum4(v, head);
			float dotFacing = sw_vu_sum4(col2, v);
			if (vu0_from_bits(0x3f34fdf4u) < dotHeading && 0.0f < dotFacing) {
				this->m_bPressed = true;
				CAutoPtr_ILifeEntity_int_ entity;
				entity.m_pPointer = static_cast<ILifeEntity *>(this);
				((CLifeEntityManager *)_7hamster_g_aSingletons[0xa6])->UnregisterUpdate(entity);
			}
		}
	}
	this->m_input.was_pressed_ = this->m_input.input_.m_pPointer->IsPressed();
	return 1;
}

// 0x19b700 CLifeActor_Switch::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_Switch::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStream, unsigned int unused1, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Switch *pToCopy;
	// struct CLifeActor_Switch *from;
	// struct CLifeActor_Switch *p;
	// struct ILifeActor *from;
	this->m_uid = uid;
	this->m_pOwner.m_pPointer = pDataObjects->m_lifeEventData.m_pPointer;
	propertyStream.m_pPointer->GetMatrix((char *)"Matrix", this->m_matrix);
	this->m_input.input_ = ((IInputManager_detail *)_7hamster_g_aSingletons[0x74])->get_input((EInputAction)0x22);
	this->m_input.was_pressed_ = false;
	CAutoPtr_ILifeEntity_int_ entity;
	entity.m_pPointer = static_cast<ILifeEntity *>(this);
	((CLifeEntityManager *)_7hamster_g_aSingletons[0xa6])->RegisterUpdate(entity);
	this->m_bPressed = false;
	CAutoPtr_ILifeActor_int_ result = {};   // null: GetActor-style out-params leave it unwritten on a miss
	result.m_pPointer = (ILifeActor *)this;
	return result;
}

// 0x19b7a0 CLifeActor_Switch::Create
bool CLifeActor_Switch::Create() {
  this->m_pOwner.m_pPointer->m_debug.AddActorLogMessage(this->m_uid, (char *)"Switch", (char *)"Enable");
  return true;
}

// 0x19b7d8 CLifeActor_Switch::Delete
void CLifeActor_Switch::Delete() {
  this->m_pOwner.m_pPointer->m_debug.AddActorLogMessage(this->m_uid, (char *)"Switch", (char *)"Disable");
  return;
}

// 0x19b810 CLifeActor_Switch::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_Switch::QueryInterface(EActorInterface unused0) {
  return CAutoPtr_IQueryActorInterface_int_{(decltype(CAutoPtr_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x19b818 CLifeActor_Switch::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_Switch::QueryInterface__c(EActorInterface unused0) {
  return CAutoPtr_const_IQueryActorInterface_int_{(decltype(CAutoPtr_const_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

