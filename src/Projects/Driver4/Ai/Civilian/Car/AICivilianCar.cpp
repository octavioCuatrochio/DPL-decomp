// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Ai/Civilian/Car/AICivilianCar.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Civilian/Car/AICivilianCar.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include "vu0_math.h"

// 0x1023f8 AICivilianCarClass::initialise
void AICivilianCarClass::initialise(AIVehicleAutoPtrClass AIVehicleAutoPtr, struct AI__Road__NormalLane__Class *lanePtr, AIExtremityEnum AILaneExitAIExtremity, bool approximateWheelGroundHeight, bool useHorn) {
  AIVehicleAutoPtrClass pAVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  unsigned __int128 auVar8;
  MAv4 MVar9;
  int *piVar10;
  AI__Civilian__Journey__Class *this_00;
  float fVar11;
  
  auVar8 = (unsigned __int128)0x0;
  this_00 = &this->m_journey;
  this->m_AIVehicleAutoPtr = AIVehicleAutoPtr;
  ((AI__Civilian__Journey__Class *)(this_00))->AI__Civilian__Journey__Class::addRoadNormalLane(*(lanePtr), AILaneExitAIExtremity == AIExtremityStart);
  MVar9 = ((AIVehicleClass *)(AIVehicleAutoPtr))->AIVehicleClass::position();
  fVar11 = ((AI__Civilian__Journey__Class *)(this_00))->AI__Civilian__Journey__Class::closestParameter(AP_VEC<MAv4ref>((auVar8 | (unsigned __int128)MVar9.m_Vector)), this->m_closestJourneyDistanceSquared, this->m_closestJourneyPosition);
  this->m_closestJourneyParameterFilter = 2;
  this->m_closestJourneyParameter = fVar11;
  ((AI__Civilian__Journey__Class *)(this_00))->AI__Civilian__Journey__Class::coordinateFrame(fVar11, this->m_closestJourneyTangentDirectionUnit, this->m_closestJourneyNormalDirectionUnit, this->m_closestJourneyBinormalDirectionUnit);
  fVar11 = AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[0];
  fVar5 = AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[1];
  fVar6 = AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[2];
  fVar7 = AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[3];
  this->m_useHorn = useHorn;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[0] = fVar11;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[1] = fVar5;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[2] = fVar6;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[3] = fVar7;
  this->m_approximateWheelGroundHeight = approximateWheelGroundHeight;
  this->m_blockageLanePtr = (AI__Road__NormalLane__Class *)0x0;
  this->m_horn = false;
  this->m_hornTime = 0.0f;
  this->m_hornStationaryTime = 0.0f;
  this->m_indicateTime = 0.0f;
  this->m_indicateOn = false;
  pAVar1 = this->m_AIVehicleAutoPtr;
  iVar2 = (pAVar1->m_hamsterRandom).m_index;
  iVar4 = 0x10;
  if (iVar2 != 0) {
    iVar4 = iVar2 + -1;
  }
  (pAVar1->m_hamsterRandom).m_index = iVar4;
  piVar10 = (pAVar1->m_hamsterRandom).m_state + iVar4;
  *piVar10 = *piVar10 + (pAVar1->m_hamsterRandom).m_state[(iVar4 + 5) % 0x11];
  uVar3 = (pAVar1->m_hamsterRandom).m_state[(pAVar1->m_hamsterRandom).m_index];
  this->m_changingLaneTime = 0.0f;
  this->m_changeLaneIndicate = AICivilianCarIndicateOff;
  this->m_changeLaneAwayFromJourneyTestHiatus = false;
  pAVar1 = this->m_AIVehicleAutoPtr;
  this->m_changeLaneTime = (float)uVar3 * 2.3283064e-10f * 30.0f;
  iVar2 = (pAVar1->m_hamsterRandom).m_index;
  iVar4 = 0x10;
  if (iVar2 != 0) {
    iVar4 = iVar2 + -1;
  }
  (pAVar1->m_hamsterRandom).m_index = iVar4;
  piVar10 = (pAVar1->m_hamsterRandom).m_state + iVar4;
  *piVar10 = *piVar10 + (pAVar1->m_hamsterRandom).m_state[(iVar4 + 5) % 0x11];
  this->m_personalityDesiredSpeedMultiplier =
       (float)(uint)(pAVar1->m_hamsterRandom).m_state[(pAVar1->m_hamsterRandom).m_index] *
       2.3283064e-10f * 0.45f + 0.65f;
  return;
}

