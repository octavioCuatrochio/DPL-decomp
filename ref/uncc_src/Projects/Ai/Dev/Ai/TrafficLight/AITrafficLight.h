// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_TRAFFICLIGHT_AITRAFFICLIGHT_H
#define PROJECTS_AI_DEV_AI_TRAFFICLIGHT_AITRAFFICLIGHT_H

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	unsigned int m_trafficLightArraySize;
	Class *m_trafficLightArray;
	unsigned int m_index;
	unsigned int m_time;
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	unsigned int trafficLightArraySize();
	Class* trafficLightArray();
	unsigned int index();
	unsigned int time();
	void step(unsigned int ui8DonatedGreenTime, unsigned int ui8DonatedAmberTime);
};

#endif // PROJECTS_AI_DEV_AI_TRAFFICLIGHT_AITRAFFICLIGHT_H
