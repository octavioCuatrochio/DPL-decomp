// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Ai/Dev/Ai/Road/Junction/AIRoadJunction.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Road/Junction/AIRoadJunction.cpp
#include "dpl.h"

// 0x30f988 AI::Road::Junction::Exit::Class::import
void AI__Road__Junction__Exit__Class::import(unsigned int unused0, struct AI__Road__Class *roadArray) {
	_Q42AI4Road8Junction4Exit_theRoadArray = roadArray;
}

// 0x30f998 AI::Road::Junction::Exit::Class::roadPtr
struct AI__Road__Class *AI__Road__Junction__Exit__Class::roadPtr() {
	return _Q42AI4Road8Junction4Exit_theRoadArray + ((unsigned short)this->m_roadIndexAndExtremity & 0x7fff);
}

// 0x30f9b8 AI::Road::Junction::Exit::Class::extremity
AIExtremityEnum AI__Road__Junction__Exit__Class::extremity() {
	return (AIExtremityEnum)((unsigned short)this->m_roadIndexAndExtremity >> 0xf);
}
