// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Actors/Train/LifeActor_Train.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Train/LifeActor_Train.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <math.h>

// VU vrsqrt Q = 1 / sqrt(|x|); a zero input gives the largest float.
static inline float train_vu_rsqrt(float x) {
	float ax = __builtin_fabsf(x);
	if (ax == 0.0f) return vu0_from_bits(0x7f7fffffu);
	return vu0_rsqrt(1.0f, ax);
}
// PS2 cvt.w.s: truncate toward zero, saturating.
static inline int train_f2i(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}

// 0x199f40 CLifeActor_Train::CLifeActor_Train
CLifeActor_Train::CLifeActor_Train() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_const_CLifeActor_Train___fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_const_CLifeActor_Train___fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *next_next_free;

  (this->m_propModelHandle).handle_m = 0xcccccccc;
  (this->m_propHandle).m_runtime_prop = nullptr;
  (this->m_propHandle).m_issue_number = 0;
  next_next_free = CLifeActor_TrainPtrList.m_allocator.m_next_free;
  if (CLifeActor_TrainPtrList.m_allocator.m_size < 0x20) {
    if (CLifeActor_TrainPtrList.m_allocator.m_num_freed == 0) {
      CLifeActor_TrainPtrList.m_allocator.m_next_free[1].prev = (fixed_list_node_pointers *)this;
      CLifeActor_TrainPtrList.m_allocator.m_next_free =
           (fixed_list_node_pointers *)&CLifeActor_TrainPtrList.m_allocator.m_next_free[1].next;
    }
    else {
      CLifeActor_TrainPtrList.m_allocator.m_next_free[1].prev = (fixed_list_node_pointers *)this;
      CLifeActor_TrainPtrList.m_allocator.m_next_free =
           (CLifeActor_TrainPtrList.m_allocator.m_next_free)->prev;
      CLifeActor_TrainPtrList.m_allocator.m_num_freed =
           CLifeActor_TrainPtrList.m_allocator.m_num_freed - 1;
    }
    CLifeActor_TrainPtrList.m_allocator.m_size = CLifeActor_TrainPtrList.m_allocator.m_size + 1;
    next_next_free->prev = CLifeActor_TrainPtrList.m_end.prev;
    next_next_free->next = &CLifeActor_TrainPtrList.m_end;
    (CLifeActor_TrainPtrList.m_end.prev)->next = next_next_free;
    CLifeActor_TrainPtrList.m_end.prev = next_next_free;
  }
}

// 0x19a020 CLifeActor_Train::~CLifeActor_Train
CLifeActor_Train::~CLifeActor_Train() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  CLifeActor_Train *apCStack_30 [4];

  apCStack_30[0] = this;
  ((fuz__fixed_list_CLifeActor_Train____32__ri__fuz_container_failure_policy_ *)(&CLifeActor_TrainPtrList))->fuz__fixed_list_CLifeActor_Train____32__ri__fuz_container_failure_policy_::remove((apCStack_30)[0]);
  this->Delete();

  return;
}

