// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_TRAFFICLIGHT_AITRAFFICLIGHTMANAGER_H
#define PROJECTS_AI_DEV_AI_TRAFFICLIGHT_AITRAFFICLIGHTMANAGER_H

struct AITrafficLightManager {
private:
	uint8 m_uiSTEP;
	static uint32 m_GlobalTimeStep;
	unsigned int m_uiTrafficLightJunctionArraySize;
	Class *m_pAITrafficLightJunctionArray;
	Class *m_pAITrafficLightArray;
	
public:
	AITrafficLightManager& operator=();
	AITrafficLightManager();
	AITrafficLightManager();
	static uint32 GetGlobalStateCount(/* parameters unknown */);
	static void SetGlobalStateCount(/* parameters unknown */);
	static void IncrementGlobalStateCount(/* parameters unknown */);
	void initialise(unsigned int uiTrafficLightJunctionArraySize, Class *pAITrafficLightJunctionArray, Class *pAITrafficLightArray);
	Enum getTrafficlightState(uint16 ui16JunctionIndex, uint16 ui16LightIndex);
	void step(unsigned int ui8DonatedGreenTime, unsigned int ui8DonatedAmberTime);
};

extern uint32 AI::TrafficLight::AITrafficLightManager::m_GlobalTimeStep;


#endif // PROJECTS_AI_DEV_AI_TRAFFICLIGHT_AITRAFFICLIGHTMANAGER_H
