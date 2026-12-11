// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Ai/Dev/Ai/Driver4/driver4.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Driver4/driver4.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// Stored offsets from the data block start become pointers (byte addition, no element scaling).
template <class T> static inline T *rel(T *offset, uint32_t base) {
  return (T *)((uintptr_t)offset + base);
}

// 0x317170 Driver4::Class::import
void Driver4__Class::import(unsigned int base) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int index;
  uint32_t _base = base;
  AI__Road__Class *roadArray = rel(m_AIRoadArray, _base);
  AI__Spline__Class *splineArray = rel(m_AISplineArray, _base);
  AI__Spline__LineClass *splineLineArray = rel(m_AISplineLineArray, _base);
  OffsetClass *roadLaneOffsetArray = rel(m_AIRoadLaneOffsetArray, _base);
  AI__Road__NormalLane__Class *roadNormalLaneArray = rel(m_AIRoadNormalLaneArray, _base);
  AI__Road__ConnectorClass *roadNormalLaneConnectorArray = rel(m_AIRoadNormalLaneConnectorArray, _base);
  AI__Road__NormalLane__Junction__Exit__Class *roadNormalLaneJunctionExitArray = rel(m_AIRoadNormalLaneJunctionExitArray, _base);
  unsigned short *roadNormalLaneJunctionExitIndexArray = rel(m_AIRoadNormalLaneJunctionExitIndexArray, _base);
  AI__Road__PavementLane__Class *roadPavementLaneArray = rel(m_AIRoadPavementLaneArray, _base);
  AI__Road__ConnectorClass *roadPavementLaneConnectorArray = rel(m_AIRoadPavementLaneConnectorArray, _base);
  AI__Road__PavementLane__Junction__Exit__Class *roadPavementLaneJunctionExitArray = rel(m_AIRoadPavementLaneJunctionExitArray, _base);
  AI__Road__ParkingLane__Class *roadParkingLaneArray = rel(m_AIRoadParkingLaneArray, _base);
  AI__Road__ConnectorClass *roadConnectorArray = rel(m_AIRoadConnectorArray, _base);
  AI__Road__Junction__Exit__Class *roadJunctionExitArray = rel(m_AIRoadJunctionExitArray, _base);
  unsigned short *roadIndexArray = rel(m_AIRoadIndexArray, _base);
  AI__TrafficLight__Junction__Class *trafficLightJunctionArray = rel(m_AITrafficLightJunctionArray, _base);
  Class__8_15720 *trafficLightArray = rel(m_AITrafficLightArray, _base);
  m_AIAtlasSpatialUnitArray = rel(m_AIAtlasSpatialUnitArray, _base);
  m_AIRoadArray = roadArray;
  m_AISplineArray = splineArray;
  m_AISplineLineArray = splineLineArray;
  m_AIRoadLaneOffsetArray = roadLaneOffsetArray;
  m_AIRoadNormalLaneArray = roadNormalLaneArray;
  m_AIRoadNormalLaneConnectorArray = roadNormalLaneConnectorArray;
  m_AIRoadNormalLaneJunctionExitArray = roadNormalLaneJunctionExitArray;
  m_AIRoadNormalLaneJunctionExitIndexArray = roadNormalLaneJunctionExitIndexArray;
  m_AIRoadPavementLaneArray = roadPavementLaneArray;
  m_AIRoadPavementLaneConnectorArray = roadPavementLaneConnectorArray;
  m_AIRoadPavementLaneJunctionExitArray = roadPavementLaneJunctionExitArray;
  m_AIRoadParkingLaneArray = roadParkingLaneArray;
  m_AIRoadConnectorArray = roadConnectorArray;
  m_AIRoadJunctionExitArray = roadJunctionExitArray;
  m_AIRoadIndexArray = roadIndexArray;
  m_AITrafficLightJunctionArray = trafficLightJunctionArray;
  m_AITrafficLightArray = trafficLightArray;
  m_AIAtlas.import(base, splineArray, splineLineArray, roadConnectorArray, roadJunctionExitArray, trafficLightArray, trafficLightJunctionArray, roadLaneOffsetArray, roadArray, roadNormalLaneJunctionExitArray, roadNormalLaneJunctionExitIndexArray, roadNormalLaneArray, roadNormalLaneConnectorArray, roadPavementLaneArray, roadPavementLaneConnectorArray, roadPavementLaneJunctionExitArray, roadParkingLaneArray, roadIndexArray);
  m_trainAIAtlas.import(base, m_AISplineArray, m_AISplineLineArray, m_AIRoadConnectorArray, m_AIRoadJunctionExitArray, m_AITrafficLightArray, m_AITrafficLightJunctionArray, m_AIRoadLaneOffsetArray, m_AIRoadArray, m_AIRoadNormalLaneJunctionExitArray, m_AIRoadNormalLaneJunctionExitIndexArray, m_AIRoadNormalLaneArray, m_AIRoadNormalLaneConnectorArray, m_AIRoadPavementLaneArray, m_AIRoadPavementLaneConnectorArray, m_AIRoadPavementLaneJunctionExitArray, m_AIRoadParkingLaneArray, m_AIRoadIndexArray);
  for (uint32_t i = 0; i < m_AITrafficLightJunctionArraySize; i++) {
    m_AITrafficLightJunctionArray[i].import(base);
  }
}

