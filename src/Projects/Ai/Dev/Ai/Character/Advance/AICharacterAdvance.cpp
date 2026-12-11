// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Ai/Dev/Ai/Character/Advance/AICharacterAdvance.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Character/Advance/AICharacterAdvance.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include "vu0_math.h"
#include <new>

// 0x3158e0 AI::Character::Advance::JustRight::getStrafeActionDirectionUnit2d
struct MAv2 AI__Character__Advance__JustRight__getStrafeActionDirectionUnit2d(struct MAv2 &toTargetCharacterDirectionUnit2d, struct HamsterRandomClass &hamsterRandom) {
	// locals in the PS2 build (incl. inlined callees):
	// float toTargetCharacterAngle;
	// float result;
	// int128_t vec1;
	// struct MAv2 result;
	float toTargetCharacterAngle = maATan2(toTargetCharacterDirectionUnit2d.m_Vector.v[0], toTargetCharacterDirectionUnit2d.m_Vector.v[1]);
	uint32 random = fuz_inline::hamster_uint32(hamsterRandom);
	float angle = (toTargetCharacterAngle - 0.62831855f) + (float)random * 2.3283064e-10f * 1.2566371f;
	struct MAv2 result;
	result.m_Vector.v[0] = vu0_sin(angle);
	result.m_Vector.v[1] = vu0_cos(angle);
	return result;
}

// 0x315a18 AI::Character::Advance::JustRight::Class::Class
AI__Character__Advance__JustRight__Class::AI__Character__Advance__JustRight__Class(struct MAv2 &toTargetCharacterDirectionUnit2d, struct HamsterRandomClass &hamsterRandom) {
	this->m_action = Enum__45_35589__numberOf;
	this->m_actionNumberOfSteps = 0;
	this->m_strafeTowardsActionDirectionUnit2d = AI__Character__Advance__JustRight__getStrafeActionDirectionUnit2d(toTargetCharacterDirectionUnit2d, hamsterRandom);
	this->m_action = (Enum__45_35589)(fuz_inline::hamster_uint32(hamsterRandom) % 3u);
	this->m_actionNumberOfSteps = fuz_inline::hamster_uint32(hamsterRandom) % 0x5au + 0x1eu;
}

// 0x315b30 AI::Character::Advance::JustRight::Class::step
void AI__Character__Advance__JustRight__Class::step(struct MAv2 &toTargetCharacterDirectionUnit2d, float toTargetCharacterDistance2d, struct HamsterRandomClass &hamsterRandom, struct MAv4 &returnPositionChangeDirectionUnit, Enum__8_28228 &returnPositionChangeSpeed, bool &returnStrafeAndWeaponDrawn) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct HamsterRandomClass &hamsterRandom;
	// MAreal x;
	// MAreal z;
	AP_SET4(returnPositionChangeDirectionUnit.m_Vector, toTargetCharacterDirectionUnit2d.m_Vector.v[0], 0.0f, toTargetCharacterDirectionUnit2d.m_Vector.v[1], 0.0f);
	returnPositionChangeSpeed = none;
	returnStrafeAndWeaponDrawn = true;
	if (this->m_actionNumberOfSteps == 0) {
		this->m_action = (Enum__45_35589)(fuz_inline::hamster_uint32(hamsterRandom) % 3u);
		this->m_actionNumberOfSteps = fuz_inline::hamster_uint32(hamsterRandom) % 0x5au + 0x1eu;
		this->m_strafeTowardsActionDirectionUnit2d = AI__Character__Advance__JustRight__getStrafeActionDirectionUnit2d(toTargetCharacterDirectionUnit2d, hamsterRandom);
	}
	Enum__45_35589 action = this->m_action;
	if (action == Enum__45_35589__strafeTowards) {
		AP_SET4(returnPositionChangeDirectionUnit.m_Vector, this->m_strafeTowardsActionDirectionUnit2d.m_Vector.v[0], 0.0f, this->m_strafeTowardsActionDirectionUnit2d.m_Vector.v[1], 0.0f);
		returnPositionChangeSpeed = strafe;
		returnStrafeAndWeaponDrawn = true;
	} else if ((int)action >= 2 && action == Enum__45_35589__dashTowards) {
		AP_SET4(returnPositionChangeDirectionUnit.m_Vector, toTargetCharacterDirectionUnit2d.m_Vector.v[0], 0.0f, toTargetCharacterDirectionUnit2d.m_Vector.v[1], 0.0f);
		if (4.5f < toTargetCharacterDistance2d) {
			returnPositionChangeSpeed = dash;
		} else {
			returnPositionChangeSpeed = none;
			this->m_actionNumberOfSteps = 1;
		}
		returnStrafeAndWeaponDrawn = false;
	} else {
		AP_SET4(returnPositionChangeDirectionUnit.m_Vector, toTargetCharacterDirectionUnit2d.m_Vector.v[0], 0.0f, toTargetCharacterDirectionUnit2d.m_Vector.v[1], 0.0f);
		returnPositionChangeSpeed = none;
		returnStrafeAndWeaponDrawn = true;
	}
	this->m_actionNumberOfSteps = this->m_actionNumberOfSteps - 1;
}

