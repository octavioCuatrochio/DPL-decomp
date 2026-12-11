// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_CHARACTER_WEAPONBURST_AICHARACTERWEAPONBURST_H
#define PROJECTS_AI_DEV_AI_CHARACTER_WEAPONBURST_AICHARACTERWEAPONBURST_H

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	unsigned int m_numberOfStepsUntilShoot;
	int m_numberOfShotsLeft;
	
public:
	Class& operator=();
	Class();
private:
	Class();
	void step();
public:
	unsigned int numberOfStepsUntilShoot();
	unsigned int numberOfShotsLeft();
};

unsigned int AI::Character::WeaponBurst::generateNumberOfStepsUntilShoot(unsigned int minimumNumberOfStepsUntilShoot, unsigned int numberOfStepsUntilShootRange, HamsterRandomClass &hamsterRandom);
int AI::Character::WeaponBurst::generateNumberOfShotsLeft(int minimumNumberOfShotsLeft, int numberOfShotsLeftRange, HamsterRandomClass &hamsterRandom);

#endif // PROJECTS_AI_DEV_AI_CHARACTER_WEAPONBURST_AICHARACTERWEAPONBURST_H
