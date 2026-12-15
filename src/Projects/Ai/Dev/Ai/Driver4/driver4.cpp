// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Ai/Dev/Ai/Driver4/driver4.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Driver4/driver4.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// Stored offsets from the data block start become pointers (byte addition, no element scaling, 32-bit addu).
// The fields are the PS2's 32-bit in-place pointers (Cities\AIExport is a PS2 memory image).
template <class T> static inline T *rel(uint32_t offset, uint32_t base) {
  return dpl_ptr32<T>(offset + base);
}

// 0x317170 Driver4::Class::import
void Driver4__Class::import(unsigned int base) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int index;
  uint32_t _base = base;
  AI__Road__Class *roadArray = rel<AI__Road__Class>(m_AIRoadArray, _base);
  AI__Spline__Class *splineArray = rel<AI__Spline__Class>(m_AISplineArray, _base);
  AI__Spline__LineClass *splineLineArray = rel<AI__Spline__LineClass>(m_AISplineLineArray, _base);
  OffsetClass *roadLaneOffsetArray = rel<OffsetClass>(m_AIRoadLaneOffsetArray, _base);
  AI__Road__NormalLane__Class *roadNormalLaneArray = rel<AI__Road__NormalLane__Class>(m_AIRoadNormalLaneArray, _base);
  AI__Road__ConnectorClass *roadNormalLaneConnectorArray = rel<AI__Road__ConnectorClass>(m_AIRoadNormalLaneConnectorArray, _base);
  AI__Road__NormalLane__Junction__Exit__Class *roadNormalLaneJunctionExitArray = rel<AI__Road__NormalLane__Junction__Exit__Class>(m_AIRoadNormalLaneJunctionExitArray, _base);
  unsigned short *roadNormalLaneJunctionExitIndexArray = rel<unsigned short>(m_AIRoadNormalLaneJunctionExitIndexArray, _base);
  AI__Road__PavementLane__Class *roadPavementLaneArray = rel<AI__Road__PavementLane__Class>(m_AIRoadPavementLaneArray, _base);
  AI__Road__ConnectorClass *roadPavementLaneConnectorArray = rel<AI__Road__ConnectorClass>(m_AIRoadPavementLaneConnectorArray, _base);
  AI__Road__PavementLane__Junction__Exit__Class *roadPavementLaneJunctionExitArray = rel<AI__Road__PavementLane__Junction__Exit__Class>(m_AIRoadPavementLaneJunctionExitArray, _base);
  AI__Road__ParkingLane__Class *roadParkingLaneArray = rel<AI__Road__ParkingLane__Class>(m_AIRoadParkingLaneArray, _base);
  AI__Road__ConnectorClass *roadConnectorArray = rel<AI__Road__ConnectorClass>(m_AIRoadConnectorArray, _base);
  AI__Road__Junction__Exit__Class *roadJunctionExitArray = rel<AI__Road__Junction__Exit__Class>(m_AIRoadJunctionExitArray, _base);
  unsigned short *roadIndexArray = rel<unsigned short>(m_AIRoadIndexArray, _base);
  AI__TrafficLight__Junction__Class *trafficLightJunctionArray = rel<AI__TrafficLight__Junction__Class>(m_AITrafficLightJunctionArray, _base);
  Class__8_15720 *trafficLightArray = rel<Class__8_15720>(m_AITrafficLightArray, _base);
  m_AIAtlasSpatialUnitArray = m_AIAtlasSpatialUnitArray + _base;
  m_AIRoadArray = dpl_word32(roadArray);
  m_AISplineArray = dpl_word32(splineArray);
  m_AISplineLineArray = dpl_word32(splineLineArray);
  m_AIRoadLaneOffsetArray = dpl_word32(roadLaneOffsetArray);
  m_AIRoadNormalLaneArray = dpl_word32(roadNormalLaneArray);
  m_AIRoadNormalLaneConnectorArray = dpl_word32(roadNormalLaneConnectorArray);
  m_AIRoadNormalLaneJunctionExitArray = dpl_word32(roadNormalLaneJunctionExitArray);
  m_AIRoadNormalLaneJunctionExitIndexArray = dpl_word32(roadNormalLaneJunctionExitIndexArray);
  m_AIRoadPavementLaneArray = dpl_word32(roadPavementLaneArray);
  m_AIRoadPavementLaneConnectorArray = dpl_word32(roadPavementLaneConnectorArray);
  m_AIRoadPavementLaneJunctionExitArray = dpl_word32(roadPavementLaneJunctionExitArray);
  m_AIRoadParkingLaneArray = dpl_word32(roadParkingLaneArray);
  m_AIRoadConnectorArray = dpl_word32(roadConnectorArray);
  m_AIRoadJunctionExitArray = dpl_word32(roadJunctionExitArray);
  m_AIRoadIndexArray = dpl_word32(roadIndexArray);
  m_AITrafficLightJunctionArray = dpl_word32(trafficLightJunctionArray);
  m_AITrafficLightArray = dpl_word32(trafficLightArray);
  m_AIAtlas.import(base, splineArray, splineLineArray, roadConnectorArray, roadJunctionExitArray, trafficLightArray, trafficLightJunctionArray, roadLaneOffsetArray, roadArray, roadNormalLaneJunctionExitArray, roadNormalLaneJunctionExitIndexArray, roadNormalLaneArray, roadNormalLaneConnectorArray, roadPavementLaneArray, roadPavementLaneConnectorArray, roadPavementLaneJunctionExitArray, roadParkingLaneArray, roadIndexArray);
  m_trainAIAtlas.import(base, dpl_ptr32<AI__Spline__Class>(m_AISplineArray), dpl_ptr32<AI__Spline__LineClass>(m_AISplineLineArray), dpl_ptr32<AI__Road__ConnectorClass>(m_AIRoadConnectorArray), dpl_ptr32<AI__Road__Junction__Exit__Class>(m_AIRoadJunctionExitArray), dpl_ptr32<Class__8_15720>(m_AITrafficLightArray), dpl_ptr32<AI__TrafficLight__Junction__Class>(m_AITrafficLightJunctionArray), dpl_ptr32<OffsetClass>(m_AIRoadLaneOffsetArray), dpl_ptr32<AI__Road__Class>(m_AIRoadArray), dpl_ptr32<AI__Road__NormalLane__Junction__Exit__Class>(m_AIRoadNormalLaneJunctionExitArray), dpl_ptr32<unsigned short>(m_AIRoadNormalLaneJunctionExitIndexArray), dpl_ptr32<AI__Road__NormalLane__Class>(m_AIRoadNormalLaneArray), dpl_ptr32<AI__Road__ConnectorClass>(m_AIRoadNormalLaneConnectorArray), dpl_ptr32<AI__Road__PavementLane__Class>(m_AIRoadPavementLaneArray), dpl_ptr32<AI__Road__ConnectorClass>(m_AIRoadPavementLaneConnectorArray), dpl_ptr32<AI__Road__PavementLane__Junction__Exit__Class>(m_AIRoadPavementLaneJunctionExitArray), dpl_ptr32<AI__Road__ParkingLane__Class>(m_AIRoadParkingLaneArray), dpl_ptr32<unsigned short>(m_AIRoadIndexArray));
  for (uint32_t i = 0; i < m_AITrafficLightJunctionArraySize; i++) {
    dpl_ptr32<AI__TrafficLight__Junction__Class>(m_AITrafficLightJunctionArray)[i].import(base);
  }
}

