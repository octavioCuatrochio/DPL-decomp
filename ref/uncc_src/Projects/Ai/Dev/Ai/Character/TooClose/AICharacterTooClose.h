// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_CHARACTER_TOOCLOSE_AICHARACTERTOOCLOSE_H
#define PROJECTS_AI_DEV_AI_CHARACTER_TOOCLOSE_AICHARACTERTOOCLOSE_H

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	unsigned int m_numberOfStepsUntilRetreat;
	
public:
	Class& operator=();
	Class();
private:
	Class();
public:
	unsigned int numberOfStepsUntilRetreat();
private:
	void step();
};

#endif // PROJECTS_AI_DEV_AI_CHARACTER_TOOCLOSE_AICHARACTERTOOCLOSE_H
