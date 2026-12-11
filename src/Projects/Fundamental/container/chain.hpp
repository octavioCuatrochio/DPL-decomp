// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Fundamental/container/chain.hpp
// Bodies: python3 -I tools/agent.py body Projects/Fundamental/container/chain.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39cdb8 void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>
void void_ri__chain__unlink_ITimeFrame__ri__chain__impl__DefaultGroupId_(struct link_ITimeFrame_ri__chain__impl__DefaultGroupId_ &what) {
  what.m_prev->m_next = what.m_next;
  what.m_next->m_prev = what.m_prev;
  what.m_prev = (&what);
  what.m_next = (&what);
  return;
}

// 0x3b0300 void ri::chain::unlink<CEmitterInstance, ri::chain::impl::DefaultGroupId>
void void_ri__chain__unlink_CEmitterInstance__ri__chain__impl__DefaultGroupId_(struct link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ &what) {
  what.m_prev->m_next = what.m_next;
  what.m_next->m_prev = what.m_prev;
  what.m_prev = (&what);
  what.m_next = (&what);
  return;
}

// 0x3b0328 void ri::chain::unlink<SParticleGroupHeader, ri::chain::impl::DefaultGroupId>
void void_ri__chain__unlink_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(struct link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ &what) {
  what.m_prev->m_next = what.m_next;
  what.m_next->m_prev = what.m_prev;
  what.m_prev = (&what);
  what.m_next = (&what);
  return;
}

// 0x3b0350 void ri::chain::unlink<CParticleEffectInstance, ri::chain::impl::DefaultGroupId>
void void_ri__chain__unlink_CParticleEffectInstance__ri__chain__impl__DefaultGroupId_(struct link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ &what) {
  what.m_prev->m_next = what.m_next;
  what.m_next->m_prev = what.m_prev;
  what.m_prev = (&what);
  what.m_next = (&what);
  return;
}

// 0x3b0378 void ri::chain::insert<SParticleGroupHeader, ri::chain::impl::DefaultGroupId>
void void_ri__chain__insert_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(struct link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ &where, struct link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ &what) {
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *prev2;
  
  if ((&where) != (&what)) {
    what.m_prev->m_next = what.m_next;
    what.m_next->m_prev = what.m_prev;
    what.m_next = (&where);
    prev2 = where.m_prev;
    what.m_prev = prev2;
    prev2->m_next = (&what);
    what.m_next->m_prev = (&what);
  }
  return;
}

// 0x3b03e8 void ri::chain::insert<CParticleEffectInstance, ri::chain::impl::DefaultGroupId>
void void_ri__chain__insert_CParticleEffectInstance__ri__chain__impl__DefaultGroupId_(struct link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ &where, struct link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ &what) {
  link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *prev2;
  
  if ((&where) != (&what)) {
    what.m_prev->m_next = what.m_next;
    what.m_next->m_prev = what.m_prev;
    what.m_next = (&where);
    prev2 = where.m_prev;
    what.m_prev = prev2;
    prev2->m_next = (&what);
    what.m_next->m_prev = (&what);
  }
  return;
}

// 0x3b0430 void ri::chain::insert<CEmitterInstance, ri::chain::impl::DefaultGroupId>
void void_ri__chain__insert_CEmitterInstance__ri__chain__impl__DefaultGroupId_(struct link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ &where, struct link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ &what) {
  link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *prev2;
  
  if ((&where) != (&what)) {
    what.m_prev->m_next = what.m_next;
    what.m_next->m_prev = what.m_prev;
    what.m_next = (&where);
    prev2 = where.m_prev;
    what.m_prev = prev2;
    prev2->m_next = (&what);
    what.m_next->m_prev = (&what);
  }
  return;
}