// 0x19a0e0 CLifeActor_Train::Create
bool CLifeActor_Train::Create() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal distSq;
	// struct MAv4 closestPos;
	// struct CreationData creationData;
	// uint128_t t2;
	// uint128_t t1;
	// struct Handle prop_handle;
	// struct CLifeActor_Train *pToCopy;
	// struct CLifeActor_Train *from;
	// struct CLifeActor_Train *p;
	float distSq = 0.0f;
	MAv4 closestPos;
	memset(&closestPos, 0, sizeof(closestPos));
	MAv4 trainPos;
	trainPos.m_Vector = this->m_TrainToWorld.m_Matrix.col[3];
	this->m_last_update_parameter = AI__Game__trainCivilianJourney(this->m_track).closestParameter(trainPos, distSq, closestPos);
	this->m_journeyLength = AI__Game__trainCivilianJourney(this->m_track).m_length;
	this->m_TrainToWorld.m_Matrix.col[3] = closestPos.m_Vector;
	PropManager *pm = (PropManager *)_7hamster_g_aSingletons[0x58];
	CreationData creationData;
	memset((void *)&creationData, 0, sizeof(creationData));
	creationData.m_instance_to_world = this->m_TrainToWorld;
	creationData.m_model_handle = this->m_propModelHandle;
	creationData.m_region_id.xz = 0xffffffffu;
	creationData.m_overrides.m_overrides = 1;
	creationData.m_overrides.m_prop_flags = 0x24;
	this->m_propHandle = pm->CreateRuntimeProp(creationData);
	bool invalid = false;
	if (this->m_propHandle.m_runtime_prop == _4prop_InvalidHandle.m_runtime_prop) {
		invalid = this->m_propHandle.m_issue_number == _4prop_InvalidHandle.m_issue_number;
	}
	if (!invalid) {
		pm->SetPropDrawDistance(this->m_propHandle, vu0_from_bits(0x437a0000u));
		pm->UpdateRuntimeProp(this->m_propHandle, this->m_TrainToWorld);
		phObjectCollisionGroupSet((PHbaseObj *)this->m_propHandle.m_runtime_prop->m_physics_object, 5);
	}
	float param = this->m_last_update_parameter;
	this->m_start_slowing_parameter = 0.0f;
	this->m_speed = 0.0f;
	this->m_updateTimer = 0;
	this->m_step_parameter = param;
	this->m_direction = 1.0f;
	this->m_targetParameter = param;
	this->SetTopSpeed(30.0f);
	CAutoPtr_ILifeEntity_int_ entity;
	entity.m_pPointer = static_cast<ILifeEntity *>(this);
	((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->RegisterUpdate(entity);
	((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Train", (char *)"Enable");
	return true;
}

// 0x19a2f8 CLifeActor_Train::Delete
void CLifeActor_Train::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle prop_handle;
	// struct CLifeActor_Train *pToCopy;
	// struct CLifeActor_Train *from;
	// struct CLifeActor_Train *p;
	bool invalid = false;
	if (this->m_propHandle.m_runtime_prop == _4prop_InvalidHandle.m_runtime_prop) {
		invalid = this->m_propHandle.m_issue_number == _4prop_InvalidHandle.m_issue_number;
	}
	if (!invalid) {
		((PropManager *)_7hamster_g_aSingletons[0x58])->DeleteRuntimeProp(this->m_propHandle, true);
		this->m_propHandle = _4prop_InvalidHandle;
	}
	CAutoPtr_ILifeEntity_int_ entity;
	entity.m_pPointer = static_cast<ILifeEntity *>(this);
	((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->UnregisterUpdate(entity);
	((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Train", (char *)"Disable");
}

// 0x19a3e0 CLifeActor_Train::UpdatePosition
void CLifeActor_Train::UpdatePosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 spool_centre;
	// struct MAv2 to_spool_centre;
	// float t;
	// struct MAv2 result;
	// MAreal s1;
	// MAreal s2;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal s;
	PropManager *pm = (PropManager *)_7hamster_g_aSingletons[0x58];
	MAv4 zeroVec;
	memset(&zeroVec, 0, sizeof(zeroVec));
	MAv2 spool_centre = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->spoolManagerPrimarySpoolCentre().m_pPointer->GetSpoolCentre();
	float tx = AP_F4(this->m_TrainToWorld.m_Matrix.col[3])[0] - spool_centre.m_Vector.v[0];
	float tz = AP_F4(this->m_TrainToWorld.m_Matrix.col[3])[2] - spool_centre.m_Vector.v[1];
	float dist = sqrtf(tx * tx + tz * tz);
	bool near = dist < vu0_from_bits(0x43960000u);
	float lastParam = this->m_last_update_parameter;
	float stepParam = this->m_step_parameter;
	float scale = fabsf(lastParam + lastParam);
	scale = scale > 1.0f ? scale : 1.0f; // max.s
	bool small = fabsf(lastParam - stepParam) < scale * vu0_from_bits(0x36a7c5acu);
	bool changed = true;
	if (small) {
		if (this->m_visible == false && near) {
			changed = true;
		} else {
			changed = false;
			if (this->m_speed < vu0_from_bits(0x3727c5acu)) {
				pm->UpdateRuntimeProp(this->m_propHandle, this->m_TrainToWorld, zeroVec, zeroVec);
			}
		}
	}
	if (changed) {
		this->m_last_update_parameter = stepParam;
		const float k177 = vu0_from_bits(0x3fe28f5cu);
		if (!near) {
			MAv4 p = AI__Game__trainCivilianJourney(this->m_track).position(stepParam);
			float pos[4];
			memcpy(pos, &p, 16);
			for (int i = 0; i < 4; i++) {
				AP_F4(this->m_TrainToWorld.m_Matrix.col[3])[i] = vu0_add(pos[i], vu0_mul(AP_F4(this->m_TrainToWorld.m_Matrix.col[1])[i], k177));
			}
			pm->UpdateRuntimeProp(this->m_propHandle, this->m_TrainToWorld, zeroVec, zeroVec);
			this->m_visible = near;
		} else {
			const float k9 = vu0_from_bits(0x41100000u);
			float aheadParam = stepParam + k9 / this->m_journeyLength;
			MAv4 pa = AI__Game__trainCivilianJourney(this->m_track).position(aheadParam);
			float behindParam = this->m_step_parameter - k9 / this->m_journeyLength;
			MAv4 pb = AI__Game__trainCivilianJourney(this->m_track).position(behindParam);
			float A[4], B[4];
			memcpy(A, &pa, 16);
			memcpy(B, &pb, 16);
			float d[4], fwd[4], right[4], c[4], up2[4], col3[4];
			for (int i = 0; i < 4; i++) d[i] = vu0_sub(A[i], B[i]);
			float s = vu0_add(vu0_add(vu0_mul(d[0], d[0]), vu0_mul(d[1], d[1])), vu0_mul(d[2], d[2]));
			float q = train_vu_rsqrt(s);
			for (int i = 0; i < 4; i++) fwd[i] = vu0_mul(d[i], q);
			// right = up x fwd with up = (0, 1, 0, 0); the VU opmula/opmsub form
			const float up[3] = {0.0f, 1.0f, 0.0f};
			c[0] = vu0_sub(vu0_mul(up[1], fwd[2]), vu0_mul(fwd[1], up[2]));
			c[1] = vu0_sub(vu0_mul(up[2], fwd[0]), vu0_mul(fwd[2], up[0]));
			c[2] = vu0_sub(vu0_mul(up[0], fwd[1]), vu0_mul(fwd[0], up[1]));
			c[3] = 0.0f;
			float s2 = vu0_add(vu0_add(vu0_mul(c[0], c[0]), vu0_mul(c[1], c[1])), vu0_mul(c[2], c[2]));
			float q2 = train_vu_rsqrt(s2);
			for (int i = 0; i < 4; i++) right[i] = vu0_mul(c[i], q2);
			up2[0] = vu0_sub(vu0_mul(fwd[1], right[2]), vu0_mul(right[1], fwd[2]));
			up2[1] = vu0_sub(vu0_mul(fwd[2], right[0]), vu0_mul(right[2], fwd[0]));
			up2[2] = vu0_sub(vu0_mul(fwd[0], right[1]), vu0_mul(right[0], fwd[1]));
			up2[3] = 0.0f;
			const float half = vu0_from_bits(0x3f000000u);
			for (int i = 0; i < 4; i++) {
				col3[i] = vu0_add(vu0_mul(vu0_add(A[i], B[i]), half), vu0_mul(up2[i], k177));
			}
			bool wasVisible = this->m_visible;
			memcpy(&this->m_TrainToWorld.m_Matrix.col[2], fwd, 16);
			memcpy(&this->m_TrainToWorld.m_Matrix.col[0], right, 16);
			memcpy(&this->m_TrainToWorld.m_Matrix.col[3], col3, 16);
			memcpy(&this->m_TrainToWorld.m_Matrix.col[1], up2, 16);
			if (wasVisible != false && !(this->m_speed < vu0_from_bits(0x3727c5acu))) {
				pm->UpdateRuntimeProp(this->m_propHandle, this->m_TrainToWorld);
			} else {
				pm->UpdateRuntimeProp(this->m_propHandle, this->m_TrainToWorld, zeroVec, zeroVec);
			}
			this->m_visible = near;
		}
	}
	float t = (dist - vu0_from_bits(0x42c80000u)) * vu0_from_bits(0x3ba3d70au);
	t = t * vu0_from_bits(0x426c0000u) + 1.0f;
	float hi = vu0_from_bits(0x42700000u);
	t = t < hi ? t : hi; // min.s
	t = t > 1.0f ? t : 1.0f; // max.s
	this->m_updateTimer = train_f2i(t);
}

// 0x19a7e0 CLifeActor_Train::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_Train::QueryInterface(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Train *pToCopy;
	// struct CLifeActor_Train *from;
	// struct CLifeActor_Train *p;
	if (eInterface == EActorInterface_GetPosition) {
		return CAutoPtr_IQueryActorInterface_int_{static_cast<IQueryActorInterface *>(static_cast<QueryGameInterface_IGetPosition_ *>(this))};
	}
	if (eInterface == EActorInterface_MovingObject) {
		return CAutoPtr_IQueryActorInterface_int_{static_cast<IQueryActorInterface *>(static_cast<QueryGameInterface_IMovingObject_ *>(this))};
	}
	return CAutoPtr_IQueryActorInterface_int_{nullptr};
}

// 0x19a810 CLifeActor_Train::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_Train::QueryInterface__c(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Train *pToCopy;
	// struct CLifeActor_Train *from;
	// struct CLifeActor_Train *p;
	if (eInterface == EActorInterface_GetPosition) {
		return CAutoPtr_const_IQueryActorInterface_int_{static_cast<IQueryActorInterface *>(static_cast<QueryGameInterface_IGetPosition_ *>(this))};
	}
	if (eInterface == EActorInterface_MovingObject) {
		return CAutoPtr_const_IQueryActorInterface_int_{static_cast<IQueryActorInterface *>(static_cast<QueryGameInterface_IMovingObject_ *>(this))};
	}
	return CAutoPtr_const_IQueryActorInterface_int_{nullptr};
}

// 0x19a840 CLifeActor_Train::GetVelocity
struct MAv4 CLifeActor_Train::GetVelocity() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 temp;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal s;
	// MAreal dummy;
  MAv4 MVar1;
  float fVar2;
  
  fVar2 = this->m_speed;
  AP_F4(MVar1.m_Vector)[0] =
       (AP_F4((this->m_TrainToWorld).m_Matrix.col[0])[0] * 1.0f + AP_F4((this->m_TrainToWorld).m_Matrix.col[1])[0] * 0.0f + AP_F4((this->m_TrainToWorld).m_Matrix.col[2])[0] * 0.0f + 0.0f) * fVar2;
  AP_F4(MVar1.m_Vector)[1] =
       (AP_F4((this->m_TrainToWorld).m_Matrix.col[0])[1] * 1.0f + AP_F4((this->m_TrainToWorld).m_Matrix.col[1])[1] * 0.0f + AP_F4((this->m_TrainToWorld).m_Matrix.col[2])[1] * 0.0f + 0.0f) * fVar2;
  AP_F4(MVar1.m_Vector)[2] =
       (AP_F4((this->m_TrainToWorld).m_Matrix.col[0])[2] * 1.0f + AP_F4((this->m_TrainToWorld).m_Matrix.col[1])[2] * 0.0f + AP_F4((this->m_TrainToWorld).m_Matrix.col[2])[2] * 0.0f + 0.0f) * fVar2;
  AP_F4(MVar1.m_Vector)[3] =
       (AP_F4((this->m_TrainToWorld).m_Matrix.col[0])[3] * 1.0f + AP_F4((this->m_TrainToWorld).m_Matrix.col[1])[3] * 0.0f + AP_F4((this->m_TrainToWorld).m_Matrix.col[2])[3] * 0.0f + AP_F4((this->m_TrainToWorld).m_Matrix.col[3])[3] * 1.0f) * fVar2;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x19aa18 CLifeActor_Train::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_Train::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStream, unsigned int unused1, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int nContainerID;
	// unsigned int nId;
	// struct CLifeActor_Train *pToCopy;
	// struct CLifeActor_Train *from;
	// struct CLifeActor_Train *p;
	// struct ILifeActor *from;
	this->m_uid = uid;
	this->m_pOwner = pDataObjects->m_lifeEventData;
	propertyStream.m_pPointer->GetMatrix((char *)"Matrix", this->m_TrainToWorld);
	propertyStream.m_pPointer->GetEnum((char *)"Track", this->m_track);
	PI_HANDLE gadget = ((CGadgetHandler *)_7hamster_g_aSingletons[0xab])->GetGadgetModelHandle(0x1c);
	uint32 h = gadget.handle_m;
	this->m_track = ((unsigned int)this->m_track < 1u) ? 1 : 0;
	this->m_propModelHandle.handle_m = ((h & 0xffffu) >> 10) << 16 | (h & 0x3ffu);
	CAutoPtr_ILifeActor_int_ result = {};   // null: GetActor-style out-params leave it unwritten on a miss
	result.m_pPointer = static_cast<ILifeActor *>(this);
	return result;
}

// 0x19aab0 CLifeActor_Train::SetTargetParameter
void CLifeActor_Train::SetTargetParameter(MAreal targetParameter) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
  MAreal MVar1;
  float x;
  
  this->m_targetParameter = targetParameter;
  if (0.0f < this->m_direction) {
    if (this->m_step_parameter <= targetParameter) {
      x = this->m_direction;
      goto LAB_0019aaf0;
    }
    MVar1 = -1.0f;
    x = this->m_speed;
  }
  else {
    x = this->m_direction;
LAB_0019aaf0:
    if ((0.0f <= x) || (this->m_targetParameter <= this->m_step_parameter)) goto LAB_0019ab3c;
    x = this->m_speed;
    MVar1 = 1.0f;
  }
  this->m_direction = MVar1;
  this->m_speed = -ABS(x);
LAB_0019ab3c:
  this->m_updateTimer = 0;
  return;
}

// 0x19ab48 CLifeActor_Train::SetTopSpeed
void CLifeActor_Train::SetTopSpeed(MAreal top_speed) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal minimum_stopping_distance;
	// MAreal dist_from_end;
  float aBS;
  float fVar2;
  
  this->m_topSpeed = top_speed;
  this->m_speed = top_speed;
  fVar2 = (top_speed * top_speed * 0.25f) / this->m_journeyLength;
  aBS = ABS(this->m_targetParameter - this->m_step_parameter);
  this->m_start_slowing_parameter = fVar2;
  if (aBS < 1e-05f) {
    this->m_speed = 0.0f;
  }
  else if (aBS < fVar2) {
    fVar2 = (top_speed * aBS) / fVar2;
    this->m_speed =
         BITCAST(MAreal,(uint)(fVar2 < 0.4f) * 0x3ecccccd | BITCAST(int,fVar2) * (uint)(fVar2 >= 0.4f) );
  }
  this->m_updateTimer = 0;
  return;
}

