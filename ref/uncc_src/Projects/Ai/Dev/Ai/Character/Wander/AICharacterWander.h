// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_CHARACTER_WANDER_AICHARACTERWANDER_H
#define PROJECTS_AI_DEV_AI_CHARACTER_WANDER_AICHARACTERWANDER_H

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	unsigned int m_numberOfStepsUntilMove;
	MAv4 m_movePosition;
	
public:
	Class& operator=();
	Class();
	Class();
	void step();
	unsigned int numberOfStepsUntilMove();
	MAv4& movePosition();
};

MAv4 AI::Character::Wander::calculateMovePosition(MAv4 &position, HamsterRandomClass &hamsterRandom);

#endif // PROJECTS_AI_DEV_AI_CHARACTER_WANDER_AICHARACTERWANDER_H
