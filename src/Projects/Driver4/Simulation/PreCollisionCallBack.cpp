// STATUS: PORTED fails (tester?): 0x21ab68 GetPhysicsObjectInstanceType m_index PS2 5075 port 7368 (pointer difference between two separately mapped test objects: data - header->m_instances spans objects, layout differs on the port); staticCallBackFromPhysics PASS
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: GetPhysicsObjectInstanceType: index = (data - header->m_instances)>>4 spans separately mapped test objects; PC layout differs
// bucket: manual   PS2 file: Projects/Driver4/Simulation/PreCollisionCallBack.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/PreCollisionCallBack.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x21ab68 GetPhysicsObjectInstanceType
struct CollisionInstance GetPhysicsObjectInstanceType(void *callback_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CollisionInstance inst;
	// struct static_inst__Instance *instance;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ r;
	// uint32_t inst_index;
	// void *pointer;
	// size_t offset;
	CollisionInstance inst;
	memset(&inst, 0, sizeof(inst));
	StaticInstanceManager *staticMgr = (StaticInstanceManager *)_7hamster_g_aSingletons[0x57];
	PropManager *propMgr = (PropManager *)_7hamster_g_aSingletons[0x58];
	void_FragmentManager *fragMgr = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
	uintptr_t data = (uintptr_t)callback_data;
	if (data == 0) {
		inst.m_type = EType_Unknown;
		return inst;
	}
	// inlined from StaticInstanceManager.h: find the region whose instance array holds callback_data
	using Node = fuz_inline::node_t<decltype(staticMgr->m_region)>;
	bool found = false;
	for (fixed_list_node_pointers *it = staticMgr->m_region.m_end.next; it != &staticMgr->m_region.m_end; it = it->next) {
		static_inst__Region &region = fuz_inline::value<Node>(it);
		InstanceDataHeader *header = region.m_config.m_instance_data;
		uint32_t index = (uint32_t)((int32_t)(uint32_t)(data - (uintptr_t)dpl_ptr32<static_inst__Instance>(header->m_instances)) >> 4);
		if (index < (uint32_t)header->m_num_instances) {
			inst._anon4.m_static_inst.m_region = &region;
			inst._anon4.m_static_inst.m_index = index;
			found = true;
			break;
		}
	}
	if (found) {
		inst.m_type = EType_StaticInstMgrInst;
		return inst;
	}
	bool inFragments = data >= (uintptr_t)&fragMgr->m_physical && data < (uintptr_t)&fragMgr->m_non_physical;
	if (inFragments) {
		inst.m_type = EType_FragMgrInst;
		inst._anon4.m_fragment = (fragment__Physical *)callback_data;
		return inst;
	}
	uintptr_t propOffset = data - (uintptr_t)&propMgr->m_runtime_props[0];
	if (propOffset < 50 * sizeof(prop__RuntimeProp) && propOffset % sizeof(prop__RuntimeProp) == 0) {
		inst.m_type = EType_RuntimePropInst;
		inst._anon4.m_rtprop = (prop__RuntimeProp *)callback_data;
		return inst;
	}
	if (data == 1 || data == 2) {
		inst.m_type = EType_VehicleInst;
	} else {
		inst.m_type = EType_Unknown;
	}
	return inst;
}