// 0x102640 AICivilianCarClass::initialise
void AICivilianCarClass::initialise(AIVehicleAutoPtrClass AIVehicleAutoPtr, struct AI__Civilian__Journey__Class &journey, bool approximateWheelGroundHeight, bool useHorn) {
	auto *journey__p = &journey;
  AIVehicleAutoPtrClass pAVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  unsigned __int128 auVar8;
  MAv4 MVar9;
  int *piVar10;
  AI__Civilian__Journey__Class *this_00;
  float fVar11;
  
  auVar8 = (unsigned __int128)0x0;
  this_00 = &this->m_journey;
  this->m_AIVehicleAutoPtr = AIVehicleAutoPtr;
  ((AI__Civilian__Journey__Class *)(this_00))->AI__Civilian__Journey__Class::swap(*(journey__p));
  MVar9 = ((AIVehicleClass *)(AIVehicleAutoPtr))->AIVehicleClass::position();
  fVar11 = ((AI__Civilian__Journey__Class *)(this_00))->AI__Civilian__Journey__Class::closestParameter(AP_VEC<MAv4ref>((auVar8 | (unsigned __int128)MVar9.m_Vector)), this->m_closestJourneyDistanceSquared, this->m_closestJourneyPosition);
  this->m_closestJourneyParameterFilter = 2;
  this->m_closestJourneyParameter = fVar11;
  ((AI__Civilian__Journey__Class *)(this_00))->AI__Civilian__Journey__Class::coordinateFrame(fVar11, this->m_closestJourneyTangentDirectionUnit, this->m_closestJourneyNormalDirectionUnit, this->m_closestJourneyBinormalDirectionUnit);
  fVar11 = AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[0];
  fVar5 = AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[1];
  fVar6 = AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[2];
  fVar7 = AP_F4((this->m_closestJourneyBinormalDirectionUnit).m_Vector)[3];
  this->m_useHorn = useHorn;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[0] = fVar11;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[1] = fVar5;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[2] = fVar6;
  AP_F4((this->m_moderatedBinormalDirectionUnit).m_Vector)[3] = fVar7;
  this->m_approximateWheelGroundHeight = approximateWheelGroundHeight;
  this->m_blockageLanePtr = (AI__Road__NormalLane__Class *)0x0;
  this->m_horn = false;
  this->m_hornTime = 0.0f;
  this->m_hornStationaryTime = 0.0f;
  this->m_indicateTime = 0.0f;
  this->m_indicateOn = false;
  pAVar1 = this->m_AIVehicleAutoPtr;
  iVar2 = (pAVar1->m_hamsterRandom).m_index;
  iVar4 = 0x10;
  if (iVar2 != 0) {
    iVar4 = iVar2 + -1;
  }
  (pAVar1->m_hamsterRandom).m_index = iVar4;
  piVar10 = (pAVar1->m_hamsterRandom).m_state + iVar4;
  *piVar10 = *piVar10 + (pAVar1->m_hamsterRandom).m_state[(iVar4 + 5) % 0x11];
  uVar3 = (pAVar1->m_hamsterRandom).m_state[(pAVar1->m_hamsterRandom).m_index];
  this->m_changingLaneTime = 0.0f;
  this->m_changeLaneIndicate = AICivilianCarIndicateOff;
  this->m_changeLaneAwayFromJourneyTestHiatus = false;
  pAVar1 = this->m_AIVehicleAutoPtr;
  this->m_changeLaneTime = (float)uVar3 * 2.3283064e-10f * 30.0f;
  iVar2 = (pAVar1->m_hamsterRandom).m_index;
  iVar4 = 0x10;
  if (iVar2 != 0) {
    iVar4 = iVar2 + -1;
  }
  (pAVar1->m_hamsterRandom).m_index = iVar4;
  piVar10 = (pAVar1->m_hamsterRandom).m_state + iVar4;
  *piVar10 = *piVar10 + (pAVar1->m_hamsterRandom).m_state[(iVar4 + 5) % 0x11];
  this->m_personalityDesiredSpeedMultiplier =
       (float)(uint)(pAVar1->m_hamsterRandom).m_state[(pAVar1->m_hamsterRandom).m_index] *
       2.3283064e-10f * 0.45f + 0.65f;
  return;
}

