// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_CHARACTER_ADVANCE_AICHARACTERADVANCE_H
#define PROJECTS_AI_DEV_AI_CHARACTER_ADVANCE_AICHARACTERADVANCE_H

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	standStill = 0,
	strafeTowards = 1,
	dashTowards = 2,
	numberOf = 3
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	unsigned int m_actionNumberOfSteps;
	Enum m_action;
	MAv2 m_strafeTowardsActionDirectionUnit2d;
	
public:
	Class& operator=();
	Class();
private:
	Class();
public:
	unsigned int actionNumberOfSteps();
	Enum action();
	MAv2 strafeTowardsActionDirectionUnit2d();
private:
	void step();
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	Enum m_distanceState;
	Class m_tooClose;
	Class m_justRight;
	Class m_tooFar;
	
public:
	Class& operator=();
	Class();
	Class();
	Enum distanceState();
	Class& tooClose();
	Class& justRight();
	Class& tooFar();
	void step();
};

MAv2 AI::Character::Advance::JustRight::getStrafeActionDirectionUnit2d(MAv2 &toTargetCharacterDirectionUnit2d, HamsterRandomClass &hamsterRandom);
Enum AI::Character::Advance::getDistanceState(MAv4 &characterPosition, MAv4 &targetCharacterPosition, MAv2 &returnToTargetCharacterDirectionUnit2d, float &returnToTargetCharacterDistance2d);
unsigned int AI::Character::Advance::JustRight::getActionNumberOfSteps(HamsterRandomClass &hamsterRandom);
Enum AI::Character::Advance::JustRight::getAction(HamsterRandomClass &hamsterRandom);

#endif // PROJECTS_AI_DEV_AI_CHARACTER_ADVANCE_AICHARACTERADVANCE_H
