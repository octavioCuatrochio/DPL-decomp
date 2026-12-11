// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchRouteFinderState/AISearchRouteFinderState.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchRouteFinderState/AISearchRouteFinderState.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x12dcc8 AISearchRouteFinderStateClass::AISearchRouteFinderStateClass
AISearchRouteFinderStateClass::AISearchRouteFinderStateClass() {
  this->m_pRoad = nullptr;
  this->m_rEndTime = 1.0f;
  this->m_pLane = nullptr;
  this->m_pJunctionExit = nullptr;
  this->m_pConnector = nullptr;
  this->m_eRoadExtremity = AIExtremityStart;
  this->m_rStartTime = 0.0f;
}

// 0x12dcf8 AISearchRouteFinderStateClass::AISearchRouteFinderStateClass
AISearchRouteFinderStateClass::AISearchRouteFinderStateClass(struct AI__Road__Class *roadIn, struct AI__Road__NormalLane__Class *laneIn, struct AI__Road__NormalLane__Junction__Exit__Class *junctionExitIn, struct AI__Road__ConnectorClass *connectorIn, AIExtremityEnum extremityIn) {
	m_pRoad = roadIn;
	m_pLane = laneIn;
	m_pJunctionExit = junctionExitIn;
	m_pConnector = connectorIn;
	m_eRoadExtremity = extremityIn;
	if (extremityIn == AIExtremityStart) {
		m_rStartTime = 0.0f;
		m_rEndTime = 1.0f;
	} else {
		m_rEndTime = 0.0f;
		m_rStartTime = 1.0f;
	}
}

// 0x12dd40 AISearchRouteFinderStateClass::AISearchRouteFinderStateClass
AISearchRouteFinderStateClass::AISearchRouteFinderStateClass(struct AI__Road__Class *roadIn, struct AI__Road__NormalLane__Class *laneIn, struct AI__Road__NormalLane__Junction__Exit__Class *junctionExitIn, struct AI__Road__ConnectorClass *connectorIn, MAreal startTimeIn, MAreal endTimeIn) {
  this->m_pRoad = roadIn;
  this->m_pLane = laneIn;
  this->m_pJunctionExit = junctionExitIn;
  this->m_pConnector = connectorIn;
  this->m_rStartTime = startTimeIn;
  this->m_rEndTime = endTimeIn;
  if (startTimeIn < endTimeIn) {
    this->m_eRoadExtremity = AIExtremityStart;
  }
  else {
    this->m_eRoadExtremity = AIExtremityEnd;
  }
}

// 0x12dd78 AISearchRouteFinderStateClass::AISearchRouteFinderStateClass
AISearchRouteFinderStateClass::AISearchRouteFinderStateClass(struct AISearchRouteFinderStateClass &rhs) {
  AI__Road__Class *road;
  AI__Road__NormalLane__Class *lane;
  AI__Road__NormalLane__Junction__Exit__Class *junctionExit;
  AI__Road__ConnectorClass *connector;
  AIExtremityEnum roadExtremity;
  
  road = ((&rhs))->AISearchRouteFinderStateClass::GetRoad();
  this->m_pRoad = road;
  lane = ((&rhs))->AISearchRouteFinderStateClass::GetLane();
  this->m_pLane = lane;
  junctionExit = ((&rhs))->AISearchRouteFinderStateClass::GetJunctionExit();
  this->m_pJunctionExit = junctionExit;
  connector = ((&rhs))->AISearchRouteFinderStateClass::GetConnector();
  this->m_pConnector = connector;
  roadExtremity = ((&rhs))->AISearchRouteFinderStateClass::GetRoadExtremity();
  this->m_eRoadExtremity = roadExtremity;
  this->m_rStartTime = rhs.m_rStartTime;
  this->m_rEndTime = rhs.m_rEndTime;
}

// 0x12ddf8 AISearchRouteFinderStateClass::GetRoad
struct AI__Road__Class *AISearchRouteFinderStateClass::GetRoad() {
  return this->m_pRoad;
}

// 0x12de00 AISearchRouteFinderStateClass::GetLane
struct AI__Road__NormalLane__Class *AISearchRouteFinderStateClass::GetLane() {
  return this->m_pLane;
}

// 0x12de08 AISearchRouteFinderStateClass::GetJunctionExit
struct AI__Road__NormalLane__Junction__Exit__Class *AISearchRouteFinderStateClass::GetJunctionExit() {
  return this->m_pJunctionExit;
}

