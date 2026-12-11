// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Ai/Dev/Ai/Character/WeaponBurst/AICharacterWeaponBurst.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Character/WeaponBurst/AICharacterWeaponBurst.cpp
#include "dpl.h"

// NOTE (0x316248 / 0x3162d8): HamsterRandomClass::asInt32() is inlined here. It indexes
// m_state[m_index]; on the PS2 a fuzzed (and impossible in-game) m_index outside [0,16]
// makes it read/write adjacent heap. The behaviour tester treats those out-of-bounds
// accesses as a PS2 crash and skips them; every in-range input matches the disassembly.

// 0x316248 AI::Character::WeaponBurst::Class::Class
AI__Character__WeaponBurst__Class::AI__Character__WeaponBurst__Class(int minimumNumberOfShotsLeft, int numberOfShotsLeftRange, struct HamsterRandomClass &hamsterRandom) {
	// locals in the PS2 build (incl. inlined callees):
	// int minimumNumberOfShotsLeft;
	// int numberOfShotsLeftRange;
	// struct HamsterRandomClass &hamsterRandom;
	this->m_numberOfStepsUntilShoot = 0;
	if (numberOfShotsLeftRange != 0) {
		// inlined HamsterRandomClass::asInt32()
		int index = hamsterRandom.m_index != 0 ? hamsterRandom.m_index - 1 : 16;
		hamsterRandom.m_index = index;
		hamsterRandom.m_state[index] = hamsterRandom.m_state[index] + hamsterRandom.m_state[(index + 5) % 17];
		// PS2 uses divu (unsigned modulo) for the range.
		minimumNumberOfShotsLeft = (int)((unsigned int)minimumNumberOfShotsLeft +
			(unsigned int)hamsterRandom.m_state[hamsterRandom.m_index] % (unsigned int)numberOfShotsLeftRange);
	}
	this->m_numberOfShotsLeft = minimumNumberOfShotsLeft;
}

// 0x3162d8 AI::Character::WeaponBurst::Class::step
void AI__Character__WeaponBurst__Class::step(unsigned int minimumNumberOfStepsUntilShoot, unsigned int numberOfStepsUntilShootRange, struct HamsterRandomClass &hamsterRandom, bool &returnShootIfWeaponDrawn) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int minimumNumberOfStepsUntilShoot;
	// unsigned int numberOfStepsUntilShootRange;
	// struct HamsterRandomClass &hamsterRandom;
	returnShootIfWeaponDrawn = false;
	if (this->m_numberOfShotsLeft == 0) {
		return;
	}
	if (this->m_numberOfStepsUntilShoot != 0) {
		this->m_numberOfStepsUntilShoot = this->m_numberOfStepsUntilShoot - 1;
		return;
	}
	this->m_numberOfShotsLeft = this->m_numberOfShotsLeft - 1;
	if (numberOfStepsUntilShootRange != 0) {
		// inlined HamsterRandomClass::asInt32()
		int index = hamsterRandom.m_index != 0 ? hamsterRandom.m_index - 1 : 16;
		hamsterRandom.m_index = index;
		hamsterRandom.m_state[index] = hamsterRandom.m_state[index] + hamsterRandom.m_state[(index + 5) % 17];
		// PS2 uses divu (unsigned modulo) for the range.
		minimumNumberOfStepsUntilShoot = minimumNumberOfStepsUntilShoot +
			hamsterRandom.m_state[hamsterRandom.m_index] % numberOfStepsUntilShootRange;
	}
	this->m_numberOfStepsUntilShoot = minimumNumberOfStepsUntilShoot;
	returnShootIfWeaponDrawn = true;
}