// 0x315d90 AI::Character::Advance::getDistanceState
Enum__45_35588 AI__Character__Advance__getDistanceState(struct MAv4 &characterPosition, struct MAv4 &targetCharacterPosition, struct MAv2 &returnToTargetCharacterDirectionUnit2d, float &returnToTargetCharacterDistance2d) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 characterPosition2d;
	// struct MAv2 targetCharacterPosition2d;
	// struct MAv2 toTargetCharacterDirection2d;
	// float toTargetCharacterDistanceSquared2d;
	// float reciprocalToTargetCharacterDistance2d;
	// MAreal result;
	// struct MAv2 result;
	struct MAv2 characterPosition2d;
	characterPosition2d.m_Vector.v[0] = AP_F4(characterPosition.m_Vector)[0];
	characterPosition2d.m_Vector.v[1] = AP_F4(characterPosition.m_Vector)[2];
	struct MAv2 targetCharacterPosition2d;
	targetCharacterPosition2d.m_Vector.v[0] = AP_F4(targetCharacterPosition.m_Vector)[0];
	targetCharacterPosition2d.m_Vector.v[1] = AP_F4(targetCharacterPosition.m_Vector)[2];
	struct MAv2 toTargetCharacterDirection2d;
	toTargetCharacterDirection2d.m_Vector.v[0] = 0.0f;
	toTargetCharacterDirection2d.m_Vector.v[1] = 0.0f;
	float toTargetCharacterDistanceSquared2d = 0.0f;
	float reciprocalToTargetCharacterDistance2d = 0.0f;
	returnToTargetCharacterDirectionUnit2d = AI__directionUnit(characterPosition2d, targetCharacterPosition2d, toTargetCharacterDirection2d, toTargetCharacterDistanceSquared2d, returnToTargetCharacterDistance2d, reciprocalToTargetCharacterDistance2d);
	// asm: 15.0 < d -> tooFar; else 0.5 < d -> justRight; else tooClose (NaN gives tooClose)
	if (15.0f < returnToTargetCharacterDistance2d) {
		return tooFar;
	}
	if (0.5f < returnToTargetCharacterDistance2d) {
		return justRight;
	}
	return tooClose;
}

