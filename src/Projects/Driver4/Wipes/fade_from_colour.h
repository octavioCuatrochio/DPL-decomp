// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Wipes/fade_from_colour.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Wipes/fade_from_colour.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39d788 wipe::fade_from_colour::~fade_from_colour
wipe__fade_from_colour::~wipe__fade_from_colour() {
	// empty in original
}

// 0x39d7b8 wipe::fade_from_colour::Step
bool wipe__fade_from_colour::Step() {
  float fVar1;
  
  fVar1 = AP_F4((this->m_colour).m_Vector)[3] - 0.008333334f / this->m_duration;
  AP_F4((this->m_colour).m_Vector)[3] = fVar1;
  return 0.0f < fVar1;
}

// 0x39d7f8 wipe::fade_from_colour::Draw
void wipe__fade_from_colour::Draw(struct WipeDrawHelper &helper) {
	auto *helper__p = &helper;
  ((WipeDrawHelper *)(helper__p))->WipeDrawHelper::DrawColouredBlock(0.0f, 0.0f, 1.0f, 1.0f, AP_VEC<MAv4ref>(*&(this->m_colour).m_Vector), this->m_bAdditive);
  return;
}

