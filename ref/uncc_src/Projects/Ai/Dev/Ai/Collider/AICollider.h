// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_COLLIDER_AICOLLIDER_H
#define PROJECTS_AI_DEV_AI_COLLIDER_AICOLLIDER_H

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	MAv2 m_position;
	float m_bottomHeight;
	float m_topHeight;
	float m_radius;
	
public:
	Class& operator=();
	Class();
	Class();
	MAv2 position();
	float radius();
	float bottomHeight();
	float topHeight();
};

#endif // PROJECTS_AI_DEV_AI_COLLIDER_AICOLLIDER_H
