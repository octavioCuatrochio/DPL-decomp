// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Ai/Dev/Ai/Character/Wander/AICharacterWander.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Character/Wander/AICharacterWander.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include "vu0_math.h"

// 0x313098 AI::Character::Wander::calculateMovePosition
struct MAv4 AI__Character__Wander__calculateMovePosition(struct MAv4 &position, struct HamsterRandomClass &hamsterRandom) {
	// locals in the PS2 build (incl. inlined callees):
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	float angle = (float)fuz_inline::hamster_uint32(hamsterRandom) * 2.3283064e-10f * 6.2831855f;
	float sinAngle = vu0_sin(angle);  // vcallms 0x478
	float cosAngle = vu0_cos(angle);  // vcallms 0x530
	float scale = (float)fuz_inline::hamster_uint32(hamsterRandom) * 2.3283064e-10f * 3.0f + 1.0f;
	float dx = scale * sinAngle;
	float dz = scale * cosAngle;
	MAv4 result;
	AP_F4(result.m_Vector)[0] = AP_F4(position.m_Vector)[0] + dx;
	AP_F4(result.m_Vector)[1] = AP_F4(position.m_Vector)[1] + 0.0f;
	AP_F4(result.m_Vector)[2] = AP_F4(position.m_Vector)[2] + dz;
	AP_F4(result.m_Vector)[3] = AP_F4(position.m_Vector)[3] + 0.0f;
	return AP_VEC<MAv4>(result.m_Vector);
}

// 0x313250 AI::Character::Wander::Class::step
void AI__Character__Wander__Class::step(struct MAv4 &position, struct HamsterRandomClass &hamsterRandom, struct MAv4 &returnPositionChangeDirectionUnit, Enum__8_28228 &returnPositionChangeSpeed) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv2 position2d;
	// struct MAv2 movePosition2d;
	// struct MAv2 toMoveDirection;
	// float toMoveDistanceSquared;
	// float toMoveDistance;
	// float reciprocalToMoveDistance;
	// struct MAv2 toMoveDirectionUnit;
	// MAreal result;
	// struct MAv2 result;
	// MAreal x;
	// MAreal y;
	AP_SET4(returnPositionChangeDirectionUnit.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
	returnPositionChangeSpeed = none;
	if (this->m_numberOfStepsUntilMove == 0) {
		MAv2 position2d;
		position2d.m_Vector.v[0] = AP_F4(position.m_Vector)[0];
		position2d.m_Vector.v[1] = AP_F4(position.m_Vector)[2];
		MAv2 movePosition2d;
		movePosition2d.m_Vector.v[0] = AP_F4((this->m_movePosition).m_Vector)[0];
		movePosition2d.m_Vector.v[1] = AP_F4((this->m_movePosition).m_Vector)[2];
		MAv2 toMoveDirection;
		toMoveDirection.m_Vector.v[0] = 0.0f;
		toMoveDirection.m_Vector.v[1] = 0.0f;
		float toMoveDistanceSquared = 0.0f;
		float toMoveDistance = 0.0f;
		float reciprocalToMoveDistance = 0.0f;
		MAv2 toMoveDirectionUnit = AI__directionUnit(position2d, movePosition2d, toMoveDirection, toMoveDistanceSquared, toMoveDistance, reciprocalToMoveDistance);
		if (toMoveDistance < 0.4f) {
			this->m_numberOfStepsUntilMove = fuz_inline::hamster_uint32(hamsterRandom) % 0xf0 + 0x78;
		} else {
			AP_SET4(returnPositionChangeDirectionUnit.m_Vector, toMoveDirectionUnit.m_Vector.v[0], 0.0f, toMoveDirectionUnit.m_Vector.v[1], 0.0f);
			if (12.0f < toMoveDistance) {
				returnPositionChangeSpeed = dash;
			} else if (6.0f < toMoveDistance) {
				returnPositionChangeSpeed = run;
			} else {
				returnPositionChangeSpeed = walk;
			}
		}
	} else {
		unsigned int steps = this->m_numberOfStepsUntilMove - 1;
		this->m_numberOfStepsUntilMove = steps;
		if (steps == 0) {
			MAv4 move = AI__Character__Wander__calculateMovePosition(position, hamsterRandom);
			AP_SET4((this->m_movePosition).m_Vector, AP_F4(move.m_Vector)[0], AP_F4(move.m_Vector)[1], AP_F4(move.m_Vector)[2], AP_F4(move.m_Vector)[3]);
		}
	}
}

// 0x313478 AI::Character::Wander::Class::Class
AI__Character__Wander__Class::AI__Character__Wander__Class(struct MAv4 &position, struct HamsterRandomClass &hamsterRandom) {
	auto *position__p = &position;
	auto *hamsterRandom__p = &hamsterRandom;
  MAv4 MVar1;
  
  this->m_numberOfStepsUntilMove = 0;
  MVar1 = AI__Character__Wander__calculateMovePosition(*position__p, *hamsterRandom__p);
  AP_F4((this->m_movePosition).m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
  AP_F4((this->m_movePosition).m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
  AP_F4((this->m_movePosition).m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
  AP_F4((this->m_movePosition).m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
}

