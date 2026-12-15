// STATUS: PORTED untested: 0x30f420(PS2 crashes on every random input) | untested asm-reviewed line by line 2026-12-12
// bucket: auto   PS2 file: Projects/Ai/Dev/Ai/Road/NormalLane/Junction/AIRoadNormalLaneJunction.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Road/NormalLane/Junction/AIRoadNormalLaneJunction.cpp
#include "dpl.h"

// 0x30f388 AI::Road::NormalLane::Junction::Exit::Class::import
void AI__Road__NormalLane__Junction__Exit__Class::import(unsigned int base, struct AI__Road__NormalLane__Junction__Exit__Class *array, unsigned short *indexArray, struct AI__Road__NormalLane__Class *normalLaneArray) {
	_Q52AI4Road10NormalLane8Junction4Exit_theArray = array;
	_Q52AI4Road10NormalLane8Junction4Exit_theIndexArray = indexArray;
	_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray = normalLaneArray;
	AI__Road__Lane__Junction__Exit__Class::import(base);
}

// 0x30f3c0 AI::Road::NormalLane::Junction::Exit::Class::toExtremity
AIExtremityEnum AI__Road__NormalLane__Junction__Exit__Class::toExtremity() {
	return (AIExtremityEnum)((this->m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner >> 0x19) & AIExtremityEnd);
}

// 0x30f3d0 AI::Road::NormalLane::Junction::Exit::Class::intersectedByIndexArraySize
unsigned char AI__Road__NormalLane__Junction__Exit__Class::intersectedByIndexArraySize() {
	return (unsigned char)this->m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner;
}

// 0x30f3d8 AI::Road::NormalLane::Junction::Exit::Class::rightOfWay
Enum__6_13008 AI__Road__NormalLane__Junction__Exit__Class::rightOfWay() {
	return (Enum__6_13008)((this->m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner >> 0x1a) & Enum__6_13008__NumberOf);
}

// 0x30f3e8 AI::Road::NormalLane::Junction::Exit::Class::corner
Enum__6_13009 AI__Road__NormalLane__Junction__Exit__Class::corner() {
	return (Enum__6_13009)((this->m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner >> 0x1c) & Enum__6_13009__NumberOf);
}

// 0x30f400 AI::Road::NormalLane::Junction::Exit::Class::toNormalLanePtr
struct AI__Road__NormalLane__Class *AI__Road__NormalLane__Junction__Exit__Class::toNormalLanePtr() {
	return _Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_toNormalLaneIndex;
}

// 0x30f420 AI::Road::NormalLane::Junction::Exit::Class::intersectedBy
struct AI__Road__NormalLane__Junction__Exit__Class &AI__Road__NormalLane__Junction__Exit__Class::intersectedBy(unsigned char index) {
	unsigned int flags = this->m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner;
	unsigned short arrayIndex = _Q52AI4Road10NormalLane8Junction4Exit_theIndexArray[(flags >> 8 & 0xffff) + index];
	return _Q52AI4Road10NormalLane8Junction4Exit_theArray[arrayIndex];
}

// 0x30f468 AI::Road::NormalLane::Junction::Exit::Class::position
struct MAv4 AI__Road__NormalLane__Junction__Exit__Class::position(float parameter) {
	unsigned int flags = this->m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner;
	return AI__Road__Lane__Junction__Exit__Class::position(
		parameter,
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_fromNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x18) & AIExtremityEnd),
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_toNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x19) & AIExtremityEnd));
}

// 0x30f4c0 AI::Road::NormalLane::Junction::Exit::Class::position
struct MAv4 AI__Road__NormalLane__Junction__Exit__Class::position(AIExtremityEnum extremity) {
	unsigned int flags = this->m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner;
	return AI__Road__Lane__Junction__Exit__Class::position(
		extremity,
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_fromNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x18) & AIExtremityEnd),
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_toNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x19) & AIExtremityEnd));
}

// 0x30f520 AI::Road::NormalLane::Junction::Exit::Class::tangentDirectionUnit
struct MAv4 AI__Road__NormalLane__Junction__Exit__Class::tangentDirectionUnit(AIExtremityEnum extremity) {
	unsigned int flags = this->m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner;
	return AI__Road__Lane__Junction__Exit__Class::tangentDirectionUnit(
		extremity,
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_fromNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x18) & AIExtremityEnd),
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_toNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x19) & AIExtremityEnd));
}

// 0x30f598 AI::Road::NormalLane::Junction::Exit::Class::coordinateFrame
void AI__Road__NormalLane__Junction__Exit__Class::coordinateFrame(float parameter, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	unsigned int flags = this->m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner;
	AI__Road__Lane__Junction__Exit__Class::coordinateFrame(
		parameter,
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_fromNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x18) & AIExtremityEnd),
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_toNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x19) & AIExtremityEnd),
		returnTangentDirectionUnit, returnNormalDirectionUnit, returnBinormalDirectionUnit);
}

// 0x30f5f8 AI::Road::NormalLane::Junction::Exit::Class::coordinateFrame
void AI__Road__NormalLane__Junction__Exit__Class::coordinateFrame(AIExtremityEnum extremity, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	unsigned int flags = this->m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner;
	AI__Road__Lane__Junction__Exit__Class::coordinateFrame(
		extremity,
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_fromNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x18) & AIExtremityEnd),
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_toNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x19) & AIExtremityEnd),
		returnTangentDirectionUnit, returnNormalDirectionUnit, returnBinormalDirectionUnit);
}

// 0x30f658 AI::Road::NormalLane::Junction::Exit::Class::closestParameter
float AI__Road__NormalLane__Junction__Exit__Class::closestParameter(struct MAv4 &position, float &returnDistanceSquared, struct MAv4 &returnClosestPosition) {
	unsigned int flags = this->m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner;
	return AI__Road__Lane__Junction__Exit__Class::closestParameter(
		position,
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_fromNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x18) & AIExtremityEnd),
		*(AI__Road__Lane__Class *)(_Q52AI4Road10NormalLane8Junction4Exit_theNormalLaneArray + this->m_toNormalLaneIndex),
		(AIExtremityEnum)((flags >> 0x19) & AIExtremityEnd),
		returnDistanceSquared, returnClosestPosition);
}
