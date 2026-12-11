// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Ai/Dev/Ai/Character/TooClose/AICharacterTooClose.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Character/TooClose/AICharacterTooClose.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x316398 AI::Character::TooClose::Class::Class
AI__Character__TooClose__Class::AI__Character__TooClose__Class() {
  this->m_numberOfStepsUntilRetreat = 0x1e;
}

// 0x3163a8 AI::Character::TooClose::Class::step
void AI__Character__TooClose__Class::step(struct MAv2 &toCharacterDirectionUnit2d, struct MAv4 &returnPositionChangeDirectionUnit, Enum__8_28228 &returnPositionChangeSpeed, bool &returnStrafeAndWeaponDrawn, bool &returnMelee) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  float fVar1;
  
  if (this->m_numberOfStepsUntilRetreat == 0) {
    fVar1 = (toCharacterDirectionUnit2d.m_Vector).v[1];
    AP_SET4(returnPositionChangeDirectionUnit.m_Vector, -(toCharacterDirectionUnit2d.m_Vector).v[0], 0.0f, -fVar1, 0.0f);
    returnPositionChangeSpeed = strafe;
    returnStrafeAndWeaponDrawn = true;
    returnMelee = false;
    return;
  }
  fVar1 = (toCharacterDirectionUnit2d.m_Vector).v[1];
  AP_SET4(returnPositionChangeDirectionUnit.m_Vector, (toCharacterDirectionUnit2d.m_Vector).v[0], 0.0f, fVar1, 0.0f);
  returnPositionChangeSpeed = dash;
  returnStrafeAndWeaponDrawn = false;
  returnMelee = true;
  this->m_numberOfStepsUntilRetreat = this->m_numberOfStepsUntilRetreat - 1;
  return;
}

