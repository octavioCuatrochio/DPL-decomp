// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_DRIVER4_DRIVER4_H
#define PROJECTS_AI_DEV_AI_DRIVER4_DRIVER4_H

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	Class m_AIAtlas;
	Class m_trainAIAtlas;
	unsigned int m_AITrafficLightJunctionArraySize;
	Class *m_AITrafficLightJunctionArray;
	Class *m_AIRoadArray;
	Class *m_AISplineArray;
	LineClass *m_AISplineLineArray;
	OffsetClass *m_AIRoadLaneOffsetArray;
	Class *m_AIRoadNormalLaneArray;
	ConnectorClass *m_AIRoadNormalLaneConnectorArray;
	Class *m_AIRoadNormalLaneJunctionExitArray;
	short unsigned int *m_AIRoadNormalLaneJunctionExitIndexArray;
	Class *m_AIRoadPavementLaneArray;
	ConnectorClass *m_AIRoadPavementLaneConnectorArray;
	Class *m_AIRoadPavementLaneJunctionExitArray;
	Class *m_AIRoadParkingLaneArray;
	ConnectorClass *m_AIRoadConnectorArray;
	Class *m_AIRoadJunctionExitArray;
	Class *m_AIAtlasSpatialUnitArray;
	short unsigned int *m_AIRoadIndexArray;
	Class *m_AITrafficLightArray;
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	Class& AIAtlas();
	Class& trainAIAtlas();
	unsigned int TrafficLightJunctionArraySize();
	Class* TrafficLightJunctionArray();
	Class* TrafficLightArray();
	Class* AIRoadArray();
	Class* AISplineArray();
	LineClass* AISplineLineArray();
	OffsetClass* AIRoadLaneOffsetArray();
	Class* AIRoadNormalLaneArray();
	ConnectorClass* AIRoadNormalLaneConnectorArray();
	Class* AIRoadNormalLaneJunctionExitArray();
	short unsigned int* AIRoadNormalLaneJunctionExitIndexArray();
	Class* AIRoadPavementLaneArray();
	ConnectorClass* AIRoadPavementLaneConnectorArray();
	Class* AIRoadPavementLaneJunctionExitArray();
	Class* AIRoadParkingLaneArray();
	ConnectorClass* AIRoadConnectorArray();
	Class* AIRoadJunctionExitArray();
	Class* AIAtlasSpatialUnitArray();
	short unsigned int* AIRoadIndexArray();
	Class* AITrafficLightArray();
};

#endif // PROJECTS_AI_DEV_AI_DRIVER4_DRIVER4_H
