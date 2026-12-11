// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Wipes/crash_wipe.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Wipes/crash_wipe.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c4838 wipe::crashwipe::~crashwipe
wipe__crashwipe::~wipe__crashwipe() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  bool bVar1;
  
  bVar1 = 1.0f <= g_TutSimSpeed;

  if (bVar1) {
    speed__SetMasterSpeedMultiplier(1.0f);
  }

  return;
}

// 0x3c48b0 wipe::crashwipe::Step
bool wipe__crashwipe::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float scale;
  float scale;
  
  scale = this->m_alpha - 0.0058333334f / this->m_scale;
  this->m_alpha = scale;
  if (scale < 0.0f) {
    this->m_alpha = 0.0f;
  }
  scale = this->m_EffectTime + 0.008333334f / this->m_scale;
  this->m_EffectTime = scale;
  if (scale < 0.5f) {
    scale = (scale + scale) * 0.6f + 0.1f;
  }
  else {
    scale = (scale - 0.5f) * 0.7692308f * 0.3f + 0.7f;
  }
  this->m_Speed = scale;
  if (1.0f <= g_TutSimSpeed) {
    speed__SetMasterSpeedMultiplier(this->m_Speed);
    scale = this->m_EffectTime;
  }
  else {
    scale = this->m_EffectTime;
  }
  return scale < 1.8f;
}

// 0x3c49e8 wipe::crashwipe::Draw
void wipe__crashwipe::Draw(struct WipeDrawHelper &helper) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal w;
	// uint128_t t1;
	// uint128_t t2;
  MAv4ref colour;
  // white block, alpha = m_alpha
  AP_SET4(colour.m_Vector, 1.0f, 1.0f, 1.0f, this->m_alpha);
  helper.DrawColouredBlock(0.0f, 0.0f, 1.0f, 1.0f, colour, true);
}