// 0x12de10 AISearchRouteFinderStateClass::GetConnector
struct AI__Road__ConnectorClass *AISearchRouteFinderStateClass::GetConnector() {
  return this->m_pConnector;
}

// 0x12de18 AISearchRouteFinderStateClass::GetRoadExtremity
AIExtremityEnum AISearchRouteFinderStateClass::GetRoadExtremity() {
  return this->m_eRoadExtremity;
}

// 0x12de58 AISearchRouteFinderStateClass::GetStartTimeLaneInboundHeadingVector
struct AIVector2FloatClass AISearchRouteFinderStateClass::GetStartTimeLaneInboundHeadingVector() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 temp;
	// float s;
	// float t;
	float t[4];
	{
		struct MAv4 tangent = m_pRoad->AI__Road__Class::tangentDirectionUnit(m_rStartTime);
		memcpy(t, &tangent.m_Vector, 16);
	}
	if (m_eRoadExtremity == (AIExtremityEnum)1) {
		// heading along the road towards its start: vf0 - tangent
		t[0] = 0.0f - t[0];
		t[1] = 0.0f - t[1];
		t[2] = 0.0f - t[2];
		t[3] = (1.0f - t[3]) - 1.0f;
	}
	struct AIVector2FloatClass result;
	result.m_s = t[0];
	result.m_t = t[2];
	return result;
}

// 0x12dec8 AISearchRouteFinderStateClass::GetEndTimeLaneOutboundHeadingVector
struct AIVector2FloatClass AISearchRouteFinderStateClass::GetEndTimeLaneOutboundHeadingVector() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 temp;
	// float s;
	// float t;
	float t[4];
	{
		struct MAv4 tangent = m_pRoad->AI__Road__Class::tangentDirectionUnit(m_rEndTime);
		memcpy(t, &tangent.m_Vector, 16);
	}
	if (m_eRoadExtremity == (AIExtremityEnum)1) {
		// heading along the road towards its start: vf0 - tangent
		t[0] = 0.0f - t[0];
		t[1] = 0.0f - t[1];
		t[2] = 0.0f - t[2];
		t[3] = (1.0f - t[3]) - 1.0f;
	}
	struct AIVector2FloatClass result;
	result.m_s = t[0];
	result.m_t = t[2];
	return result;
}

// 0x12df50 AISearchRouteFinderStateClass::GetEndTimeLaneOutboundHeadingAngle
MAreal AISearchRouteFinderStateClass::GetEndTimeLaneOutboundHeadingAngle() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 temp;
  MAv4 tangentDirectionUnit2;
  MAreal maATan22;
  float fVar3;
  float fVar4;
  MAv4 temp;
  
  fVar4 = 0.0f;
  fVar3 = 0.0f;
  tangentDirectionUnit2 = ((AI__Road__Class *)(this->m_pRoad))->tangentDirectionUnit(this->m_rEndTime);
  AP_F4(temp.m_Vector)[0] = AP_F4(tangentDirectionUnit2.m_Vector)[0];
  AP_F4(temp.m_Vector)[2] = AP_F4(tangentDirectionUnit2.m_Vector)[2];
  if (this->m_eRoadExtremity == AIExtremityEnd) {
    AP_F4(temp.m_Vector)[0] = fVar3 - AP_F4(temp.m_Vector)[0];
    AP_F4(temp.m_Vector)[2] = fVar4 - AP_F4(temp.m_Vector)[2];
  }
  maATan22 = maATan2(AP_F4(temp.m_Vector)[0],AP_F4(temp.m_Vector)[2]);
  return maATan22;
}

// 0x12dfb0 AISearchRouteFinderStateClass::IsSameState
bool AISearchRouteFinderStateClass::IsSameState(struct AISearchRouteFinderStateClass &rhs) {
  bool bVar1;
  float fVar2;
  
  bVar1 = false;
  if (this->m_pRoad == rhs.m_pRoad) {
    if (this->m_pLane == rhs.m_pLane) {
      fVar2 = rhs.m_rStartTime;
    }
    else if (this->m_pLane == nullptr) {
      fVar2 = rhs.m_rStartTime;
    }
    else {
      if (rhs.m_pLane != nullptr) {
        return false;
      }
      fVar2 = rhs.m_rStartTime;
    }
    if ((this->m_rStartTime == fVar2) && (this->m_rEndTime == rhs.m_rEndTime)) {
      bVar1 = true;
    }
  }
  return bVar1;
}

