// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Actors/WorldProp/LifeActor_WorldProp.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/WorldProp/LifeActor_WorldProp.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a21b0 CLifeActor_WorldProp::CLifeActor_WorldProp
CLifeActor_WorldProp::CLifeActor_WorldProp() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;


  AP_SET4((this->m_staticSmashData).m_impact_point.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  (this->m_staticSmashData).m_region_id.xz = 0xffffffff;
  (this->m_staticSmashData).m_threshold = 0.0f;
  (this->m_staticSmashData).m_collide = true;
  AP_SET4((this->m_staticSmashData).m_collider_velocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  (this->m_staticSmashData).m_collision_strength = 0.0f;
  (this->m_staticSmashData).m_colliding_object = nullptr;
  (this->m_staticSmashData).m_always_break = false;
  (this->m_staticSmashData).m_always_break_dislodgeables = false;
  (this->m_staticSmashData).m_bullet_hit = false;
  (this->m_staticSmashData).m_triggered = false;
  (this->m_staticSmashData).m_smash_result = ESmashResult_Unaffected;
  (this->m_animHandle).m_anim_prop = nullptr;
  (this->m_animHandle).m_issue_number = 0;
  (this->m_runtimeHandle).m_runtime_prop = nullptr;
  (this->m_runtimeHandle).m_issue_number = 0;
}

// 0x3a23e0 CLifeActor_WorldProp::GetUID
uint64 CLifeActor_WorldProp::GetUID() {
  return this->m_uid;
}

// 0x3a23e8 CLifeActor_WorldProp::hamsterFactoryType
EFactoryType CLifeActor_WorldProp::hamsterFactoryType() {
  return EFactoryType_LifeActor_WorldProp;
}

// 0x3a23f0 CLifeActor_WorldProp::Render
void CLifeActor_WorldProp::Render(struct CAutoPtr_IViewport_Draw_int_ unused0) {
  return;
}

