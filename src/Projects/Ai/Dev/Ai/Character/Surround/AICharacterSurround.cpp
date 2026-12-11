// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Ai/Dev/Ai/Character/Surround/AICharacterSurround.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Character/Surround/AICharacterSurround.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x3155b0 AI::Character::Surround::Class::step
void AI__Character__Surround__Class::step(struct MAv4 &position, struct MAv4 &felonPosition, struct MAv4 &felonSatellitePosition, struct HamsterRandomClass &hamsterRandom, struct MAv4 &returnPositionChangeDirectionUnit, Enum__8_28228 &returnPositionChangeSpeed, bool &returnStrafeAndWeaponDrawn) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 toFelonDirection;
	// float toFelonDistanceSquared;
	// float toFelonDistance;
	// float reciprocalToFelonDistance;
	// struct MAv4 toFelonSatelliteDirection;
	// float toFelonSatelliteDistanceSquared;
	// float toFelonSatelliteDistance;
	// float reciprocalToFelonSatelliteDistance;
	// struct MAv4 toFelonSatelliteDirectionUnit;
	// uint128_t t1;
	// uint128_t t2;
	// struct HamsterRandomClass &hamsterRandom;
  float unit[4] = {0.0f, 0.0f, 1.0f, 0.0f};
  memcpy(&returnPositionChangeDirectionUnit.m_Vector, unit, 16);
  returnPositionChangeSpeed = none;
  returnStrafeAndWeaponDrawn = false;
  MAv4 toFelonDirection;
  memcpy(&toFelonDirection.m_Vector, unit, 16);
  float toFelonDistanceSquared = 0.0f;
  float toFelonDistance = 0.0f;
  float reciprocalToFelonDistance = 0.0f;
  AI__directionUnit(position, felonPosition, toFelonDirection, toFelonDistanceSquared, toFelonDistance, reciprocalToFelonDistance);
  MAv4 toFelonSatelliteDirection;
  memcpy(&toFelonSatelliteDirection.m_Vector, unit, 16);
  float toFelonSatelliteDistanceSquared = 0.0f;
  float toFelonSatelliteDistance = 0.0f;
  float reciprocalToFelonSatelliteDistance = 0.0f;
  MAv4 toFelonSatelliteDirectionUnit = AI__directionUnit(position, felonSatellitePosition, toFelonSatelliteDirection, toFelonSatelliteDistanceSquared, toFelonSatelliteDistance, reciprocalToFelonSatelliteDistance);
  if (m_state == stationary) {
    if (m_stateStationary.m_numberOfStepsLeft != 0) {
      m_stateStationary.m_numberOfStepsLeft = m_stateStationary.m_numberOfStepsLeft - 1;
    }
    memcpy(&returnPositionChangeDirectionUnit.m_Vector, unit, 16);
    returnPositionChangeSpeed = none;
    returnStrafeAndWeaponDrawn = true;
    if (m_stateStationary.m_numberOfStepsLeft == 0) {
      if (2.0f < toFelonSatelliteDistance) {
        m_state = move;
      } else {
        m_state = stationary;
        m_stateStationary.m_numberOfStepsLeft = fuz_inline::hamster_uint32(hamsterRandom) % 0x3c + 10;
      }
    }
  } else {
    returnPositionChangeDirectionUnit = toFelonSatelliteDirectionUnit;
    returnPositionChangeSpeed = dash;
    returnStrafeAndWeaponDrawn = false;
    if (1.0f < toFelonSatelliteDistance) {
      if (toFelonDistance < 10.0f) {
        returnPositionChangeSpeed = strafe;
        returnStrafeAndWeaponDrawn = true;
      } else {
        returnPositionChangeSpeed = dash;
        returnStrafeAndWeaponDrawn = false;
      }
    } else {
      returnPositionChangeSpeed = none;
      returnStrafeAndWeaponDrawn = true;
      m_state = stationary;
      m_stateStationary.m_numberOfStepsLeft = fuz_inline::hamster_uint32(hamsterRandom) % 0x3c + 10;
    }
  }
}

// 0x315868 AI::Character::Surround::Class::Class
AI__Character__Surround__Class::AI__Character__Surround__Class(struct HamsterRandomClass &hamsterRandom) {
	// locals in the PS2 build (incl. inlined callees):
	// struct HamsterRandomClass &hamsterRandom;
  m_state = move;
  m_stateStationary.m_numberOfStepsLeft = fuz_inline::hamster_uint32(hamsterRandom) % 0x3c + 10;
}

