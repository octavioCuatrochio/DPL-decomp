// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Ai/Dev/Ai/Character/Investigate/AICharacterInvestigate.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Character/Investigate/AICharacterInvestigate.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include "vu0_math.h"

// 0x312a90 AI::Character::Investigate::calculateWanderPosition
struct MAv4 AI__Character__Investigate__calculateWanderPosition(struct MAv4 &interestPosition, struct HamsterRandomClass &hamsterRandom) {
	// locals in the PS2 build (incl. inlined callees):
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	// angle = random [0,1) * 2pi (inlined HamsterRandomClass::asUint32 scaled by 2^-32)
	float angle = (float)fuz_inline::hamster_uint32(hamsterRandom) * 2.3283064e-10f * 6.2831855f;
	float sinAngle = vu0_sin(angle);  // vcallms 0x478
	float cosAngle = vu0_cos(angle);  // vcallms 0x530
	float scale = (float)fuz_inline::hamster_uint32(hamsterRandom) * 2.3283064e-10f;
	scale = scale + scale + 1.0f;
	float dx = scale * sinAngle;
	float dz = scale * cosAngle;
	MAv4 result;
	AP_F4(result.m_Vector)[0] = AP_F4(interestPosition.m_Vector)[0] + dx;
	AP_F4(result.m_Vector)[1] = AP_F4(interestPosition.m_Vector)[1] + 0.0f;
	AP_F4(result.m_Vector)[2] = AP_F4(interestPosition.m_Vector)[2] + dz;
	AP_F4(result.m_Vector)[3] = AP_F4(interestPosition.m_Vector)[3] + 0.0f;
	return AP_VEC<MAv4>(result.m_Vector);
}

