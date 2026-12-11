// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_CHARACTER_GETINTOVEHICLE_AICHARACTERGETINTOVEHICLE_H
#define PROJECTS_AI_DEV_AI_CHARACTER_GETINTOVEHICLE_AICHARACTERGETINTOVEHICLE_H

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	translate = 0,
	headToDoor = 1,
	enter = 2,
	numberOf = 3
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	Enum m_state;
	unsigned int m_directToDoorCount;
	
public:
	Class& operator=();
	Class();
	Class();
	Enum state();
	unsigned int directToDoorCount();
	void step();
};

void AI::Character::GetInToVehicle::wedge(MAv2 &position, float gradient, Enum &returnRelativeToLineA, Enum &returnRelativeToLineB, Enum &returnRelativeToXAxis, Enum &returnRelativeToZAxis, Enum &returnOctant);
float AI::Character::GetInToVehicle::distanceFromBox(MAv2 &position, MAv2 &halfSize);
bool AI::Character::GetInToVehicle::intersects(MAv2 &positionA, MAv2 &positionB, MAv2 &size);
Enum AI::Character::GetInToVehicle::Line::fromExtremityPoint(Enum extremityPoint);
void AI::Character::GetInToVehicle::region(MAv2 &position, MAv2 &halfSize, Enum &returnXRegion, Enum &returnZRegion);
void AI::Character::GetInToVehicle::translate(MAv4 &targetPosition, MAv4 &position, float heading, MAv4 &returnPositionChangeDirectionUnit, Enum &returnPositionChangeSpeed, float &returnHeadingChangePerGameStep);

#endif // PROJECTS_AI_DEV_AI_CHARACTER_GETINTOVEHICLE_AICHARACTERGETINTOVEHICLE_H