// 0x102888 AICivilianCarClass::updateClosestJourneyParameterInSyncWithHandling
void AICivilianCarClass::updateClosestJourneyParameterInSyncWithHandling(bool approximateWheelGroundHeight) {
	this->m_rJPUpdateTimer = this->m_rJPUpdateTimer - 1;
	bool updateNow = false;
	if (this->m_AIVehicleAutoPtr != nullptr) {
		float updateFraction = this->m_AIVehicleAutoPtr->vehicleHandlingGetUpdateFraction();
		float updateRate = this->m_AIVehicleAutoPtr->vehicleHandlingGetUpdateRate();
		if (!(updateRate <= 1.0f - updateFraction)) {
			updateNow = true;
		}
	}
	if (!updateNow) {
		bool timerExpired = false;
		if (this->m_AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer == nullptr) {
			timerExpired = this->m_rJPUpdateTimer < 1;
		}
		if (!timerExpired) {
			return;
		}
	}
	unsigned int filter = this->m_closestJourneyParameterFilter;
	this->m_rJPUpdateTimer = 5;
	this->m_closestJourneyParameterFilter = filter + 1;
	if (1 < filter + 1) {
		bool headingOk = true;
		MAv4 vehiclePosition = this->m_AIVehicleAutoPtr->position();
		this->m_closestJourneyParameter = this->m_journey.closestParameter(
			vehiclePosition, this->m_closestJourneyDistanceSquared, this->m_closestJourneyPosition);
		this->m_journey.coordinateFrame(this->m_closestJourneyParameter,
			this->m_closestJourneyTangentDirectionUnit, this->m_closestJourneyNormalDirectionUnit,
			this->m_closestJourneyBinormalDirectionUnit);
		this->m_AIVehicleAutoPtr->clearAwayFromJourney();
		if (16.0f < this->m_closestJourneyDistanceSquared) {
			headingOk = false;
			if (this->m_changeLaneAwayFromJourneyTestHiatus == false) {
				this->m_AIVehicleAutoPtr->setAwayFromJourney();
			}
		}
		else {
			float heading = this->m_AIVehicleAutoPtr->heading();
			float sinHeading = vu0_sin(heading);
			float cosHeading = vu0_cos(heading);
			float tangentX = AP_F4(this->m_closestJourneyTangentDirectionUnit.m_Vector)[0];
			float tangentZ = AP_F4(this->m_closestJourneyTangentDirectionUnit.m_Vector)[2];
			float tangentLengthSquared = tangentX * tangentX + 0.0f + tangentZ * tangentZ;
			if (1e-05f < fabsf(tangentLengthSquared)) {
				float invLength = 1.0f / sqrtf(tangentLengthSquared);
				float alignment = sinHeading * tangentX * invLength + invLength * 0.0f * 0.0f
					+ cosHeading * tangentZ * invLength + invLength * 0.0f * 0.0f;
				if (alignment < 0.75f) {
					headingOk = false;
					if (this->m_changeLaneAwayFromJourneyTestHiatus == false) {
						this->m_AIVehicleAutoPtr->setAwayFromJourney();
					}
				}
			}
		}
		if (headingOk) {
			this->m_changeLaneAwayFromJourneyTestHiatus = false;
		}
		this->m_closestJourneyParameterFilter = 0;
	}

	float *closestBinormal = AP_F4(this->m_closestJourneyBinormalDirectionUnit.m_Vector);
	float *moderatedBinormal = AP_F4(this->m_moderatedBinormalDirectionUnit.m_Vector);
	float oldClosestW = closestBinormal[3];
	float oldModeratedW = moderatedBinormal[3];
	float deltaX = moderatedBinormal[0] - closestBinormal[0];
	float deltaY = moderatedBinormal[1] - closestBinormal[1];
	float deltaZ = moderatedBinormal[2] - closestBinormal[2];
	float deltaLengthSquared = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
	bool moderated = false;
	if (this->m_AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer != nullptr && 6.25e-06f < deltaLengthSquared) {
		float invDeltaLength = 1.0f / sqrtf(deltaLengthSquared);
		float newX = moderatedBinormal[0] - deltaX * invDeltaLength * 0.0025f;
		float newY = moderatedBinormal[1] - deltaY * invDeltaLength * 0.0025f;
		float newZ = moderatedBinormal[2] - deltaZ * invDeltaLength * 0.0025f;
		float newLengthSquared = newX * newX + newY * newY + newZ * newZ;
		if (newLengthSquared > 1e-05f) {
			float invNewLength = 1.0f / sqrtf(newLengthSquared);
			float newW = oldModeratedW - (oldModeratedW - oldClosestW) * invDeltaLength * 0.0025f;
			moderatedBinormal[0] = newX * invNewLength;
			moderatedBinormal[1] = newY * invNewLength;
			moderatedBinormal[2] = newZ * invNewLength;
			moderatedBinormal[3] = newW * invNewLength;
			moderated = true;
		}
	}
	if (!moderated) {
		float x = closestBinormal[0];
		float y = closestBinormal[1];
		float z = closestBinormal[2];
		float w = closestBinormal[3];
		moderatedBinormal[0] = x;
		moderatedBinormal[1] = y;
		moderatedBinormal[2] = z;
		moderatedBinormal[3] = w;
	}

	bool computeWheels = false;
	if (this->m_AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer != nullptr) {
		if (this->m_approximateWheelGroundHeight != false && approximateWheelGroundHeight) {
			computeWheels = !this->m_AIVehicleAutoPtr->AIVehicleDriverIsDead();
		}
		if (!computeWheels) {
			MAv4 position = this->m_AIVehicleAutoPtr->position();
			MAv2 areaPosition;
			areaPosition.m_Vector.v[0] = AP_F4(position.m_Vector)[0];
			areaPosition.m_Vector.v[1] = AP_F4(position.m_Vector)[2];
			ResidentAreaAutoPtrClass residentArea = residentAreaGetSingleton();
			float radius = this->m_AIVehicleAutoPtr->radius();
			computeWheels = !residentArea->residentAreaResident(areaPosition, radius, 210.0f);
		}
	}
	if (!computeWheels) {
		return;
	}

	float planeY = moderatedBinormal[1];
	float planeX = moderatedBinormal[0];
	float invPlaneY = 1.0f;
	if (planeY != 0.0f) {
		invPlaneY = 1.0f / planeY;
	}
	float planeZ = moderatedBinormal[2];
	float planeD = (-(planeX * AP_F4(this->m_closestJourneyPosition.m_Vector)[0])
		- planeY * AP_F4(this->m_closestJourneyPosition.m_Vector)[1])
		- planeZ * AP_F4(this->m_closestJourneyPosition.m_Vector)[2];
	MAm4 matrix = this->m_AIVehicleAutoPtr->matrix();
	float alms[8] = {};
	MAv4 norms[8] = {};
	int surfs[8] = {};
	for (int wheel = 0; wheel < eMaxWheels; wheel++) {
		eWheelIndex wheelIndex = (eWheelIndex)wheel;
		if (!this->m_AIVehicleAutoPtr->vehicleIsWheelPresent(wheelIndex)) {
			continue;
		}
		MAv4 contact = this->m_AIVehicleAutoPtr->vehicleGetWheelContactPosition(wheelIndex);
		float cx = AP_F4(contact.m_Vector)[0];
		float cy = AP_F4(contact.m_Vector)[1];
		float cz = AP_F4(contact.m_Vector)[2];
		float cw = AP_F4(contact.m_Vector)[3];
		float *c0 = AP_F4(matrix.m_Matrix.col[0]);
		float *c1 = AP_F4(matrix.m_Matrix.col[1]);
		float *c2 = AP_F4(matrix.m_Matrix.col[2]);
		float *c3 = AP_F4(matrix.m_Matrix.col[3]);
		alms[wheel] = -((planeX * (c0[0] * cx + c1[0] * cy + c2[0] * cz + c3[0] * cw)
			+ planeZ * (c0[2] * cx + c1[2] * cy + c2[2] * cz + c3[2] * cw) + planeD) * invPlaneY)
			- (c0[1] * cx + c1[1] * cy + c2[1] * cz + c3[1] * cw);
		AP_F4(norms[wheel].m_Vector)[0] = planeX;
		AP_F4(norms[wheel].m_Vector)[1] = planeY;
		AP_F4(norms[wheel].m_Vector)[2] = planeZ;
		AP_F4(norms[wheel].m_Vector)[3] = 1.0f;
		surfs[wheel] = 5;
	}
	this->m_AIVehicleAutoPtr->vehicleHandlingDonateWheelSuspensionCompressions(alms, norms, surfs);
}