// 0x19abe8 CLifeActor_Train::Update
int CLifeActor_Train::Update() {
  int iVar1;
  
  this->m_updateTimer = this->m_updateTimer + -1;
  this->UpdateSplinePosition();
  this->UpdateVelocity();
  iVar1 = this->m_updateTimer;
  if (iVar1 < 1) {
    this->UpdatePosition();
    iVar1 = this->m_updateTimer;
  }
  return iVar1;
}

// 0x19ac40 CLifeActor_Train::UpdateSplinePosition
void CLifeActor_Train::UpdateSplinePosition() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal parameterUpdate;
  float parameterUpdate;
  
  parameterUpdate = this->m_step_parameter +
          (this->m_direction * this->m_speed) / (this->m_journeyLength * 120.0f);
  this->m_step_parameter = parameterUpdate;
  if (0.0f < this->m_direction) {
    if (this->m_targetParameter < parameterUpdate) {
      this->m_speed = 0.0f;
      this->m_step_parameter = this->m_targetParameter;
      return;
    }
    parameterUpdate = this->m_direction;
  }
  else {
    parameterUpdate = this->m_direction;
  }
  if ((parameterUpdate < 0.0f) && (this->m_step_parameter < this->m_targetParameter)) {
    this->m_speed = 0.0f;
    this->m_step_parameter = this->m_targetParameter;
  }
  return;
}

