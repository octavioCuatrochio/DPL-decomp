// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Ai/Dev/Ai/Civilian/Journey/AICivilianJourney.h
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Civilian/Journey/AICivilianJourney.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3d9760 AI::Civilian::Journey::RoadNormalLaneSegmentClass::length
float AI__Civilian__Journey__RoadNormalLaneSegmentClass::length() {
  float length2;
  
  length2 = (((AI__Road__Lane__Class *)this->m_roadNormalLanePtr))->AI__Road__Lane__Class::length();
  return length2;
}

// 0x3d9780 AI::Civilian::Journey::RoadNormalLaneSegmentClass::reciprocalLength
float AI__Civilian__Journey__RoadNormalLaneSegmentClass::reciprocalLength() {
  float reciprocalLength2;
  
  reciprocalLength2 = (((AI__Road__Lane__Class *)this->m_roadNormalLanePtr))->AI__Road__Lane__Class::reciprocalLength();
  return reciprocalLength2;
}

// 0x3d97a0 AI::Civilian::Journey::RoadNormalLaneSegmentClass::position
struct MAv4 AI__Civilian__Journey__RoadNormalLaneSegmentClass::position(float parameter) {
  MAv4 MVar1;
  
  if (this->m_direction == AIDirectionAgainst) {
    parameter = 1.0f - parameter;
  }
  MVar1 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)this->m_roadNormalLanePtr))->AI__Road__Lane__Class::position(parameter);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x3d97e0 AI::Civilian::Journey::RoadNormalLaneSegmentClass::position
struct MAv4 AI__Civilian__Journey__RoadNormalLaneSegmentClass::position(AIExtremityEnum extremity) {
  MAv4 MVar1;
  
  if (this->m_direction == AIDirectionAgainst) {
    extremity = (AIExtremityEnum)((uint)(extremity == AIExtremityStart));
  }
  MVar1 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)this->m_roadNormalLanePtr))->AI__Road__Lane__Class::position(extremity);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x3d9810 AI::Civilian::Journey::RoadNormalLaneSegmentClass::tangentDirectionUnit
struct MAv4 AI__Civilian__Journey__RoadNormalLaneSegmentClass::tangentDirectionUnit(AIExtremityEnum extremity) {
	// locals in the PS2 build (incl. inlined callees):
	// AIExtremityEnum extremity;
  MAv4 MVar1;
  MAv4 MVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  fVar6 = 1.0f;
  fVar5 = 0.0f;
  fVar4 = 0.0f;
  fVar3 = 0.0f;
  if (this->m_direction == AIDirectionAgainst) {
    MVar2 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)this->m_roadNormalLanePtr))->AI__Road__Lane__Class::tangentDirectionUnit((AIExtremityEnum)(extremity == AIExtremityStart));
    AP_F4(MVar1.m_Vector)[1] = fVar4 - AP_F4(MVar2.m_Vector)[1];
    AP_F4(MVar1.m_Vector)[0] = fVar3 - AP_F4(MVar2.m_Vector)[0];
    AP_F4(MVar1.m_Vector)[2] = fVar5 - AP_F4(MVar2.m_Vector)[2];
    AP_F4(MVar1.m_Vector)[3] = (fVar6 - AP_F4(MVar2.m_Vector)[3]) - fVar6;
  }
  else {
    MVar1 = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)this->m_roadNormalLanePtr))->AI__Road__Lane__Class::tangentDirectionUnit(extremity);
  }
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x3d9860 AI::Civilian::Journey::RoadNormalLaneSegmentClass::coordinateFrame
void AI__Civilian__Journey__RoadNormalLaneSegmentClass::coordinateFrame(float parameter, struct MAv4 &tangentDirectionUnit, struct MAv4 &normalDirectionUnit, struct MAv4 &binormalDirectionUnit) {
	auto *tangentDirectionUnit__p = &tangentDirectionUnit;
	auto *normalDirectionUnit__p = &normalDirectionUnit;
	auto *binormalDirectionUnit__p = &binormalDirectionUnit;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar7 = 1.0f;
  fVar6 = 0.0f;
  fVar5 = 0.0f;
  fVar4 = 0.0f;
  if (this->m_direction == AIDirectionAgainst) {
    ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)this->m_roadNormalLanePtr))->AI__Road__Lane__Class::coordinateFrame(1.0f - parameter, *tangentDirectionUnit__p, *normalDirectionUnit__p, *binormalDirectionUnit__p);
    fVar1 = AP_F4(tangentDirectionUnit__p->m_Vector)[1];
    fVar2 = AP_F4(tangentDirectionUnit__p->m_Vector)[2];
    fVar3 = AP_F4(tangentDirectionUnit__p->m_Vector)[3];
    AP_F4(tangentDirectionUnit__p->m_Vector)[0] = fVar4 - AP_F4(tangentDirectionUnit__p->m_Vector)[0];
    AP_F4(tangentDirectionUnit__p->m_Vector)[1] = fVar5 - fVar1;
    AP_F4(tangentDirectionUnit__p->m_Vector)[2] = fVar6 - fVar2;
    AP_F4(tangentDirectionUnit__p->m_Vector)[3] = (fVar7 - fVar3) - fVar7;
    fVar1 = AP_F4(normalDirectionUnit__p->m_Vector)[1];
    fVar2 = AP_F4(normalDirectionUnit__p->m_Vector)[2];
    fVar3 = AP_F4(normalDirectionUnit__p->m_Vector)[3];
    AP_F4(normalDirectionUnit__p->m_Vector)[0] = fVar4 - AP_F4(normalDirectionUnit__p->m_Vector)[0];
    AP_F4(normalDirectionUnit__p->m_Vector)[1] = fVar5 - fVar1;
    AP_F4(normalDirectionUnit__p->m_Vector)[2] = fVar6 - fVar2;
    AP_F4(normalDirectionUnit__p->m_Vector)[3] = (fVar7 - fVar3) - fVar7;
  }
  else {
    ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)this->m_roadNormalLanePtr))->AI__Road__Lane__Class::coordinateFrame(parameter, *tangentDirectionUnit__p, *normalDirectionUnit__p, *binormalDirectionUnit__p);
  }
  return;
}