// 0x315ea8 AI::Character::Advance::Class::Class
AI__Character__Advance__Class::AI__Character__Advance__Class(struct MAv4 &characterPosition, struct MAv4 &targetCharacterPosition, struct HamsterRandomClass &hamsterRandom) {
	// members: m_distanceState, m_tooClose (TooClose::Class::Class runs), m_justRight, m_tooFar
	this->m_distanceState = Enum__45_35588__numberOf;
	struct MAv2 diff;
	diff.m_Vector.v[0] = AP_F4(targetCharacterPosition.m_Vector)[0] - AP_F4(characterPosition.m_Vector)[0];
	diff.m_Vector.v[1] = AP_F4(targetCharacterPosition.m_Vector)[2] - AP_F4(characterPosition.m_Vector)[2];
	new (&this->m_justRight) AI__Character__Advance__JustRight__Class(diff, hamsterRandom);
	AI__Character__TooFar__Class tooFarCopy = this->m_tooFar;
	this->m_tooFar = tooFarCopy;
	struct MAv2 toTargetCharacterDirectionUnit2d;
	toTargetCharacterDirectionUnit2d.m_Vector.v[0] = 0.0f;
	toTargetCharacterDirectionUnit2d.m_Vector.v[1] = 1.0f;
	float toTargetCharacterDistance2d = 0.0f;
	Enum__45_35588 state = AI__Character__Advance__getDistanceState(characterPosition, targetCharacterPosition, toTargetCharacterDirectionUnit2d, toTargetCharacterDistance2d);
	this->m_distanceState = state;
	if (state != justRight) {
		if ((int)state < 2) {
			if (state == tooClose) {
				AI__Character__TooClose__Class tooCloseTemp;
				this->m_tooClose.m_numberOfStepsUntilRetreat = tooCloseTemp.m_numberOfStepsUntilRetreat;
				return;
			}
		} else if (state == tooFar) {
			return;
		}
	}
	AI__Character__Advance__JustRight__Class justRightTemp(toTargetCharacterDirectionUnit2d, hamsterRandom);
	this->m_justRight = justRightTemp;
}

// 0x316040 AI::Character::Advance::Class::step
void AI__Character__Advance__Class::step(struct MAv4 &characterPosition, struct HamsterRandomClass &hamsterRandom, struct MAv4 &targetCharacterPosition, struct MAv4 &returnPositionChangeDirectionUnit, Enum__8_28228 &returnPositionChangeSpeed, bool &returnStrafeAndWeaponDrawn, bool &returnMelee) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 toTargetCharacterDirectionUnit2d;
	// float toTargetCharacterDistance2d;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv2 result;
	AP_SET4(returnPositionChangeDirectionUnit.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	returnPositionChangeSpeed = none;
	returnStrafeAndWeaponDrawn = true;
	returnMelee = false;
	struct MAv2 toTargetCharacterDirectionUnit2d;
	toTargetCharacterDirectionUnit2d.m_Vector.v[0] = 0.0f;
	toTargetCharacterDirectionUnit2d.m_Vector.v[1] = 1.0f;
	float toTargetCharacterDistance2d = 0.0f;
	Enum__45_35588 oldState = this->m_distanceState;
	Enum__45_35588 newState = AI__Character__Advance__getDistanceState(characterPosition, targetCharacterPosition, toTargetCharacterDirectionUnit2d, toTargetCharacterDistance2d);
	this->m_distanceState = newState;
	if (oldState != newState) {
		bool reinitJustRight = true;
		if (newState != justRight) {
			if ((int)newState < 2) {
				if (newState == tooClose) {
					AI__Character__TooClose__Class tooCloseTemp;
					this->m_tooClose.m_numberOfStepsUntilRetreat = tooCloseTemp.m_numberOfStepsUntilRetreat;
					reinitJustRight = false;
				}
			} else if (newState == tooFar) {
				reinitJustRight = false;
			}
		}
		if (reinitJustRight) {
			AI__Character__Advance__JustRight__Class justRightTemp(toTargetCharacterDirectionUnit2d, hamsterRandom);
			this->m_justRight = justRightTemp;
		}
	}
	Enum__45_35588 state = this->m_distanceState;
	if (state != justRight) {
		if ((int)state < 2) {
			if (state == tooClose) {
				this->m_tooClose.step(toTargetCharacterDirectionUnit2d, returnPositionChangeDirectionUnit, returnPositionChangeSpeed, returnStrafeAndWeaponDrawn, returnMelee);
				return;
			}
		} else if (state == tooFar) {
			this->m_tooFar.step(toTargetCharacterDirectionUnit2d, returnPositionChangeDirectionUnit);
			returnPositionChangeSpeed = dash;
			returnStrafeAndWeaponDrawn = false;
			returnMelee = false;
			return;
		}
	}
	this->m_justRight.step(toTargetCharacterDirectionUnit2d, toTargetCharacterDistance2d, hamsterRandom, returnPositionChangeDirectionUnit, returnPositionChangeSpeed, returnStrafeAndWeaponDrawn);
	returnMelee = false;
}

