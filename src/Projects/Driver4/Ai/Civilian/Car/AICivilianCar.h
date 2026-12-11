// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/Civilian/Car/AICivilianCar.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Civilian/Car/AICivilianCar.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38bc50 AICivilianCarClass::AICivilianCarClass
AICivilianCarClass::AICivilianCarClass() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  float closestJourneyParameter;
  
  this->m_AIVehicleAutoPtr = (AIVehicleAutoPtrClass)0x0;

  this->m_closestJourneyParameter = 0.0f;
  closestJourneyParameter = this->m_closestJourneyParameter;
  this->m_closestJourneyParameterFilter = 2;
  AP_SET4((this->m_closestJourneyPosition).m_Vector, closestJourneyParameter, closestJourneyParameter, closestJourneyParameter, 1.0f);
  AP_SET4((this->m_closestJourneyTangentDirectionUnit).m_Vector, closestJourneyParameter, closestJourneyParameter, 1.0f, closestJourneyParameter);
  AP_SET4((this->m_closestJourneyNormalDirectionUnit).m_Vector, 1.0f, closestJourneyParameter, closestJourneyParameter, closestJourneyParameter);
  AP_SET4((this->m_moderatedBinormalDirectionUnit).m_Vector, closestJourneyParameter, 1.0f, closestJourneyParameter, closestJourneyParameter);
  this->m_personalityDesiredSpeedMultiplier = 1.0f;
  this->m_rJPUpdateTimer = 5;
  this->m_rWithinLaneOffset = closestJourneyParameter;
  this->m_bJourneyUpdatesAreRequired = true;
  this->m_closestJourneyDistanceSquared = 0.0f;
  AP_SET4((this->m_closestJourneyBinormalDirectionUnit).m_Vector, closestJourneyParameter, 1.0f, closestJourneyParameter, closestJourneyParameter);
  this->m_blockageLanePtr = nullptr;
  this->m_useHorn = true;
  this->m_horn = false;
  this->m_hornTime = closestJourneyParameter;
  this->m_hornStationaryTime = closestJourneyParameter;
  this->m_approximateWheelGroundHeight = false;
  this->m_indicateTime = closestJourneyParameter;
  this->m_indicateOn = false;
  this->m_changeLaneTime = closestJourneyParameter;
  this->m_changingLaneTime = closestJourneyParameter;
  this->m_changeLaneIndicate = AICivilianCarIndicateOff;
  this->m_changeLaneAwayFromJourneyTestHiatus = false;
  this->m_eSuggestedLaneChange = AICivilianCarIndicateOff;
}