// 0x3d98f0 AI::Civilian::Journey::RoadNormalLaneSegmentClass::coordinateFrame
void AI__Civilian__Journey__RoadNormalLaneSegmentClass::coordinateFrame(AIExtremityEnum extremity, struct MAv4 &tangentDirectionUnit, struct MAv4 &normalDirectionUnit, struct MAv4 &binormalDirectionUnit) {
	// locals in the PS2 build (incl. inlined callees):
	// AIExtremityEnum extremity;
	auto *tangentDirectionUnit__p = &tangentDirectionUnit;
	auto *normalDirectionUnit__p = &normalDirectionUnit;
	auto *binormalDirectionUnit__p = &binormalDirectionUnit;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar7 = 1.0f;
  fVar6 = 0.0f;
  fVar5 = 0.0f;
  fVar4 = 0.0f;
  if (this->m_direction == AIDirectionAgainst) {
    ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)this->m_roadNormalLanePtr))->AI__Road__Lane__Class::coordinateFrame((AIExtremityEnum)(extremity == AIExtremityStart), *tangentDirectionUnit__p, *normalDirectionUnit__p, *binormalDirectionUnit__p);
    fVar1 = AP_F4(tangentDirectionUnit__p->m_Vector)[1];
    fVar2 = AP_F4(tangentDirectionUnit__p->m_Vector)[2];
    fVar3 = AP_F4(tangentDirectionUnit__p->m_Vector)[3];
    AP_F4(tangentDirectionUnit__p->m_Vector)[0] = fVar4 - AP_F4(tangentDirectionUnit__p->m_Vector)[0];
    AP_F4(tangentDirectionUnit__p->m_Vector)[1] = fVar5 - fVar1;
    AP_F4(tangentDirectionUnit__p->m_Vector)[2] = fVar6 - fVar2;
    AP_F4(tangentDirectionUnit__p->m_Vector)[3] = (fVar7 - fVar3) - fVar7;
    fVar1 = AP_F4(normalDirectionUnit__p->m_Vector)[1];
    fVar2 = AP_F4(normalDirectionUnit__p->m_Vector)[2];
    fVar3 = AP_F4(normalDirectionUnit__p->m_Vector)[3];
    AP_F4(normalDirectionUnit__p->m_Vector)[0] = fVar4 - AP_F4(normalDirectionUnit__p->m_Vector)[0];
    AP_F4(normalDirectionUnit__p->m_Vector)[1] = fVar5 - fVar1;
    AP_F4(normalDirectionUnit__p->m_Vector)[2] = fVar6 - fVar2;
    AP_F4(normalDirectionUnit__p->m_Vector)[3] = (fVar7 - fVar3) - fVar7;
  }
  else {
    ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)this->m_roadNormalLanePtr))->AI__Road__Lane__Class::coordinateFrame(extremity, *tangentDirectionUnit__p, *normalDirectionUnit__p, *binormalDirectionUnit__p);
  }
  return;
}

// 0x3d9970 AI::Civilian::Journey::RoadNormalLaneSegmentClass::closestParameter
float AI__Civilian__Journey__RoadNormalLaneSegmentClass::closestParameter(MAv4ref position, float &distanceSquared, struct MAv4 &closestPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// float returnValue;
	auto *distanceSquared__p = &distanceSquared;
	auto *closestPosition__p = &closestPosition;
  float returnValue;
  MAv4 MStack_20;
  
  AP_F4(MStack_20.m_Vector)[0] = AP_F4(position.m_Vector)[0];
  AP_F4(MStack_20.m_Vector)[1] = AP_F4(position.m_Vector)[1];
  AP_F4(MStack_20.m_Vector)[2] = AP_F4(position.m_Vector)[2];
  AP_F4(MStack_20.m_Vector)[3] = AP_F4(position.m_Vector)[3];
  returnValue = ((AI__Road__Lane__Class *)((AI__Road__Lane__Class *)this->m_roadNormalLanePtr))->AI__Road__Lane__Class::closestParameter(MStack_20, *(distanceSquared__p), *(closestPosition__p));
  if (this->m_direction == AIDirectionAgainst) {
    returnValue = 1.0f - returnValue;
  }
  return returnValue;
}