// 0x21acb0 staticCallBackFromPhysics
PHstatus staticCallBackFromPhysics(PHbaseObj *object1, PHbaseObj *object2, PHcollisionFrameInfo *collisionFrameInfo) {
	// locals in the PS2 build (incl. inlined callees):
	// PHstatus returnvalue;
	// struct SSpotFX_Collision col;
	// MAreal x;
	// MAreal y;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
  PHstatus PVar1;
  float *pfVar2;
  unsigned __int128 auVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  SSpotFX_Collision col;
  
  fVar9 = 1.0f;
  PVar1 = PreCollisionCallback_Vehicle(object1,object2,collisionFrameInfo);
  if (PVar1 == 9) {
    PVar1 = 9;
  }
  else {
    PVar1 = ((PropManager *)(_7hamster_g_aSingletons[0x58]))->PropManager::PreCollisionCallback_Prop(object1, object2, collisionFrameInfo);
    if (PVar1 == 9) {
      fVar5 = AP_F4((collisionFrameInfo->uInit).m_Vector)[0];
      fVar4 = AP_F4((collisionFrameInfo->uInit).m_Vector)[1];
      auVar3 = ZEXT416((uint)(BITCAST(int,fVar4) >> 0x1f)) << 0x60 |
               ZEXT416((uint)(BITCAST(int,fVar5) >> 0x1f)) << 0x40 |
               ZEXT416(BITCAST(uint,fVar4)) << 0x20 | ZEXT416(BITCAST(uint,fVar5));
      fVar4 = AP_LN<0,4>(auVar3);
      fVar5 = AP_LN<4,4>(auVar3);
      if (object1 == (PHbaseObj *)0x0) {
        fVar6 = AP_F4(collisionFrameInfo->object[1].impactPoint.m_Vector)[0];
        fVar7 = AP_F4(collisionFrameInfo->object[1].impactPoint.m_Vector)[1];
        fVar8 = AP_F4(collisionFrameInfo->object[1].impactPoint.m_Vector)[2];
        object1 = object2;
      }
      else {
        fVar6 = AP_F4(collisionFrameInfo->object[0].impactPoint.m_Vector)[0];
        fVar7 = AP_F4(collisionFrameInfo->object[0].impactPoint.m_Vector)[1];
        fVar8 = AP_F4(collisionFrameInfo->object[0].impactPoint.m_Vector)[2];
      }
      AP_F4(col.position.m_Vector)[0] =
           (AP_F4((collisionFrameInfo->frame).frameToWorld.m_Matrix.col[0])[0] * fVar6 + AP_F4((collisionFrameInfo->frame).frameToWorld.m_Matrix.col[1])[0] * fVar7 + AP_F4((collisionFrameInfo->frame).frameToWorld.m_Matrix.col[2])[0] * fVar8) * fVar9;
      AP_F4(col.position.m_Vector)[1] =
           (AP_F4((collisionFrameInfo->frame).frameToWorld.m_Matrix.col[0])[1] * fVar6 + AP_F4((collisionFrameInfo->frame).frameToWorld.m_Matrix.col[1])[1] * fVar7 + AP_F4((collisionFrameInfo->frame).frameToWorld.m_Matrix.col[2])[1] * fVar8) * fVar9;
      AP_F4(col.position.m_Vector)[2] =
           (AP_F4((collisionFrameInfo->frame).frameToWorld.m_Matrix.col[0])[2] * fVar6 + AP_F4((collisionFrameInfo->frame).frameToWorld.m_Matrix.col[1])[2] * fVar7 + AP_F4((collisionFrameInfo->frame).frameToWorld.m_Matrix.col[2])[2] * fVar8) * fVar9;
      AP_F4(col.position.m_Vector)[3] = fVar9 - fVar9;
      pfVar2 = (float *)phObjectPosition(object1);
      AP_F4(col.position.m_Vector)[0] = AP_F4(col.position.m_Vector)[0] + *pfVar2 * fVar9;
      AP_F4(col.position.m_Vector)[1] = AP_F4(col.position.m_Vector)[1] + pfVar2[1] * fVar9;
      AP_F4(col.position.m_Vector)[2] = AP_F4(col.position.m_Vector)[2] + pfVar2[2] * fVar9;
      col.material2 = collisionFrameInfo->object[1].materialIndex;
      AP_F4(col.impulse.m_Vector)[2] = 0.0f;
      AP_F4(col.impulse.m_Vector)[0] = BITCAST(float,SUB164(ZEXT416(0x461c4000),0));
      AP_F4(col.impulse.m_Vector)[1] = BITCAST(float,SUB164(ZEXT416(0x461c4000),4));
      AP_F4(col.impulse.m_Vector)[3] = fVar9 - fVar9;
      AP_F4(col.position.m_Vector)[3] = fVar9 - fVar9;
      col.material1 = collisionFrameInfo->object[0].materialIndex;
      col.tangent = ABS(AP_F4((collisionFrameInfo->uInit).m_Vector)[2] / SQRT(fVar4 * fVar4 + fVar5 * fVar5 + 0.0f + 1.0f));
      ((CCollisionSoundManager *)(_7hamster_g_aSingletons[0x62]))->CCollisionSoundManager::AddCollision(col);
    }
  }
  return PVar1;
}

