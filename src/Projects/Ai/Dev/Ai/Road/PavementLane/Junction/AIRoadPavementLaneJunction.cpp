// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Ai/Dev/Ai/Road/PavementLane/Junction/AIRoadPavementLaneJunction.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Road/PavementLane/Junction/AIRoadPavementLaneJunction.cpp
#include "dpl.h"

// 0x30f908 AI::Road::PavementLane::Junction::Exit::Class::import
void AI__Road__PavementLane__Junction__Exit__Class::import(unsigned int unused0, struct AI__Road__PavementLane__Class *pavementLaneArray) {
	_Q52AI4Road12PavementLane8Junction4Exit_thePavementLaneArray = pavementLaneArray;
}

// 0x30f930 AI::Road::PavementLane::Junction::Exit::Class::toPavementLanePtr
struct AI__Road__PavementLane__Class *AI__Road__PavementLane__Junction__Exit__Class::toPavementLanePtr() {
	return _Q52AI4Road12PavementLane8Junction4Exit_thePavementLaneArray + ((unsigned short)this->m_toPavementLaneIndexAndToExtremity & 0x7fff);
}

// 0x30f950 AI::Road::PavementLane::Junction::Exit::Class::toExtremity
AIExtremityEnum AI__Road__PavementLane__Junction__Exit__Class::toExtremity() {
	return (AIExtremityEnum)((unsigned short)this->m_toPavementLaneIndexAndToExtremity >> 0xf);
}