// 0x3d99c8 AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::length
float AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass::length() {
  float length2;
  
  length2 = (((AI__Road__Lane__Junction__Exit__Class *)this->m_roadNormalLaneJunctionExitPtr))->AI__Road__Lane__Junction__Exit__Class::length();
  return length2;
}

// 0x3d99e8 AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::reciprocalLength
float AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass::reciprocalLength() {
  float reciprocalLength2;
  
  reciprocalLength2 = (((AI__Road__Lane__Junction__Exit__Class *)this->m_roadNormalLaneJunctionExitPtr))->AI__Road__Lane__Junction__Exit__Class::reciprocalLength();
  return reciprocalLength2;
}

// 0x3d9a08 AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::position
struct MAv4 AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass::position(float parameter) {
  MAv4 MVar1;
  
  MVar1 = ((AI__Road__NormalLane__Junction__Exit__Class *)(this->m_roadNormalLaneJunctionExitPtr))->AI__Road__NormalLane__Junction__Exit__Class::position(parameter);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x3d9a28 AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::position
struct MAv4 AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass::position(AIExtremityEnum extremity) {
  MAv4 MVar1;
  
  MVar1 = ((AI__Road__NormalLane__Junction__Exit__Class *)(this->m_roadNormalLaneJunctionExitPtr))->AI__Road__NormalLane__Junction__Exit__Class::position(extremity);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x3d9a48 AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::tangentDirectionUnit
struct MAv4 AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass::tangentDirectionUnit(AIExtremityEnum extremity) {
  MAv4 MVar1;
  
  MVar1 = ((AI__Road__NormalLane__Junction__Exit__Class *)(this->m_roadNormalLaneJunctionExitPtr))->AI__Road__NormalLane__Junction__Exit__Class::tangentDirectionUnit(extremity);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x3d9a68 AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::coordinateFrame
void AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass::coordinateFrame(float parameter, struct MAv4 &tangentDirectionUnit, struct MAv4 &normalDirectionUnit, struct MAv4 &binormalDirectionUnit) {
	auto *tangentDirectionUnit__p = &tangentDirectionUnit;
	auto *normalDirectionUnit__p = &normalDirectionUnit;
	auto *binormalDirectionUnit__p = &binormalDirectionUnit;
  ((AI__Road__NormalLane__Junction__Exit__Class *)(this->m_roadNormalLaneJunctionExitPtr))->AI__Road__NormalLane__Junction__Exit__Class::coordinateFrame(parameter, *tangentDirectionUnit__p, *normalDirectionUnit__p, *binormalDirectionUnit__p);
  return;
}

// 0x3d9a88 AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::coordinateFrame
void AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass::coordinateFrame(AIExtremityEnum extremity, struct MAv4 &tangentDirectionUnit, struct MAv4 &normalDirectionUnit, struct MAv4 &binormalDirectionUnit) {
	auto *tangentDirectionUnit__p = &tangentDirectionUnit;
	auto *normalDirectionUnit__p = &normalDirectionUnit;
	auto *binormalDirectionUnit__p = &binormalDirectionUnit;
  ((AI__Road__NormalLane__Junction__Exit__Class *)(this->m_roadNormalLaneJunctionExitPtr))->AI__Road__NormalLane__Junction__Exit__Class::coordinateFrame(extremity, *tangentDirectionUnit__p, *normalDirectionUnit__p, *binormalDirectionUnit__p);
  return;
}

// 0x3d9aa8 AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass::closestParameter
float AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass::closestParameter(MAv4ref position, float &distanceSquared, struct MAv4 &closestPosition) {
	auto *distanceSquared__p = &distanceSquared;
	auto *closestPosition__p = &closestPosition;
  float fVar1;
  MAv4 MStack_20;
  
  AP_F4(MStack_20.m_Vector)[0] = AP_F4(position.m_Vector)[0];
  AP_F4(MStack_20.m_Vector)[1] = AP_F4(position.m_Vector)[1];
  AP_F4(MStack_20.m_Vector)[2] = AP_F4(position.m_Vector)[2];
  AP_F4(MStack_20.m_Vector)[3] = AP_F4(position.m_Vector)[3];
  fVar1 = ((AI__Road__NormalLane__Junction__Exit__Class *)(this->m_roadNormalLaneJunctionExitPtr))->AI__Road__NormalLane__Junction__Exit__Class::closestParameter(MStack_20, *(distanceSquared__p), *(closestPosition__p));
  return fVar1;
}