// 0x38c6f8 AICivilianCarClass::AICivilianCarClass
AICivilianCarClass::AICivilianCarClass(AIVehicleAutoPtrClass AIVehicleAutoPtr, struct AI__Road__NormalLane__Class *lanePtr, AIExtremityEnum AILaneExitAIExtremity, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  AIVehicleAutoPtrClass AIVehicleAutoPtr2;
  int iVar2;
  int iVar3;
  int *piVar4;
  MAreal MVar5;
  float fVar6;
  
  this->m_AIVehicleAutoPtr = AIVehicleAutoPtr;

  this->m_closestJourneyParameter = 0.0f;
  fVar6 = this->m_closestJourneyParameter;
  AP_SET4((this->m_moderatedBinormalDirectionUnit).m_Vector, fVar6, 1.0f, fVar6, fVar6);
  AP_SET4((this->m_closestJourneyBinormalDirectionUnit).m_Vector, fVar6, 1.0f, fVar6, fVar6);
  AP_SET4((this->m_closestJourneyPosition).m_Vector, fVar6, fVar6, fVar6, 1.0f);
  AP_SET4((this->m_closestJourneyTangentDirectionUnit).m_Vector, fVar6, fVar6, 1.0f, fVar6);
  this->m_changingLaneTime = fVar6;
  this->m_hornTime = fVar6;
  this->m_hornStationaryTime = fVar6;
  this->m_indicateTime = fVar6;
  this->m_changeLaneTime = fVar6;
  this->m_closestJourneyParameterFilter = 2;
  AP_SET4((this->m_closestJourneyNormalDirectionUnit).m_Vector, 1.0f, fVar6, fVar6, fVar6);
  this->m_personalityDesiredSpeedMultiplier = 1.0f;
  this->m_rJPUpdateTimer = 5;
  this->m_bJourneyUpdatesAreRequired = journeyUpdatesAreRequired;
  this->m_closestJourneyDistanceSquared = 0.0f;
  this->m_blockageLanePtr = nullptr;
  this->m_useHorn = useHorn;
  this->m_horn = false;
  this->m_approximateWheelGroundHeight = approximateWheelGroundHeight;
  this->m_indicateOn = false;
  this->m_changeLaneIndicate = AICivilianCarIndicateOff;
  this->m_changeLaneAwayFromJourneyTestHiatus = false;
  this->m_eSuggestedLaneChange = AICivilianCarIndicateOff;
  AIVehicleAutoPtr2 = this->m_AIVehicleAutoPtr;
  iVar2 = (AIVehicleAutoPtr2->m_hamsterRandom).m_index;
  iVar3 = 0x10;
  if (iVar2 != 0) {
    iVar3 = iVar2 + -1;
  }
  (AIVehicleAutoPtr2->m_hamsterRandom).m_index = iVar3;
  piVar4 = (AIVehicleAutoPtr2->m_hamsterRandom).m_state + iVar3;
  *piVar4 = *piVar4 + (AIVehicleAutoPtr2->m_hamsterRandom).m_state[(iVar3 + 5) % 0x11];
  fVar6 = (float)(uint)(AIVehicleAutoPtr2->m_hamsterRandom).m_state[(AIVehicleAutoPtr2->m_hamsterRandom).m_index] *
          2.3283064e-10f - 0.5f;
  this->m_rWithinLaneOffset = fVar6;
  if (fVar6 <= 0.0f) {
    MVar5 = fVar6 - 0.25f;
  }
  else {
    MVar5 = fVar6 + 0.25f;
  }
  this->m_rWithinLaneOffset = MVar5;
  this->initialise(AIVehicleAutoPtr, lanePtr, AILaneExitAIExtremity, approximateWheelGroundHeight, useHorn);
}

// 0x38c908 AICivilianCarClass::AICivilianCarClass
AICivilianCarClass::AICivilianCarClass(AIVehicleAutoPtrClass AIVehicleAutoPtr, struct AI__Civilian__Journey__Class &journey, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	auto *journey__p = &journey;
  AIVehicleAutoPtrClass pAVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  MAreal MVar5;
  float fVar6;
  
  this->m_AIVehicleAutoPtr = AIVehicleAutoPtr;

  this->m_closestJourneyParameter = 0.0f;
  fVar6 = this->m_closestJourneyParameter;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[0] = fVar6;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[1] = 1.0f;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[2] = fVar6;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[3] = fVar6;
  AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[0] = fVar6;
  AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[1] = 1.0f;
  AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[2] = fVar6;
  AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[3] = fVar6;
  AP_F4((this->m_closestJourneyPosition).m_Vector)[0] = fVar6;
  AP_F4((this->m_closestJourneyPosition).m_Vector)[1] = fVar6;
  AP_F4((this->m_closestJourneyPosition).m_Vector)[2] = fVar6;
  AP_F4((this->m_closestJourneyPosition).m_Vector)[3] = 1.0f;
  AP_F4((this->m_closestJourneyTangentDirectionUnit).m_Vector)[0] = fVar6;
  AP_F4((this->m_closestJourneyTangentDirectionUnit).m_Vector)[1] = fVar6;
  AP_F4((this->m_closestJourneyTangentDirectionUnit).m_Vector)[2] = 1.0f;
  AP_F4((this->m_closestJourneyTangentDirectionUnit).m_Vector)[3] = fVar6;
  this->m_rWithinLaneOffset = fVar6;
  this->m_hornTime = fVar6;
  this->m_hornStationaryTime = fVar6;
  this->m_indicateTime = fVar6;
  this->m_changeLaneTime = fVar6;
  this->m_changingLaneTime = fVar6;
  this->m_closestJourneyParameterFilter = 2;
  AP_F4((this->m_closestJourneyNormalDirectionUnit).m_Vector)[0] = 1.0f;
  AP_F4((this->m_closestJourneyNormalDirectionUnit).m_Vector)[1] = fVar6;
  AP_F4((this->m_closestJourneyNormalDirectionUnit).m_Vector)[2] = fVar6;
  AP_F4((this->m_closestJourneyNormalDirectionUnit).m_Vector)[3] = fVar6;
  this->m_personalityDesiredSpeedMultiplier = 1.0f;
  this->m_rJPUpdateTimer = 5;
  this->m_bJourneyUpdatesAreRequired = journeyUpdatesAreRequired;
  this->m_closestJourneyDistanceSquared = 0.0f;
  this->m_blockageLanePtr = (AI__Road__NormalLane__Class *)0x0;
  this->m_useHorn = useHorn;
  this->m_horn = false;
  this->m_approximateWheelGroundHeight = approximateWheelGroundHeight;
  this->m_indicateOn = false;
  this->m_changeLaneIndicate = AICivilianCarIndicateOff;
  this->m_changeLaneAwayFromJourneyTestHiatus = false;
  this->m_eSuggestedLaneChange = AICivilianCarIndicateOff;
  pAVar1 = this->m_AIVehicleAutoPtr;
  iVar2 = (pAVar1->m_hamsterRandom).m_index;
  iVar3 = 0x10;
  if (iVar2 != 0) {
    iVar3 = iVar2 + -1;
  }
  (pAVar1->m_hamsterRandom).m_index = iVar3;
  piVar4 = (pAVar1->m_hamsterRandom).m_state + iVar3;
  *piVar4 = *piVar4 + (pAVar1->m_hamsterRandom).m_state[(iVar3 + 5) % 0x11];
  fVar6 = (float)(uint)(pAVar1->m_hamsterRandom).m_state[(pAVar1->m_hamsterRandom).m_index] *
          2.3283064e-10f - 0.5f;
  this->m_rWithinLaneOffset = fVar6;
  if (fVar6 <= 0.0f) {
    MVar5 = fVar6 - 0.25f;
  }
  else {
    MVar5 = fVar6 + 0.25f;
  }
  this->m_rWithinLaneOffset = MVar5;
  this->initialise(AIVehicleAutoPtr, *journey__p, approximateWheelGroundHeight, useHorn);
}

