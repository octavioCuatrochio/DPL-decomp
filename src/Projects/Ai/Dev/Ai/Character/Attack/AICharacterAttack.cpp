// STATUS: PORTED (std::accumulate<unsigned int*,int> 0x3da480 has no PC definition: inlined as attack_accumulate)
// bucket: manual   PS2 file: Projects/Ai/Dev/Ai/Character/Attack/AICharacterAttack.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Character/Attack/AICharacterAttack.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include "fuz_inline.h"

// std::accumulate<unsigned int *, int> (0x3da480, an STL template instance with no PC definition): same loop here.
static int attack_accumulate(unsigned int *first, unsigned int *last, int init) {
	for (; first != last; ++first)
		init = (int)((unsigned int)init + *first);
	return init;
}

// 0x3134b0 AI::Character::Attack::JustRight::getActionNumberOfSteps
unsigned int AI__Character__Attack__JustRight__getActionNumberOfSteps(Enum__45_35623 action, struct HamsterRandomClass &hamsterRandom) {
	// HamsterRandomClass::asUint32 inlined; divu
	if (action == strafeAway)
		return fuz_inline::hamster_uint32(hamsterRandom) % 0x1eu + 0xf;
	if (action == crouch)
		return fuz_inline::hamster_uint32(hamsterRandom) % 0x5au + 0x5a;
	return fuz_inline::hamster_uint32(hamsterRandom) % 0x5au + 0x1e;
}

// 0x313608 AI::Character::Attack::JustRight::getAction
Enum__45_35623 AI__Character__Attack__JustRight__getAction(struct HamsterRandomClass &hamsterRandom) {
	// Hand-written from the asm (0x313608).
	if (AI__Character__Attack__JustRight__getAction__totalWeight__guard == 0) {
		AI__Character__Attack__JustRight__getAction__totalWeight = (unsigned int)attack_accumulate(
			AI__Character__Attack__JustRight__getAction__weightArray, AI__Character__Attack__JustRight__getAction__weightArray + 5, 0);
		AI__Character__Attack__JustRight__getAction__totalWeight__guard = 1;
	}
	uint32 r = fuz_inline::hamster_uint32(hamsterRandom);
	uint32 totalWeight = AI__Character__Attack__JustRight__getAction__totalWeight;
	uint32 index = totalWeight != 0 ? r % totalWeight : r;   // divu: no trap on zero (HI = dividend)
	for (unsigned int actionIndex = 0; actionIndex < 5; actionIndex++) {
		unsigned int weight = AI__Character__Attack__JustRight__getAction__weightArray[actionIndex];
		if (index < weight)
			return (Enum__45_35623)actionIndex;
		index -= weight;
	}
	return (Enum__45_35623)0;
}

// 0x313710 AI::Character::Attack::JustRight::getStrafeActionDirectionUnit2d
struct MAv2 AI__Character__Attack__JustRight__getStrafeActionDirectionUnit2d(struct MAv2 &toAttackeeCharacterDirectionUnit2d, struct HamsterRandomClass &hamsterRandom) {
	// Hand-written from the asm (0x313710).
	float toAttackeeCharacterAngle = maATan2(toAttackeeCharacterDirectionUnit2d.m_Vector.v[0], toAttackeeCharacterDirectionUnit2d.m_Vector.v[1]);
	float r = (float)fuz_inline::hamster_uint32(hamsterRandom) * BITCAST(float, 0x2f800000u);   // / 2^32
	float angle = (toAttackeeCharacterAngle - BITCAST(float, 0x3fdd2b0bu)) + r * BITCAST(float, 0x405d2b0bu);
	struct MAv2 result;
	result.m_Vector.v[0] = vu0_sin(angle);   // vcallms 0x478
	result.m_Vector.v[1] = vu0_cos(angle);   // vcallms 0x530
	return result;
}

