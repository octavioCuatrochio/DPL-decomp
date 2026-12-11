// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_CHARACTER_SURROUND_AICHARACTERSURROUND_H
#define PROJECTS_AI_DEV_AI_CHARACTER_SURROUND_AICHARACTERSURROUND_H

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	move = 0,
	stationary = 1,
	numberOf = 2
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	unsigned int m_numberOfStepsLeft;
	
public:
	Class& operator=();
	Class();
private:
	Class();
public:
	unsigned int numberOfStepsLeft();
private:
	void step();
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	Enum m_state;
	Class m_stateMove;
	Class m_stateStationary;
	
public:
	Class& operator=();
	Class();
	Class();
	Enum state();
	Class& stateMove();
	Class& stateStationary();
	void step();
};

unsigned int AI::Character::Surround::State::Stationary::getNumberOfStepsLeft(HamsterRandomClass &hamsterRandom);

#endif // PROJECTS_AI_DEV_AI_CHARACTER_SURROUND_AICHARACTERSURROUND_H