// 0x312c40 AI::Character::Investigate::Class::step
void AI__Character__Investigate__Class::step(struct MAv4 &position, float heading, struct MAv4 &interestPosition, struct HamsterRandomClass &hamsterRandom, struct MAv4 &returnPositionChangeDirectionUnit, Enum__8_28228 &returnPositionChangeSpeed, float &returnHeadingChangePerGameStep) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 position2d;
	// struct MAv2 interestPosition2d;
	// struct MAv2 toInterestDirection;
	// float toInterestDistanceSquared;
	// float toInterestDistance;
	// float reciprocalToInterestDistance;
	// struct MAv2 toInterestDirectionUnit;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// struct MAv2 result;
	// struct MAv2 wanderPosition2d;
	// struct MAv2 toWanderDirection;
	// float toWanderDistanceSquared;
	// float toWanderDistance;
	// float reciprocalToWanderDistance;
	// struct MAv2 toWanderDirectionUnit;
	// MAreal x;
	// MAreal y;
	// float smallestAngleToIdealHeading;
	AP_SET4(returnPositionChangeDirectionUnit.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
	returnPositionChangeSpeed = none;
	returnHeadingChangePerGameStep = 0.0f;
	MAv2 position2d;
	position2d.m_Vector.v[0] = AP_F4(position.m_Vector)[0];
	position2d.m_Vector.v[1] = AP_F4(position.m_Vector)[2];
	MAv2 interestPosition2d;
	interestPosition2d.m_Vector.v[0] = AP_F4(interestPosition.m_Vector)[0];
	interestPosition2d.m_Vector.v[1] = AP_F4(interestPosition.m_Vector)[2];
	MAv2 toInterestDirection;
	toInterestDirection.m_Vector.v[0] = 0.0f;
	toInterestDirection.m_Vector.v[1] = 0.0f;
	float toInterestDistanceSquared = 0.0f;
	float toInterestDistance = 0.0f;
	float reciprocalToInterestDistance = 0.0f;
	MAv2 toInterestDirectionUnit = AI__directionUnit(position2d, interestPosition2d, toInterestDirection, toInterestDistanceSquared, toInterestDistance, reciprocalToInterestDistance);
	if (toInterestDistance < 3.0f) {
		unsigned int steps = this->m_numberOfStepsLessThanMaximumDistanceUntilWander;
		if (steps != 0) {
			this->m_numberOfStepsLessThanMaximumDistanceUntilWander = steps - 1;
			if (steps - 1 == 0) {
				MAv4 wander = AI__Character__Investigate__calculateWanderPosition(interestPosition, hamsterRandom);
				AP_SET4((this->m_wanderPosition).m_Vector, AP_F4(wander.m_Vector)[0], AP_F4(wander.m_Vector)[1], AP_F4(wander.m_Vector)[2], AP_F4(wander.m_Vector)[3]);
			}
			float angleB = maATan2(toInterestDirectionUnit.m_Vector.v[0], toInterestDirectionUnit.m_Vector.v[1]);
			float smallestAngleToIdealHeading = AI__smallestAngleFromAToB(heading, angleB);
			float sign = 1.0f;
			if (smallestAngleToIdealHeading < 0.0f) sign = -1.0f;
			float absAngle = __builtin_fabsf(smallestAngleToIdealHeading);
			returnHeadingChangePerGameStep = 0.0f;
			if (0.28f < absAngle) {
				returnHeadingChangePerGameStep = sign * 0.07f;
			} else {
				returnHeadingChangePerGameStep = smallestAngleToIdealHeading * 0.25f;
			}
		} else {
			MAv2 wanderPosition2d;
			wanderPosition2d.m_Vector.v[0] = AP_F4((this->m_wanderPosition).m_Vector)[0];
			wanderPosition2d.m_Vector.v[1] = AP_F4((this->m_wanderPosition).m_Vector)[2];
			MAv2 toWanderDirection;
			toWanderDirection.m_Vector.v[0] = 0.0f;
			toWanderDirection.m_Vector.v[1] = 0.0f;
			float toWanderDistanceSquared = 0.0f;
			float toWanderDistance = 0.0f;
			float reciprocalToWanderDistance = 0.0f;
			MAv2 toWanderDirectionUnit = AI__directionUnit(position2d, wanderPosition2d, toWanderDirection, toWanderDistanceSquared, toWanderDistance, reciprocalToWanderDistance);
			if (toWanderDistance < 0.4f) {
				// inlined HamsterRandomClass::asUint32 (unsigned modulo)
				this->m_numberOfStepsLessThanMaximumDistanceUntilWander = fuz_inline::hamster_uint32(hamsterRandom) % 0x78 + 0x1e;
			} else {
				AP_SET4(returnPositionChangeDirectionUnit.m_Vector, toWanderDirectionUnit.m_Vector.v[0], 0.0f, toWanderDirectionUnit.m_Vector.v[1], 0.0f);
				returnPositionChangeSpeed = walk;
			}
		}
		if (this->m_numberOfStepsGreaterThanMaximumDistanceUntilMove == 0) {
			this->m_numberOfStepsGreaterThanMaximumDistanceUntilMove = fuz_inline::hamster_uint32(hamsterRandom) % 0x5a;
		}
	} else if (this->m_numberOfStepsGreaterThanMaximumDistanceUntilMove == 0) {
		AP_SET4(returnPositionChangeDirectionUnit.m_Vector, toInterestDirectionUnit.m_Vector.v[0], 0.0f, toInterestDirectionUnit.m_Vector.v[1], 0.0f);
		if (12.0f < toInterestDistance) {
			returnPositionChangeSpeed = dash;
		} else if (6.0f < toInterestDistance) {
			returnPositionChangeSpeed = run;
		} else {
			returnPositionChangeSpeed = walk;
		}
	} else {
		this->m_numberOfStepsGreaterThanMaximumDistanceUntilMove = this->m_numberOfStepsGreaterThanMaximumDistanceUntilMove - 1;
	}
}

// 0x313058 AI::Character::Investigate::Class::Class
AI__Character__Investigate__Class::AI__Character__Investigate__Class(struct MAv4 &interestPosition, struct HamsterRandomClass &hamsterRandom) {
	auto *interestPosition__p = &interestPosition;
	auto *hamsterRandom__p = &hamsterRandom;
  MAv4 MVar1;
  
  this->m_numberOfStepsLessThanMaximumDistanceUntilWander = 0;
  MVar1 = AI__Character__Investigate__calculateWanderPosition(*interestPosition__p, *hamsterRandom__p);
  AP_F4((this->m_wanderPosition).m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
  AP_F4((this->m_wanderPosition).m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
  AP_F4((this->m_wanderPosition).m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
  AP_F4((this->m_wanderPosition).m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
  this->m_numberOfStepsGreaterThanMaximumDistanceUntilMove = 0;
}