// 0x38cbe0 AICivilianCarClass::AICivilianCarClass
AICivilianCarClass::AICivilianCarClass(struct AICivilianCarClass &_ctor_arg) : m_journey(_ctor_arg.m_journey) {
  m_AIVehicleAutoPtr = _ctor_arg.m_AIVehicleAutoPtr;
  m_closestJourneyParameter = _ctor_arg.m_closestJourneyParameter;
  m_closestJourneyParameterFilter = _ctor_arg.m_closestJourneyParameterFilter;
  m_closestJourneyDistanceSquared = _ctor_arg.m_closestJourneyDistanceSquared;
  m_closestJourneyPosition = _ctor_arg.m_closestJourneyPosition;
  m_closestJourneyTangentDirectionUnit = _ctor_arg.m_closestJourneyTangentDirectionUnit;
  m_closestJourneyNormalDirectionUnit = _ctor_arg.m_closestJourneyNormalDirectionUnit;
  m_closestJourneyBinormalDirectionUnit = _ctor_arg.m_closestJourneyBinormalDirectionUnit;
  m_moderatedBinormalDirectionUnit = _ctor_arg.m_moderatedBinormalDirectionUnit;
  m_blockageLanePtr = _ctor_arg.m_blockageLanePtr;
  m_useHorn = _ctor_arg.m_useHorn;
  m_horn = _ctor_arg.m_horn;
  m_hornTime = _ctor_arg.m_hornTime;
  m_hornStationaryTime = _ctor_arg.m_hornStationaryTime;
  m_approximateWheelGroundHeight = _ctor_arg.m_approximateWheelGroundHeight;
  m_indicateTime = _ctor_arg.m_indicateTime;
  m_indicateOn = _ctor_arg.m_indicateOn;
  m_changeLaneTime = _ctor_arg.m_changeLaneTime;
  m_changingLaneTime = _ctor_arg.m_changingLaneTime;
  m_changeLaneIndicate = _ctor_arg.m_changeLaneIndicate;
  m_changeLaneAwayFromJourneyTestHiatus = _ctor_arg.m_changeLaneAwayFromJourneyTestHiatus;
  m_personalityDesiredSpeedMultiplier = _ctor_arg.m_personalityDesiredSpeedMultiplier;
  m_rJPUpdateTimer = _ctor_arg.m_rJPUpdateTimer;
  m_rWithinLaneOffset = _ctor_arg.m_rWithinLaneOffset;
  m_eSuggestedLaneChange = _ctor_arg.m_eSuggestedLaneChange;
  m_bJourneyUpdatesAreRequired = _ctor_arg.m_bJourneyUpdatesAreRequired;
}

