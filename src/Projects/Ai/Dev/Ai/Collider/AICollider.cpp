// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Ai/Dev/Ai/Collider/AICollider.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Collider/AICollider.cpp
#include "dpl.h"

// 0x316470 AI::Collider::Class::Class
AI__Collider__Class::AI__Collider__Class(struct MAv2 &position, float bottomHeight, float topHeight, float radius) {
	// PS2 loads the whole MAv2 (8 bytes) from `position` before any store.
	MAv2 positionCopy = position;
	this->m_radius = radius;
	this->m_position = positionCopy;
	this->m_bottomHeight = bottomHeight;
	this->m_topHeight = topHeight;
	if (topHeight < bottomHeight) {
		this->m_bottomHeight = topHeight;
		this->m_topHeight = bottomHeight;
	}
}