// 0x313848 AI::Character::Attack::JustRight::Class::step
void AI__Character__Attack__JustRight__Class::step(struct MAv2 &toAttackeeCharacterDirectionUnit2d, float toAttackeeCharacterDistance2d, struct HamsterRandomClass &hamsterRandom, struct MAv4 &returnPositionChangeDirectionUnit, Enum__8_28228 &returnPositionChangeSpeed, bool &returnStrafeAndWeaponDrawn, bool &returnCrouch, bool &returnCowerIfCrouched) {
	// Hand-written from the asm (0x313848). Speed: 0 none, 1 strafe, 4 dash.
	const float dx = toAttackeeCharacterDirectionUnit2d.m_Vector.v[0], dz = toAttackeeCharacterDirectionUnit2d.m_Vector.v[1];
	AP_SET4(returnPositionChangeDirectionUnit.m_Vector, dx, 0.0f, dz, 0.0f);
	returnPositionChangeSpeed = (Enum__8_28228)0;
	returnStrafeAndWeaponDrawn = true;
	returnCrouch = false;
	returnCowerIfCrouched = false;
	if (this->m_actionNumberOfSteps == 0) {
		Enum__45_35623 action = AI__Character__Attack__JustRight__getAction(hamsterRandom);
		this->m_action = action;
		this->m_actionNumberOfSteps = AI__Character__Attack__JustRight__getActionNumberOfSteps(action, hamsterRandom);
		this->m_strafeTowardsActionDirectionUnit2d = AI__Character__Attack__JustRight__getStrafeActionDirectionUnit2d(toAttackeeCharacterDirectionUnit2d, hamsterRandom);
		this->m_crouchActionCower = (int)fuz_inline::hamster_uint32(hamsterRandom) < 0;
	}
	switch ((int)this->m_action) {
	case strafeTowards:
		AP_SET4(returnPositionChangeDirectionUnit.m_Vector, this->m_strafeTowardsActionDirectionUnit2d.m_Vector.v[0], 0.0f,
			this->m_strafeTowardsActionDirectionUnit2d.m_Vector.v[1], 0.0f);
		returnPositionChangeSpeed = (Enum__8_28228)1;
		returnStrafeAndWeaponDrawn = true;
		break;
	case strafeAway:
		AP_SET4(returnPositionChangeDirectionUnit.m_Vector, -toAttackeeCharacterDirectionUnit2d.m_Vector.v[0], 0.0f,
			-toAttackeeCharacterDirectionUnit2d.m_Vector.v[1], 0.0f);
		returnPositionChangeSpeed = (Enum__8_28228)1;
		returnStrafeAndWeaponDrawn = true;
		break;
	case crouch:
		AP_SET4(returnPositionChangeDirectionUnit.m_Vector, toAttackeeCharacterDirectionUnit2d.m_Vector.v[0], 0.0f,
			toAttackeeCharacterDirectionUnit2d.m_Vector.v[1], 0.0f);
		returnPositionChangeSpeed = (Enum__8_28228)0;
		returnStrafeAndWeaponDrawn = true;
		returnCrouch = true;
		returnCowerIfCrouched = this->m_crouchActionCower;
		this->m_actionNumberOfSteps = this->m_actionNumberOfSteps - 1;
		return;
	case dashTowards:
		AP_SET4(returnPositionChangeDirectionUnit.m_Vector, toAttackeeCharacterDirectionUnit2d.m_Vector.v[0], 0.0f,
			toAttackeeCharacterDirectionUnit2d.m_Vector.v[1], 0.0f);
		if (5.0f < toAttackeeCharacterDistance2d) {
			returnPositionChangeSpeed = (Enum__8_28228)4;
		} else {
			returnPositionChangeSpeed = (Enum__8_28228)0;
			this->m_actionNumberOfSteps = 1;
		}
		returnStrafeAndWeaponDrawn = false;
		break;
	default:   // standStill, numberOf and out-of-range (jump table 0x44d5f0 / bound check)
		AP_SET4(returnPositionChangeDirectionUnit.m_Vector, toAttackeeCharacterDirectionUnit2d.m_Vector.v[0], 0.0f,
			toAttackeeCharacterDirectionUnit2d.m_Vector.v[1], 0.0f);
		returnPositionChangeSpeed = (Enum__8_28228)0;
		returnStrafeAndWeaponDrawn = true;
		break;
	}
	returnCrouch = false;
	returnCowerIfCrouched = false;
	this->m_actionNumberOfSteps = this->m_actionNumberOfSteps - 1;
}

