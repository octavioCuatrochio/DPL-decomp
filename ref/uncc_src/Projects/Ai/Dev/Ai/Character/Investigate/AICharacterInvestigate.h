// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_CHARACTER_INVESTIGATE_AICHARACTERINVESTIGATE_H
#define PROJECTS_AI_DEV_AI_CHARACTER_INVESTIGATE_AICHARACTERINVESTIGATE_H

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	unsigned int m_numberOfStepsLessThanMaximumDistanceUntilWander;
	MAv4 m_wanderPosition;
	unsigned int m_numberOfStepsGreaterThanMaximumDistanceUntilMove;
	
public:
	Class& operator=();
	Class();
	Class();
	void step();
	unsigned int numberOfStepsLessThanMaximumDistanceUntilWander();
	MAv4& wanderPosition();
	unsigned int numberOfStepsGreaterThanMaximumDistanceUntilMove();
};

MAv4 AI::Character::Investigate::calculateWanderPosition(MAv4 &interestPosition, HamsterRandomClass &hamsterRandom);

#endif // PROJECTS_AI_DEV_AI_CHARACTER_INVESTIGATE_AICHARACTERINVESTIGATE_H