// 0x102e68 AICivilianCarClass::manageJourney
void AICivilianCarClass::manageJourney(AICivilianRoadMapAutoPtrClass AICivilianRoadMapAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// bool culDeSac;
	// unsigned char laneJourneySegmentAILaneNumberOfAIJunctionLanes;
	// unsigned char laneJourneySegmentAILaneAINumberOfConnections;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ roadNormalLaneSegmentListIterator;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// unsigned int __n;
	// struct fixed_list_node_pointers *ptrs;
	// struct AI__Road__NormalLane__Class *newLanePtr;
	// AIExtremityEnum newAIExtremity;
	// bool AIJunctionLanesBlockedArray[16];
	// unsigned int numberOfBlockedAIJunctionLanes;
	// unsigned int AIJunctionLaneIndex;
	// unsigned char laneJourneySegmentAILaneAIJunctionLaneIndex;
	// unsigned int count;
	// bool AILanesBlockedArray[16];
	// unsigned int numberOfBlockedAILanes;
	// unsigned int laneJourneySegmentAILaneAIConnectionIndex;
	// unsigned int AILaneIndex;
	// struct AIVirtualVehicleClass *pVirtualVehicle;
	// AIExtremityEnum extremity;
	// float parameter;
	// Hand-written from the asm (0x102e68).
	typedef fuz_inline::node_t<RoadNormalLaneSegmentListClass> RoadNormalLaneNode;
	typedef fuz_inline::node_t<SegmentPtrListClass> SegmentPtrNode;
	bool culDeSac = false;
	bool AIJunctionLanesBlockedArray[16];
	while ((1.0f - this->m_closestJourneyParameter) * this->m_journey.m_length < 30.0f) {
		if (!this->m_journey.addRoadNormalLanePossible())
			break;
		if (!this->m_journey.addRoadNormalLaneJunctionExitPossible())
			break;
		if (culDeSac)
			break;
		// last road normal lane segment of the journey
		struct fixed_list_node_pointers *node = this->m_journey.m_roadNormalLaneSegmentList.m_end.next;
		for (int n = (int)this->m_journey.m_roadNormalLaneSegmentList.m_allocator.m_size - 2; n != -1; n--)
			node = node->next;
		struct AI__Road__NormalLane__Class *lane = fuz_inline::value<RoadNormalLaneNode>(node).m_roadNormalLanePtr;
		unsigned int numberOfExits = lane->m_junctionExitArraySize;
		unsigned int numberOfConnectors = lane->connectorArraySize();
		if (numberOfExits == 0 && numberOfConnectors == 0) {
			culDeSac = true;
			continue;
		}
		if (lane->culDeSac()) {
			culDeSac = true;
			continue;
		}
		unsigned int numberBlocked = 0;
		struct AI__Road__NormalLane__Class *nextLane;
		AIExtremityEnum nextExtremity;
		AIVehicleClass *vehicle;
		if (numberOfExits != 0) {
			for (unsigned int i = 0; i < numberOfExits && i < 0x10; i++) {
				struct AI__Road__NormalLane__Class *toLane = lane->junctionExitArray()[i].toNormalLanePtr();
				if (AICivilianRoadMapAutoPtr->blocked(*reinterpret_cast<AI__Road__Class *>(toLane)) || toLane->culDeSac()) {
					AIJunctionLanesBlockedArray[i] = true;
					numberBlocked++;
				} else {
					AIJunctionLanesBlockedArray[i] = false;
				}
			}
			unsigned int index;
			vehicle = (AIVehicleClass *)(this->m_AIVehicleAutoPtr);
			if (numberBlocked == 0 || numberOfExits == numberBlocked) {
				uint32 r = fuz_inline::hamster_uint32(vehicle->m_hamsterRandom);
				index = (numberOfExits != 0 ? r % numberOfExits : r) & 0xff;   // divu
			} else {
				uint32 r = fuz_inline::hamster_uint32(vehicle->m_hamsterRandom);
				unsigned int range = numberOfExits - numberBlocked;
				int remaining = (int)((range != 0 ? r % range : r) + 1);
				unsigned int k = 0;
				do {
					if (!AIJunctionLanesBlockedArray[k])
						remaining--;
					k = (k + 1) & 0xff;
				} while (remaining != 0);
				index = (k - 1) & 0xff;
			}
			struct AI__Road__NormalLane__Junction__Exit__Class *exit = &lane->junctionExitArray()[index];
			nextLane = exit->toNormalLanePtr();
			nextExtremity = exit->toExtremity();
			float oldLength = this->m_journey.m_length;
			this->m_journey.addRoadNormalLaneJunctionExit(*exit);
			float scale = oldLength * this->m_journey.m_reciprocalLength;
			this->m_closestJourneyParameter = this->m_closestJourneyParameter * scale;
			float value = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->GetVirtualVehiclePtr()->m_rNewJourneyParameter;
			((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->GetVirtualVehiclePtr()->m_rNewJourneyParameter = value * scale;
			value = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->GetVirtualVehiclePtr()->m_rOldJourneyParameter;
			((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->GetVirtualVehiclePtr()->m_rOldJourneyParameter = value * scale;
			AIVirtualVehicleClass *target = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->GetVirtualVehiclePtr();
			AIVirtualVehicleClass *source = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->GetVirtualVehiclePtr();
			target->m_rLastCalculatedJourneyParameter = source->m_rLastCalculatedJourneyParameter * scale;
		} else {
			for (unsigned int i = 0; i < numberOfConnectors && i < 0x10; i++) {
				struct AI__Road__NormalLane__Class *toLane = lane->connectorArray()[i].ptr__c();
				if (AICivilianRoadMapAutoPtr->blocked(*reinterpret_cast<AI__Road__Class *>(toLane)) || toLane->culDeSac()) {
					numberBlocked++;
					AIJunctionLanesBlockedArray[i] = true;
				} else {
					AIJunctionLanesBlockedArray[i] = false;
				}
			}
			unsigned int index;
			vehicle = (AIVehicleClass *)(this->m_AIVehicleAutoPtr);
			if (numberBlocked == 0 || numberOfConnectors == numberBlocked) {
				uint32 r = fuz_inline::hamster_uint32(vehicle->m_hamsterRandom);
				index = numberOfConnectors != 0 ? r % numberOfConnectors : r;   // divu
			} else {
				uint32 r = fuz_inline::hamster_uint32(vehicle->m_hamsterRandom);
				unsigned int range = numberOfConnectors - numberBlocked;
				int remaining = (int)((range != 0 ? r % range : r) + 1);
				unsigned int k = 0;
				do {
					if (!AIJunctionLanesBlockedArray[k])
						remaining--;
					k++;
				} while (remaining != 0);
				index = k - 1;
			}
			nextLane = lane->connectorArray()[index].ptr__c();
			nextExtremity = lane->connectorArray()[index].extremity();
		}
		float oldLength = this->m_journey.m_length;
		this->m_journey.addRoadNormalLane(*nextLane, (int)nextExtremity != 0);
		float scale = oldLength * this->m_journey.m_reciprocalLength;
		this->m_closestJourneyParameter = this->m_closestJourneyParameter * scale;
		AIVirtualVehicleClass *virtualVehicle = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->GetVirtualVehiclePtr();
		virtualVehicle->m_rNewJourneyParameter = virtualVehicle->m_rNewJourneyParameter * scale;
		virtualVehicle->m_rOldJourneyParameter = virtualVehicle->m_rOldJourneyParameter * scale;
		virtualVehicle->m_rLastCalculatedJourneyParameter = virtualVehicle->m_rLastCalculatedJourneyParameter * scale;
	}
	for (;;) {
		bool pop = false;
		if (this->m_journey.m_segmentPtrList.m_allocator.m_size != 0) {
			float travelled = this->m_closestJourneyParameter * this->m_journey.m_length;
			pop = fuz_inline::value<SegmentPtrNode>(this->m_journey.m_segmentPtrList.m_end.next)->length() < travelled;   // virtual
		}
		if (!pop)
			break;
		this->journeyPopOriginSegment();
	}
}

// 0x1034a0 AICivilianCarClass::journeyPopOriginSegment
void AICivilianCarClass::journeyPopOriginSegment() {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVirtualVehicleClass *pVirtualVehicle;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentPtrListIterator;
	typedef fuz_inline::node_t<SegmentPtrListClass> SegmentPtrNode;
	struct SegmentClass *originSegment = fuz_inline::value<SegmentPtrNode>(this->m_journey.m_segmentPtrList.m_end.next);
	float originLength = originSegment->length();   // virtual
	float journeyLength = this->m_journey.m_length;
	float reciprocal = 0.0f;
	if (!(journeyLength - originLength == 0.0f))
		reciprocal = 1.0f / (journeyLength - originLength);
	this->m_closestJourneyParameter = (this->m_closestJourneyParameter * journeyLength - originLength) * reciprocal;
	AIVirtualVehicleClass *virtualVehicle = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->GetVirtualVehiclePtr();
	virtualVehicle->m_rNewJourneyParameter = (virtualVehicle->m_rNewJourneyParameter * journeyLength - originLength) * reciprocal;
	virtualVehicle->m_rOldJourneyParameter = (virtualVehicle->m_rOldJourneyParameter * journeyLength - originLength) * reciprocal;
	virtualVehicle->m_rLastCalculatedJourneyParameter = (virtualVehicle->m_rLastCalculatedJourneyParameter * journeyLength - originLength) * reciprocal;
	this->m_journey.popOriginSegment();
}

// 0x103598 AICivilianCarClass::stepHorn
void AICivilianCarClass::stepHorn(float timeSinceLastStepHorn, bool hornObstacle, bool hornBrake) {
  AIVehicleAutoPtrClass pAVar1;
  int iVar2;
  bool bVar3;
  int iVar4;
  int *piVar5;
  float speed2;
  float fVar7;
  
  if (this->m_useHorn == false) {
    return;
  }
  fVar7 = 0.0f;
  if (0.0f < this->m_hornTime) {
    this->m_hornTime = this->m_hornTime - timeSinceLastStepHorn;
  }
  speed2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->speed();
  if (0.1f <= ABS(speed2)) {
    this->m_hornStationaryTime = fVar7;
    fVar7 = this->m_hornTime;
    if ((!hornObstacle) || (!hornBrake)) goto LAB_00103810;
  }
  else {
    this->m_hornStationaryTime = this->m_hornStationaryTime + timeSinceLastStepHorn;
    if ((!hornObstacle) || ((!hornBrake || (this->m_hornStationaryTime <= 8.0f)))) {
      fVar7 = this->m_hornTime;
LAB_00103810:
      if (0.0f < fVar7) {
        return;
      }
      this->m_horn = false;
      pAVar1 = this->m_AIVehicleAutoPtr;
      iVar2 = (pAVar1->m_hamsterRandom).m_index;
      iVar4 = 0x10;
      if (iVar2 != 0) {
        iVar4 = iVar2 + -1;
      }
      (pAVar1->m_hamsterRandom).m_index = iVar4;
      piVar5 = (pAVar1->m_hamsterRandom).m_state + iVar4;
      *piVar5 = *piVar5 + (pAVar1->m_hamsterRandom).m_state[(iVar4 + 5) % 0x11];
      fVar7 = (float)(uint)(pAVar1->m_hamsterRandom).m_state[(pAVar1->m_hamsterRandom).m_index] *
              2.3283064e-10f * 1.5f;
      goto LAB_001038d0;
    }
    fVar7 = this->m_hornTime;
  }
  if (0.0f < fVar7) {
    return;
  }
  bVar3 = (bool)(this->m_horn ^ 1);
  this->m_horn = bVar3;
  if (bVar3 == false) {
    pAVar1 = this->m_AIVehicleAutoPtr;
    iVar2 = (pAVar1->m_hamsterRandom).m_index;
    iVar4 = 0x10;
    if (iVar2 != 0) {
      iVar4 = iVar2 + -1;
    }
    (pAVar1->m_hamsterRandom).m_index = iVar4;
    piVar5 = (pAVar1->m_hamsterRandom).m_state + iVar4;
    *piVar5 = *piVar5 + (pAVar1->m_hamsterRandom).m_state[(iVar4 + 5) % 0x11];
    fVar7 = (float)(uint)(pAVar1->m_hamsterRandom).m_state[(pAVar1->m_hamsterRandom).m_index] *
            2.3283064e-10f * 6.0f + 1.0f;
  }
  else {
    pAVar1 = this->m_AIVehicleAutoPtr;
    iVar2 = (pAVar1->m_hamsterRandom).m_index;
    iVar4 = 0x10;
    if (iVar2 != 0) {
      iVar4 = iVar2 + -1;
    }
    (pAVar1->m_hamsterRandom).m_index = iVar4;
    piVar5 = (pAVar1->m_hamsterRandom).m_state + iVar4;
    *piVar5 = *piVar5 + (pAVar1->m_hamsterRandom).m_state[(iVar4 + 5) % 0x11];
    fVar7 = (float)(uint)(pAVar1->m_hamsterRandom).m_state[(pAVar1->m_hamsterRandom).m_index] *
            2.3283064e-10f + 1.0f;
  }
LAB_001038d0:
  this->m_hornTime = fVar7;
  return;
}

// 0x1038f8 AICivilianCarClass::indicateStep
void AICivilianCarClass::indicateStep(float timeSinceLastIndicateStep) {
	// locals in the PS2 build (incl. inlined callees):
	// AICivilianCarIndicateEnum AICivilianCarIndicate;
	// float journeySegmentStartPosition;
	// bool visitedFirstJourneyJunctionLaneSegment;
	// float journeyJunctionLaneSegmentEndPosition;
	// unsigned int journeySegmentIndex;
	// float journeySegmentEndPosition;
	// unsigned int index;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentPtrListIterator;
	// unsigned int __n;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentClass___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentTypeEnum_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ segmentTypeListIterator;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ roadNormalLaneJunctionExitJourneySegmentListIterator;
	// Hand-written from the asm (0x1038f8). Indicate: 0 off, 1 left, 2 right.
	AIVehicleClass *vehicle;
	((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->vehicleActivateLamp((ePartSubType)0x46, false, false);
	((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->vehicleActivateLamp((ePartSubType)0x47, false, false);
	((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->vehicleActivateLamp((ePartSubType)0xc, false, false);
	((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->vehicleActivateLamp((ePartSubType)0xd, false, false);
	int indicate = 0;
	if (0.0f < this->m_changingLaneTime) {
		indicate = (int)this->m_changeLaneIndicate;
	} else if (this->m_journey.m_roadNormalLaneJunctionExitSegmentList.m_allocator.m_size != 0) {
		typedef fuz_inline::node_t<SegmentPtrListClass> SegmentPtrNode;
		typedef fuz_inline::node_t<SegmentTypeListClass> SegmentTypeNode;
		typedef fuz_inline::node_t<RoadNormalLaneJunctionExitSegmentListClass> JunctionExitNode;
		unsigned int count = this->m_journey.m_segmentTypeList.m_allocator.m_size;
		bool found = false;
		float accumulated = 0.0f;
		float junctionDistance = 0.0f;
		for (unsigned int i = 0; i < count; i++) {
			struct fixed_list_node_pointers *segmentNode = this->m_journey.m_segmentPtrList.m_end.next;
			for (unsigned int n = i; n != 0; n--)
				segmentNode = segmentNode->next;
			accumulated = accumulated + fuz_inline::value<SegmentPtrNode>(segmentNode)->length();   // virtual
			struct fixed_list_node_pointers *typeNode = this->m_journey.m_segmentTypeList.m_end.next;
			for (unsigned int n = i; n != 0; n--)
				typeNode = typeNode->next;
			if ((int)fuz_inline::value<SegmentTypeNode>(typeNode) != 0) {
				found = true;
				junctionDistance = accumulated;
			}
			if (found)
				break;
		}
		float distance = junctionDistance - this->m_closestJourneyParameter * this->m_journey.m_length;
		if (0.0f < distance && distance < 100.0f) {
			int corner = (int)fuz_inline::value<JunctionExitNode>(this->m_journey.m_roadNormalLaneJunctionExitSegmentList.m_end.next)
				.m_roadNormalLaneJunctionExitPtr->corner();
			if (corner == 1)
				indicate = 2;
			else if (corner == 0)
				indicate = 1;
		}
	}
	if (indicate == 0)
		return;
	this->m_indicateTime = this->m_indicateTime + timeSinceLastIndicateStep;
	if (BITCAST(float, 0x3e99999au) < this->m_indicateTime) {   // 0.3
		this->m_indicateTime = 0.0f;
		this->m_indicateOn = !this->m_indicateOn;
	}
	if (!this->m_indicateOn)
		return;
	vehicle = (AIVehicleClass *)(this->m_AIVehicleAutoPtr);
	if (indicate == 1) {
		vehicle->vehicleActivateLamp((ePartSubType)0x46, true, true);
		((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->vehicleActivateLamp((ePartSubType)0xc, true, true);
	}
	if (indicate == 2) {
		((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->vehicleActivateLamp((ePartSubType)0x47, true, true);
		((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->vehicleActivateLamp((ePartSubType)0xd, true, true);
	}
}

// 0x103bf0 AICivilianCarClass::closestLanePtr
struct AI__Road__NormalLane__Class *AICivilianCarClass::closestLanePtr() {
	typedef fuz_inline::node_t<RoadNormalLaneSegmentListClass> RoadNormalLaneNode;
	typedef fuz_inline::node_t<RoadNormalLaneJunctionExitSegmentListClass> JunctionExitNode;
	if (this->m_journey.m_roadNormalLaneSegmentList.m_allocator.m_size != 0)
		return fuz_inline::value<RoadNormalLaneNode>(this->m_journey.m_roadNormalLaneSegmentList.m_end.next).m_roadNormalLanePtr;
	if (this->m_journey.m_roadNormalLaneJunctionExitSegmentList.m_allocator.m_size == 0)
		return nullptr;
	return fuz_inline::value<JunctionExitNode>(this->m_journey.m_roadNormalLaneJunctionExitSegmentList.m_end.next)
		.m_roadNormalLaneJunctionExitPtr->toNormalLanePtr();
}

// 0x103c68 AICivilianCarClass::AIVehicleClimbingCharacter
struct CAutoPtr_ICharacter_int_ AICivilianCarClass::AIVehicleClimbingCharacter() {
  CAutoPtr_ICharacter_int_ CVar1;
  
  CVar1 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleClass::climbingCharacter();
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(CVar1.m_pPointer)};
}

// 0x103c90 AICivilianCarClass::AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared
float AICivilianCarClass::AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared() {
  float fVar1;
  
  fVar1 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared();
  return fVar1;
}

// 0x103cb0 AICivilianCarClass::journeySegmentStep
void AICivilianCarClass::journeySegmentStep(float timeSinceLastJourneySegmentStep) {
  ((AI__Civilian__Journey__Class *)(&this->m_journey))->segmentStep(timeSinceLastJourneySegmentStep, this->m_closestJourneyParameter);
  return;
}

// 0x103ce0 AICivilianCarClass::journeyRecalculateParameters
void AICivilianCarClass::journeyRecalculateParameters() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal inOldJourneyParameter;
	// MAreal inNewJourneyParameter;
	// MAreal inLastCalculatedJourneyParameter;
  unsigned __int128 auVar1;
  AIVirtualVehicleClass *pAVar2;
  MAv4 MVar3;
  float fVar4;
  
  auVar1 = (unsigned __int128)0x0;
  MVar3 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleClass::position();
  fVar4 = ((AI__Civilian__Journey__Class *)(&this->m_journey))->AI__Civilian__Journey__Class::closestParameter(AP_VEC<MAv4ref>((auVar1 | (unsigned __int128)MVar3.m_Vector)), this->m_closestJourneyDistanceSquared, this->m_closestJourneyPosition);
  this->m_closestJourneyParameter = fVar4;
  pAVar2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleClass::GetVirtualVehiclePtr();
  pAVar2->m_rOldJourneyParameter = this->m_closestJourneyParameter;
  pAVar2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleClass::GetVirtualVehiclePtr();
  pAVar2->m_rNewJourneyParameter = this->m_closestJourneyParameter;
  pAVar2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleClass::GetVirtualVehiclePtr();
  pAVar2->m_rLastCalculatedJourneyParameter = this->m_closestJourneyParameter;
  ((AI__Civilian__Journey__Class *)(&this->m_journey))->AI__Civilian__Journey__Class::coordinateFrame(this->m_closestJourneyParameter, this->m_closestJourneyTangentDirectionUnit, this->m_closestJourneyNormalDirectionUnit, this->m_closestJourneyBinormalDirectionUnit);
  return;
}

// 0x103d78 AICivilianCarClass::journeyChangeLane
void AICivilianCarClass::journeyChangeLane(struct AI__Road__NormalLane__Class *lanePtr, bool oppositeDirection) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal inOldJourneyParameter;
	// MAreal inNewJourneyParameter;
	// MAreal inLastCalculatedJourneyParameter;
  size_t sVar1;
  unsigned __int128 auVar2;
  AIVirtualVehicleClass *pAVar3;
  MAv4 MVar4;
  AI__Civilian__Journey__Class *this_00;
  float fVar5;
  
  auVar2 = (unsigned __int128)0x0;
  this->m_changeLaneAwayFromJourneyTestHiatus = true;
                    /* inlined from Z:/SDK/fuz/fuz/container/fixed_node_allocator.hpp */
  sVar1 = (this->m_journey).m_segmentTypeList.m_allocator.m_size;
                    /* end of inlined section */
  while (sVar1 != 0) {
    this->journeyPopOriginSegment();
    sVar1 = (this->m_journey).m_segmentTypeList.m_allocator.m_size;
  }
  this_00 = &this->m_journey;
  ((AI__Civilian__Journey__Class *)(this_00))->AI__Civilian__Journey__Class::addRoadNormalLane(*(lanePtr), oppositeDirection);
  MVar4 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleClass::position();
  fVar5 = ((AI__Civilian__Journey__Class *)(this_00))->AI__Civilian__Journey__Class::closestParameter(AP_VEC<MAv4ref>((auVar2 | (unsigned __int128)MVar4.m_Vector)), this->m_closestJourneyDistanceSquared, this->m_closestJourneyPosition);
  this->m_closestJourneyParameter = fVar5;
  pAVar3 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleClass::GetVirtualVehiclePtr();
  pAVar3->m_rOldJourneyParameter = this->m_closestJourneyParameter;
  pAVar3 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleClass::GetVirtualVehiclePtr();
  pAVar3->m_rNewJourneyParameter = this->m_closestJourneyParameter;
  pAVar3 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleClass::GetVirtualVehiclePtr();
  pAVar3->m_rLastCalculatedJourneyParameter = this->m_closestJourneyParameter;
  ((AI__Civilian__Journey__Class *)(this_00))->AI__Civilian__Journey__Class::coordinateFrame(this->m_closestJourneyParameter, this->m_closestJourneyTangentDirectionUnit, this->m_closestJourneyNormalDirectionUnit, this->m_closestJourneyBinormalDirectionUnit);
  return;
}

// 0x103e60 AICivilianCarClass::hornVolume
float AICivilianCarClass::hornVolume() {
  float fVar1;
  
  fVar1 = 0.0f;
  if ((this->m_useHorn != false) && (this->m_horn != false)) {
    fVar1 = 1.0f;
  }
  return fVar1;
}

// 0x103e90 AICivilianCarClass::blockageLanePtr
struct AI__Road__NormalLane__Class *AICivilianCarClass::blockageLanePtr() {
  return this->m_blockageLanePtr;
}

// 0x103e98 AICivilianCarClass::setBlockageLanePtr
void AICivilianCarClass::setBlockageLanePtr(struct AI__Road__NormalLane__Class *lanePtr) {
  this->m_blockageLanePtr = lanePtr;
  return;
}

// 0x103ea0 AICivilianCarClass::changeLaneTime
float AICivilianCarClass::changeLaneTime() {
  return this->m_changeLaneTime;
}

// 0x103ea8 AICivilianCarClass::setChangeLaneTime
void AICivilianCarClass::setChangeLaneTime(float changeLaneTime) {
  this->m_changeLaneTime = changeLaneTime;
  return;
}

// 0x103eb0 AICivilianCarClass::changingLaneTime
float AICivilianCarClass::changingLaneTime() {
  return this->m_changingLaneTime;
}

// 0x103eb8 AICivilianCarClass::setChangingLaneTime
void AICivilianCarClass::setChangingLaneTime(float changingLaneTime) {
  this->m_changingLaneTime = changingLaneTime;
  return;
}

// 0x103ec0 AICivilianCarClass::setChangeLaneIndicate
void AICivilianCarClass::setChangeLaneIndicate(AICivilianCarIndicateEnum indicate) {
  this->m_changeLaneIndicate = indicate;
  return;
}

// 0x103ec8 AICivilianCarClass::AIVehicleActivateLamp
void AICivilianCarClass::AIVehicleActivateLamp(ePartSubType type, bool b, bool override) {
  ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->vehicleActivateLamp(type, b, override);
  return;
}

// 0x103ee8 AICivilianCarClass::position
struct MAv4 AICivilianCarClass::position() {
  MAv4 MVar1;
  
  MVar1 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleClass::position();
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x103f08 AICivilianCarClass::speed
float AICivilianCarClass::speed() {
  float speed2;
  
  speed2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->speed();
  return speed2;
}

// 0x103f28 AICivilianCarClass::heading
float AICivilianCarClass::heading() {
  float heading2;
  
  heading2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->heading();
  return heading2;
}

// 0x103f58 AICivilianCarClass::height
float AICivilianCarClass::height() {
  float height2;
  
  height2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->height();
  return height2;
}

// 0x103f78 AICivilianCarClass::radius
float AICivilianCarClass::radius() {
  float radius2;
  
  radius2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->radius();
  return radius2;
}

// 0x103f98 AICivilianCarClass::AIVehiclePhysicsObjectPtr
PHobject *AICivilianCarClass::AIVehiclePhysicsObjectPtr() {
  PHobject *vehiclePhysicsObjectPtr2;
  
  vehiclePhysicsObjectPtr2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->vehiclePhysicsObjectPtr();
  return vehiclePhysicsObjectPtr2;
}

// 0x103fb8 AICivilianCarClass::AIVehicleVehicleIsMovingObject
bool AICivilianCarClass::AIVehicleVehicleIsMovingObject(struct CAutoPtr_const_IMovingObject_int_ movingObjectPtr) {
  bool vehicleIsMovingObject2;
  
  vehicleIsMovingObject2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->vehicleIsMovingObject(movingObjectPtr);
  return vehicleIsMovingObject2;
}

// 0x103fd8 AICivilianCarClass::AIVehicleSendManipulationPacket
void AICivilianCarClass::AIVehicleSendManipulationPacket(struct SVehicleManipulationPacket &vehicleManipulationPacket) {
	auto *vehicleManipulationPacket__p = &vehicleManipulationPacket;
  ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->AIVehicleClass::vehicleSendManipulationPacket(*(vehicleManipulationPacket__p));
  return;
}

// 0x104000 AICivilianCarClass::AIVehicleBike
bool AICivilianCarClass::AIVehicleBike() {
  bool isBike2;
  
  isBike2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->isBike();
  return isBike2;
}

// 0x104028 AICivilianCarClass::isAIVehicle
bool AICivilianCarClass::isAIVehicle(AIVehicleAutoPtrClass AIVehicleAutoPtr) {
  return this->m_AIVehicleAutoPtr == AIVehicleAutoPtr;
}

// 0x104038 AICivilianCarClass::AIVehicleWeaponDischargedTowards
bool AICivilianCarClass::AIVehicleWeaponDischargedTowards() {
  bool weaponDischargedTowards2;
  
  weaponDischargedTowards2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->weaponDischargedTowards();
  return weaponDischargedTowards2;
}

// 0x104058 AICivilianCarClass::AIVehicleFailedHijack
bool AICivilianCarClass::AIVehicleFailedHijack() {
  bool failedHijack2;
  
  failedHijack2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->failedHijack();
  return failedHijack2;
}

// 0x104078 AICivilianCarClass::AIVehicleAwayFromJourney
bool AICivilianCarClass::AIVehicleAwayFromJourney() {
  bool awayFromJourney2;
  
  awayFromJourney2 = ((AIVehicleClass *)(this->m_AIVehicleAutoPtr))->awayFromJourney();
  return awayFromJourney2;
}

// 0x104098 AICivilianCarClass::personalityDesiredSpeedMultiplier
float AICivilianCarClass::personalityDesiredSpeedMultiplier() {
  return this->m_personalityDesiredSpeedMultiplier;
}