// 0x313b08 AI::Character::Attack::getDistanceState
Enum__45_35588 AI__Character__Attack__getDistanceState(struct MAv4 &characterPosition, struct MAv4 &attackeeCharacterPosition, struct MAv2 &returnToAttackeeCharacterDirectionUnit2d, float &returnToAttackeeCharacterDistance2d) {
	// Hand-written from the asm (0x313b08). 0 tooClose, 1 justRight, 2 tooFar.
	struct MAv2 characterPosition2d, attackeeCharacterPosition2d, toAttackeeCharacterDirection2d;
	characterPosition2d.m_Vector.v[0] = AP_F4(characterPosition.m_Vector)[0];
	characterPosition2d.m_Vector.v[1] = AP_F4(characterPosition.m_Vector)[2];
	attackeeCharacterPosition2d.m_Vector.v[0] = AP_F4(attackeeCharacterPosition.m_Vector)[0];
	attackeeCharacterPosition2d.m_Vector.v[1] = AP_F4(attackeeCharacterPosition.m_Vector)[2];
	toAttackeeCharacterDirection2d.m_Vector.v[0] = 0.0f;
	toAttackeeCharacterDirection2d.m_Vector.v[1] = 0.0f;
	float toAttackeeCharacterDistanceSquared2d = 0.0f;
	float reciprocalToAttackeeCharacterDistance2d = 0.0f;
	returnToAttackeeCharacterDirectionUnit2d = AI__directionUnit(characterPosition2d, attackeeCharacterPosition2d,
		toAttackeeCharacterDirection2d, toAttackeeCharacterDistanceSquared2d, returnToAttackeeCharacterDistance2d,
		reciprocalToAttackeeCharacterDistance2d);
	if (15.0f < returnToAttackeeCharacterDistance2d)
		return (Enum__45_35588)2;
	if (1.0f < returnToAttackeeCharacterDistance2d)
		return (Enum__45_35588)1;
	return (Enum__45_35588)0;
}

// The state-entry code the PS2 inlines in the constructor and in step(): tooClose gets a fresh TooClose,
// tooFar keeps its (empty) state, anything else re-initialises JustRight.
static void enterDistanceState(struct AI__Character__Attack__Class &attack, struct MAv2 &toAttackeeCharacterDirectionUnit2d, struct HamsterRandomClass &hamsterRandom) {
	int state = (int)attack.m_distanceState;
	if (state == 0) {
		AI__Character__TooClose__Class tooClose;
		attack.m_tooClose = tooClose;
	} else if (state == 2) {
		// copy of m_tooFar onto itself: no effect
	} else {
		struct AI__Character__Attack__JustRight__Class justRight;
		justRight.m_actionNumberOfSteps = 0;
		justRight.m_action = (Enum__45_35623)5;
		justRight.m_strafeTowardsActionDirectionUnit2d = AI__Character__Attack__JustRight__getStrafeActionDirectionUnit2d(toAttackeeCharacterDirectionUnit2d, hamsterRandom);
		justRight.m_crouchActionCower = (int)fuz_inline::hamster_uint32(hamsterRandom) < 0;
		Enum__45_35623 action = AI__Character__Attack__JustRight__getAction(hamsterRandom);
		justRight.m_action = action;
		justRight.m_actionNumberOfSteps = AI__Character__Attack__JustRight__getActionNumberOfSteps(action, hamsterRandom);
		attack.m_justRight = justRight;
	}
}

