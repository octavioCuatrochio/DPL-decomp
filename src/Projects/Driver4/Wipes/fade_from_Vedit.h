// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Wipes/fade_from_Vedit.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Wipes/fade_from_Vedit.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39ecf8 wipe::fade_from_vedit::~fade_from_vedit
wipe__fade_from_vedit::~wipe__fade_from_vedit() {
	// empty in original
}

// 0x39ed28 wipe::fade_from_vedit::Step
bool wipe__fade_from_vedit::Step() {
  float fVar1;
  
  if (_13fromveditwipe_bPendingGameRunning) {
    return true;
  }
  fVar1 = this->m_alpha - 0.008333334f / this->m_duration;
  this->m_alpha = fVar1;
  return 0.0f < fVar1;
}

// 0x39ed78 wipe::fade_from_vedit::Draw
void wipe__fade_from_vedit::Draw(struct WipeDrawHelper &helper) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal w;
	// uint128_t t1;
	// uint128_t t2;
	// black block, alpha = m_alpha
	MAv4ref colour;
	AP_SET4(colour.m_Vector, 0.0f, 0.0f, 0.0f, this->m_alpha);
	helper.DrawColouredBlock(0.0f, 0.0f, 1.0f, 1.0f, colour, false);
}