// 0x19ace8 CLifeActor_Train::UpdateVelocity
void CLifeActor_Train::UpdateVelocity() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal target_speed;
	// MAreal dist_from_end;
	// MAreal y;
  float fVar1;
  float fVar2;
  
  fVar1 = ABS(this->m_targetParameter - this->m_step_parameter);
  fVar2 = this->m_topSpeed;
  if (fVar1 < 1e-05f) {
    fVar2 = 0.0f;
    this->m_step_parameter = this->m_targetParameter;
  }
  else {
    if (this->m_start_slowing_parameter <= fVar1) {
      fVar1 = this->m_speed;
      goto LAB_0019ad58;
    }
    fVar1 = (fVar2 * fVar1) / this->m_start_slowing_parameter;
    fVar2 = BITCAST(float,(uint)(fVar1 < 0.4f) * 0x3ecccccd | BITCAST(int,fVar1) * (uint)(fVar1 >= 0.4f));
  }
  fVar1 = this->m_speed;
LAB_0019ad58:
  if (fVar1 < fVar2) {
    fVar1 = fVar1 + 0.016666668f;
    this->m_speed =
         BITCAST(MAreal,BITCAST(int,fVar2) * (uint)(fVar2 < fVar1) | BITCAST(int,fVar1) * (uint)(fVar2 >= fVar1));
    return;
  }
  if (fVar2 < fVar1) {
    fVar1 = fVar1 - 0.016666668f;
    this->m_speed =
         BITCAST(MAreal,BITCAST(int,fVar2) * (uint)(fVar1 < fVar2) | BITCAST(int,fVar1) * (uint)(fVar1 >= fVar2));
  }
  return;
}

// 0x19adc0 CLifeActor_Train::GetMatrix
struct MAm4 CLifeActor_Train::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_TrainToWorld).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_TrainToWorld).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_TrainToWorld).m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->m_TrainToWorld).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_TrainToWorld).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_TrainToWorld).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_TrainToWorld).m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->m_TrainToWorld).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_TrainToWorld).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_TrainToWorld).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_TrainToWorld).m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->m_TrainToWorld).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_TrainToWorld).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_TrainToWorld).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_TrainToWorld).m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->m_TrainToWorld).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

// 0x19ade8 CLifeActor_Train::GetSpeed
MAreal CLifeActor_Train::GetSpeed() {
  return this->m_speed;
}

// 0x19adf0 CLifeActor_Train::movingObjectWidth
float CLifeActor_Train::movingObjectWidth() {
  return 2.9f;
}

// 0x19ae08 CLifeActor_Train::movingObjectLength
float CLifeActor_Train::movingObjectLength() {
  return 4.2f;
}

// 0x19ae20 CLifeActor_Train::movingObjectHeight
float CLifeActor_Train::movingObjectHeight() {
  return 20.4f;
}