// 0x313c20 AI::Character::Attack::Class::Class
AI__Character__Attack__Class::AI__Character__Attack__Class(struct MAv4 &characterPosition, struct MAv4 &attackeeCharacterPosition, unsigned int minimumNumberOfStepsUntilWeaponBurst, unsigned int numberOfStepsUntilWeaponBurstRange, int weaponBurstMinimumNumberOfShotsLeft, int weaponBurstNumberOfShotsLeftRange, struct HamsterRandomClass &hamsterRandom)
	: m_numberOfStepsUntilWeaponBurst(numberOfStepsUntilWeaponBurstRange == 0 ? minimumNumberOfStepsUntilWeaponBurst
		: minimumNumberOfStepsUntilWeaponBurst + fuz_inline::hamster_uint32(hamsterRandom) % numberOfStepsUntilWeaponBurstRange),
	  m_weaponBurst(weaponBurstMinimumNumberOfShotsLeft, weaponBurstNumberOfShotsLeftRange, hamsterRandom),
	  m_distanceState((Enum__45_35588)3),
	  m_tooClose()
{
	// Hand-written from the asm (0x313c20). JustRight's inlined constructor:
	this->m_justRight.m_actionNumberOfSteps = 0;
	this->m_justRight.m_action = (Enum__45_35623)5;
	struct MAv2 toAttackee2d;
	toAttackee2d.m_Vector.v[0] = AP_F4(attackeeCharacterPosition.m_Vector)[0] - AP_F4(characterPosition.m_Vector)[0];
	toAttackee2d.m_Vector.v[1] = AP_F4(attackeeCharacterPosition.m_Vector)[2] - AP_F4(characterPosition.m_Vector)[2];
	this->m_justRight.m_strafeTowardsActionDirectionUnit2d = AI__Character__Attack__JustRight__getStrafeActionDirectionUnit2d(toAttackee2d, hamsterRandom);
	this->m_justRight.m_crouchActionCower = (int)fuz_inline::hamster_uint32(hamsterRandom) < 0;
	Enum__45_35623 action = AI__Character__Attack__JustRight__getAction(hamsterRandom);
	this->m_justRight.m_action = action;
	this->m_justRight.m_actionNumberOfSteps = AI__Character__Attack__JustRight__getActionNumberOfSteps(action, hamsterRandom);
	struct MAv2 toAttackeeCharacterDirectionUnit2d;
	toAttackeeCharacterDirectionUnit2d.m_Vector.v[0] = 0.0f;
	toAttackeeCharacterDirectionUnit2d.m_Vector.v[1] = 1.0f;
	float toAttackeeCharacterDistance2d = 0.0f;
	Enum__45_35588 state = AI__Character__Attack__getDistanceState(characterPosition, attackeeCharacterPosition,
		toAttackeeCharacterDirectionUnit2d, toAttackeeCharacterDistance2d);
	this->m_distanceState = state;
	enterDistanceState(*this, toAttackeeCharacterDirectionUnit2d, hamsterRandom);
}

