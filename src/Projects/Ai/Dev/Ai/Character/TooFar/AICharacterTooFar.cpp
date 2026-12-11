// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Ai/Dev/Ai/Character/TooFar/AICharacterTooFar.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Character/TooFar/AICharacterTooFar.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x316448 AI::Character::TooFar::Class::step
void AI__Character__TooFar__Class::step(struct MAv2 &toCharacterDirectionUnit2d, struct MAv4 &returnPositionChangeDirectionUnit) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  float toCharacterDirectionUnit2d_y;
  
  toCharacterDirectionUnit2d_y = (toCharacterDirectionUnit2d.m_Vector).v[1];
  AP_SET4(returnPositionChangeDirectionUnit.m_Vector, (toCharacterDirectionUnit2d.m_Vector).v[0], 0.0f, toCharacterDirectionUnit2d_y, 0.0f);
  return;
}