// 0x3b7b30 void ri::chain::unlink<prop::RuntimeProp, ri::chain::impl::DefaultGroupId>
void void_ri__chain__unlink_prop__RuntimeProp__ri__chain__impl__DefaultGroupId_(struct link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ &what) {
  what.m_prev->m_next = what.m_next;
  what.m_next->m_prev = what.m_prev;
  what.m_prev = (&what);
  what.m_next = (&what);
  return;
}

// 0x3b7b58 void ri::chain::insert<prop::RuntimeProp, ri::chain::impl::DefaultGroupId>
void void_ri__chain__insert_prop__RuntimeProp__ri__chain__impl__DefaultGroupId_(struct link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ &where, struct link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ &what) {
  link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *prev2;
  
  if ((&where) != (&what)) {
    what.m_prev->m_next = what.m_next;
    what.m_next->m_prev = what.m_prev;
    what.m_next = (&where);
    prev2 = where.m_prev;
    what.m_prev = prev2;
    prev2->m_next = (&what);
    what.m_next->m_prev = (&what);
  }
  return;
}

// 0x3b9938 void ri::chain::insert<anim_obj::AnimProp, ri::chain::impl::DefaultGroupId>
void void_ri__chain__insert_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(struct link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ &where, struct link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ &what) {
  link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *prev2;
  
  if ((&where) != (&what)) {
    what.m_prev->m_next = what.m_next;
    what.m_next->m_prev = what.m_prev;
    what.m_next = (&where);
    prev2 = where.m_prev;
    what.m_prev = prev2;
    prev2->m_next = (&what);
    what.m_next->m_prev = (&what);
  }
  return;
}

// 0x3b9a38 void ri::chain::unlink<anim_obj::AnimProp, ri::chain::impl::DefaultGroupId>
void void_ri__chain__unlink_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(struct link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ &what) {
  what.m_prev->m_next = what.m_next;
  what.m_next->m_prev = what.m_prev;
  what.m_prev = (&what);
  what.m_next = (&what);
  return;
}

// 0x3bb530 void ri::chain::unlink<lighting_env::Sample, ri::chain::impl::DefaultGroupId>
void void_ri__chain__unlink_lighting_env__Sample__ri__chain__impl__DefaultGroupId_(struct link_lighting_env__Sample_ri__chain__impl__DefaultGroupId_ &what) {
  what.m_prev->m_next = what.m_next;
  what.m_next->m_prev = what.m_prev;
  what.m_prev = (&what);
  what.m_next = (&what);
  return;
}

// 0x3bb558 void ri::chain::insert<lighting_env::Sample, ri::chain::impl::DefaultGroupId>
void void_ri__chain__insert_lighting_env__Sample__ri__chain__impl__DefaultGroupId_(struct link_lighting_env__Sample_ri__chain__impl__DefaultGroupId_ &where, struct link_lighting_env__Sample_ri__chain__impl__DefaultGroupId_ &what) {
  link_lighting_env__Sample_ri__chain__impl__DefaultGroupId_ *prev2;
  
  if ((&where) != (&what)) {
    what.m_prev->m_next = what.m_next;
    what.m_next->m_prev = what.m_prev;
    what.m_next = (&where);
    prev2 = where.m_prev;
    what.m_prev = prev2;
    prev2->m_next = (&what);
    what.m_next->m_prev = (&what);
  }
  return;
}

// 0x3c98c0 void ri::chain::insert<ITimeFrame, ri::chain::impl::DefaultGroupId>
void void_ri__chain__insert_ITimeFrame__ri__chain__impl__DefaultGroupId_(struct link_ITimeFrame_ri__chain__impl__DefaultGroupId_ &where, struct link_ITimeFrame_ri__chain__impl__DefaultGroupId_ &what) {
  link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *prev2;
  
  if ((&where) != (&what)) {
    what.m_prev->m_next = what.m_next;
    what.m_next->m_prev = what.m_prev;
    what.m_next = (&where);
    prev2 = where.m_prev;
    what.m_prev = prev2;
    prev2->m_next = (&what);
    what.m_next->m_prev = (&what);
  }
  return;
}