// 0x313f58 step__Q42AI9Character6Attack5ClassRC4MAv4UiUiUiUiiiRC18HamsterRandomClassT1R4MAv4RQ42AI9Character5Speed4EnumRbN412_
void AI__Character__Attack__Class::step(struct MAv4 &characterPosition, unsigned int minimumNumberOfStepsUntilWeaponBurst, unsigned int numberOfStepsUntilWeaponBurstRange, unsigned int weaponBurstMinimumNumberOfStepsUntilShoot, unsigned int weaponBurstNumberOfStepsUntilShootRange, int weaponBurstMinimumNumberOfShotsLeft, int weaponBurstNumberOfShotsLeftRange, struct HamsterRandomClass &hamsterRandom, struct MAv4 &attackeeCharacterPosition, struct MAv4 &returnPositionChangeDirectionUnit, Enum__8_28228 &returnPositionChangeSpeed, bool &returnStrafeAndWeaponDrawn, bool &returnShootIfWeaponDrawn, bool &returnCrouch, bool &returnCowerIfCrouched, bool &returnMelee) {
	// locals in the PS2 build (incl. inlined callees):
	// struct HamsterRandomClass &hamsterRandom;
	// struct MAv4 &attackeeCharacterPosition;
	// struct MAv4 &returnPositionChangeDirectionUnit;
	// Enum__8_28228 &returnPositionChangeSpeed;
	// bool &returnStrafeAndWeaponDrawn;
	// bool &returnCowerIfCrouched;
	// bool &returnMelee;
	// struct MAv2 toAttackeeCharacterDirectionUnit2d;
	// float toAttackeeCharacterDistance2d;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv2 result;
	// unsigned int minimumNumberOfStepsUntilWeaponBurst;
	// unsigned int numberOfStepsUntilWeaponBurstRange;
	// Hand-written from the asm (0x313f58).
	AP_SET4(returnPositionChangeDirectionUnit.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	returnPositionChangeSpeed = (Enum__8_28228)0;
	returnStrafeAndWeaponDrawn = true;
	returnShootIfWeaponDrawn = false;
	returnCrouch = false;
	returnCowerIfCrouched = false;
	returnMelee = false;
	struct MAv2 toAttackeeCharacterDirectionUnit2d;
	toAttackeeCharacterDirectionUnit2d.m_Vector.v[0] = 0.0f;
	toAttackeeCharacterDirectionUnit2d.m_Vector.v[1] = 1.0f;
	float toAttackeeCharacterDistance2d = 0.0f;
	Enum__45_35588 previousState = this->m_distanceState;
	Enum__45_35588 state = AI__Character__Attack__getDistanceState(characterPosition, attackeeCharacterPosition,
		toAttackeeCharacterDirectionUnit2d, toAttackeeCharacterDistance2d);
	this->m_distanceState = state;
	if (previousState != state)
		enterDistanceState(*this, toAttackeeCharacterDirectionUnit2d, hamsterRandom);
	int current = (int)this->m_distanceState;
	if (current == 0) {
		this->m_tooClose.step(toAttackeeCharacterDirectionUnit2d, returnPositionChangeDirectionUnit, returnPositionChangeSpeed,
			returnStrafeAndWeaponDrawn, returnMelee);
		returnShootIfWeaponDrawn = false;
		returnCrouch = false;
		returnCowerIfCrouched = false;
	} else if (current == 2) {
		this->m_tooFar.step(toAttackeeCharacterDirectionUnit2d, returnPositionChangeDirectionUnit);
		returnPositionChangeSpeed = (Enum__8_28228)4;
		returnStrafeAndWeaponDrawn = false;
		returnShootIfWeaponDrawn = false;
		returnCrouch = false;
		returnCowerIfCrouched = false;
		returnMelee = false;
	} else {
		this->m_justRight.step(toAttackeeCharacterDirectionUnit2d, toAttackeeCharacterDistance2d, hamsterRandom,
			returnPositionChangeDirectionUnit, returnPositionChangeSpeed, returnStrafeAndWeaponDrawn, returnCrouch, returnCowerIfCrouched);
		returnShootIfWeaponDrawn = false;
		returnMelee = false;
	}
	if ((int)this->m_distanceState == 0)
		return;
	if (this->m_weaponBurst.m_numberOfShotsLeft != 0) {
		this->m_weaponBurst.step(weaponBurstMinimumNumberOfStepsUntilShoot, weaponBurstNumberOfStepsUntilShootRange, hamsterRandom, returnShootIfWeaponDrawn);
		return;
	}
	if (this->m_numberOfStepsUntilWeaponBurst != 0) {
		this->m_numberOfStepsUntilWeaponBurst = this->m_numberOfStepsUntilWeaponBurst - 1;
		return;
	}
	AI__Character__WeaponBurst__Class weaponBurst(weaponBurstMinimumNumberOfShotsLeft, weaponBurstNumberOfShotsLeftRange, hamsterRandom);
	this->m_weaponBurst = weaponBurst;
	if (numberOfStepsUntilWeaponBurstRange != 0)
		this->m_numberOfStepsUntilWeaponBurst = minimumNumberOfStepsUntilWeaponBurst + fuz_inline::hamster_uint32(hamsterRandom) % numberOfStepsUntilWeaponBurstRange;
	else
		this->m_numberOfStepsUntilWeaponBurst = minimumNumberOfStepsUntilWeaponBurst;
}

