// STATUS: PORTED
// note (retest 2026-12-14, classified): Notify 0x130960 / Notify_InVehicle 0x130a78 port crash = character->GetVehicle() returns a PS2 vehicle pointer the tester cannot build natively (null on PC; the PS2 calls through it); code matches asm
// note (retest 2026-12-14, classified): Notify_StartedGettingIn 0x130a08 = original out-of-bounds write: a character missing from the suspect map gets node = the end sentinel (this + 0xcbc) and the PS2 stores the flag byte at +0x281 = a byte of m_PatrolDataArray[0] list link m_array[3].next; the port writes the same relative offset from its sentinel (a different PC field)
// bucket: broken   PS2 file: Projects/Driver4/Ai/FelonySystem/AIFelonySystemFelonyManager/AIFelonySystemFelonyManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/FelonySystem/AIFelonySystemFelonyManager/AIFelonySystemFelonyManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// fuz::fixed_map<CAutoPtr<const ICharacter>, AIFelonySystemFelonySuspectClass> lookup as the PS2 inlines it:
// equal_range, then the first iterator's node, or the list's end sentinel when the key is absent (the
// original then reads/writes the suspect through that sentinel, like *end()).
typedef struct fixed_list_node_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__ SuspectNode;
// PS2 behaviour kept: an absent key gives end() as the node, and the Notify_* callbacks then write the suspect's
// fields through it (onto whatever follows m_end: on the PS2 m_thePlayerFelonySuspectPtr, m_FelonyVehicleMap...;
// natively other members). Only matches the PS2 for keys that are in the map.
static SuspectNode *FindSuspectNode(AIFelonySystemFelonyManagerClass *self, CAutoPtr_const_ICharacter_int_ key) {
	auto er = self->m_FelonySuspectsMap.equal_range(key);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return (SuspectNode *)&self->m_FelonySuspectsMap.m_list.m_end;
	}
	return (SuspectNode *)er.first.debug.ptr;
}

// fuz::fixed_map<CAutoPtr<const IVehicle>, float, 20> (m_FelonyVehicleMap): the inlined find, and the
// inlined erase (unlink the node, push it on the allocator's free list).
typedef struct fixed_list_node_pair_const_hamster__CAutoPtr_const_IVehicle_int__float__ VehicleNode;
static VehicleNode *VehicleMapEnd(AIFelonySystemFelonyManagerClass *self) {
	return (VehicleNode *)&self->m_FelonyVehicleMap.m_list.m_end;
}
static VehicleNode *FindVehicleNode(AIFelonySystemFelonyManagerClass *self, CAutoPtr_const_IVehicle_int_ key) {
	auto er = self->m_FelonyVehicleMap.equal_range(key);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return VehicleMapEnd(self);
	}
	return (VehicleNode *)er.first.debug.ptr;
}
static void EraseVehicleNode(AIFelonySystemFelonyManagerClass *self, VehicleNode *node) {
	auto &alloc = self->m_FelonyVehicleMap.m_list.m_allocator;
	struct fixed_list_node_pointers *prev = node->pointers.prev;
	struct fixed_list_node_pointers *next = node->pointers.next;
	prev->next = next;
	next->prev = prev;
	node->pointers.prev = alloc.m_next_free;
	alloc.m_next_free = &node->pointers;
	alloc.m_num_freed = alloc.m_num_freed + 1;
	alloc.m_size = alloc.m_size - 1;
}
static bool IsBikeClass(eVehicleType c) {
	return c == eVehicleType_Bike || c == eVehicleType_RoadBike || c == eVehicleType_Moped;
}

// What both removals do for one suspect: drop it as the player suspect, stop observing its character, and
// remove its two chase targets from the cop car AI (vtable[9] DeleteChaseCoordinator, [7] UnregisterChaseTarget).
static void ReleaseSuspect(AIFelonySystemFelonyManagerClass *self, AIFelonySystemFelonySuspectClass &S) {
	if (&S == self->m_thePlayerFelonySuspectPtr) {
		self->m_thePlayerFelonySuspectPtr = nullptr;
	}
	ICharacterObserver *observer = self != nullptr ? static_cast<ICharacterObserver *>(self) : nullptr;
	const_cast<CCharacter *>(S.m_pCharacter.m_pPointer)->UnregisterObserver(CAutoPtr_ICharacterObserver_int_{observer});   // vtable[81]
	for (uint32 i = 0; i < 2; i++) {
		AICopCarAIManagerClass *copCars = (AICopCarAIManagerClass *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager];
		copCars->DeleteChaseCoordinator(S.m_ChaseStatusArray[i].m_theChaseTarget, (AIFelonySystemChaseCarTypeEnum)i);
		copCars = (AICopCarAIManagerClass *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager];
		copCars->UnregisterChaseTarget(S.m_ChaseStatusArray[i].m_theChaseTarget, (AIFelonySystemChaseCarTypeEnum)i);
	}
}

// The suspect (other than `self`'s `node`) whose character is in `vehicle`: the shoot callbacks flag a
// felony on the driver too. End sentinel when `vehicle` is null or nobody shares it.
static SuspectNode *FindSuspectSharingVehicle(AIFelonySystemFelonyManagerClass *self, SuspectNode *node, const IVehicle *vehicle) {
	struct fixed_list_node_pointers *end = &self->m_FelonySuspectsMap.m_list.m_end;
	struct fixed_list_node_pointers *j = end;
	if (vehicle != nullptr) {
		for (j = end->next; j != end; j = j->next) {
			if ((SuspectNode *)j != node &&
				((SuspectNode *)j)->value.first.m_pPointer->GetVehicle__c().m_pPointer == vehicle) {   // vtable[71]
				break;
			}
		}
	}
	return (SuspectNode *)j;
}
static bool IsWatchedOrHeard(SuspectNode *node) {
	return node->value.second.m_ChaseStatusArray[0].m_bIsBeingWatched || node->value.second.m_ChaseStatusArray[0].m_bIsBeingHeard;
}
// Inlined HamsterRandomClass::asInt32 of m_PatrolDataArray[0]: bring the next chase car ping-in forward to
// 360..719 steps.
static void BringPatrolPingInForward(AIFelonySystemFelonyManagerClass *self) {
	AIFelonySystemPatrolDataClass &patrol = self->m_PatrolDataArray[0];
	HamsterRandomClass &rnd = patrol.m_HamsterRandom;
	int index = rnd.m_index != 0 ? rnd.m_index - 1 : 16;
	rnd.m_index = index;
	rnd.m_state[index] += rnd.m_state[(index + 5) % 17];
	int32 next = (int32)((uint32)rnd.m_state[rnd.m_index] % 360u + 360u);   // divu
	if (next < patrol.m_i32TimeTillNextChaseCarPingIn) {
		patrol.m_i32TimeTillNextChaseCarPingIn = next;
	}
}
// ShootWeaponCallback / ShootSceneryCallback (same code, felony index 1 / 2).
static void ShootFelony(AIFelonySystemFelonyManagerClass *self, CAutoPtr_const_ICharacter_int_ character, int felony) {
	if (character.m_pPointer == nullptr) {
		return;
	}
	SuspectNode *end = (SuspectNode *)&self->m_FelonySuspectsMap.m_list.m_end;
	SuspectNode *node = FindSuspectNode(self, character);
	const IVehicle *vehicle = character.m_pPointer->GetVehicle__c().m_pPointer;   // vtable[71]
	SuspectNode *other = FindSuspectSharingVehicle(self, node, vehicle);
	bool found = node != end, hasOther = other != end;
	if ((found && IsWatchedOrHeard(node)) || (hasOther && IsWatchedOrHeard(other))) {
		if (found) {
			if (vehicle != nullptr) {
				node->value.second.m_InCarWeaponFelonyStatusArray[felony].m_bFelonyFlag = true;
			} else {
				node->value.second.m_WeaponFelonyStatusArray[felony].m_bFelonyFlag = true;
			}
		}
		if (hasOther) {
			other->value.second.m_InCarWeaponFelonyStatusArray[felony].m_bFelonyFlag = true;
		}
	}
	BringPatrolPingInForward(self);
}


// Is `victim` the character of one of m_PatrolDataArray[0]'s patrol cops (a character pursuer)?
static bool VictimIsPatrolCop(AIFelonySystemFelonyManagerClass *self, const ICharacter *victim) {
	AIFelonySystemPatrolDataClass &patrol = self->m_PatrolDataArray[0];
	for (uint32 i = patrol.m_PatrolCharacterList.m_allocator.m_size - 1; i != 0xffffffffu; i--) {
		AIChasePursuerClass *pursuer = patrol.GetPatrolCharacter(i).m_pPointer->m_theChasePurser.m_pPointer;
		if (pursuer->ePursuerType != (PursuerTypeEnum)0) {
			continue;
		}
		CCharacter *cop = pursuer->m_piPursuerCharacter.m_pPointer;
		if (cop != nullptr && (const CCharacter *)victim == cop) {
			return true;
		}
	}
	return false;
}
// A felony nobody saw: logged at the victim's position, weapon felony `alive` / `dead` by its health.
static void LogUnseenAttack(AIFelonySystemFelonyManagerClass *self, ICharacter *victim, int alive, int dead) {
	struct MAv4 position = victim->GetPosition();   // vtable[3]
	float health = victim->GetHealth();             // vtable[121]
	self->LogAnonymousFelony(position, E_FEL_VEHICLE_NONE,
		(AIFelonySystemWeaponFelonyTypeEnum)(0.0f < health ? alive : dead), E_FEL_INCAR_WEAPON_NONE);
}

// cvt.w.s (the PS2 FPU truncates toward zero; out of range saturates).
static int32 TruncToInt(float f) {
	if (f >= 2147483648.0f) {
		return 0x7fffffff;
	}
	if (f < -2147483648.0f) {
		return (int32)0x80000000u;
	}
	return (int32)f;
}

// The inlined fixed_map operator[]: the suspect at `key`, inserting a default one (built in a temporary,
// copied into the pair handed to insert; both temporaries destroyed after it, pair first) when absent.
static AIFelonySystemFelonySuspectClass &SuspectEntry(AIFelonySystemFelonyManagerClass *self, CAutoPtr_const_ICharacter_int_ key) {
	auto er = self->m_FelonySuspectsMap.equal_range(key);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		return ((SuspectNode *)er.first.debug.ptr)->value.second;
	}
	AIFelonySystemFelonySuspectClass blank;
	pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass_ entry = { key, blank };
	auto it = self->m_FelonySuspectsMap.m_list.insert(er.first, entry);
	return ((SuspectNode *)it.debug.ptr)->value.second;
}

// The lanes of a VU0 4-component dot product, summed as the asm does: ((x + y) + z) + w.
static float Dot4(const float *a, const float *b) {
	float sum = a[0] * b[0] + a[1] * b[1];
	sum = sum + a[2] * b[2];
	return sum + a[3] * b[3];
}
// m_theChaseCarAllocationClassArray entry without a chase target.
static void ClearAllocation(AIFelonySystemChaseCarAllocationClass &alloc) {
	alloc.m_piChaseTarget.m_pPointer = nullptr;
	alloc.m_rFelonyLevel = 0.0f;
	alloc.m_ui8TotalNumChaseCarsRequired = 0;
	alloc.m_ui8NumChaseCarsRequired = 0;
}
// UpdateFelonVisibility: is the line from the pursuer to the felon blocked by the road the pursuer is on
// (the felon off that road's sides, or the road's end bounders in between)?
static bool RoadBlocksView(AI__Atlas__Class &atlas, struct MAv4 &pursuerPosition, struct MAv4 &felonPosition, const float *toFelon) {
	struct MAv4 closestRoadPosition;
	AP_SET4(closestRoadPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	float closestRoadParameter = 0.0f;
	float closestRoadDistanceSquared = 0.0f;
	AI__Road__Class *road = atlas.closestRoadPtr(pursuerPosition, closestRoadParameter, closestRoadDistanceSquared, closestRoadPosition, true, true);
	struct MAv4 felonClosestRoadPosition;
	AP_SET4(felonClosestRoadPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	float felonClosestRoadDistanceSquared = 0.0f;
	float t = road->AI__Road__Class::closestParameter(felonPosition, felonClosestRoadDistanceSquared, felonClosestRoadPosition);
	int lanes = road->m_normalLaneArraySizeArray[0] + road->m_normalLaneArraySizeArray[1] + road->m_pavementLaneArraySize + road->m_parkingLaneArraySize;
	float width = (float)lanes;
	width = width + width;
	if (0.0f < t && t < 1.0f) {
		float widthSquared = width * width;
		return closestRoadDistanceSquared < widthSquared * 0.25f && widthSquared < felonClosestRoadDistanceSquared;
	}
	for (int e = 0; e < 2; e++) {
		struct MAv4 tangent = road->AI__Road__Class::tangentDirectionUnit((AIExtremityEnum)e);
		const float *tg = AP_F4(tangent.m_Vector);
		// vopmula / vopmsub: tangent x (0, 1, 0); w lane 0
		float bounder[4] = { tg[1] * 0.0f - 1.0f * tg[2], tg[2] * 0.0f - 0.0f * tg[0], tg[0] * 1.0f - 0.0f * tg[1], 0.0f };
		for (int l = 0; l < 4; l++) {
			bounder[l] = bounder[l] * width;
		}
		struct MAv4 end = road->AI__Road__Class::position((AIExtremityEnum)e);
		const float *ep = AP_F4(end.m_Vector);
		const float *pp = AP_F4(pursuerPosition.m_Vector);
		float start[4], rel[4], span[4];
		for (int l = 0; l < 4; l++) {
			start[l] = ep[l] - bounder[l];
			span[l] = bounder[l] * 2.0f;
			rel[l] = pp[l] - start[l];
		}
		float den = toFelon[0] * span[2] - toFelon[2] * span[0];
		if (den == 0.0f) {
			continue;
		}
		float inv = 1.0f / den;
		float along = (rel[2] * span[0] - rel[0] * span[2]) * inv;
		float sight = (rel[2] * toFelon[0] - rel[0] * toFelon[2]) * inv;
		if (0.0f <= along && along <= 1.0f && (sight < 0.0f || 1.0f < sight)) {
			return true;
		}
	}
	return false;
}

// Step: copDiff from the active life event (an inlined switch).
static int CopDifficultyForLifeEvent(int e) {
	if (e == 0x6f || e == 0x27 || e == 0x18 || (2 <= e && e < 5) || e == 0x61 || e == 0x5a || e == 0x68 ||
		(0x9e <= e && e < 0xa0) || e == 0x15e || (0x169 <= e && e < 0x16d) || (0x177 <= e && e < 0x17b)) {
		return 2;
	}
	return 0;
}
// Step: the three felony status tables of a suspect.
enum StepFelonyKind { kStepVehicleFelony, kStepWeaponFelony, kStepInCarWeaponFelony };
// The felony data table entry whose m_ui8IncrementFelonyValue the PS2 reads for the minimum check: it always
// indexes AIFelonySystemVehicleFelonyDataClassArray, even for weapon felonies; weapon index 17 reads one entry past
// its end, which is AIFelonySystemWeaponFelonyDataClassArray[0] in the PS2 data layout.
static uint8 MinimumCheckIncrement(uint32 i) {
	if (i < (uint32)E_FEL_VEHICLE_NUM_OF) {
		return _32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[i].m_ui8IncrementFelonyValue;
	}
	return _32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[i - (uint32)E_FEL_VEHICLE_NUM_OF].m_ui8IncrementFelonyValue;
}
// A felony (re)offence: raise the first chase status' felony levels by the data table entry, inlined twice per kind.
static void RaiseFelonyLevel(AIFelonySystemFelonyManagerClass *self, AIFelonySystemFelonySuspectClass &S, StepFelonyKind kind,
							 uint32 i, const AIFelonySystemFelonyDataClass &data, FelonySystemFelonyStatusClass &status) {
	FelonySystemChaseStatusClass &CS0 = S.m_ChaseStatusArray[0];
	AIFelonySystemCopRadioSampleManagerClass &radio = self->m_CopRadioSampleManager;
	float level;
	if (kind == kStepWeaponFelony) {
		CS0.m_bIsWanted = true;
		level = CS0.m_rWeaponFelonyLevel;
	} else {
		level = CS0.m_bRelevantFelonyLevelIsVehicles ? CS0.m_rCurrentVehiclesFelonyLevel : CS0.m_rVehicleFelonyLevel;
	}
	uint32 percent = (uint32)TruncToInt(level * 100.0f);
	if (&S == self->m_thePlayerFelonySuspectPtr) {
		uint32 event;
		if (kind == kStepVehicleFelony) {
			radio.m_eLastVehicleFelonyType = (AIFelonySystemVehicleFelonyTypeEnum)i;
			event = 7;
		} else if (kind == kStepWeaponFelony) {
			radio.m_eLastWeaponFelonyType = (AIFelonySystemWeaponFelonyTypeEnum)i;
			event = 8;
		} else {
			radio.m_eLastInCarWeaponFelonyType = (AIFelonySystemInCarWeaponFelonyTypeEnum)i;
			event = 9;
		}
		radio.m_bFelonyIsAnonymous = false;
		radio.m_CopRadioEventStatusClassArray[event].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
	}
	if (percent < data.m_ui8MaximumFelonyValue) {
		const float kPercent = BITCAST(float, 0x3c23d70au);   // 0.01
		if (percent + MinimumCheckIncrement(i) < data.m_ui8MinimumFelonyValue) {
			float minimum = (float)(int)data.m_ui8MinimumFelonyValue * kPercent;
			if (kind == kStepWeaponFelony) {
				float sum = CS0.m_rVehicleFelonyLevel + minimum;
				CS0.m_rWeaponFelonyLevel = minimum;
				if (1.0f < sum) {
					CS0.m_rVehicleFelonyLevel = 1.0f - minimum;
				}
			} else if (CS0.m_bRelevantFelonyLevelIsVehicles) {
				CS0.m_rCurrentVehiclesFelonyLevel = minimum;
			} else {
				float sum = minimum + CS0.m_rWeaponFelonyLevel;
				CS0.m_rVehicleFelonyLevel = minimum;
				if (1.0f < sum) {
					CS0.m_rWeaponFelonyLevel = 1.0f - minimum;
				}
			}
		} else {
			float increment = (float)(int)data.m_ui8IncrementFelonyValue * kPercent;
			if (kind == kStepWeaponFelony) {
				float weapon = CS0.m_rWeaponFelonyLevel + increment;
				CS0.m_rWeaponFelonyLevel = weapon;
				if (1.0f < weapon) {
					CS0.m_rWeaponFelonyLevel = 1.0f;
				}
				if (1.0f < CS0.m_rVehicleFelonyLevel + CS0.m_rWeaponFelonyLevel) {
					CS0.m_rVehicleFelonyLevel = 1.0f - CS0.m_rWeaponFelonyLevel;
				}
			} else if (CS0.m_bRelevantFelonyLevelIsVehicles) {
				float current = CS0.m_rCurrentVehiclesFelonyLevel + increment;
				CS0.m_rCurrentVehiclesFelonyLevel = current;
				if (1.0f < current) {
					CS0.m_rCurrentVehiclesFelonyLevel = 1.0f;
				}
			} else {
				float vehicle = CS0.m_rVehicleFelonyLevel + increment;
				CS0.m_rVehicleFelonyLevel = vehicle;
				if (1.0f < vehicle) {
					CS0.m_rVehicleFelonyLevel = 1.0f;
				}
				if (1.0f < CS0.m_rVehicleFelonyLevel + CS0.m_rWeaponFelonyLevel) {
					CS0.m_rWeaponFelonyLevel = 1.0f - CS0.m_rVehicleFelonyLevel;
				}
			}
		}
		CS0.m_bHasJustGainedFelony = true;
	}
	status.m_ui32FelonyStatusReOffendTimer = data.m_ui32FelonyStatusReOffendTimerLimit;
}
// One table: debounce each felony flag into its status, then raise the felony on a new or repeated offence.
static void StepFelonyStatusArray(AIFelonySystemFelonyManagerClass *self, AIFelonySystemFelonySuspectClass &S, StepFelonyKind kind,
								  FelonySystemFelonyStatusClass *statusArray, const AIFelonySystemFelonyDataClass *dataArray, uint32 count) {
	for (uint32 i = 0; i < count; i++) {
		FelonySystemFelonyStatusClass &status = statusArray[i];
		const AIFelonySystemFelonyDataClass &data = dataArray[i];
		bool flag = status.m_bFelonyFlag;
		if (flag == status.m_bFelonyStatus) {
			status.m_ui32FelonyStatusToggleTimer = flag ? data.m_ui32FelonyStatusToggleTimerLimitOff : data.m_ui32FelonyStatusToggleTimerLimitOn;
		} else if (status.m_ui32FelonyStatusToggleTimer != 0) {
			status.m_ui32FelonyStatusToggleTimer = status.m_ui32FelonyStatusToggleTimer - 1;
		} else {
			status.m_bFelonyStatus = flag;
			status.m_ui32FelonyStatusToggleTimer = status.m_bFelonyStatus ? data.m_ui32FelonyStatusToggleTimerLimitOff : data.m_ui32FelonyStatusToggleTimerLimitOn;
			if (status.m_bFelonyStatus) {
				RaiseFelonyLevel(self, S, kind, i, data, status);
			}
		}
		if (status.m_bFelonyStatus) {
			if (status.m_ui32FelonyStatusReOffendTimer != 0) {
				status.m_ui32FelonyStatusReOffendTimer = status.m_ui32FelonyStatusReOffendTimer - 1;
			} else {
				RaiseFelonyLevel(self, S, kind, i, data, status);
			}
		}
		status.m_bFelonyFlag = false;
	}
}
// Step: max over the contributors (felony, weapon felony, time at large, chase duration) scaled by one factor table,
// walked from the last contributor down as the PS2 does.
static float MaxContribution(const float *contributor, const float *scale) {
	float best = 0.0f;
	for (int k = 3; k >= 0; k--) {
		float value = contributor[k] * scale[k];
		if (best < value) {
			best = value;
		}
	}
	return best;
}
// Step: skid test on the felon's vehicle (vtable[71] GetVehicle__c, IVehicle vtable[26] GetHandling, IQueryHandling vtable[12]).
static float FelonVehicleSkid(CCharacter *character, bool rearWheel) {
	IVehicle *vehicle = const_cast<IVehicle *>(character->GetVehicle__c().m_pPointer);
	return vehicle->GetHandling().m_pPointer->IsSkidding(rearWheel);
}

// UpdateFelonPursuitAssignment: the suspects sharing this one's vehicle are chased too.
static void ChaseSuspectsSharingVehicle(AIFelonySystemFelonyManagerClass *self, SuspectNode *node, uint32 type) {
	const IVehicle *vehicle = node->value.first.m_pPointer->GetVehicle__c().m_pPointer;   // vtable[71]
	if (vehicle == nullptr) {
		return;
	}
	struct fixed_list_node_pointers *end = &self->m_FelonySuspectsMap.m_list.m_end;
	for (struct fixed_list_node_pointers *o = self->m_FelonySuspectsMap.m_list.m_end.next; o != end; o = o->next) {
		if (o == (struct fixed_list_node_pointers *)node) {
			continue;
		}
		SuspectNode *other = (SuspectNode *)o;
		if (other->value.first.m_pPointer->GetVehicle__c().m_pPointer == vehicle) {
			FelonySystemChaseStatusClass &CS = other->value.second.m_ChaseStatusArray[type];
			CS.m_bIsBeingChased = true;
			CS.m_ui16ChasersNotAwareTimer = 1200;
		}
	}
}
// UpdateFelonPursuitAssignment: siren lights on (vtable[56] ActivateLamp 0x50..0x53) when patrolling as cop cars.
static void SirensOn(IVehicle *vehicle, uint32 type) {
	if (vehicle == nullptr || type != 0) {
		return;
	}
	for (int lamp = 0x50; lamp <= 0x53; lamp++) {
		vehicle->ActivateLamp((ePartSubType)lamp, true, false);
	}
}
// UpdateFelonPursuitAssignment: a cop car joining a chase stops looking like a civilian.
static void DropCivilianCover(AIFelonySystemPatrolCharacterClass *pc) {
	if (pc->m_bIsStillCiv) {
		pc->m_bIsStillCiv = false;
		pc->m_piPatrolVehicle.m_pPointer->m_bIsStillCiv = false;
		AIFelonySystemPatrolCharacterClass *passenger = pc->m_piPatrolVehicle.m_pPointer->m_piVehiclePassenger.m_pPointer;
		if (passenger != nullptr) {
			passenger->m_bIsStillCiv = false;
		}
	}
}
// UpdateFelonPursuitAssignment: put a driving cop's car on the target, or take it off when it waits for a passenger.
static AICopCarCoordinatorClass *PursueInCar(ICopCarAIManager *copCars, AIFelonySystemPatrolCharacterClass *pc, AIChaseTargetClass *target, uint32 type) {
	if (pc->m_piPatrolVehicle.m_pPointer->m_bIsWaitingForPassenger) {
		copCars->RemoveVehicleFromPursuit(pc->m_theChasePurser, (AIFelonySystemChaseCarTypeEnum)type);   // vtable[29]
		return nullptr;
	}
	CAutoPtr_AIChaseTargetClass_int_ piTarget = { target };
	return copCars->SetVehicleInPursuit(pc->m_theChasePurser, piTarget, (AIFelonySystemChaseCarTypeEnum)type).m_pPointer;   // vtable[25]
}
// UpdateFelonPursuitAssignment: a cop leaves his car (taken off the moving object manager's list first).
static void CopGetsOut(CCharacter *character) {
	MovingObjectManagerElementClass element;
	element.m_type = MovingObjectManagerTypeCharacter;
	element.m_ptr.m_pPointer = static_cast<IMovingObject *>(character);
	((MovingObjectManagerClass *)_7hamster_g_aSingletons[ESingletonType_movingObjectManager])->addMovingObject(element);
	_Q22AI3Cop_manager.characterGetOutOfVehicle(*character);
}

// UpdatePatrolPingIn: the inlined HamsterRandomClass::asInt32 (lagged additive generator, 17 words).
static int32 HamsterNext(HamsterRandomClass &rnd) {
	int index = rnd.m_index != 0 ? rnd.m_index - 1 : 16;
	rnd.m_index = index;
	rnd.m_state[index] += rnd.m_state[(index + 5) % 17];
	return rnd.m_state[rnd.m_index];
}
// (float)(uint32)r: the asm halves odd values ((r >> 1) | (r & 1)) before cvt.s.w and doubles back.
static float UIntToFloat(uint32 r) {
	return (float)r;
}
typedef struct fixed_list_AIFelonySystemFelonyManagerClass__AIFelonySystemPotentialPingPosition_64_ri__fuz_container_failure_policy_ PingList;
typedef struct fixed_list_node_AIFelonySystemPotentialPingPosition_ PingNode;
// The inlined fixed_list::clear (pop_back m_size times, each node to the head of the free list).
static void PingListClear(PingList &list) {
	for (size_t n = list.m_allocator.m_size; n != 0; n--) {
		struct fixed_list_node_pointers *node = list.m_end.prev;
		struct fixed_list_node_pointers *prev = node->prev;
		node->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = node;
		list.m_allocator.m_num_freed++;
		list.m_allocator.m_size--;
		prev->next = &list.m_end;
		list.m_end.prev = prev;
	}
}
// The inlined fixed_list::push_back (a freed node if any, else the next never-used one).
static void PingListPushBack(PingList &list, uint32 index, float score0, float score1) {
	struct fixed_list_node_pointers *node = list.m_allocator.m_next_free;
	if (list.m_allocator.m_num_freed == 0) {
		list.m_allocator.m_next_free = &(((PingNode *)node) + 1)->pointers;
	} else {
		list.m_allocator.m_next_free = node->prev;
		list.m_allocator.m_num_freed--;
	}
	PingNode *ping = (PingNode *)node;
	ping->value.m_RoadIntersectionIndex = index;
	ping->value.m_PatrolVehiclePingScoreArray[0] = score0;
	ping->value.m_PatrolVehiclePingScoreArray[1] = score1;
	list.m_allocator.m_size++;
	node->prev = list.m_end.prev;
	node->next = &list.m_end;
	list.m_end.prev->next = node;
	list.m_end.prev = node;
}
// Function-static AIPingRoadDoughnutIntersectionClass DoughnutIntersectionArray[64], built once.
static void InitDoughnuts(struct AIPingRoadDoughnutIntersectionClass *array) {
	for (int k = 0; k < 64; k++) {
		array[k].m_roadPtr = nullptr;
		array[k].m_pingSpacePosition.m_Vector.v[0] = 0.0f;
		array[k].m_pingSpacePosition.m_Vector.v[1] = 0.0f;
		array[k].m_pingSpaceDirectionUnit.m_Vector.v[0] = 0.0f;
		array[k].m_pingSpaceDirectionUnit.m_Vector.v[1] = 1.0f;
		array[k].m_parameter = 0.0f;
	}
}
// UpdatePatrolPingIn: the two ping-in scores of a doughnut intersection heading `h` (same code in both ping loops).
static void PingScores(const float *h, float predominantS, float predominantT, float predominantCut, const struct MAv2 &spoolVelocity,
		float spoolSpeedSquared, const struct AIVector2FloatClass &desired, bool fromPlayer, float &score0, float &score1) {
	float cosPredominant = predominantS * h[0] + predominantT * h[1];
	float cosSpool = spoolVelocity.m_Vector.v[0] * h[0] + spoolVelocity.m_Vector.v[1] * h[1];
	float cosDesired = desired.m_s * h[0] + desired.m_t * h[1];
	score0 = 0.0f;
	score1 = 0.0f;
	if (predominantCut < cosPredominant) {
		if (spoolSpeedSquared < 100.0f || 0.5f < cosSpool) {
			score0 = cosDesired + 1.0f;
		}
		if (fromPlayer && 400.0f < spoolSpeedSquared && BITCAST(float, 0x3f3504f3u) < cosSpool) {   // 0.70710677
			score1 = cosDesired + 1.0f;
		}
	}
}
// UpdatePatrolPingIn foot path: keep the two lane positions furthest from the road centre.
static void ConsiderLanePosition(const float *p, const float *roadPosition, float *furthest, float *second, float &dFurthest, float &dSecond) {
	float dx = p[0] - roadPosition[0];
	float dy = p[1] - roadPosition[1];
	float dz = p[2] - roadPosition[2];
	float d2 = dx * dx + dy * dy + dz * dz;
	if (dFurthest < d2) {
		second[0] = furthest[0]; second[1] = furthest[1]; second[2] = furthest[2];
		dSecond = dFurthest;
		dFurthest = d2;
		furthest[0] = p[0]; furthest[1] = p[1]; furthest[2] = p[2];
	} else if (dSecond < d2) {
		second[0] = p[0]; second[1] = p[1]; second[2] = p[2];
		dSecond = d2;
	}
}
static float WrapPi(float h) {
	if (BITCAST(float, 0x40490fdbu) < h) {   // pi
		return h - BITCAST(float, 0x40c90fdbu);   // 2 pi
	}
	if (h < BITCAST(float, 0xc0490fdbu)) {
		return h + BITCAST(float, 0x40c90fdbu);
	}
	return h;
}

// 0x12e018 AIFelonySystemFelonyManagerClass::AIFelonySystemFelonyManagerClass
AIFelonySystemFelonyManagerClass::AIFelonySystemFelonyManagerClass() {
	// locals in the PS2 build (incl. inlined callees):
	// AIFelonySystemCityEnum eCity;
	// struct AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
	// uint32 counter;
  AIFelonySystemCopRadioEventStatusClass *pAVar1;
  AIFelonySystemChaseCarAllocationClass *pAVar2;
  CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ *pCVar3;
  ECCMEra era;
  long era2;
  fixed_list_node_pointers *pfVar6;
  fixed_list_node_pointers *pfVar7;
  AIFelonySystemPatrolDataClass *pAVar8;
  int counter;
  AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
  
  pfVar7 = &(this->m_FelonySuspectsMap).m_list.m_end;
  pfVar6 = &(this->m_FelonyVehicleMap).m_list.m_end;

  pAVar8 = this->m_PatrolDataArray;

  (this->m_FelonySuspectsMap).m_list.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_FelonySuspectsMap;
  (this->m_FelonySuspectsMap).m_list.m_end.prev = pfVar7;
  (this->m_FelonyVehicleMap).m_list.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_FelonyVehicleMap;
  (this->m_FelonyVehicleMap).m_list.m_end.prev = pfVar6;
  (this->m_theAnonymousFelonyEvent).m_AnonymousFelonyEventChaseTarget.m_rAttractionStrength = 60.0f;
  (this->m_theAnonymousFelonyEvent).m_eStatus = E_AFS_CLOSED;
  (this->m_theAnonymousFelonyEvent).m_AnonymousFelonyEventChaseTarget.m_ui8BehaviourFlags = '\x01';
  (this->m_FelonySuspectsMap).m_list.m_allocator.m_num_freed = 0;
  (this->m_FelonySuspectsMap).m_list.m_allocator.m_size = 0;
  (this->m_FelonySuspectsMap).m_list.m_end.next = pfVar7;
  this->m_thePlayerFelonySuspectPtr = nullptr;
  (this->m_pPlayersLastVehicle).m_pPointer = nullptr;
  (this->m_FelonyVehicleMap).m_list.m_allocator.m_num_freed = 0;
  (this->m_FelonyVehicleMap).m_list.m_allocator.m_size = 0;
  (this->m_FelonyVehicleMap).m_list.m_end.next = pfVar6;
  (this->m_theAnonymousFelonyEvent).m_AnonymousFelonyEventChaseTarget.m_piTargetCharacter.m_pPointer
       = nullptr;
  (this->m_theAnonymousFelonyEvent).m_AnonymousFelonyEventChaseTarget.m_piTargetMovingObject.
  m_pPointer = nullptr;
  *(uint32_t *)&(this->m_theAnonymousFelonyEvent).m_AnonymousFelonyEventChaseTarget.eTargetType =
       3;
  (this->m_theAnonymousFelonyEvent).m_bBlocked = false;
  this->m_eCopAlertStatus = E_CAS_PASSIVE;
  this->m_iMissionHelicopterInUse = 0;
  this->m_ui32StepCounter = 0;
  this->m_ui8currentPatrolCarTypeAsInt = '\0';
  // PS2: here it calls the AIFelonySystemPatrolDataClass ctor (0x1391c8) on m_PatrolDataArray[0..1]; C++ constructs
  // that member array before this body, so a placement-new loop here ran each ctor (and its seed) twice.
  (this->m_CopRadioSampleManager).m_bPlayerIsBeingChased = false;
  (this->m_CopRadioSampleManager).m_bPlayerHasBeenDealtWith = false;
  (this->m_CopRadioSampleManager).m_ui32TimeOfLastReportage = 0;
  (this->m_CopRadioSampleManager).m_ui8SizeOfLastReportage = '\0';
  pAVar8 = this->m_PatrolDataArray;
  (this->m_CopRadioSampleManager).m_eLastVehicleFelonyType = E_FEL_VEHICLE_NONE;
  (this->m_CopRadioSampleManager).m_eLastWeaponFelonyType = E_FEL_WEAPON_NONE;
  (this->m_CopRadioSampleManager).m_eLastInCarWeaponFelonyType = E_FEL_INCAR_WEAPON_NONE;
  (this->m_CopRadioSampleManager).m_bFelonyIsAnonymous = true;
  (this->m_CopRadioSampleManager).m_eCurrentHeading = E_CRH_NONE;
  (this->m_CopRadioSampleManager).m_ui32EventTimer = 1000;
  ((HamsterRandomClass *)(&(this->m_CopRadioSampleManager).m_HamsterRandom))->seed(0x1e22b);
  pfVar7 = &(this->m_theFelonyPotentialPingPositionList).m_end;
  pAVar2 = this->m_theChaseCarAllocationClassArray;
  counter = 0x14;
  pAVar1 = (this->m_CopRadioSampleManager).m_CopRadioEventStatusClassArray;
  do {
    pAVar1->m_ui32TimeOfLastEventOccurance = 0;
    counter = counter + -1;
    pAVar1->m_ui32TimeOfLastEventReportage = 0;
    pAVar1 = pAVar1 + 1;
  } while (counter != -1);
  (this->m_theFelonyPotentialPingPositionList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_theFelonyPotentialPingPositionList;
  (this->m_theFelonyPotentialPingPositionList).m_end.prev = pfVar7;
  counter = 5;
  (this->m_theFelonyPotentialPingPositionList).m_allocator.m_num_freed = 0;
  (this->m_theFelonyPotentialPingPositionList).m_allocator.m_size = 0;
  (this->m_theFelonyPotentialPingPositionList).m_end.next = pfVar7;
  do {
    (pAVar2->m_piChaseTarget).m_pPointer = nullptr;
    counter = counter + -1;
    pAVar2->m_rFelonyLevel = 0.0f;
    pAVar2->m_bRecalcNeeded = true;
    pAVar2->m_ui8NumChaseCarsRequired = '\0';
    pAVar2->m_ui8TotalNumChaseCarsRequired = '\0';
    pAVar2->m_bChaseCarAllocated = false;
    pAVar2 = pAVar2 + 1;
  } while (counter != -1);
  for (counter = 8; counter != -1; counter = counter + -1) {
  }
  ((HamsterRandomClass *)(&this->m_HamsterRandom))->seed(0x1e22b);
  (this->m_v2PredominantPrimarySpoolCentreVelocity).m_s = 0.0f;
  (this->m_v2PredominantPrimarySpoolCentreVelocity).m_t = 0.0f;
  counter = 5;
  this->m_ui8headingDirectionUpateTimer = '\0';
  (this->m_v3playerFelonPositionVector).m_x = 0.0f;
  pAVar2 = this->m_theChaseCarAllocationClassArray + 5;
  (this->m_v3playerFelonPositionVector).m_y = 0.0f;
  (this->m_v3playerFelonPositionVector).m_z = 0.0f;
  this->m_bFelonOverHalf = false;
  this->m_bCopsSecondaryVehiclePriorityHasBeenSetToRequired = false;
  this->m_bNoCops = false;
  do {
    (pAVar2->m_piChaseTarget).m_pPointer = nullptr;
    counter = counter + -1;
    pAVar2 = pAVar2 + -1;
  } while (counter != -1);
  counter = 9;
  pCVar3 = this->m_thePatrolCharacterArray + 9;
  do {
    pCVar3->m_pPointer = nullptr;
    counter = counter + -1;
    pCVar3 = pCVar3 + -1;
  } while (counter != -1);
  era2 = ((CInitialisationData *)(_7hamster_g_aSingletons[ESingletonType_InitialisationData]))->GetEra();
  currentPursuitDifficultyParameterPacket.m_rChasePopulationDensity =
       _32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[0].m_rChasePopulationDensity;
  currentPursuitDifficultyParameterPacket.m_rPursuitVehicleArmour =
       _32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[0].m_rPursuitVehicleArmour;
  pAVar8->Initialise(eCharacterRole_Cop, currentPursuitDifficultyParameterPacket.m_rChasePopulationDensity, '\x03', currentPursuitDifficultyParameterPacket.m_rPursuitVehicleArmour, E_PATROLCARTYPE_COP);
  pAVar8->AddChaseCarVehicleType(_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleTypeArray[era2 == 1], false);
  pAVar8->AddChaseCarVehicleType(_32AIFelonySystemFelonyManagerClass_AIFelonySystemSecondaryVehicleTypeArray[era2 == 1], true);
  era = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->GetEra();
  if (era == ECCMEra_Now) {
    pAVar8->AddChaseCarWeaponType(eWeapon00_Beretta);
  }
  else {
    pAVar8->AddChaseCarWeaponType(eWeapon70_Revolver);
  }
  ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + 1))->Initialise(eCharacterRole_Goon, 0.0f, '\0', 8.0f, E_PATROLCARTYPE_GOON);
}

// 0x12e3b8 AIFelonySystemFelonyManagerClass::~AIFelonySystemFelonyManagerClass
AIFelonySystemFelonyManagerClass::~AIFelonySystemFelonyManagerClass() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 currentPatrolCarTypeAsInt;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIFelonySystemFelonyManagerClass__AIFelonySystemPotentialPingPosition_64_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_IVehicle_int__float__20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
	// Hand-written from the asm (0x12e3b8). After the body the PS2 destroys m_PatrolDataArray[1], [0] (C++ does
	// that here too: the only member with a destructor), walks the vehicle map (trivial elements) and destroys
	// each suspect still linked in m_FelonySuspectsMap: that walk is written out below.
	for (uint32 currentPatrolCarTypeAsInt = 0; currentPatrolCarTypeAsInt < 2; currentPatrolCarTypeAsInt++) {
		this->DeleteAllChaseEntities((AIFelonySystemPatrolCarTypeEnum)currentPatrolCarTypeAsInt);
	}
	this->RemoveAllFelonySuspects();
	SpoolableResourceManager *spool = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
	if (spool != nullptr) {
		ECCMEra era = ((CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager])->GetEra();
		SpooledEntryID type = (SpooledEntryID)(uint16_t)_32AIFelonySystemFelonyManagerClass_AIFelonySystemSecondaryVehicleTypeArray[era != ECCMEra_Now ? 0 : 1];
		if (spool->IsEntityLoaded(SpooledPackageType_Vehicles, type) && this->m_bCopsSecondaryVehiclePriorityHasBeenSetToRequired) {
			spool->SetEntityPriority(SpooledPackageType_Vehicles, type, (ESpoolPriority)2);
		}
	}
	struct fixed_list_node_pointers *end = &this->m_FelonySuspectsMap.m_list.m_end;
	for (struct fixed_list_node_pointers *it = end->next; it != end;) {
		struct fixed_list_node_pointers *next = it->next;
		((SuspectNode *)it)->value.second.~AIFelonySystemFelonySuspectClass();
		it = next;
	}
}

// 0x12e5b8 AIFelonySystemFelonyManagerClass::Step
void AIFelonySystemFelonyManagerClass::Step(struct AI__Atlas__Class &atlas) {
	// locals in the PS2 build (incl. inlined callees):
	// int currentLifeEventID;
	// bool playerWasBeingChased;
	// AIFelonySystemPatrolCarTypeEnum currentPatrolCarType;
	// struct MAv4 anonFelonyPosition;
	// MAreal result;
	// struct MAv4 currentPosition;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// uint32 currentPatrolCarTypeAsInt;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_IVehicle_int_ vehicle;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ j;
	// MAreal felonSpeed;
	// struct MAv4 felonPosition;
	// struct AI__Road__NormalLane__Class *closestAIRoadNormalLanePtr;
	// MAreal closestAILaneDistanceSquared;
	// struct MAv4 closestAILaneAICurvePosition;
	// MAreal closestAILaneAICurveParameter;
	// AIDirectionEnum closestAILaneAIDirection;
	// float closestRoadParameter;
	// float closestRoadDistanceSquared;
	// struct MAv4 closestRoadPosition;
	// struct AI__Road__Class *closestRoad;
	// uint128_t t1;
	// uint128_t t2;
	// struct AIVector3FloatClass v3LaneHeading;
	// struct MAv4 felonHeadingVector;
	// struct AIVector3FloatClass v3FelonHeadingVector;
	// MAreal cosAngleBetweenFelonHeadingAndLaneHeading;
	// float x;
	// float y;
	// float z;
	// AIExtremityEnum roadExtremity;
	// uint32 currentVehicleFelonyAsInt;
	// uint32 currentVehicleFelonyAsIntegerPercent;
	// uint32 inTimeOfLastEventOccurance;
	// uint32 currentWeaponFelonyAsInt;
	// uint32 currentWeaponFelonyAsIntegerPercent;
	// uint32 currentInCarWeaponFelonyAsInt;
	// struct CAutoPtr_AICopCarCoordinatorClass_int_ AICopCarCoordinatorPtr;
	// AIFelonySystemPatrolCarTypeEnum patrolCarType;
	// float chaseCarParameterContributorArray[4];
	// MAreal desiredChaseCarObstruction;
	// MAreal desiredChaseCarAggression;
	// MAreal desiredChaseCarPower;
	// MAreal desiredChaseCarRisk;
	// uint8 currentChaseCarParameterContributor;
	// MAreal inCopObstruction;
	// MAreal inCopAggresion;
	// MAreal inCopPower;
	// struct AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
	// MAreal inChaseCarArmourLevel;
	// MAreal inChaseCarPatrolDensity;
	// uint32 counter;
	// bool bAware;
	// Hand-written from the asm (0x12e5b8).
	copDiff = CopDifficultyForLifeEvent(GetLifeProgression().GetActiveLifeEventID());
	AIFelonySystemAnonymousFelonyEventClass &anonymous = this->m_theAnonymousFelonyEvent;
	if (anonymous.m_eStatus == E_AFS_ASSIGNED) {
		CLifeSystem *life = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
		IPlayer *player = life->GetPlayer(EPlayer1);
		if (player != nullptr) {
			struct MAv4 target = anonymous.m_AnonymousFelonyEventChaseTarget.GetTargetPosition();
			struct MAv4 playerPosition = player->GetPosition();   // vtable[3]
			const float *tp = AP_F4(target.m_Vector);
			const float *pp = AP_F4(playerPosition.m_Vector);
			float d[4];
			for (int l = 0; l < 4; l++) {
				d[l] = tp[l] - pp[l];
			}
			if (40000.0f < Dot4(d, d)) {
				anonymous.m_eStatus = E_AFS_CLOSED;
			}
		}
	}
	if (anonymous.m_eStatus == E_AFS_ATTENDED) {
		uint16 timer = anonymous.m_ui16AnonymousFelonyAttendTimer;
		if (timer != 0) {
			uint16 left = (uint16)(timer - 1);
			anonymous.m_ui16AnonymousFelonyAttendTimer = left;
			if (left == 0) {
				struct MAv4 position = anonymous.m_AnonymousFelonyEventChaseTarget.GetTargetPosition();
				float *pv = AP_F4(position.m_Vector);
				pv[0] = pv[0] < 0.0f ? pv[0] + 5000.0f : pv[0] - 5000.0f;
				pv[2] = pv[2] < 0.0f ? pv[2] + 5000.0f : pv[2] - 5000.0f;
				this->LogAnonymousFelony(position, E_FEL_VEHICLE_NONE, E_FEL_WEAPON_CIV_WOUND, E_FEL_INCAR_WEAPON_NONE);
			}
		}
	}
	this->m_CopRadioSampleManager.Step();
	bool wasNotAware = false;
	if (this->m_thePlayerFelonySuspectPtr != nullptr) {
		wasNotAware = this->m_thePlayerFelonySuspectPtr->m_ChaseStatusArray[0].m_ui16ChasersNotAwareTimer != 0;
	}
	const uint32 type = this->m_ui8currentPatrolCarTypeAsInt;
	struct fixed_list_node_pointers *suspectsEnd = &this->m_FelonySuspectsMap.m_list.m_end;
	// Chase status timers and suspicion.
	for (struct fixed_list_node_pointers *it = suspectsEnd->next; it != suspectsEnd; it = it->next) {
		AIFelonySystemFelonySuspectClass &S = ((SuspectNode *)it)->value.second;
		for (uint32 c = 0; c < 2; c++) {
			FelonySystemChaseStatusClass &CS = S.m_ChaseStatusArray[c];
			if (0.0f < CS.m_rVehicleFelonyLevel + CS.m_rWeaponFelonyLevel) {
				CS.m_ui16TimeAtLarge = (uint16)(CS.m_ui16TimeAtLarge + 1);
			} else {
				CS.m_ui16TimeAtLarge = 0;
			}
			if (CS.GetRelevantFelonyLevelIsVehicles() || !(0.0f < CS.m_rVehicleFelonyLevel + CS.m_rWeaponFelonyLevel)) {
				float speed = CS.m_theChaseTarget.m_pPointer->GetTargetSpeed();
				uint32 compliance = ((uint32)TruncToInt(fabsf(speed) + 10.0f) & 0xffffu) << 5;
				if (!(31 < (int32)compliance)) {
					compliance = 32;
				}
				CS.m_ui16MaximumSpeedForCompliance = (uint16)compliance;
			} else if (0x20 < CS.m_ui16MaximumSpeedForCompliance) {
				CS.m_ui16MaximumSpeedForCompliance = (uint16)(CS.m_ui16MaximumSpeedForCompliance - 1);
			}
			if (CS.m_ui16ChasersNotAwareTimer != 0) {
				CS.m_ui16ChasersNotAwareTimer = (uint16)(CS.m_ui16ChasersNotAwareTimer - 1);
			}
			CS.UpdateSuspicion();
			if (CS.m_bIsBeingChased && !S.m_bIsOnFoot && !CS.m_bRelevantFelonyLevelIsVehicles) {
				CS.m_rCurrentVehiclesFelonyLevel = CS.m_rVehicleFelonyLevel + CS.m_rWeaponFelonyLevel;
			}
		}
		if (S.m_ui16CollisionFelonyImmunityTimer != 0) {
			S.m_ui16CollisionFelonyImmunityTimer = (uint16)(S.m_ui16CollisionFelonyImmunityTimer - 1);
		}
	}
	// Felonies the cops see or hear, then the felony status tables and the chase coordinator parameters.
	for (struct fixed_list_node_pointers *it = suspectsEnd->next; it != suspectsEnd; it = it->next) {
		AIFelonySystemFelonySuspectClass &S = ((SuspectNode *)it)->value.second;
		FelonySystemChaseStatusClass &CS0 = S.m_ChaseStatusArray[0];
		CCharacter *character = const_cast<CCharacter *>(S.m_pCharacter.m_pPointer);
		if (CS0.m_bIsBeingWatched || CS0.m_bIsBeingHeard) {
			if (character->GetVehicle__c().m_pPointer != nullptr) {   // vtable[71]
				bool skidding = true;
				if (FelonVehicleSkid(character, false) == 0.0f) {
					skidding = !(FelonVehicleSkid(character, true) == 0.0f);
				}
				if (skidding) {
					S.m_VehicleFelonyStatusArray[12].m_bFelonyFlag = true;
				}
			}
			if (CS0.m_bIsBeingWatched) {
				if (character->IsCharacterHoldingWeapon()) {   // vtable[146]
					if (CS0.m_rSuspicionLevel == 1.0f) {
						S.m_WeaponFelonyStatusArray[0].m_bFelonyFlag = true;
					} else if (character->GetVehicle__c().m_pPointer != nullptr) {
						const IVehicle *vehicle = character->GetVehicle__c().m_pPointer;
						for (struct fixed_list_node_pointers *o = this->m_FelonySuspectsMap.m_list.m_end.next; o != suspectsEnd; o = o->next) {
							SuspectNode *other = (SuspectNode *)o;
							if (other->value.first.m_pPointer->GetVehicle__c().m_pPointer == vehicle) {   // vtable[71]
								other->value.second.m_InCarWeaponFelonyStatusArray[0].m_bFelonyFlag = true;
							}
						}
					}
				}
				if (character->GetVehicle__c().m_pPointer != nullptr) {
					IMovingObject *moving = static_cast<IMovingObject *>(const_cast<IVehicle *>(character->GetVehicle__c().m_pPointer));
					float speed = moving->GetSpeed();   // IMovingObject vtable[7]
					moving = static_cast<IMovingObject *>(const_cast<IVehicle *>(character->GetVehicle__c().m_pPointer));
					struct MAv4 felonPosition = moving->GetPosition();   // vtable[3]
					if (!CS0.m_bIsBeingChased) {
						if (BITCAST(float, 0x4217fd41u) < speed) {   // 37.99732
							S.m_VehicleFelonyStatusArray[14].m_bFelonyFlag = true;
						} else if (BITCAST(float, 0x41fa55d0u) < speed) {   // 31.2919
							S.m_VehicleFelonyStatusArray[10].m_bFelonyFlag = true;
						}
					}
					if (this->m_ui32StepCounter == 0) {
						S.m_bCurrentWrongWayFlag = false;
						struct MAv4 closestRoadPosition;
						AP_SET4(closestRoadPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
						struct MAv4 closestLanePosition;
						AP_SET4(closestLanePosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
						float closestLaneDistanceSquared = BITCAST(float, 0x7f7fffffu);   // FLT_MAX
						float closestLaneParameter = 0.0f;
						AIDirectionEnum closestLaneDirection = (AIDirectionEnum)0;
						float closestRoadParameter = 0.0f;
						float closestRoadDistanceSquared = 0.0f;
						AI__Road__Class *road = atlas.closestRoadPtr(felonPosition, closestRoadParameter, closestRoadDistanceSquared, closestRoadPosition, true, true);
						AI__Road__NormalLane__Class *lane = nullptr;
						if (road != nullptr) {
							lane = road->closestNormalLanePtr(felonPosition, closestLaneDirection, closestLaneParameter, closestLaneDistanceSquared, closestLanePosition);
						}
						if (lane != nullptr) {
							if (!(closestLaneDistanceSquared < 5.0f)) {
								S.m_bIsOnRoad = false;
							} else if (0.0f < closestLaneParameter && closestLaneParameter < 1.0f) {
								if (!S.m_bIsOnRoad) {
									S.m_eCurrentSpeedLimit = road->speedLimit();
									S.m_bIsOnRoad = true;
								}
								if (5.0f < speed) {
									struct MAv4 tangent = lane->AI__Road__Lane__Class::tangentDirectionUnit(closestLaneParameter);
									const float *tg = AP_F4(tangent.m_Vector);
									struct MAv4 heading = character->GetHeadingVector();   // vtable[6]
									const float *hd = AP_F4(heading.m_Vector);
									float along = hd[0] * tg[0] + hd[1] * tg[1];
									along = along + hd[2] * tg[2];
									if (closestLaneDirection == AIDirectionAgainst) {
										along = -along;
									}
									if (along < BITCAST(float, 0x3f3504f3u)) {   // cos 45
										S.m_bCurrentWrongWayFlag = true;
									}
								}
							} else {
								if (S.m_bIsOnRoad) {
									Class__8_15720 *light = road->roadTrafficLightPtr((AIExtremityEnum)(0.5f <= closestLaneParameter ? 1 : 0));
									if (light != nullptr && light->m_state == Stop) {
										S.m_VehicleFelonyStatusArray[11].m_bFelonyFlag = true;
									}
								}
								S.m_bIsOnRoad = false;
							}
						}
					}
					if (S.m_bCurrentWrongWayFlag) {
						S.m_VehicleFelonyStatusArray[15].m_bFelonyFlag = true;
					}
				}
			}
		}
		StepFelonyStatusArray(this, S, kStepVehicleFelony, S.m_VehicleFelonyStatusArray,
							  _32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray, (uint32)E_FEL_VEHICLE_NUM_OF);
		StepFelonyStatusArray(this, S, kStepWeaponFelony, S.m_WeaponFelonyStatusArray,
							  _32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray, 18);
		StepFelonyStatusArray(this, S, kStepInCarWeaponFelony, S.m_InCarWeaponFelonyStatusArray,
							  _32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray, 10);
		if (this->m_ui32StepCounter == 0) {
			FelonySystemChaseStatusClass &CS = S.m_ChaseStatusArray[type];
			ICopCarAIManager *copCars = (ICopCarAIManager *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager];
			AICopCarCoordinatorClass *coordinator = copCars->GetChaseCoordinator(CS.m_theChaseTarget, (AIFelonySystemChaseCarTypeEnum)type).m_pPointer;   // vtable[10]
			if (coordinator != nullptr) {
				float contributor[4];
				contributor[0] = CS.m_rVehicleFelonyLevel;
				if (CS.m_rVehicleFelonyLevel < CS.m_rCurrentVehiclesFelonyLevel) {
					contributor[0] = CS.m_rCurrentVehiclesFelonyLevel;
				}
				contributor[1] = CS.m_rWeaponFelonyLevel;
				contributor[2] = (float)(int)CS.m_ui16TimeAtLarge;
				contributor[3] = (float)(int)coordinator->m_ui16ChaseDuration;
				coordinator->m_rTargetFelony = CS.m_bRelevantFelonyLevelIsVehicles ? CS.m_rCurrentVehiclesFelonyLevel
					: CS.m_rVehicleFelonyLevel + CS.m_rWeaponFelonyLevel;
				coordinator->m_rCopObstruction = MaxContribution(contributor, _32AIFelonySystemFelonyManagerClass_chaseCarParameterContributorObstructionScaleFactorArray);
				coordinator->m_rCopAggression = MaxContribution(contributor, _32AIFelonySystemFelonyManagerClass_chaseCarParameterContributorAggressionScaleFactorArray);
				coordinator->m_rCopPower = MaxContribution(contributor, _32AIFelonySystemFelonyManagerClass_chaseCarParameterContributorPowerScaleFactorArray);
				// The PS2 also works out the risk maximum (chaseCarParameterContributorRiskScaleFactorArray) and drops it.
			}
		}
	}
	if (this->m_ui32StepCounter == 0) {
		const AIFelonySystemPursuitDifficultyParameterPacket &packet =
			_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[copDiff];
		AIFelonySystemPatrolDataClass &patrol = this->m_PatrolDataArray[type];
		patrol.m_rChaseCarArmourLevel = packet.m_rPursuitVehicleArmour;
		patrol.m_rChaseCarPatrolDensity = packet.m_rChasePopulationDensity;
		if (packet.m_rChasePopulationDensity == 0.0f) {
			patrol.m_i32DesiredTimeBetweenChaseCarPingIn = 1;
		} else {
			patrol.m_i32DesiredTimeBetweenChaseCarPingIn = TruncToInt(1440.0f / packet.m_rChasePopulationDensity);
		}
		this->UpdatePredominantSpoolCenterVelocity();
		this->UpdateFelonVisibility((AIFelonySystemPatrolCarTypeEnum)type, atlas);
		this->UpdateFelonPursuitAssignment((AIFelonySystemPatrolCarTypeEnum)type);
		this->UpdatePatrolPingIn((AIFelonySystemPatrolCarTypeEnum)type, atlas);
		for (int k = 5; k >= 0; k--) {
			this->m_theChaseCarAllocationClassArray[k].m_piChaseTarget.m_pPointer = nullptr;
		}
		for (int k = 9; k >= 0; k--) {
			this->m_thePatrolCharacterArray[k].m_pPointer = nullptr;
		}
		this->m_ui32StepCounter = 12;
		if (this->m_ui8currentPatrolCarTypeAsInt == 0) {
			this->m_ui8currentPatrolCarTypeAsInt = 2;
		}
		this->m_ui8currentPatrolCarTypeAsInt = (uint8)(this->m_ui8currentPatrolCarTypeAsInt - 1);
	} else {
		this->m_ui32StepCounter = this->m_ui32StepCounter - 1;
	}
	for (uint32 k = 0; k < 2; k++) {
		AIFelonySystemPatrolDataClass &patrol = this->m_PatrolDataArray[k];
		if (0 < patrol.m_i32TimeTillNextChaseCarPingIn) {
			patrol.m_i32TimeTillNextChaseCarPingIn = patrol.m_i32TimeTillNextChaseCarPingIn - 1;
		}
		patrol.DeleteDistantPatrolCharacters();
		patrol.DeleteTimedOutDeadCharacters();
		patrol.DeleteDistantPatrolVehicles();
	}
	AIFelonySystemCopRadioSampleManagerClass &radio = this->m_CopRadioSampleManager;
	if (this->m_thePlayerFelonySuspectPtr != nullptr) {
		if (this->m_thePlayerFelonySuspectPtr->m_ChaseStatusArray[0].m_ui16ChasersNotAwareTimer != 0) {
			if (!wasNotAware) {
				radio.m_CopRadioEventStatusClassArray[0].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
			}
			radio.m_bPlayerIsBeingChased = true;
		} else {
			if (wasNotAware) {
				radio.GenerateEventReportage(E_CRE_LOSE_CONTACT);
			}
			radio.m_bPlayerIsBeingChased = false;
			radio.m_ui32TimeOfLastReportage = 0;
			radio.m_ui8SizeOfLastReportage = 0;
			radio.m_eCurrentHeading = E_CRH_NONE;
			radio.m_ui32EventTimer = 1000;
			memset(radio.m_CopRadioEventStatusClassArray, 0, sizeof(radio.m_CopRadioEventStatusClassArray));
		}
	}
	CGameOverlayManager *overlay = (CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager];
	COverheadMap *map = overlay->m_piOHMap.m_pPointer;
	if (map != nullptr) {
		AIFelonySystemFelonySuspectClass *player = this->m_thePlayerFelonySuspectPtr;
		bool aware = false;
		if (player != nullptr) {
			aware = player->m_ChaseStatusArray[0].m_bIsBeingChased || player->m_ChaseStatusArray[0].m_ui16ChasersNotAwareTimer != 0 ||
				player->m_ChaseStatusArray[1].m_bIsBeingChased || player->m_ChaseStatusArray[1].m_ui16ChasersNotAwareTimer != 0;
		}
		map->SetCopsAware(aware);
	}
}

// 0x12ff78 AIFelonySystemFelonyManagerClass::AddFelonySuspect
bool AIFelonySystemFelonyManagerClass::AddFelonySuspect(struct CAutoPtr_const_CCharacter_int_ inCharacter, MAreal inCopFelonyLevel, MAreal inGoonFelonyLevel, uint16 inCopTimeAtLarge, uint16 inGoonTimeAtLarge, bool inIsPriorityCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_CCharacter_int_ piPlayerCharacter;
	// bool spaceAvailable;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// uint32 currentPatrolCarTypeAsInt;
	// struct AIFelonySystemFelonyManagerClass *pToCopy;
	// struct AIFelonySystemFelonyManagerClass *from;
	// struct AIFelonySystemFelonyManagerClass *p;
	// Hand-written from the asm (0x12ff78). Full map: a priority character takes the place of the first
	// non-priority suspect (erased inline); otherwise nothing is added.
	CLifeSystem *life = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	IPlayer *player = life->GetPlayer(EPlayer1);
	CCharacter *playerCharacter = nullptr;
	if (player != nullptr) {
		playerCharacter = player->GetCharacter().m_pPointer;   // vtable[17]
	}
	bool room = false;
	auto &alloc = this->m_FelonySuspectsMap.m_list.m_allocator;
	if (alloc.m_size < 5) {
		room = true;
	} else if (inIsPriorityCharacter) {
		struct fixed_list_node_pointers *end = &this->m_FelonySuspectsMap.m_list.m_end;
		for (struct fixed_list_node_pointers *it = end->next; it != end; it = it->next) {
			SuspectNode *node = (SuspectNode *)it;
			if (node->value.second.m_ChaseStatusArray[0].m_bIsPriorityCharacter) {
				continue;
			}
			struct fixed_list_node_pointers *prev = node->pointers.prev;
			struct fixed_list_node_pointers *next = node->pointers.next;
			prev->next = next;
			next->prev = prev;
			node->value.second.~AIFelonySystemFelonySuspectClass();
			node->pointers.prev = alloc.m_next_free;
			alloc.m_next_free = &node->pointers;
			alloc.m_num_freed = alloc.m_num_freed + 1;
			alloc.m_size = alloc.m_size - 1;
			room = true;
			break;
		}
	}
	if (!room) {
		return false;
	}
	CCharacter *character = const_cast<CCharacter *>(inCharacter.m_pPointer);
	bool onFoot = character->GetVehicle__c().m_pPointer == nullptr;   // vtable[71]
	CAutoPtr_const_ICharacter_int_ key = { static_cast<ICharacter *>(character) };
	{
		AIFelonySystemFelonySuspectClass &slot = SuspectEntry(this, key);
		AIFelonySystemFelonySuspectClass fresh(inCharacter, inCopFelonyLevel, inGoonFelonyLevel, inCopTimeAtLarge,
			inGoonTimeAtLarge, inIsPriorityCharacter, onFoot);
		slot = fresh;
	}
	AIFelonySystemFelonySuspectClass &S = SuspectEntry(this, key);
	for (uint32 i = 0; i < 2; i++) {
		S.m_ChaseStatusArray[i].CreateChaseTarget(S.m_pCharacter);
	}
	ICharacterObserver *observer = static_cast<ICharacterObserver *>(this);
	character->RegisterObserver(CAutoPtr_ICharacterObserver_int_{observer});   // vtable[80]
	if (playerCharacter == character) {
		this->m_thePlayerFelonySuspectPtr = &SuspectEntry(this, key);
	}
	return true;
}

// 0x130620 AIFelonySystemFelonyManagerClass::RemoveFelonySuspect
bool AIFelonySystemFelonyManagerClass::RemoveFelonySuspect(struct CAutoPtr_const_ICharacter_int_ inCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct AIFelonySystemFelonyManagerClass *pToCopy;
	// struct AIFelonySystemFelonyManagerClass *from;
	// struct AIFelonySystemFelonyManagerClass *p;
	// uint32 currentPatrolCarTypeAsInt;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	// Hand-written from the asm (0x130620): the inlined fixed_map erase.
	SuspectNode *node = FindSuspectNode(this, inCharacter);
	if (node == (SuspectNode *)&this->m_FelonySuspectsMap.m_list.m_end) {
		return false;
	}
	ReleaseSuspect(this, node->value.second);
	struct fixed_list_node_pointers *prev = node->pointers.prev;
	struct fixed_list_node_pointers *next = node->pointers.next;
	prev->next = next;
	next->prev = prev;
	node->value.second.~AIFelonySystemFelonySuspectClass();
	auto &alloc = this->m_FelonySuspectsMap.m_list.m_allocator;
	node->pointers.prev = alloc.m_next_free;
	alloc.m_next_free = &node->pointers;
	alloc.m_num_freed = alloc.m_num_freed + 1;
	alloc.m_size = alloc.m_size - 1;
	return true;
}

// 0x130780 AIFelonySystemFelonyManagerClass::RemoveAllFelonySuspects
bool AIFelonySystemFelonyManagerClass::RemoveAllFelonySuspects() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct AIFelonySystemFelonyManagerClass *pToCopy;
	// struct AIFelonySystemFelonyManagerClass *from;
	// struct AIFelonySystemFelonyManagerClass *p;
	// uint32 currentPatrolCarTypeAsInt;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// uint32 i;
	// uint32 j;
	// Hand-written from the asm (0x130780): release every suspect, then the inlined clear() (pop_back size times).
	struct fixed_list_node_pointers *end = &this->m_FelonySuspectsMap.m_list.m_end;
	for (struct fixed_list_node_pointers *it = end->next; it != end; it = it->next) {
		ReleaseSuspect(this, ((SuspectNode *)it)->value.second);
	}
	auto &alloc = this->m_FelonySuspectsMap.m_list.m_allocator;
	for (uint32 n = alloc.m_size - 1; n != 0xffffffffu; n--) {
		SuspectNode *node = (SuspectNode *)end->prev;
		struct fixed_list_node_pointers *prev = node->pointers.prev;
		node->value.second.~AIFelonySystemFelonySuspectClass();
		node->pointers.prev = alloc.m_next_free;
		alloc.m_next_free = &node->pointers;
		alloc.m_num_freed = alloc.m_num_freed + 1;
		alloc.m_size = alloc.m_size - 1;
		prev->next = end;
		end->prev = prev;
	}
	for (uint32 i = 0; i < 6; i++) {
		this->m_theChaseCarAllocationClassArray[i].m_piChaseTarget.m_pPointer = nullptr;
	}
	for (uint32 i = 0; i < 10; i++) {
		this->m_thePatrolCharacterArray[i].m_pPointer = nullptr;
	}
	return true;
}

// 0x130960 AIFelonySystemFelonyManagerClass::Notify
void AIFelonySystemFelonyManagerClass::Notify(ENotification eNotification, EDetails eDetails, struct CAutoPtr_ICharacter_int_ pCharacter, EVehicleDoor eDoor) {
  switch(eNotification) {
  case ENotification_StartedAttemptingToGetIn:
    this->Notify_StartedAttemptingToGetIn(CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))(pCharacter.m_pPointer)}, eDoor, eDetails);
    break;
  case ENotification_StartedGettingIn:
    this->Notify_StartedGettingIn(CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))(pCharacter.m_pPointer)}, eDoor, eDetails);
    break;
  case ENotification_StartedGettingOut:
    this->Notify_StartedGettingOut(CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))(pCharacter.m_pPointer)}, eDoor, eDetails);
    break;
  case ENotification_InVehicle:
    this->Notify_InVehicle(CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))(pCharacter.m_pPointer)}, eDoor, eDetails);
    break;
  case ENotification_OutOfVehicle:
    this->Notify_OutOfVehicle(CAutoPtr_CCharacter_int_{(decltype(CAutoPtr_CCharacter_int_::m_pPointer))(pCharacter.m_pPointer)}, eDoor, eDetails);
    break;
  default:
    break;
  }
  return;
}

// 0x130a08 AIFelonySystemFelonyManagerClass::Notify_StartedGettingIn
void AIFelonySystemFelonyManagerClass::Notify_StartedGettingIn(struct CAutoPtr_CCharacter_int_ pCharacter, EVehicleDoor unused1, EDetails eDetails) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// EDetails e;
	// Hand-written from the asm (0x130a08).
	SuspectNode *node = FindSuspectNode(this, CAutoPtr_const_ICharacter_int_{(ICharacter *)pCharacter.m_pPointer});
	if ((int)eDetails == 0) {
		node->value.second.m_bIsPullingSomeoneOutOfAVehicle = false;
	} else if ((int)eDetails == 1) {
		node->value.second.m_bIsPullingSomeoneOutOfAVehicle = true;
	}
}

// 0x130a78 AIFelonySystemFelonyManagerClass::Notify_InVehicle
void AIFelonySystemFelonyManagerClass::Notify_InVehicle(struct CAutoPtr_CCharacter_int_ pCharacter, EVehicleDoor unused1, EDetails eDetails) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// EDetails e;
	// struct CAutoPtr_IVehicle_int_ piEnteredVehicle;
	// bool vehicleIsCopCar;
	// uint32 currentPatrolVehicleIndex;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_IVehicle_int__float__20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_IVehicle_int__float__20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// MAreal inFelonyLevel;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	// MAreal inCurrentVehiclesFelonyLevel;
	// uint32 inTimeOfLastEventOccurance;
	// Hand-written from the asm (0x130a78). S = the suspect (through end() when absent, like the PS2).
	SuspectNode *node = FindSuspectNode(this, CAutoPtr_const_ICharacter_int_{(ICharacter *)pCharacter.m_pPointer});
	if ((int)eDetails != 0) {
		return;
	}
	AIFelonySystemFelonySuspectClass &S = node->value.second;
	FelonySystemChaseStatusClass &cs = S.m_ChaseStatusArray[0];
	CCharacter *character = pCharacter.m_pPointer;
	bool inPatrolVehicle = false;
	IVehicle *vehicle = character->GetVehicle().m_pPointer;   // vtable[70]
	for (uint32 i = this->m_PatrolDataArray[0].m_PatrolVehicleList.m_allocator.m_size - 1; i != 0xffffffffu; i--) {
		IVehicle *patrol = this->m_PatrolDataArray[0].GetPatrolVehicle(i).m_pPointer->m_piVehicle.m_pPointer;
		if (patrol != nullptr && vehicle == patrol) {
			inPatrolVehicle = true;
		}
	}
	if (cs.m_bIsBeingWatched) {
		if (S.m_bIsPullingSomeoneOutOfAVehicle) {
			if (inPatrolVehicle) {
				S.m_WeaponFelonyStatusArray[17].m_bFelonyFlag = true;
			} else {
				S.m_WeaponFelonyStatusArray[15].m_bFelonyFlag = true;
			}
			cs.m_bIsWanted = true;
		} else if (inPatrolVehicle) {
			cs.m_bIsWanted = true;
			S.m_WeaponFelonyStatusArray[16].m_bFelonyFlag = true;
		}
		if (cs.m_bIsWanted) {
			S.m_bIsOnFoot = false;
		} else {
			IVehicle *v = character->GetVehicle().m_pPointer;
			eVehicleType c = ((CVehicleSpecification *)v->GetSpecification().m_pPointer)->GetVehicleClass();   // vtable[25]
			if (IsBikeClass(c)) {
				S.m_bIsOnFoot = false;
			} else {
				VehicleNode *vn = FindVehicleNode(this, CAutoPtr_const_IVehicle_int_{character->GetVehicle().m_pPointer});
				if (vn == VehicleMapEnd(this)) {
					cs.m_bRelevantFelonyLevelIsVehicles = true;
				} else {
					float half = vn->value.second * 0.5f;
					cs.m_bIsWanted = true;
					cs.m_rSuspicionLevel = 1.0f;
					cs.m_bHasJustGainedFelony = true;
					cs.m_rVehicleFelonyLevel = half;
					cs.m_rWeaponFelonyLevel = half;
					EraseVehicleNode(this, vn);
				}
				S.m_bIsOnFoot = false;
			}
		}
	} else {
		VehicleNode *vn = FindVehicleNode(this, CAutoPtr_const_IVehicle_int_{character->GetVehicle().m_pPointer});
		if (vn != VehicleMapEnd(this)) {
			cs.m_rCurrentVehiclesFelonyLevel = vn->value.second;
			EraseVehicleNode(this, vn);
		}
		bool reset = false;
		IVehicle *v = character->GetVehicle().m_pPointer;
		eVehicleType c = ((CVehicleSpecification *)v->GetSpecification().m_pPointer)->GetVehicleClass();
		if (!IsBikeClass(c)) {
			IVehicle *now = character->GetVehicle().m_pPointer;
			if ((IVehicle *)this->m_pPlayersLastVehicle.m_pPointer != now || this->m_thePlayerFelonySuspectPtr != &S) {
				reset = true;
			}
		}
		if (reset) {
			cs.m_ui16TimeAtLarge = 0;
			cs.m_bRelevantFelonyLevelIsVehicles = true;
			S.m_VehicleFelonyStatusArray[16].m_bFelonyFlag = false;
			S.m_VehicleFelonyStatusArray[16].m_bFelonyStatus = false;
			cs.m_rSuspicionLevel = 0.0f;
		}
		S.m_bIsOnFoot = false;
	}
	if (&S == this->m_thePlayerFelonySuspectPtr) {
		this->m_CopRadioSampleManager.m_CopRadioEventStatusClassArray[12].m_ui32TimeOfLastEventOccurance =
			this->m_CopRadioSampleManager.m_ui32EventTimer;
	}
}

// 0x130e40 AIFelonySystemFelonyManagerClass::Notify_OutOfVehicle
void AIFelonySystemFelonyManagerClass::Notify_OutOfVehicle(struct CAutoPtr_CCharacter_int_ pCharacter, EVehicleDoor unused1, EDetails unused2) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// uint32 inTimeOfLastEventOccurance;
	// Hand-written from the asm (0x130e40). S = the suspect (through end() when absent, like the PS2).
	SuspectNode *node = FindSuspectNode(this, CAutoPtr_const_ICharacter_int_{(ICharacter *)pCharacter.m_pPointer});
	AIFelonySystemFelonySuspectClass &S = node->value.second;
	FelonySystemChaseStatusClass &cs = S.m_ChaseStatusArray[0];
	if (cs.m_bIsBeingWatched) {
		float vehicleLevel = cs.m_rVehicleFelonyLevel + cs.m_rCurrentVehiclesFelonyLevel;
		cs.m_rVehicleFelonyLevel = vehicleLevel;
		if (1.0f < vehicleLevel + cs.m_rWeaponFelonyLevel) {
			cs.m_rWeaponFelonyLevel = 1.0f - vehicleLevel;
		}
		if (!(cs.m_rVehicleFelonyLevel == 0.0f)) {
			cs.m_bIsWanted = true;
		}
	}
	if (!(cs.m_rCurrentVehiclesFelonyLevel == 0.0f)) {
		if (!cs.m_bRelevantFelonyLevelIsVehicles && &S == this->m_thePlayerFelonySuspectPtr) {
			this->m_pPlayersLastVehicle = S.m_pCharacter.m_pPointer->GetVehicle__c();   // vtable[71]
		}
		if (this->m_FelonyVehicleMap.m_list.m_allocator.m_size < 20) {
			CAutoPtr_const_IVehicle_int_ key = S.m_pCharacter.m_pPointer->GetVehicle__c();
			this->m_FelonyVehicleMap[key] = cs.m_rCurrentVehiclesFelonyLevel;
		}
		if (cs.m_ui16ChasersNotAwareTimer != 0 && !cs.m_bIsBeingWatched) {
			const IVehicle *v = S.m_pCharacter.m_pPointer->GetVehicle__c().m_pPointer;
			AIChaseTargetClass &target = this->m_theAnonymousFelonyEvent.m_AnonymousFelonyEventChaseTarget;
			target.eTargetType = (TargetTypeEnum)1;
			target.m_piTargetMovingObject.m_pPointer = static_cast<IMovingObject *>(const_cast<IVehicle *>(v));   // null stays null
			target.m_piTargetCharacter.m_pPointer = nullptr;
			this->m_theAnonymousFelonyEvent.m_eStatus = (AnonymousFelonyStatusEnum)0;
		}
	}
	S.m_bIsOnFoot = true;
	if (&S == this->m_thePlayerFelonySuspectPtr) {
		this->m_CopRadioSampleManager.m_CopRadioEventStatusClassArray[12].m_ui32TimeOfLastEventOccurance =
			this->m_CopRadioSampleManager.m_ui32EventTimer;
	}
	float total = cs.m_rVehicleFelonyLevel + cs.m_rWeaponFelonyLevel;
	cs.m_rCurrentVehiclesFelonyLevel = 0.0f;
	cs.m_bRelevantFelonyLevelIsVehicles = false;
	if (total == cs.m_rCurrentVehiclesFelonyLevel) {
		S.m_VehicleFelonyStatusArray[16].m_bFelonyStatus = false;
		cs.m_ui16TimeAtLarge = 0;
		S.m_VehicleFelonyStatusArray[16].m_bFelonyFlag = false;
	}
}

// 0x131030 AIFelonySystemFelonyManagerClass::VehicleVehicleCollisionCallback
void AIFelonySystemFelonyManagerClass::VehicleVehicleCollisionCallback(struct CAutoPtr_IVehicle_int_ vehicleOne, struct CAutoPtr_IVehicle_int_ vehicleTwo, struct MAv3 *impulse) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIChaseManagerClass *pCopChaseManager;
	// struct collidedVehicleData collidedVehicleDataArray[2];
	// MAreal nearestPursuerToIncidentDistanceSquared;
	// MAreal collisionMagnitude;
	// uint32 currentPatrolCharacterIndex;
	// struct IVehicle *p;
	// struct IVehicle *from;
	// MAreal result;
	// struct sSimpleYesNoQuestion_eMsgAreYouATrailer_false_ msgAreYouTrailer;
	// struct sSimpleYesNoQuestion_eMsgAreYouATruckCab_false_ msgAreYouCab;
	// MAreal dummy;
	// struct MAv3 dummy;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// Hand-written from the asm (0x131030). Works out which vehicle is a cop (and chasing), skips cop/cop and
	// trailer/cab hits, blames the faster vehicle (by more than 5) and flags vehicle felony 0 (impulse^2 > 2000)
	// or 1 (> 10000) on the watched/heard suspects driving a vehicle to blame; a suspect not to blame, or immune
	// while hit by a chasing cop, gets a collision immunity timer instead.
	ICopCarAIManager *copCars = (ICopCarAIManager *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager];
	AIChaseManagerClass *chase = copCars->AIChaseManagerPtr(0);   // vtable[33]
	collidedVehicleData data[2];
	for (int k = 0; k < 2; k++) {
		data[k].isACop = false;
		data[k].isInAChase = false;
		data[k].isToBlame = false;
	}
	IMovingObject *movingOne = static_cast<IMovingObject *>(vehicleOne.m_pPointer);
	IMovingObject *movingTwo = static_cast<IMovingObject *>(vehicleTwo.m_pPointer);
	AIFelonySystemPatrolDataClass &patrol = this->m_PatrolDataArray[0];
	for (uint32 i = patrol.m_PatrolCharacterList.m_allocator.m_size - 1; i != 0xffffffffu; i--) {
		AIChasePursuerClass *pursuer = patrol.GetPatrolCharacter(i).m_pPointer->m_theChasePurser.m_pPointer;
		if (pursuer->ePursuerType == (PursuerTypeEnum)0) {
			IVehicle *copVehicle = pursuer->m_piPursuerCharacter.m_pPointer->GetVehicle().m_pPointer;   // vtable[70]
			if (vehicleOne.m_pPointer == copVehicle) {
				if (chase->GetChaseCarAIPtr(CAutoPtr_AIChasePursuerClass_int_{pursuer}).m_pPointer != nullptr) {
					data[0].isInAChase = true;
				}
				data[0].isACop = true;
			} else if (vehicleTwo.m_pPointer == copVehicle) {
				if (chase->GetChaseCarAIPtr(CAutoPtr_AIChasePursuerClass_int_{pursuer}).m_pPointer != nullptr) {
					data[1].isInAChase = true;
				}
				data[1].isACop = true;
			}
		}
		// The nearest-pursuer distance it computes here is never used; the two calls remain.
		movingOne->GetPosition();      // vtable[3]
		pursuer->GetPursuerPosition();
	}
	if (data[0].isACop) {
		if (data[1].isACop) {
			return;
		}
	} else if (!data[1].isACop) {
		sSimpleYesNoQuestion_eMsgAreYouATrailer_false_ trailer;
		sSimpleYesNoQuestion_eMsgAreYouATruckCab_false_ cab;
		trailer.msgid = eMsgAreYouATrailer;
		trailer.ret = false;
		cab.msgid = eMsgAreYouATruckCab;
		cab.ret = false;
		vehicleOne.m_pPointer->SendVehicleMessage(trailer);   // vtable[24]
		vehicleTwo.m_pPointer->SendVehicleMessage(cab);
		if (trailer.ret && cab.ret) {
			return;
		}
		vehicleOne.m_pPointer->SendVehicleMessage(cab);
		vehicleTwo.m_pPointer->SendVehicleMessage(trailer);
		if (trailer.ret && cab.ret) {
			return;
		}
	}
	float speedOne = fabsf(movingOne->GetSpeed()) + 5.0f;   // vtable[7]
	if (speedOne < fabsf(movingTwo->GetSpeed())) {
		data[0].isToBlame = false;
		data[1].isToBlame = true;
	} else {
		float slowerOne = fabsf(movingOne->GetSpeed()) - 5.0f;
		data[1].isToBlame = slowerOne < fabsf(movingTwo->GetSpeed());
		data[0].isToBlame = true;
	}
	const float *v = AP_F4(impulse->m_Vector);
	float ix = v[0] * 0.01f, iy = v[1] * 0.01f, iz = v[2] * 0.01f;
	float force = ix * ix + iy * iy;
	force = force + iz * iz;
	struct fixed_list_node_pointers *end = &this->m_FelonySuspectsMap.m_list.m_end;
	for (struct fixed_list_node_pointers *it = end->next; it != end; it = it->next) {
		SuspectNode *node = (SuspectNode *)it;
		AIFelonySystemFelonySuspectClass &S = node->value.second;
		if (!IsWatchedOrHeard(node)) {
			continue;
		}
		int me, them;
		if (S.m_pCharacter.m_pPointer->GetVehicle__c().m_pPointer == vehicleOne.m_pPointer) {   // vtable[71]
			me = 0;
			them = 1;
		} else if (S.m_pCharacter.m_pPointer->GetVehicle__c().m_pPointer == vehicleTwo.m_pPointer) {
			me = 1;
			them = 0;
		} else {
			continue;
		}
		if (!data[me].isToBlame ||
			(data[them].isACop && data[them].isInAChase && S.m_ChaseStatusArray[0].m_bIsImmune)) {
			S.m_ui16CollisionFelonyImmunityTimer = (uint16)TruncToInt(force * 0.025f);
			continue;
		}
		if (S.m_ui16CollisionFelonyImmunityTimer != 0 || !(2000.0f < force)) {
			continue;
		}
		if (10000.0f < force) {
			S.m_VehicleFelonyStatusArray[1].m_bFelonyFlag = true;
		} else {
			S.m_VehicleFelonyStatusArray[0].m_bFelonyFlag = true;
		}
	}
}

// 0x131588 AIFelonySystemFelonyManagerClass::VehicleObjectCollisionCallback
void AIFelonySystemFelonyManagerClass::VehicleObjectCollisionCallback(struct CAutoPtr_IVehicle_int_ vehicle, struct MAv3 *impulse) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
	// struct MAv3 dummy;
	// MAreal result;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// Hand-written from the asm (0x131588): a hard enough hit (|impulse * 0.01|^2 > 10000, VU0 lanes summed
	// x+y, +z) by a watched/heard suspect's vehicle is vehicle felony 7.
	const float *im = AP_F4(impulse->m_Vector);
	float x = im[0] * 0.01f, y = im[1] * 0.01f, z = im[2] * 0.01f;
	float sq = x * x + y * y;
	sq = sq + z * z;
	if (!(10000.0f < sq)) {
		return;
	}
	struct fixed_list_node_pointers *end = &this->m_FelonySuspectsMap.m_list.m_end;
	for (struct fixed_list_node_pointers *it = end->next; it != end; it = it->next) {
		SuspectNode *node = (SuspectNode *)it;
		if (!IsWatchedOrHeard(node)) {
			continue;
		}
		AIFelonySystemFelonySuspectClass &S = node->value.second;
		if ((IVehicle *)S.m_pCharacter.m_pPointer->GetVehicle__c().m_pPointer != vehicle.m_pPointer) {   // vtable[71]
			continue;
		}
		if (S.m_ui16CollisionFelonyImmunityTimer == 0) {
			S.m_VehicleFelonyStatusArray[7].m_bFelonyFlag = true;
		}
		return;
	}
}

// 0x131670 AIFelonySystemFelonyManagerClass::VehiclePedestrianCollisionCallback
void AIFelonySystemFelonyManagerClass::VehiclePedestrianCollisionCallback(struct CAutoPtr_IVehicle_int_ vehicle, struct CAutoPtr_ICharacter_int_ victim) {
	// locals in the PS2 build (incl. inlined callees):
	// bool victimIsCop;
	// bool spotted;
	// uint32 currentPatrolCharacterIndex;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// Hand-written from the asm (0x131670). Running over a patrol cop is vehicle felony 5, anyone else 3.
	AIFelonySystemPatrolDataClass &patrol = this->m_PatrolDataArray[0];
	bool victimIsCop = false;
	for (uint32 i = patrol.m_PatrolCharacterList.m_allocator.m_size - 1; i != 0xffffffffu; i--) {
		AIChasePursuerClass *pursuer = patrol.GetPatrolCharacter(i).m_pPointer->m_theChasePurser.m_pPointer;
		if (pursuer->ePursuerType != (PursuerTypeEnum)0) {
			continue;
		}
		CCharacter *cop = pursuer->m_piPursuerCharacter.m_pPointer;
		if (cop != nullptr && (CCharacter *)victim.m_pPointer == cop) {
			victimIsCop = true;
			break;
		}
	}
	bool driverFound = false;
	struct fixed_list_node_pointers *end = &this->m_FelonySuspectsMap.m_list.m_end;
	for (struct fixed_list_node_pointers *it = end->next; it != end; it = it->next) {
		SuspectNode *node = (SuspectNode *)it;
		if (!IsWatchedOrHeard(node)) {
			continue;
		}
		AIFelonySystemFelonySuspectClass &S = node->value.second;
		if ((IVehicle *)S.m_pCharacter.m_pPointer->GetVehicle__c().m_pPointer != vehicle.m_pPointer) {   // vtable[71]
			continue;
		}
		driverFound = true;
		if (S.m_ui16CollisionFelonyImmunityTimer == 0) {
			if (victimIsCop) {
				S.m_VehicleFelonyStatusArray[5].m_bFelonyFlag = true;
			} else {
				S.m_VehicleFelonyStatusArray[3].m_bFelonyFlag = true;
			}
		}
		break;
	}
	if (driverFound) {
		return;
	}
	// No suspect drives it: look for the patrol cop in that vehicle (the PS2 only searches; nothing is set).
	for (uint32 i = patrol.m_PatrolCharacterList.m_allocator.m_size - 1; i != 0xffffffffu; i--) {
		AIChasePursuerClass *pursuer = patrol.GetPatrolCharacter(i).m_pPointer->m_theChasePurser.m_pPointer;
		if (pursuer->ePursuerType != (PursuerTypeEnum)0) {
			continue;
		}
		if (pursuer->m_piPursuerCharacter.m_pPointer->GetVehicle().m_pPointer == vehicle.m_pPointer) {   // vtable[70]
			break;
		}
	}
}

// 0x131818 AIFelonySystemFelonyManagerClass::ShootWeaponCallback
void AIFelonySystemFelonyManagerClass::ShootWeaponCallback(struct CAutoPtr_const_ICharacter_int_ character) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ j;
	// struct CAutoPtr_const_IVehicle_int_ charVehicle;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *ptrs;
	// int32 shortTime;
	// Hand-written from the asm (0x131818).
	ShootFelony(this, character, 1);
}

// 0x131a18 AIFelonySystemFelonyManagerClass::ShootSceneryCallback
void AIFelonySystemFelonyManagerClass::ShootSceneryCallback(struct CAutoPtr_const_ICharacter_int_ character) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ j;
	// struct CAutoPtr_const_IVehicle_int_ charVehicle;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *ptrs;
	// int32 shortTime;
	// Hand-written from the asm (0x131a18): ShootWeaponCallback with felony index 2.
	ShootFelony(this, character, 2);
}

// 0x131c18 AIFelonySystemFelonyManagerClass::ShootVehicleCallback
void AIFelonySystemFelonyManagerClass::ShootVehicleCallback(struct CAutoPtr_const_ICharacter_int_ character, struct CAutoPtr_const_IVehicle_int_ victimVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ j;
	// struct CAutoPtr_const_IVehicle_int_ charVehicle;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// bool victimVehicleIsCopCar;
	// uint32 currentPatrolVehicleIndex;
	// struct fixed_list_node_pointers *ptrs;
	// Hand-written from the asm (0x131c18). Shooting a patrol vehicle is felony 4 (8 for the other suspect),
	// any other vehicle 3.
	if (character.m_pPointer == nullptr) {
		return;
	}
	SuspectNode *end = (SuspectNode *)&this->m_FelonySuspectsMap.m_list.m_end;
	SuspectNode *node = FindSuspectNode(this, character);
	const IVehicle *vehicle = character.m_pPointer->GetVehicle__c().m_pPointer;   // vtable[71]
	SuspectNode *other = FindSuspectSharingVehicle(this, node, vehicle);
	bool found = node != end, hasOther = other != end;
	if (!((found && IsWatchedOrHeard(node)) || (hasOther && IsWatchedOrHeard(other)))) {
		return;
	}
	bool patrolVehicle = false;
	for (uint32 i = this->m_PatrolDataArray[0].m_PatrolVehicleList.m_allocator.m_size - 1; i != 0xffffffffu; i--) {
		IVehicle *patrol = this->m_PatrolDataArray[0].GetPatrolVehicle(i).m_pPointer->m_piVehicle.m_pPointer;
		if (patrol != nullptr && (const IVehicle *)victimVehicle.m_pPointer == patrol) {
			patrolVehicle = true;
			break;
		}
	}
	if (patrolVehicle) {
		if (found) {
			if (vehicle != nullptr) {
				node->value.second.m_InCarWeaponFelonyStatusArray[4].m_bFelonyFlag = true;
			} else {
				node->value.second.m_WeaponFelonyStatusArray[4].m_bFelonyFlag = true;
			}
		}
		if (hasOther) {
			other->value.second.m_InCarWeaponFelonyStatusArray[8].m_bFelonyFlag = true;
		}
	} else {
		if (found) {
			if (vehicle != nullptr) {
				node->value.second.m_InCarWeaponFelonyStatusArray[3].m_bFelonyFlag = true;
			} else {
				node->value.second.m_WeaponFelonyStatusArray[3].m_bFelonyFlag = true;
			}
		}
		if (hasOther) {
			other->value.second.m_InCarWeaponFelonyStatusArray[3].m_bFelonyFlag = true;
		}
	}
}

// 0x131e38 AIFelonySystemFelonyManagerClass::ShootPedCallback
void AIFelonySystemFelonyManagerClass::ShootPedCallback(struct CAutoPtr_const_ICharacter_int_ perpetrator, struct CAutoPtr_const_ICharacter_int_ victim) {
	// locals in the PS2 build (incl. inlined callees):
	// bool victimIsCop;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ j;
	// struct CAutoPtr_const_IVehicle_int_ perpVehicle;
	// uint32 currentPatrolCharacterIndex;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *ptrs;
	// struct MAv4 felonyPosition;
	// Hand-written from the asm (0x131e38). Weapon felony 5/6 (wounded civilian/cop), 7/8 (killed); in-car
	// variants when shooting from a vehicle (and for the suspect sharing it). Killing a cop is also logged as
	// anonymous; nobody watching and no cop hit: anonymous only.
	if (perpetrator.m_pPointer == nullptr) {
		return;
	}
	ICharacter *target = const_cast<ICharacter *>(victim.m_pPointer);
	bool victimIsCop = VictimIsPatrolCop(this, victim.m_pPointer);
	SuspectNode *end = (SuspectNode *)&this->m_FelonySuspectsMap.m_list.m_end;
	SuspectNode *node = FindSuspectNode(this, perpetrator);
	const IVehicle *vehicle = perpetrator.m_pPointer->GetVehicle__c().m_pPointer;   // vtable[71]
	SuspectNode *other = FindSuspectSharingVehicle(this, node, vehicle);
	bool found = node != end, hasOther = other != end;
	if (!found && !hasOther) {
		LogUnseenAttack(this, target, 5, 7);
		return;
	}
	if (!((found && IsWatchedOrHeard(node)) || (hasOther && IsWatchedOrHeard(other)) || victimIsCop)) {
		LogUnseenAttack(this, target, 5, 7);
		return;
	}
	float health = target->GetHealth();   // vtable[121]
	int felony = health <= 0.0f ? (victimIsCop ? 8 : 7) : (victimIsCop ? 6 : 5);
	if (found) {
		if (vehicle != nullptr) {
			node->value.second.m_InCarWeaponFelonyStatusArray[felony].m_bFelonyFlag = true;
		} else {
			node->value.second.m_WeaponFelonyStatusArray[felony].m_bFelonyFlag = true;
		}
	}
	if (hasOther) {
		other->value.second.m_InCarWeaponFelonyStatusArray[felony].m_bFelonyFlag = true;
	}
	if (felony == 8) {
		struct MAv4 position = target->GetPosition();   // vtable[3]
		this->LogAnonymousFelony(position, E_FEL_VEHICLE_NONE, (AIFelonySystemWeaponFelonyTypeEnum)8, E_FEL_INCAR_WEAPON_NONE);
	}
}

// 0x1321e0 AIFelonySystemFelonyManagerClass::MeleePedCallback
void AIFelonySystemFelonyManagerClass::MeleePedCallback(struct CAutoPtr_const_ICharacter_int_ perpetrator, struct CAutoPtr_const_ICharacter_int_ victim) {
	// locals in the PS2 build (incl. inlined callees):
	// bool victimIsCop;
	// uint32 currentPatrolCharacterIndex;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct MAv4 felonyPosition;
	// Hand-written from the asm (0x1321e0). Weapon felony 11/12 (hurt civilian/cop), 13/14 (killed); killing a
	// cop is also logged as anonymous; unseen and no cop hit: anonymous only (11 alive / 13 dead).
	if (perpetrator.m_pPointer == nullptr) {
		return;
	}
	ICharacter *target = const_cast<ICharacter *>(victim.m_pPointer);
	bool victimIsCop = VictimIsPatrolCop(this, victim.m_pPointer);
	SuspectNode *node = FindSuspectNode(this, perpetrator);
	if (node == (SuspectNode *)&this->m_FelonySuspectsMap.m_list.m_end || !(IsWatchedOrHeard(node) || victimIsCop)) {
		LogUnseenAttack(this, target, 11, 13);
		return;
	}
	AIFelonySystemFelonySuspectClass &S = node->value.second;
	float health = target->GetHealth();   // vtable[121]
	if (health <= 0.0f) {
		if (victimIsCop) {
			S.m_WeaponFelonyStatusArray[14].m_bFelonyFlag = true;
			struct MAv4 position = target->GetPosition();   // vtable[3]
			this->LogAnonymousFelony(position, E_FEL_VEHICLE_NONE, (AIFelonySystemWeaponFelonyTypeEnum)14, E_FEL_INCAR_WEAPON_NONE);
		} else {
			S.m_WeaponFelonyStatusArray[13].m_bFelonyFlag = true;
		}
	} else if (victimIsCop) {
		S.m_WeaponFelonyStatusArray[12].m_bFelonyFlag = true;
	} else {
		S.m_WeaponFelonyStatusArray[11].m_bFelonyFlag = true;
	}
}

// 0x132430 AIFelonySystemFelonyManagerClass::ShootGrenadeCallback
void AIFelonySystemFelonyManagerClass::ShootGrenadeCallback(struct CAutoPtr_const_ICharacter_int_ perpetrator) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ j;
	// struct CAutoPtr_const_IVehicle_int_ perpVehicle;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *ptrs;
	// Hand-written from the asm (0x132430): weapon felony 9 (in-car 9 from a vehicle, and for the suspect
	// sharing it); unseen: anonymous at the thrower's position.
	if (perpetrator.m_pPointer == nullptr) {
		return;
	}
	SuspectNode *end = (SuspectNode *)&this->m_FelonySuspectsMap.m_list.m_end;
	SuspectNode *node = FindSuspectNode(this, perpetrator);
	const IVehicle *vehicle = perpetrator.m_pPointer->GetVehicle__c().m_pPointer;   // vtable[71]
	SuspectNode *other = FindSuspectSharingVehicle(this, node, vehicle);
	bool found = node != end, hasOther = other != end;
	if (!((found && IsWatchedOrHeard(node)) || (hasOther && IsWatchedOrHeard(other)))) {
		struct MAv4 position = const_cast<ICharacter *>(perpetrator.m_pPointer)->GetPosition();   // vtable[3]
		this->LogAnonymousFelony(position, E_FEL_VEHICLE_NONE, (AIFelonySystemWeaponFelonyTypeEnum)9, E_FEL_INCAR_WEAPON_NONE);
		return;
	}
	if (found) {
		if (vehicle != nullptr) {
			node->value.second.m_InCarWeaponFelonyStatusArray[9].m_bFelonyFlag = true;
		} else {
			node->value.second.m_WeaponFelonyStatusArray[9].m_bFelonyFlag = true;
		}
	}
	if (hasOther) {
		other->value.second.m_InCarWeaponFelonyStatusArray[9].m_bFelonyFlag = true;
	}
}

// 0x132608 AIFelonySystemFelonyManagerClass::JumpOnCarCallBack
void AIFelonySystemFelonyManagerClass::JumpOnCarCallBack(struct CAutoPtr_const_ICharacter_int_ perpetrator, PHobject *objectJumpedOn) {
	// locals in the PS2 build (incl. inlined callees):
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// uint32 currentPatrolVehicleIndex;
	// Hand-written from the asm (0x132608).
	SuspectNode *node = FindSuspectNode(this, perpetrator);
	if (node == (SuspectNode *)&this->m_FelonySuspectsMap.m_list.m_end) {
		return;
	}
	AIFelonySystemFelonySuspectClass &S = node->value.second;
	if (!S.m_ChaseStatusArray[0].m_bIsBeingWatched && !S.m_ChaseStatusArray[0].m_bIsBeingHeard) {
		return;
	}
	for (uint32 i = this->m_PatrolDataArray[0].m_PatrolVehicleList.m_allocator.m_size - 1; i != 0xffffffffu; i--) {
		IVehicle *vehicle = this->m_PatrolDataArray[0].GetPatrolVehicle(i).m_pPointer->m_piVehicle.m_pPointer;
		if (vehicle == nullptr) {
			continue;
		}
		IHandling *handling = vehicle->GetHandling().m_pPointer;   // vtable[26]
		if (static_cast<IHandlingInternal *>(handling)->GetPhysicsObject() == objectJumpedOn) {   // vtable[60]
			S.m_WeaponFelonyStatusArray[10].m_bFelonyFlag = true;
			return;
		}
	}
}

// 0x132720 AIFelonySystemFelonyManagerClass::ScarePedsWithVehicleCallback
void AIFelonySystemFelonyManagerClass::ScarePedsWithVehicleCallback(MAv4ref objectPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// MAreal result;
	// struct fixed_list_node_pointers *ptrs;
	// Hand-written from the asm (0x132720): the first watched/heard suspect driving off-road within 2 units of
	// the object (squared distance < 4, VU0 lanes summed x+y, +z, +w) gets vehicle felony 13.
	struct fixed_list_node_pointers *end = &this->m_FelonySuspectsMap.m_list.m_end;
	for (struct fixed_list_node_pointers *it = end->next; it != end; it = it->next) {
		SuspectNode *node = (SuspectNode *)it;
		AIFelonySystemFelonySuspectClass &S = node->value.second;
		if (S.m_bIsOnRoad || !IsWatchedOrHeard(node) || S.m_bIsOnFoot) {
			continue;
		}
		const IVehicle *vehicle = S.m_pCharacter.m_pPointer->GetVehicle__c().m_pPointer;   // vtable[71]
		IMovingObject *moving = static_cast<IMovingObject *>(const_cast<IVehicle *>(vehicle));
		struct MAv4 position = moving->GetPosition();   // vtable[3]
		const float *a = AP_F4(position.m_Vector);
		const float *b = AP_F4(objectPosition.m_Vector);
		float dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2], dw = a[3] - b[3];
		float sq = dx * dx + dy * dy;
		sq = sq + dz * dz;
		sq = sq + dw * dw;
		if (sq < 4.0f) {
			if (S.m_ui16CollisionFelonyImmunityTimer == 0) {
				S.m_VehicleFelonyStatusArray[13].m_bFelonyFlag = true;
			}
			return;
		}
	}
}

// 0x132830 AIFelonySystemFelonyManagerClass::UpdatePredominantSpoolCenterVelocity
void AIFelonySystemFelonyManagerClass::UpdatePredominantSpoolCenterVelocity() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 spoolCentreVelocityMAv2;
	// struct AIVector2FloatClass v2spoolCentreVelocity;
	// float s;
	// float t;
	// struct AIVector3FloatClass newPosition;
	// struct AIVector3FloatClass positionalChangeVector;
	// MAreal result;
	// CopRadioLocationEnum newCopRadioLocation;
	// MAreal newHeading;
	// CopRadioHeadingEnum newCopRadioHeading;
	// uint32 inTimeOfLastEventOccurance;
	// Hand-written from the asm (0x132830): smooths the primary spool centre velocity, and every 11th call
	// updates the cop-radio location / heading of the player felon (the comparisons as the asm makes them).
	SpoolManager *spool = (SpoolManager *)_7hamster_g_aSingletons[ESingletonType_SpoolManager];
	if (spool->spoolManagerPrimarySpoolCentre().m_pPointer == nullptr) {
		return;
	}
	ResidentAreaClass *area = residentAreaGetSingleton();
	struct MAv2 velocity = area->residentAreaPrimarySpoolCentreVelocity();
	float vx = velocity.m_Vector.v[0], vy = velocity.m_Vector.v[1];
	AIVector2FloatClass &pred = this->m_v2PredominantPrimarySpoolCentreVelocity;
	float ps = pred.m_s, pt = pred.m_t;
	if (1.0f < ps * ps + pt * pt || 1.0f < vx * vx + vy * vy) {
		pred.m_s = ps + (vx - ps) * 0.1f;
		pred.m_t = pt + (vy - pt) * 0.1f;
	}
	AIFelonySystemFelonySuspectClass *player = this->m_thePlayerFelonySuspectPtr;
	if (player == nullptr) {
		return;
	}
	if (this->m_ui8headingDirectionUpateTimer != 0) {
		this->m_ui8headingDirectionUpateTimer = (uint8)(this->m_ui8headingDirectionUpateTimer - 1);
		return;
	}
	this->m_ui8headingDirectionUpateTimer = 10;
	struct MAv4 position = player->m_pCharacter.m_pPointer->GetPosition();   // vtable[3]
	const float *v = AP_F4(position.m_Vector);
	float x = v[0], y = v[1], z = v[2];
	AIVector3FloatClass &last = this->m_v3playerFelonPositionVector;
	float dx = x - last.m_x, dy = y - last.m_y, dz = z - last.m_z;
	last.m_y = y;
	last.m_x = x;
	last.m_z = z;
	AIFelonySystemCopRadioSampleManagerClass &radio = this->m_CopRadioSampleManager;
	if (!(100.0f < dx * dx + dy * dy + dz * dz)) {
		radio.m_eCurrentHeading = E_CRH_NONE;
		return;
	}
	CopRadioLocationEnum location;
	if (x < -768.0f) {
		location = E_CRL_NEW_JERSEY;
	} else if (z < -1920.0f) {
		if (x < 384.0f && -3456.0f < z) {
			location = E_CRL_HARLEM;
		} else if (!(x < 1152.0f)) {
			location = E_CRL_BRONX;
		} else {
			location = -2688.0f < z ? E_CRL_HARLEM : E_CRL_BRONX;
		}
	} else if (z < 1920.0f) {
		location = x < 1536.0f ? E_CRL_MANHATTAN : E_CRL_QUEENS;
	} else {
		float edge = BITCAST(float, 0x457973f9u) - x * BITCAST(float, 0x3f932013u);   // 3991.2483 - x * 1.1494163
		location = z < edge ? E_CRL_MANHATTAN : E_CRL_BROOKLYN;
	}
	if (radio.m_eCurrentLocation != location) {
		radio.m_eCurrentLocation = location;
		radio.m_CopRadioEventStatusClassArray[11].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
	}
	float angle = maATan2(dx, dz);
	CopRadioHeadingEnum heading;
	if (angle < BITCAST(float, 0xc02fede0u)) {          // -2.7488937
		heading = E_CRH_NORTH_EAST;
	} else if (angle < BITCAST(float, 0xbffb53d2u)) {   // -1.9634955
		heading = E_CRH_NORTH;
	} else if (angle < BITCAST(float, 0xbf96cbe4u)) {   // -1.1780972
		heading = E_CRH_NORTH_WEST;
	} else if (angle < BITCAST(float, 0xbec90fdbu)) {   // -0.3926991
		heading = E_CRH_WEST;
	} else if (angle < BITCAST(float, 0x3ec90fdbu)) {   // 0.3926991
		heading = E_CRH_SOUTH_WEST;
	} else if (angle < BITCAST(float, 0x3f96cbe4u)) {   // 1.1780972
		heading = E_CRH_SOUTH;
	} else if (angle < BITCAST(float, 0x3ffb53d2u)) {   // 1.9634955
		heading = E_CRH_SOUTH_EAST;
	} else if (angle < BITCAST(float, 0x402fede0u)) {   // 2.7488937
		heading = E_CRH_EAST;
	} else {
		heading = E_CRH_NORTH_EAST;
	}
	if (radio.m_eCurrentHeading != heading) {
		radio.m_eCurrentHeading = heading;
		radio.m_CopRadioEventStatusClassArray[10].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
	}
}

// 0x132c58 AIFelonySystemFelonyManagerClass::UpdateFelonVisibility
void AIFelonySystemFelonyManagerClass::UpdateFelonVisibility(AIFelonySystemPatrolCarTypeEnum currentPatrolCarType, struct AI__Atlas__Class &atlas) {
	// locals in the PS2 build (incl. inlined callees):
	// bool currentlyProcessingCops;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ currentPatrolCharacter;
	// MAreal currentChasePursuerDistanceSquared;
	// struct MAv4 currentChasePursuerToFelonVector;
	// uint32 currentFelonIndex;
	// MAreal greatestFelonyLevel;
	// bool eraIsNow;
	// uint32 patrolCharacterIndex;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_IVehicle_int__float__20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// AIFelonySystemPatrolCarTypeEnum patrolCarType;
	// MAreal sumOfInverseSquareDistances;
	// bool bCanTriggerChaseArray;
	// struct MAv4 felonPosition;
	// struct fixed_list_node_pointers *ptrs;
	// uint32 PatrolCharacterIndex;
	// bool chasePursuerCanSeeFelon;
	// bool chasePursuerCanHearFelon;
	// bool chasePursuerIsConscious;
	// struct MAv4 currentChasePursuerPosition;
	// MAreal cosineOfAngleOfFelonElevation;
	// MAreal currentChasePursuerToFelonVectorUnitDotCurrentChasePursuerHeadingVector;
	// MAreal distanceMultiplierForHeading;
	// struct MAv4 &rhs;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// MAreal inNearestPatrolEntityDistanceSquared;
	// MAreal x;
	// MAreal closestRoadParameter;
	// MAreal closestRoadDistanceSquared;
	// struct MAv4 closestRoadPosition;
	// struct AI__Road__Class *closestRoad;
	// MAreal felonClosestRoadDistanceSquared;
	// struct MAv4 felonClosestRoadPosition;
	// MAreal felonClosestRoadParameter;
	// MAreal roadWidth;
	// bool bounderOccluded;
	// uint32 extremityAsInt;
	// struct MAv4 bounderDirection;
	// struct MAv4 currentChasePursuerPositionMinusBounderPosition;
	// MAreal denominator;
	// MAreal s;
	// MAreal reciprocalDenominator;
	// MAreal currentChasePursuerToFelonVectorIntersectionParameter;
	// MAreal bounderDirectionIntersectionParameter;
	// MAreal inverseSquareDistance;
	// MAreal releventFelonyLevel;
	// int8 desiredNumberOfPatrolCharacters;
	// struct AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
	// MAreal reciprocalOfSumOfInverseSquareDistances;
	// struct AIChaseTargetClass *pToCopy;
	// struct AIChaseTargetClass *from;
	// struct AIChaseTargetClass *p;
	// EWeapons inWeapon;
	// Hand-written from the asm (0x132c58).
	const uint32 type = (uint32)currentPatrolCarType;
	AIFelonySystemPatrolDataClass &patrol = this->m_PatrolDataArray[type];
	const uint32 numPatrol = patrol.m_PatrolCharacterList.m_allocator.m_size;
	struct fixed_list_node_pointers *suspectsEnd = &this->m_FelonySuspectsMap.m_list.m_end;
	if (numPatrol == 0) {
		for (struct fixed_list_node_pointers *it = suspectsEnd->next; it != suspectsEnd; it = it->next) {
			FelonySystemChaseStatusClass &CS = ((SuspectNode *)it)->value.second.m_ChaseStatusArray[type];
			CS.m_bIsBeingWatched = false;
			CS.m_bIsBeingHeard = false;
		}
	} else {
		// Dead cops; passengers whose driver is gone get out. Live, non-passenger ones are listed.
		for (uint32 i = 0; i < numPatrol; i++) {
			AIFelonySystemPatrolCharacterClass *pc = patrol.GetPatrolCharacter(i).m_pPointer;
			AIChasePursuerClass *pursuer = pc->m_theChasePurser.m_pPointer;
			patrolCharacterStatusEnum oldStatus = pc->m_eStatus;
			if (pursuer->ePursuerType == (PursuerTypeEnum)0) {
				if (pursuer->m_piPursuerCharacter.m_pPointer->IsDead()) {   // vtable[144]
					pc->m_eStatus = E_PCS_DEAD;
					if (oldStatus == E_PCS_DRIVING) {
						patrol.UnregisterChasePursuer(pc->m_theChasePurser);
					}
				} else if (oldStatus == E_PCS_PASSENGER) {
					AIFelonySystemPatrolCharacterClass *driver = pc->m_piPatrolVehicle.m_pPointer->m_piVehicleDriver.m_pPointer;
					bool getOut = true;
					if (driver != nullptr) {
						getOut = driver->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer->IsDead();
					}
					if (getOut) {
						pc->m_bIsExitingVehicle = true;
						CCharacter *own = pc->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
						MovingObjectManagerElementClass element;
						element.m_type = MovingObjectManagerTypeCharacter;
						element.m_ptr.m_pPointer = static_cast<IMovingObject *>(own);
						((MovingObjectManagerClass *)_7hamster_g_aSingletons[ESingletonType_movingObjectManager])->addMovingObject(element);
						_Q22AI3Cop_manager.characterGetOutOfVehicle(*own);
						_Q22AI3Cop_manager.characterSetNoFelon(*own);
					}
				}
			}
			this->m_thePatrolCharacterArray[i].m_pPointer = (oldStatus != E_PCS_DEAD && oldStatus != E_PCS_PASSENGER) ? pc : nullptr;
		}
		float maxFelony = 0.0f;
		struct fixed_list_node_pointers *vehiclesEnd = &this->m_FelonyVehicleMap.m_list.m_end;
		for (struct fixed_list_node_pointers *it = vehiclesEnd->next; it != vehiclesEnd; it = it->next) {
			float level = ((VehicleNode *)it)->value.second;
			if (maxFelony < level) {
				maxFelony = level;
			}
		}
		uint32 felon = 0;
		for (struct fixed_list_node_pointers *it = suspectsEnd->next; it != suspectsEnd; it = it->next, felon++) {
			SuspectNode *node = (SuspectNode *)it;
			AIFelonySystemFelonySuspectClass &S = node->value.second;
			FelonySystemChaseStatusClass &CS = S.m_ChaseStatusArray[type];
			if (!CS.m_bIsImmune) {
				FelonySystemChaseStatusClass &CS0 = S.m_ChaseStatusArray[0];
				if (maxFelony < CS0.m_rCurrentVehiclesFelonyLevel) {
					maxFelony = CS0.m_rCurrentVehiclesFelonyLevel;
				}
				float level = CS0.m_rVehicleFelonyLevel + CS0.m_rWeaponFelonyLevel;
				if (maxFelony < level) {
					maxFelony = level;
				}
				CS.m_bIsBeingWatched = false;
				bool canTriggerChase = false;
				CS.m_bIsBeingHeard = false;
				float totalScore = 0.0f;
				CS.m_rNearestPatrolEntityDistanceSquared = BITCAST(float, 0x497423f0u);   // 1e6
				ICharacter *felonCharacter = node->value.first.m_pPointer;
				struct MAv4 felonPosition = felonCharacter->GetPosition();   // vtable[3]
				AIFelonySystemChaseCarAllocationClass &alloc = this->m_theChaseCarAllocationClassArray[felon];
				for (uint32 j = 0; j < numPatrol; j++) {
					AIFelonySystemPatrolCharacterClass *pc = patrol.GetPatrolCharacter(j).m_pPointer;
					bool canSee = false;
					bool canHear = false;
					patrolCharacterStatusEnum status = pc->m_eStatus;
					bool notMeleed = true;
					AIChasePursuerClass *pursuer = pc->m_theChasePurser.m_pPointer;
					if (pursuer != nullptr && pursuer->m_piPursuerCharacter.m_pPointer != nullptr) {
						notMeleed = !pursuer->m_piPursuerCharacter.m_pPointer->IsMeleed();   // vtable[97]
					}
					bool active = status != E_PCS_DEAD && notMeleed;
					bool scorable = active && status != E_PCS_PASSENGER;
					if (!active) {
						alloc.m_ChaseCarScoreArray[j] = 0.0f;
						continue;
					}
					struct MAv4 pursuerPosition = pc->m_theChasePurser.m_pPointer->GetPursuerPosition();
					struct MAv4 pursuerHeading = pc->m_theChasePurser.m_pPointer->GetPursuerHeadingVector();
					const float *fp = AP_F4(felonPosition.m_Vector);
					const float *pp = AP_F4(pursuerPosition.m_Vector);
					const float *ph = AP_F4(pursuerHeading.m_Vector);
					float toFelon[4];
					for (int l = 0; l < 4; l++) {
						toFelon[l] = fp[l] - pp[l];
					}
					float distanceSquared = Dot4(toFelon, toFelon);
					float invDistance = 1.0f / sqrtf(distanceSquared);   // rsqrt.s
					float unit[4];
					for (int l = 0; l < 4; l++) {
						unit[l] = toFelon[l] * invDistance;
					}
					static const float kUp[4] = { 0.0f, 1.0f, 0.0f, 1.0f };   // the asm's (0, 1, 0, 1)
					float vertical = Dot4(unit, kUp);
					float horizontal = Dot4(unit, ph);
					struct MAv4 felonHeading = felonCharacter->GetHeadingVector();   // vtable[6]
					float facing = Dot4(AP_F4(felonHeading.m_Vector), ph);
					float scoreFactor = 2.5f - facing * 1.5f;
					if (distanceSquared < CS.m_rNearestPatrolEntityDistanceSquared) {
						CS.m_rNearestPatrolEntityDistanceSquared = distanceSquared;
					}
					uint32 alert = (uint32)this->m_eCopAlertStatus;
					if (distanceSquared < _32AIFelonySystemFelonyManagerClass_m_rVisibilityRangeSquaredArray[alert]) {
						if (_32AIFelonySystemFelonyManagerClass_m_rVisibilityHorizontalAngleCosineArray[alert] <= horizontal &&
							fabsf(vertical) < _32AIFelonySystemFelonyManagerClass_m_rVisibilityVerticalAngleCosineArray[alert]) {
							if (!RoadBlocksView(atlas, pursuerPosition, felonPosition, toFelon)) {
								canSee = true;
								CS.m_bIsBeingWatched = true;
							}
						}
						alert = (uint32)this->m_eCopAlertStatus;
						if (distanceSquared < _32AIFelonySystemFelonyManagerClass_m_rAudibilityRangeSquaredArray[alert]) {
							canHear = true;
							CS.m_bIsBeingHeard = true;
						}
						if (distanceSquared < 625.0f) {
							canSee = true;
							canHear = true;
							CS.m_bIsBeingWatched = true;
							CS.m_bIsBeingHeard = true;
						}
					}
					if ((CS.m_rSuspicionLevel == 1.0f || CS.m_bRelevantFelonyLevelIsVehicles) &&
						(canSee || (canHear && (CS.m_bHasJustGainedFelony || CS.m_bIsBeingChased)))) {
						canTriggerChase = true;
					}
					if (!scorable) {
						alloc.m_ChaseCarScoreArray[j] = 0.0f;
						continue;
					}
					if (status == E_PCS_DRIVING && pc->m_piPatrolVehicle.m_pPointer->m_piVehiclePassenger.m_pPointer != nullptr) {
						scoreFactor = scoreFactor * 0.5f;
					}
					float score = 1.0f / (distanceSquared * scoreFactor);
					alloc.m_ChaseCarScoreArray[j] = score;
					totalScore = totalScore + score;
				}
				if (!canTriggerChase) {
					for (uint32 k = 0; k < numPatrol; k++) {
						alloc.m_ChaseCarScoreArray[k] = 0.0f;
					}
					ClearAllocation(alloc);
				} else {
					float felonyLevel = CS.m_bRelevantFelonyLevelIsVehicles ? CS.m_rCurrentVehiclesFelonyLevel
						: CS.m_rVehicleFelonyLevel + CS.m_rWeaponFelonyLevel;
					const AIFelonySystemPursuitDifficultyParameterPacket &packet =
						_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[copDiff];
					uint32 numRequired;
					if (felonyLevel == 0.0f) {
						numRequired = 0;
					} else if (felonyLevel < packet.m_rNumberOfDesiredChasersFelonyCutoffArray[0]) {
						numRequired = 2;
					} else if (felonyLevel < packet.m_rNumberOfDesiredChasersFelonyCutoffArray[1]) {
						numRequired = 4;
					} else if (felonyLevel < packet.m_rNumberOfDesiredChasersFelonyCutoffArray[2]) {
						numRequired = 6;
					} else {
						numRequired = 8;
					}
					if (numRequired == 0 || felonCharacter->IsDead()) {   // vtable[144]
						ClearAllocation(alloc);
					} else {
						float invTotal = 1.0f / totalScore;
						for (uint32 k = 0; k < numPatrol; k++) {
							float score = alloc.m_ChaseCarScoreArray[k];
							if (score == totalScore) {
								alloc.m_ChaseCarScoreArray[k] = 11.0f;
								break;
							}
							alloc.m_ChaseCarScoreArray[k] = score * (invTotal * (float)(int)numRequired);
						}
						alloc.m_piChaseTarget = CS.m_theChaseTarget;
						alloc.m_rFelonyLevel = felonyLevel;
						alloc.m_ui8TotalNumChaseCarsRequired = (uint8)numRequired;
						alloc.m_ui8NumChaseCarsRequired = (uint8)numRequired;
					}
				}
			}
			CS.m_bHasJustGainedFelony = false;
		}
		AIFelonySystemAnonymousFelonyEventClass &anonymous = this->m_theAnonymousFelonyEvent;
		if (type == 0 && (uint32)anonymous.m_eStatus < (uint32)E_AFS_ATTENDED && !anonymous.m_bBlocked) {
			AIFelonySystemChaseCarAllocationClass &alloc = this->m_theChaseCarAllocationClassArray[felon];
			alloc.m_piChaseTarget.m_pPointer = &anonymous.m_AnonymousFelonyEventChaseTarget;
			alloc.m_rFelonyLevel = 0.0f;
			alloc.m_ui8TotalNumChaseCarsRequired = 1;
			alloc.m_ui8NumChaseCarsRequired = 1;
			for (uint32 k = 0; k < numPatrol; k++) {
				AIFelonySystemPatrolCharacterClass *pc = this->m_thePatrolCharacterArray[k].m_pPointer;
				if (pc != nullptr) {
					ICopCarAIManager *copCars = (ICopCarAIManager *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager];
					copCars->GetPursuitType(pc->m_theChasePurser, (AIFelonySystemChaseCarTypeEnum)type);   // vtable[24]
					alloc.m_ChaseCarScoreArray[k] = BITCAST(float, 0x3dcccccdu);   // 0.1
				} else {
					alloc.m_ChaseCarScoreArray[k] = 0.0f;
				}
			}
		}
		this->m_eCopAlertStatus = (AIFelonySystemCopAlertStatusEnum)(0.0f < maxFelony ? 1 : 0);
		ECCMEra era = ((CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager])->GetEra();
		bool now = era == ECCMEra_Now;
		AIFelonySystemPatrolDataClass &copPatrol = this->m_PatrolDataArray[0];
		if (0.5f <= maxFelony && !this->m_bFelonOverHalf) {
			copPatrol.AddChaseCarWeaponType(now ? eWeapon00_Bullpup : eWeapon70_Shotgun);
			EWeapons dropped = now ? eWeapon00_Beretta : eWeapon70_Revolver;
			copPatrol.m_WeaponTypeList.remove(dropped);
			SpoolableResourceManager *spool = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
			SpooledEntryID vehicleType = (SpooledEntryID)(uint16_t)_32AIFelonySystemFelonyManagerClass_AIFelonySystemSecondaryVehicleTypeArray[now ? 1 : 0];
			if (!spool->IsEntityLoaded(SpooledPackageType_Vehicles, vehicleType)) {
				spool->RequestEntity(SpooledPackageType_Vehicles, vehicleType, nullptr, ESpoolPriority_Preferred);
			}
			this->m_bCopsSecondaryVehiclePriorityHasBeenSetToRequired = false;
			this->m_bFelonOverHalf = true;
		} else if (maxFelony < 0.5f && this->m_bFelonOverHalf) {
			copPatrol.AddChaseCarWeaponType(now ? eWeapon00_Beretta : eWeapon70_Revolver);
			EWeapons dropped = now ? eWeapon00_Bullpup : eWeapon70_Shotgun;
			copPatrol.m_WeaponTypeList.remove(dropped);
			SpoolableResourceManager *spool = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
			SpooledEntryID vehicleType = (SpooledEntryID)(uint16_t)_32AIFelonySystemFelonyManagerClass_AIFelonySystemSecondaryVehicleTypeArray[now ? 1 : 0];
			if (spool->IsEntityLoaded(SpooledPackageType_Vehicles, vehicleType) &&
				this->m_bCopsSecondaryVehiclePriorityHasBeenSetToRequired && copPatrol.m_ui8NumSecondaryVehicles == 0) {
				spool = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
				spool->SetEntityPriority(SpooledPackageType_Vehicles, vehicleType, ESpoolPriority_Preferred);
				this->m_bCopsSecondaryVehiclePriorityHasBeenSetToRequired = false;
			}
			this->m_bFelonOverHalf = false;
		}
		if (0.5f < maxFelony) {
			SpooledEntryID vehicleType = (SpooledEntryID)(uint16_t)_32AIFelonySystemFelonyManagerClass_AIFelonySystemSecondaryVehicleTypeArray[now ? 1 : 0];
			SpoolableResourceManager *spool = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
			if (!spool->IsEntityLoaded(SpooledPackageType_Vehicles, vehicleType)) {
				this->m_bCopsSecondaryVehiclePriorityHasBeenSetToRequired = false;
			} else if (!this->m_bCopsSecondaryVehiclePriorityHasBeenSetToRequired) {
				spool = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
				spool->SetEntityPriority(SpooledPackageType_Vehicles, vehicleType, ESpoolPriority_Required);
				this->m_bCopsSecondaryVehiclePriorityHasBeenSetToRequired = true;
			}
		}
	}
	AIFelonySystemFelonySuspectClass *player = this->m_thePlayerFelonySuspectPtr;
	this->m_CopRadioSampleManager.m_bFelonyIsAnonymous = player == nullptr ? true : !player->m_ChaseStatusArray[0].m_bIsBeingChased;
}

// 0x133be0 AIFelonySystemFelonyManagerClass::UpdateFelonPursuitAssignment
void AIFelonySystemFelonyManagerClass::UpdateFelonPursuitAssignment(AIFelonySystemPatrolCarTypeEnum currentPatrolCarType) {
	// locals in the PS2 build (incl. inlined callees):
	// bool inCarCopAssignedToAnonymousFelony;
	// bool onFootCopAssignedToAnonymousFelony;
	// uint8 currentFelonIndex;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ suspectIter;
	// AIFelonySystemPatrolCarTypeEnum patrolCarType;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ patrolCharactersRequiringVehiclesArray[10];
	// uint8 nextFreePatrolCharactersRequiringVehiclesArrayIndex;
	// uint32 numAvailableChaseCarSlots;
	// MAreal biggestTotalScore;
	// uint32 indexOfPatrolCharacterWithBiggestScore;
	// float totalScoreArray[20];
	// MAreal biggestContributingScore;
	// uint8 indexOfFelonWithBiggestContributingScore;
	// bool felonFound;
	// uint32 patrolCharacterIndex;
	// struct CAutoPtr_AICopCarCoordinatorClass_int_ currentChaseCoordinatorPtr;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ k;
	// MAreal currentFelonsContributingScore;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
	// struct CAutoPtr_AICopCarCoordinatorClass_int_ thisChaseCarsCorrespondingCoordinator;
	// MAreal inDesiredChaseSpeed;
	// struct CAutoPtr_const_IVehicle_int_ felonVehicle;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ j;
	// struct CAutoPtr_CCharacter_int_ pCChar;
	// bool chaseVehicleImmobilised;
	// bool ejectPassengers;
	// uint32 wheelIndex;
	// uint32 inTimeOfLastEventOccurance;
	// MAreal result;
	// bool needsAssigning;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AICopCharacterListIterator;
	// bool foundPursuerCloseToFelon;
	// MAreal totalScore;
	// MAreal reciprocalOfTotalScore;
	// struct pair_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__bool_ patrolVehicleWithAvailableSeatArray[5];
	// uint8 nextFreePatrolVehicleWithAvailableSeatArrayIndex;
	// float patrolCharacterToPartolVehicleWithFreeSeatScoreArray[10][5];
	// bool allocationMade;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// uint8 currentFullFatVehicleIndex;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ pFullFatPatrolVehicle;
	// bool driverSideAssigned;
	// bool passengerSideAssigned;
	// struct pair_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__bool_ vehicleWithFreeSeat;
	// struct pair_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__bool_ vehicleWithoutFreeSeat;
	// uint8 indexOfPatrolVehicleWithGreatestTotalScore;
	// MAreal totalScoreOfPatrolVehicleWithGreatestTotalScore;
	// uint8 indexOfPatrolCharacterWithGreatestContributingScoreToPatrolVehicleWithGreatestTotalScore;
	// uint8 currentPatrolVehicleWithFreeSeatIndex;
	// MAreal currentPatrolVehiclesTotalScore;
	// uint8 indexOfPatrolCharacterWithGreatestContributingScore;
	// MAreal contributingScoreOfPatrolCharacterWithGreatestContributingScore;
	// struct MAv4 currentPatrolVehiclePosition;
	// uint8 currentPatrolCharacterRequiringVehicleIndex;
	// MAreal currentPatrolCharactersContributingScore;
	// Hand-written from the asm (0x133be0).
	const uint32 type = (uint32)currentPatrolCarType;
	struct fixed_list_node_pointers *suspectsEnd = &this->m_FelonySuspectsMap.m_list.m_end;
	for (struct fixed_list_node_pointers *it = this->m_FelonySuspectsMap.m_list.m_end.next; it != suspectsEnd; it = it->next) {
		((SuspectNode *)it)->value.second.m_ChaseStatusArray[type].m_bIsBeingChased = false;
	}
	this->m_theAnonymousFelonyEvent.m_bBlocked = false;
	bool inCarCopAssignedToAnonymousFelony = false;
	bool onFootCopAssignedToAnonymousFelony = false;
	ICopCarAIManager *copCars = (ICopCarAIManager *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager];
	AIFelonySystemPatrolDataClass &patrol = this->m_PatrolDataArray[type];
	const uint32 numPatrol = patrol.m_PatrolCharacterList.m_allocator.m_size;
	if (numPatrol != 0) {
		AIFelonySystemCopRadioSampleManagerClass &radio = this->m_CopRadioSampleManager;
		AIFelonySystemPatrolCharacterClass *needVehicle[10] = {};
		uint32 numNeedVehicle = 0;
		for (;;) {
			// The patrol character with the biggest summed score; ones nobody wants leave the chase.
			float totalScore[10];
			float bestScore = -1.0f;
			uint32 best = 0;
			for (uint32 i = 0; i < numPatrol; i++) {
				AIFelonySystemPatrolCharacterClass *pc = this->m_thePatrolCharacterArray[i].m_pPointer;
				if (pc == nullptr) {
					continue;
				}
				totalScore[i] = 0.0f;
				AIChasePursuerClass *pursuer = pc->m_theChasePurser.m_pPointer;
				bool fit = pursuer->ePursuerType != (PursuerTypeEnum)2 || pursuer->m_piPursuerHelicopter.m_pPointer->m_rDamage <= 0.75f;
				if (fit) {
					for (int c = 5; c >= 0; c--) {
						if (this->m_theChaseCarAllocationClassArray[c].m_piChaseTarget.m_pPointer != nullptr) {
							totalScore[i] = totalScore[i] + this->m_theChaseCarAllocationClassArray[c].m_ChaseCarScoreArray[i];
						}
					}
				}
				float score = totalScore[i];
				if (score == 0.0f) {
					if (this->m_thePatrolCharacterArray[i].m_pPointer->m_eStatus == E_PCS_DRIVING) {
						AICopCarCoordinatorClass *coordinator = copCars->GetChaseCarCoordinator(this->m_thePatrolCharacterArray[i].m_pPointer->m_theChasePurser,
							(AIFelonySystemChaseCarTypeEnum)type).m_pPointer;   // vtable[21]
						if (coordinator != nullptr && coordinator->m_ui16LastCopCountdown == 0) {
							copCars->SetVehicleRandomRouteFinding(this->m_thePatrolCharacterArray[i].m_pPointer->m_theChasePurser,
								(AIFelonySystemChaseCarTypeEnum)type);   // vtable[26]
						}
					}
					this->m_thePatrolCharacterArray[i].m_pPointer = nullptr;
				} else if (bestScore < score) {
					bestScore = score;
					best = i;
				}
			}
			if (bestScore == -1.0f) {
				break;
			}
			// The felon (allocation) that wants it most; the last allocation slot is the anonymous felony.
			uint32 chosen = 0;
			float chosenScore = -1.0f;
			uint32 c = 0;
			for (struct fixed_list_node_pointers *it = this->m_FelonySuspectsMap.m_list.m_end.next; it != suspectsEnd; it = it->next, c = (uint8)(c + 1)) {
				AIFelonySystemChaseCarAllocationClass &alloc = this->m_theChaseCarAllocationClassArray[c];
				if (alloc.m_piChaseTarget.m_pPointer == nullptr || alloc.m_ChaseCarScoreArray[best] == 0.0f) {
					continue;
				}
				alloc.m_bRecalcNeeded = true;
				float score = alloc.m_ChaseCarScoreArray[best];
				if (chosenScore < score) {
					chosenScore = score;
					chosen = c;
				} else if (chosenScore == score && ((SuspectNode *)it)->value.second.m_ChaseStatusArray[type].m_bIsPriorityCharacter) {
					chosenScore = score;
					chosen = c;
				}
				alloc.m_ChaseCarScoreArray[best] = 0.0f;
			}
			{
				AIFelonySystemChaseCarAllocationClass &alloc = this->m_theChaseCarAllocationClassArray[c];
				if (alloc.m_piChaseTarget.m_pPointer != nullptr && alloc.m_ChaseCarScoreArray[best] != 0.0f) {
					alloc.m_bRecalcNeeded = true;
					if (chosenScore < alloc.m_ChaseCarScoreArray[best]) {
						chosen = c;
					}
					alloc.m_ChaseCarScoreArray[best] = 0.0f;
				}
			}
			AIFelonySystemChaseCarAllocationClass &alloc = this->m_theChaseCarAllocationClassArray[chosen];
			// Assign it to that felon.
			bool felonFound = false;
			c = 0;
			for (struct fixed_list_node_pointers *it = this->m_FelonySuspectsMap.m_list.m_end.next; it != suspectsEnd; it = it->next, c = (uint8)(c + 1)) {
				if (c != chosen) {
					continue;
				}
				SuspectNode *node = (SuspectNode *)it;
				AIFelonySystemPatrolCharacterClass *pc = this->m_thePatrolCharacterArray[best].m_pPointer;
				if (pc->m_eStatus == E_PCS_DRIVING) {
					const AIFelonySystemPursuitDifficultyParameterPacket &packet =
						_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[copDiff];
					pc->m_theChasePurser.m_pPointer->m_rDesiredChaseSpeed = packet.m_rPursuerTopSpeed;
					AICopCarCoordinatorClass *coordinator = PursueInCar(copCars, pc, alloc.m_piChaseTarget.m_pPointer, type);
					if (coordinator != nullptr) {
						DropCivilianCover(pc);
						CAutoPtr_const_ICharacter_int_ key = { static_cast<ICharacter *>(const_cast<CCharacter *>(alloc.m_piChaseTarget.m_pPointer->m_piTargetCharacter.m_pPointer)) };
						if (pc->m_theChasePurser.m_pPointer->ePursuerType == (PursuerTypeEnum)0) {
							CCharacter *cop = pc->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
							AIFelonySystemFelonySuspectClass &entry = SuspectEntry(this, key);
							_Q22AI3Cop_manager.characterRespondToFelonSuspect(*cop, entry.m_ChaseStatusArray[type]);
							cop = pc->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
							EWeapons weapon = patrol.GetRandomChaseCarWeaponType();
							_Q22AI3Cop_manager.characterSetWeapon(*cop, weapon);
							AIFelonySystemPatrolCharacterClass *passenger = pc->m_piPatrolVehicle.m_pPointer->m_piVehiclePassenger.m_pPointer;
							if (passenger != nullptr) {
								CCharacter *other = passenger->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
								AIFelonySystemFelonySuspectClass &entry2 = SuspectEntry(this, key);
								_Q22AI3Cop_manager.characterRespondToFelonSuspect(*other, entry2.m_ChaseStatusArray[type]);
								other = passenger->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
								EWeapons weapon2 = patrol.GetRandomChaseCarWeaponType();
								_Q22AI3Cop_manager.characterSetWeapon(*other, weapon2);
							}
						}
						FelonySystemChaseStatusClass &CS = node->value.second.m_ChaseStatusArray[type];
						CS.m_bIsBeingChased = true;
						this->m_theAnonymousFelonyEvent.m_bBlocked = true;
						CS.m_ui16ChasersNotAwareTimer = 1200;
						ChaseSuspectsSharingVehicle(this, node, type);
						SirensOn(this->m_thePatrolCharacterArray[best].m_pPointer->m_piPatrolVehicle.m_pPointer->m_piVehicle.m_pPointer, type);
					}
				} else {
					CAutoPtr_CCharacter_int_ character = pc->m_theChasePurser.m_pPointer->m_piPursuerCharacter;
					((AIPedestrianManager *)_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager])->unregisterCharacter(character);
					CAutoPtr_const_ICharacter_int_ key = { static_cast<ICharacter *>(const_cast<CCharacter *>(alloc.m_piChaseTarget.m_pPointer->m_piTargetCharacter.m_pPointer)) };
					CCharacter *cop = this->m_thePatrolCharacterArray[best].m_pPointer->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
					AIFelonySystemFelonySuspectClass &entry = SuspectEntry(this, key);
					_Q22AI3Cop_manager.characterRespondToFelonSuspect(*cop, entry.m_ChaseStatusArray[type]);
					EWeapons weapon = patrol.GetRandomChaseCarWeaponType();
					_Q22AI3Cop_manager.characterSetWeapon(*cop, weapon);
					FelonySystemChaseStatusClass &CS = node->value.second.m_ChaseStatusArray[type];
					CS.m_bIsBeingChased = true;
					CS.m_ui16ChasersNotAwareTimer = 1200;
					ChaseSuspectsSharingVehicle(this, node, type);
					this->m_thePatrolCharacterArray[best].m_pPointer->m_bStealthModeOn = false;
				}
				felonFound = true;
				break;
			}
			if (!felonFound) {
				// The anonymous felony.
				AIFelonySystemPatrolCharacterClass *pc = this->m_thePatrolCharacterArray[best].m_pPointer;
				if (pc->m_eStatus != E_PCS_DRIVING) {
					onFootCopAssignedToAnonymousFelony = true;
					CAutoPtr_CCharacter_int_ character = pc->m_theChasePurser.m_pPointer->m_piPursuerCharacter;
					((AIPedestrianManager *)_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager])->unregisterCharacter(character);
					CCharacter *cop = this->m_thePatrolCharacterArray[best].m_pPointer->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
					struct MAv4 position = alloc.m_piChaseTarget.m_pPointer->GetTargetPosition();
					_Q22AI3Cop_manager.characterInvestigateAnonymousFelon(*cop, position);
				} else {
					AICopCarCoordinatorClass *coordinator = PursueInCar(copCars, pc, alloc.m_piChaseTarget.m_pPointer, type);
					if (coordinator != nullptr) {
						pc = this->m_thePatrolCharacterArray[best].m_pPointer;
						DropCivilianCover(pc);
						inCarCopAssignedToAnonymousFelony = true;
						pc->m_theChasePurser.m_pPointer->m_rDesiredChaseSpeed = 25.0f;
						if (pc->m_theChasePurser.m_pPointer->ePursuerType == (PursuerTypeEnum)0) {
							CCharacter *cop = pc->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
							struct MAv4 position = alloc.m_piChaseTarget.m_pPointer->GetTargetPosition();
							_Q22AI3Cop_manager.characterInvestigateAnonymousFelon(*cop, position);
							AIFelonySystemPatrolCharacterClass *passenger = pc->m_piPatrolVehicle.m_pPointer->m_piVehiclePassenger.m_pPointer;
							if (passenger != nullptr) {
								CCharacter *other = passenger->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
								struct MAv4 position2 = alloc.m_piChaseTarget.m_pPointer->GetTargetPosition();
								_Q22AI3Cop_manager.characterInvestigateAnonymousFelon(*other, position2);
							}
						}
						SirensOn(pc->m_piPatrolVehicle.m_pPointer->m_piVehicle.m_pPointer, type);
					}
				}
			}
			// Get out of the car near the target, or ask for a car when far away on foot.
			struct MAv4 targetPosition = alloc.m_piChaseTarget.m_pPointer->GetTargetPosition();
			struct MAv4 pursuerPosition = this->m_thePatrolCharacterArray[best].m_pPointer->m_theChasePurser.m_pPointer->GetPursuerPosition();
			float toTarget[4];
			for (int l = 0; l < 4; l++) {
				toTarget[l] = AP_F4(targetPosition.m_Vector)[l] - AP_F4(pursuerPosition.m_Vector)[l];
			}
			AIFelonySystemPatrolCharacterClass *pc = this->m_thePatrolCharacterArray[best].m_pPointer;
			if (pc->m_theChasePurser.m_pPointer->ePursuerType == (PursuerTypeEnum)0) {
				if (pc->m_eStatus == E_PCS_DRIVING && !pc->m_bIsExitingVehicle) {
					IVehicle *vehicle = pc->m_piPatrolVehicle.m_pPointer->m_piVehicle.m_pPointer;
					bool disabled = false;
					if (vehicle != nullptr) {
						disabled = vehicle->IsImmobilised();   // vtable[51]
						if (!disabled) {
							for (int wheel = 3; wheel >= 0; wheel--) {
								if (vehicle->IsWheelDetached((eWheelIndex)wheel)) {   // vtable[41]
									disabled = true;
									break;
								}
							}
						}
					}
					bool getOut = false;
					if (disabled) {
						float speed = static_cast<IMovingObject *>(vehicle)->GetSpeed();   // IMovingObject vtable[7]
						if (speed < BITCAST(float, 0x3dcccccdu)) {   // 0.1
							getOut = true;
							if (chosen == 0) {
								radio.m_CopRadioEventStatusClassArray[18].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
							}
						} else {
							copCars->RemoveVehicleFromPursuit(this->m_thePatrolCharacterArray[best].m_pPointer->m_theChasePurser,
								(AIFelonySystemChaseCarTypeEnum)type);   // vtable[29]
							SVehicleManipulationPacket packet;
							packet.fThrust = 0.0f;
							packet.fSteerValue = 0.0f;
							packet.fBurnout = 0.0f;
							packet.fHornVolume = 0.0f;
							packet.fLeanFB = 0.0f;
							packet.bHandbrake = true;
							packet.bNitro = false;
							packet.bAction1 = false;
							packet.bBrakeIsPressed = false;
							vehicle->SendManipulationPacket(packet);   // vtable[2]
						}
					}
					pc = this->m_thePatrolCharacterArray[best].m_pPointer;
					bool atTarget = false;
					if (pc->m_theChasePurser.m_pPointer->m_bAtTarget) {
						atTarget = Dot4(toTarget, toTarget) < 2500.0f;
					}
					if (atTarget) {
						if (!felonFound) {
							this->m_theAnonymousFelonyEvent.m_eStatus = E_AFS_ATTENDED;
							this->m_theAnonymousFelonyEvent.m_ui16AnonymousFelonyAttendTimer = 1200;
						}
						if (!getOut) {
							AIChaseTargetClass *target = alloc.m_piChaseTarget.m_pPointer;
							int targetType = (int)target->eTargetType;
							if (targetType == 1) {
								if (target->GetTargetSpeed() < 5.0f) {
									getOut = true;
								}
							} else if (targetType == 0) {
								bool stopped = false;
								if (target->m_piTargetCharacter.m_pPointer->GetVehicle__c().m_pPointer == nullptr) {   // vtable[71]
									stopped = true;
								} else if (const_cast<IVehicle *>(alloc.m_piChaseTarget.m_pPointer->m_piTargetCharacter.m_pPointer->GetVehicle__c().m_pPointer)->IsImmobilised()) {
									stopped = true;
								} else if (alloc.m_piChaseTarget.m_pPointer->GetTargetSpeed() < 4.0f) {
									stopped = true;
								}
								if (stopped) {
									getOut = true;
								}
							} else if (targetType == 2) {
								getOut = true;
							}
						}
					}
					if (getOut) {
						pc = this->m_thePatrolCharacterArray[best].m_pPointer;
						pc->m_bIsExitingVehicle = true;
						CopGetsOut(pc->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer);
						pc = this->m_thePatrolCharacterArray[best].m_pPointer;
						AIFelonySystemPatrolCharacterClass *passenger = pc->m_piPatrolVehicle.m_pPointer->m_piVehiclePassenger.m_pPointer;
						if (passenger != nullptr && !passenger->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer->IsDead()) {   // vtable[144]
							CopGetsOut(passenger->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer);
						}
					}
				} else if (pc->m_eStatus == E_PCS_ON_FOOT && !pc->m_bIsEnteringVehicle) {
					bool wantsVehicle = false;
					AIChaseTargetClass *target = alloc.m_piChaseTarget.m_pPointer;
					bool farCheckDone = false;
					if (target->eTargetType == (TargetTypeEnum)0 && target->m_piTargetCharacter.m_pPointer->GetVehicle__c().m_pPointer != nullptr) {
						if (!const_cast<IVehicle *>(alloc.m_piChaseTarget.m_pPointer->m_piTargetCharacter.m_pPointer->GetVehicle__c().m_pPointer)->IsImmobilised() &&
							4.0f < alloc.m_piChaseTarget.m_pPointer->GetTargetSpeed() && 900.0f < Dot4(toTarget, toTarget)) {
							wantsVehicle = true;
							farCheckDone = true;
						}
					}
					if (!farCheckDone && 2500.0f < Dot4(toTarget, toTarget)) {
						wantsVehicle = true;
					}
					if (wantsVehicle) {
						bool notGettingIn = true;
						CharacterListClass &cops = _Q22AI3Cop_manager.m_characterList;
						CCharacter *cop = this->m_thePatrolCharacterArray[best].m_pPointer->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
						for (struct fixed_list_node_pointers *n = cops.m_end.next; n != &cops.m_end; n = n->next) {
							AI__Cop__Character__Class &entry = ((fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *)n)->value;
							if (entry.m_cCharacterPtr == cop && entry.m_vehicleState == getIn) {
								notGettingIn = false;
							}
						}
						if (notGettingIn) {
							needVehicle[numNeedVehicle] = this->m_thePatrolCharacterArray[best].m_pPointer;
							numNeedVehicle = (uint8)(numNeedVehicle + 1);
						}
					}
				}
			}
			// One chase car less to find; done with this patrol character.
			pc = this->m_thePatrolCharacterArray[best].m_pPointer;
			if (pc->m_piPatrolVehicle.m_pPointer != nullptr && pc->m_piPatrolVehicle.m_pPointer->m_piVehiclePassenger.m_pPointer != nullptr) {
				alloc.m_ui8NumChaseCarsRequired = (uint8)(alloc.m_ui8NumChaseCarsRequired - 1);
			}
			if (alloc.m_ui8NumChaseCarsRequired != 0) {
				alloc.m_ui8NumChaseCarsRequired = (uint8)(alloc.m_ui8NumChaseCarsRequired - 1);
			}
			alloc.m_bChaseCarAllocated = true;
			this->m_thePatrolCharacterArray[best].m_pPointer = nullptr;
			if (alloc.m_ui8NumChaseCarsRequired == 0) {
				bool anyLeft = false;
				for (uint32 k = 0; k < numPatrol; k++) {
					if (this->m_thePatrolCharacterArray[k].m_pPointer != nullptr && k != best) {
						if (alloc.m_ChaseCarScoreArray[k] < BITCAST(float, 0x39d1b717u)) {   // 0.0004
							alloc.m_ChaseCarScoreArray[k] = 0.0f;
						} else {
							anyLeft = true;
						}
					}
				}
				if (!anyLeft) {
					alloc.m_piChaseTarget.m_pPointer = nullptr;
				}
			}
			// Rescale the scores of the allocations touched.
			c = 0;
			for (struct fixed_list_node_pointers *it = this->m_FelonySuspectsMap.m_list.m_end.next; it != suspectsEnd; it = it->next, c = (uint8)(c + 1)) {
				AIFelonySystemChaseCarAllocationClass &a = this->m_theChaseCarAllocationClassArray[c];
				if (a.m_piChaseTarget.m_pPointer == nullptr || !a.m_bRecalcNeeded) {
					continue;
				}
				float sum = 0.0f;
				for (uint32 k = 0; k < numPatrol; k++) {
					if (this->m_thePatrolCharacterArray[k].m_pPointer != nullptr) {
						sum = sum + a.m_ChaseCarScoreArray[k];
					}
				}
				float invSum = 1.0f / sum;
				for (uint32 k = 0; k < numPatrol; k++) {
					if (this->m_thePatrolCharacterArray[k].m_pPointer == nullptr) {
						continue;
					}
					if (a.m_ChaseCarScoreArray[k] == sum && !a.m_bChaseCarAllocated) {
						a.m_ChaseCarScoreArray[k] = 11.0f;
						break;
					}
					a.m_ChaseCarScoreArray[k] = a.m_ChaseCarScoreArray[k] * (invSum * (float)(int)a.m_ui8NumChaseCarsRequired);
				}
			}
		}
		// Cops on foot that need a car: list the patrol vehicles with a free seat.
		uint32 freeChaseSlots = 5u - copCars->GetNumChasePursuers();   // vtable[17]
		struct SeatEntry {
			AIFelonySystemPatrolVehicleClass *vehicle;
			bool driverSeat;
		};
		SeatEntry seats[256];   // patrolVehicleWithAvailableSeatArray[5] on the PS2: one entry per full patrol vehicle
		uint32 numSeats = 0;
		for (uint32 v = (uint8)(patrol.m_ui8NumFullVehicles - 1); v != 0xff; v = (uint8)(v - 1)) {
			AIFelonySystemPatrolVehicleClass *pv = patrol.GetFullFatPatrolVehicle(v).m_pPointer;
			pv->m_bIsWaitingForPassenger = false;
			bool driverComing = false;
			bool passengerComing = false;
			CharacterListClass &cops = _Q22AI3Cop_manager.m_characterList;
			for (struct fixed_list_node_pointers *n = cops.m_end.next; n != &cops.m_end; n = n->next) {
				AI__Cop__Character__Class &entry = ((fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *)n)->value;
				if (entry.m_vehicleState != getIn || entry.m_vehicleStateGetIn.m_vehiclePtr.m_pPointer != pv->m_piVehicle.m_pPointer) {
					continue;
				}
				if (entry.m_vehicleStateGetIn.m_vehicleDoor == (EVehicleDoor)0) {
					driverComing = true;
				} else if (entry.m_vehicleStateGetIn.m_vehicleDoor == (EVehicleDoor)1) {
					passengerComing = true;
				}
			}
			bool usable = false;
			if (!pv->m_piVehicle.m_pPointer->IsImmobilised()) {   // vtable[51]
				usable = !pv->m_bIsBorrowed;
			}
			if (!usable) {
				seats[numSeats].vehicle = nullptr;
				seats[numSeats].driverSeat = false;
				numSeats = (uint8)(numSeats + 1);
				continue;
			}
			bool hasDriver = pv->m_piVehicleDriver.m_pPointer != nullptr || driverComing;
			if (hasDriver) {
				bool passengerSeatFree = false;
				if (pv->m_piVehiclePassenger.m_pPointer == nullptr) {
					CAutoPtr_ICharacter_int_ nobody = { nullptr };
					passengerSeatFree = IsVehicleEntryDoorAvailable(pv->m_piVehicle, (EVehicleDoor)1, true, true, nobody);
				}
				if (!passengerSeatFree) {
					continue;
				}
				if (passengerComing) {
					pv->m_bIsWaitingForPassenger = true;
					continue;
				}
				seats[numSeats].vehicle = pv;
				seats[numSeats].driverSeat = false;
				numSeats = (uint8)(numSeats + 1);
			} else {
				bool driverSeatFree = false;
				if (freeChaseSlots != 0) {
					CAutoPtr_ICharacter_int_ nobody = { nullptr };
					driverSeatFree = IsVehicleEntryDoorAvailable(pv->m_piVehicle, (EVehicleDoor)0, true, true, nobody);
					if (driverSeatFree && driverComing) {
						continue;
					}
				}
				seats[numSeats].vehicle = driverSeatFree ? pv : nullptr;
				seats[numSeats].driverSeat = driverSeatFree;
				numSeats = (uint8)(numSeats + 1);
			}
		}
		// Send the nearest cops to them, best total first.
		for (;;) {
			bool found = false;
			uint32 bestSeat = 0;
			uint32 bestCop = 0;
			float bestTotal = 0.0f;
			for (uint32 vi = 0; vi < numSeats; vi = (uint8)(vi + 1)) {
				if (freeChaseSlots == 0 && seats[vi].driverSeat) {
					seats[vi].vehicle = nullptr;
				}
				if (seats[vi].vehicle == nullptr) {
					continue;
				}
				struct MAv4 seatPosition = static_cast<IMovingObject *>(seats[vi].vehicle->m_piVehicle.m_pPointer)->GetPosition();   // vtable[3]
				float total = 0.0f;
				float bestScore = 0.0f;
				uint32 bestK = 0;
				for (uint32 k = 0; k < numNeedVehicle; k = (uint8)(k + 1)) {
					if (needVehicle[k] == nullptr) {
						continue;
					}
					struct MAv4 copPosition = needVehicle[k]->m_theChasePurser.m_pPointer->GetPursuerPosition();
					float d[4];
					for (int l = 0; l < 4; l++) {
						d[l] = AP_F4(seatPosition.m_Vector)[l] - AP_F4(copPosition.m_Vector)[l];
					}
					float score = 625.0f - Dot4(d, d);
					if (score < 0.0f) {
						score = 0.0f;
					}
					if (bestScore < score) {
						found = true;
						bestScore = score;
						bestK = k;
					}
					total = total + score;
				}
				if (bestTotal < total) {
					bestSeat = vi;
					bestTotal = total;
					bestCop = bestK;
				}
			}
			if (!found) {
				break;
			}
			SeatEntry &seat = seats[bestSeat];
			CCharacter *cop = needVehicle[bestCop]->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
			_Q22AI3Cop_manager.characterGetInToVehicle(*cop, seat.vehicle->m_piVehicle, (EVehicleDoor)(seat.driverSeat ? 0 : 1));
			needVehicle[bestCop] = nullptr;
			if (seat.driverSeat) {
				freeChaseSlots = freeChaseSlots - 1;
			} else {
				seat.vehicle->m_bIsWaitingForPassenger = true;
			}
			seat.vehicle = nullptr;
		}
		for (uint32 k = 0; k < numNeedVehicle; k = (uint8)(k + 1)) {
			if (needVehicle[k] != nullptr) {
				_Q22AI3Cop_manager.characterGetOutOfVehicle(*needVehicle[k]->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer);
			}
		}
	}
	if (inCarCopAssignedToAnonymousFelony && !onFootCopAssignedToAnonymousFelony) {
		this->m_theAnonymousFelonyEvent.m_eStatus = E_AFS_ASSIGNED;
	}
}

// 0x1359b8 AIFelonySystemFelonyManagerClass::UpdatePatrolPingIn
void AIFelonySystemFelonyManagerClass::UpdatePatrolPingIn(AIFelonySystemPatrolCarTypeEnum currentPatrolCarType, struct AI__Atlas__Class &atlas) {
	// locals in the PS2 build (incl. inlined callees):
	// bool currentlyProcessingCops;
	// struct CAutoPtr_SpoolCentre_int_ spoolCentreAutoPtr;
	// uint32 numAvailableChaseCarSlots;
	// uint32 numberOfChaseCarsOfThisType;
	// uint32 numAvailableChaseCarsOfThisType;
	// uint32 numAvailableChaseCars;
	// uint32 numAvailableRoadBlockChaseCars;
	// struct MAv2 spoolCentrePositionMAv2;
	// struct AIVector2FloatClass v2spoolCentrePosition;
	// struct MAv2 spoolCentreVelocityMAv2;
	// struct AIVector2FloatClass v2spoolCentreVelocity;
	// MAreal minValueOfCosOfFrontRange;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ neediestFelonIterator;
	// uint8 currentFelonIndex;
	// uint8 greatestNeed;
	// uint8 indexOfFelonWithTheGreatestNeed;
	// struct MAv4 felonPosition;
	// struct MAv4 felonHeadingUnitVector;
	// MAreal felonSpeed;
	// bool considerRoadBlock;
	// bool considerOutboundPingIn;
	// bool considerHelicopter;
	// bool considerOnFoot;
	// bool considerSecondaryVehicle;
	// struct AIVector2FloatClass v2felonPosition;
	// struct AIVector2FloatClass v2spoolCenterToFelonVector;
	// struct AIVector2FloatClass v2felonHeadingUnitVector;
	// struct AIVector2FloatClass desiredPingInDirection;
	// bool pingInOnFoot;
	// bool inhibitOnFootPingIn;
	// MAreal totalInboundScore;
	// MAreal totalOutboundScore;
	// uint8 numScores;
	// struct AIPingRoadDoughnutIntersectionClass DoughnutIntersectionArray[64];
	// MAreal pingInRadiusSquared;
	// MAreal pingInRadiusReciprocal;
	// uint32 numberOfDoughnutIntersections;
	// uint8 pingInAttemptCount;
	// float s;
	// float t;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// uint8 thisFelonsNumChaseCarsRequired;
	// AIFelonySystemPatrolCarTypeEnum patrolCarType;
	// MAreal felonFelony;
	// struct AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ felonIterator;
	// int32 felonIndex;
	// MAreal dummy;
	// float thisLength;
	// MAreal greatestCosAngle;
	// uint32 IntersectionWithGreatestCosAngle;
	// struct AIVector2FloatClass HeadingToIntersectionWithGreatestCosAngle;
	// bool roadIsClearWinner;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct MAv2 result;
	// struct MAv2 HeadingToIntersectionMAv2;
	// struct AIVector2FloatClass v2HeadingToIntersection;
	// MAreal cosOfDeviationFromSpoolHeading;
	// MAreal cosOfDeviationFromDesiredPingInDirection;
	// MAreal outScore;
	// MAreal inScore;
	// uint32 inRoadIntersectionIndex;
	// MAreal inpatrolVehiclePingScoreInbound;
	// MAreal inpatrolVehiclePingScoreOutbound;
	// struct fixed_node_AIFelonySystemFelonyManagerClass__AIFelonySystemPotentialPingPosition_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_AIFelonySystemFelonyManagerClass__AIFelonySystemPotentialPingPosition_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// MAreal parameterOnRoadToPingOnTo;
	// struct AIVector3FloatClass AIRoadAICurveTangentDirectionUnit;
	// struct AIVector3FloatClass positionOnRoad;
	// struct AIVector3FloatClass positionOnLaneFurthestFromRoadCenter;
	// struct AIVector3FloatClass positionOnLaneSecondFurthestFromRoadCenter;
	// MAreal distanceSquaredFromRoadCenterOfLaneFurthestFromRoadCenter;
	// MAreal distanceSquaredFromRoadCenterOfLaneSecondFurthestFromRoadCenter;
	// struct AIVector3FloatClass vectorSpanningRoad;
	// uint32 numCarsRequired;
	// MAreal result;
	// unsigned char currentPavementLaneIndex;
	// struct MAv4 positionOnPavementLaneMAv4;
	// struct AIVector3FloatClass positionOnPavementLane;
	// unsigned char currentParkingLaneIndex;
	// struct MAv4 positionOnParkingLaneMAv4;
	// struct AIVector3FloatClass positionOnParkingLane;
	// struct MAv4 positionOnNormalLaneMAv4;
	// struct AIVector3FloatClass positionOnNormalLane;
	// MAreal desiredFantasyChaseVehicleFacingDirection;
	// float characterPositionOffset;
	// MAreal desiredFantasyChaseCharacterFacingDirection;
	// MAreal reciprocalTwiceNumCarsRequired;
	// uint32 currentRoadBlockVehicleIndex;
	// struct AIVector3FloatClass positionToPingOnTo;
	// struct AIVector3FloatClass lateralOffSet;
	// MAreal desiredFantasyChaseVehicleFacingDirectionWithRotationalOffset;
	// PHengine *physicsEnginePtr;
	// struct PHWorlCollisionResult physicsWorlCollisionResult[1];
	// struct MAv3 phv3PositionToPingOnTo;
	// uint128_t t1;
	// uint128_t t2;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ pPatrolVehicle;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ pPatrolCharacter;
	// uint32 inTimeOfLastEventOccurance;
	// MAreal totalScore;
	// MAreal scoreCutoff;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIFelonySystemFelonyManagerClass__AIFelonySystemPotentialPingPosition_64_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ j;
	// bool desiredPingInIsInbound;
	// struct AIVector2FloatClass HeadingToIntersection;
	// AIDirectionEnum AIDirection;
	// MAreal mult;
	// MAreal headingOfRoadAtPointToPingInTo;
	// struct fixed_list_node_pointers *ptrs;
	// struct MAv4 positionToPingOnTo;
	// bool typesToConciderArray[4];
	// struct PHLineCollisionParameters lineCollisionParameters;
	// struct PHLineCollisionResult lineCollisionResult;
	// struct MAv4 &rhs;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piNewPatrolCharacter;
	// AIDirectionEnum direction;
	// struct AI__Road__NormalLane__Class *lanePtr;
	// bool typesToConsiderArray[4];
	// bool immediateChase;
	// Hand-written from the asm (0x1359b8): Ghidra lost the control flow ("Removing unreachable block").
	// Inlined: HamsterRandomClass::asInt32, fixed_list clear / push_back / iteration, the two function-static
	// DoughnutIntersectionArray[64] (dpl.h globals at 0x4566b8 / 0x456ec0) and their first-use guards.
	struct AIPingRoadDoughnutIntersectionClass *footDoughnuts = AIFelonySystemFelonyManagerClass__UpdatePatrolPingIn__DoughnutIntersectionArray_4566b8;
	int &footDoughnutsBuilt = AIFelonySystemFelonyManagerClass__UpdatePatrolPingIn__DoughnutIntersectionArray_4566b8__guard;
	struct AIPingRoadDoughnutIntersectionClass *carDoughnuts = AIFelonySystemFelonyManagerClass__UpdatePatrolPingIn__DoughnutIntersectionArray_456ec0;
	int &carDoughnutsBuilt = AIFelonySystemFelonyManagerClass__UpdatePatrolPingIn__DoughnutIntersectionArray_456ec0__guard;
	const uint32 type = (uint32)currentPatrolCarType;
	const bool currentlyProcessingCops = type == 0;
	if (currentlyProcessingCops && this->m_bNoCops) {
		return;
	}
	AIFelonySystemPatrolDataClass &patrol = this->m_PatrolDataArray[type];
	if (patrol.m_ui8ChaseCarMaxChasers == 0) {
		return;
	}
	if (0 < patrol.m_i32TimeTillNextChaseCarPingIn) {
		return;
	}
	SpoolCentre *spoolCentre = ((SpoolManager *)_7hamster_g_aSingletons[ESingletonType_SpoolManager])->spoolManagerPrimarySpoolCentre().m_pPointer;
	if (spoolCentre == nullptr) {
		return;
	}
	ICopCarAIManager *copCars = (ICopCarAIManager *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager];
	uint32 numAvailableChaseCarSlots = 5u - copCars->GetNumChasePursuers();   // vtable[17]
	uint32 numberOfChaseCarsOfThisType = copCars->GetNumChasePursuers((AIFelonySystemChaseCarTypeEnum)type);   // vtable[18]
	uint32 numAvailableChaseCars = numberOfChaseCarsOfThisType < patrol.m_ui8ChaseCarMaxChasers ? patrol.m_ui8ChaseCarMaxChasers - numberOfChaseCarsOfThisType : 0u;
	uint32 numPatrolCharacters = patrol.m_PatrolCharacterList.m_allocator.m_size;
	if (numAvailableChaseCarSlots < numAvailableChaseCars) {
		numAvailableChaseCars = numAvailableChaseCarSlots;
	}
	int32 numAvailableRoadBlockChaseCars = 5 - (int32)patrol.m_PatrolVehicleList.m_allocator.m_size;
	struct MAv2 spoolCentrePosition = spoolCentre->GetSpoolCentre();
	struct MAv2 spoolCentreVelocity = residentAreaGetSingleton()->residentAreaPrimarySpoolCentreVelocity();
	const float predominantS = this->m_v2PredominantPrimarySpoolCentreVelocity.m_s;
	const float predominantT = this->m_v2PredominantPrimarySpoolCentreVelocity.m_t;
	const float spoolSpeedSquared = spoolCentreVelocity.m_Vector.v[0] * spoolCentreVelocity.m_Vector.v[0] +
		spoolCentreVelocity.m_Vector.v[1] * spoolCentreVelocity.m_Vector.v[1];
	const float minValueOfCosOfFrontRange = (predominantS * predominantS + predominantT * predominantT) * BITCAST(float, 0x3a03126fu) - 1.0f;   // 0.0005

	// The felon that needs the most chase cars (a priority character wins a tie).
	struct fixed_list_node_pointers *suspectsEnd = &this->m_FelonySuspectsMap.m_list.m_end;
	struct fixed_list_node_pointers *neediestFelon = suspectsEnd;
	uint32 indexOfFelonWithTheGreatestNeed = 6;
	uint8 greatestNeed = 0;
	uint8 currentFelonIndex = 0;
	for (struct fixed_list_node_pointers *i = suspectsEnd->next; i != suspectsEnd; i = i->next) {
		AIFelonySystemChaseCarAllocationClass &alloc = this->m_theChaseCarAllocationClassArray[currentFelonIndex];
		if (alloc.m_piChaseTarget.m_pPointer != nullptr) {
			uint8 need = alloc.m_ui8NumChaseCarsRequired;
			if (need != 0 && (greatestNeed < need ||
					(greatestNeed == need && ((SuspectNode *)i)->value.second.m_ChaseStatusArray[type].m_bIsPriorityCharacter))) {
				neediestFelon = i;
				greatestNeed = need;
				indexOfFelonWithTheGreatestNeed = currentFelonIndex;
			}
		}
		currentFelonIndex = (uint8)(currentFelonIndex + 1);
	}
	bool considerOnFoot = false;           // $21
	bool considerHelicopter = false;       // 0x204
	bool felonSlow = false;                // 0x208 (felonSpeed < 20)
	bool considerSecondaryVehicle = false; // 0x20c
	bool considerOutboundPingIn;           // 0x200
	const bool haveNeediestFelon = indexOfFelonWithTheGreatestNeed < 6;
	struct MAv4 felonPosition;
	struct MAv4 felonHeadingUnitVector;
	if (haveNeediestFelon) {
		AIChaseTargetClass *target = this->m_theChaseCarAllocationClassArray[indexOfFelonWithTheGreatestNeed].m_piChaseTarget.m_pPointer;
		felonPosition = target->GetTargetPosition();
		felonHeadingUnitVector = target->GetTargetHeadingVector();
		float felonSpeed = target->GetTargetSpeed();
		float felonFelony = this->m_theChaseCarAllocationClassArray[indexOfFelonWithTheGreatestNeed].m_rFelonyLevel;
		if (felonSpeed < 20.0f) {
			felonSlow = true;
		}
		if (20.0f < felonSpeed) {
			uint32 r = (uint32)HamsterNext(this->m_HamsterRandom);
			if (UIntToFloat(r) * BITCAST(float, 0x2f800000u) < felonFelony) {   // 2^-32
				considerOnFoot = true;
			}
		}
		if (this->m_PatrolDataArray[0].m_ChaseHelicopterList.m_allocator.m_size == 0 &&
				this->m_PatrolDataArray[1].m_ChaseHelicopterList.m_allocator.m_size == 0 &&
				this->m_iMissionHelicopterInUse == 0) {
			struct AIFelonySystemPursuitDifficultyParameterPacket packet = _32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[copDiff];
			if (packet.m_rUseHelicopterFelonyCutoff < felonFelony && felonSpeed < 20.0f) {
				considerHelicopter = true;
			}
		}
		if (patrol.m_ui8NumSecondaryVehicles < 2) {
			struct AIFelonySystemPursuitDifficultyParameterPacket packet = _32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[copDiff];
			if (packet.m_rUseSecondaryVehicleTypeFelonyCutoff < felonFelony) {
				ICharacter *felon = static_cast<ICharacter *>(const_cast<CCharacter *>(target->m_piTargetCharacter.m_pPointer));
				considerSecondaryVehicle = felon->GetVehicle__c().m_pPointer == nullptr;   // vtable[71]
			}
		}
		considerOutboundPingIn = false;
	} else {
		if (!(numPatrolCharacters < patrol.m_ui8ChaseCarMaxChasers)) {
			return;
		}
		size_t numSuspects = this->m_FelonySuspectsMap.m_list.m_allocator.m_size;
		if (this->m_thePlayerFelonySuspectPtr == nullptr && numSuspects != 0) {
			struct fixed_list_node_pointers *felonIterator = suspectsEnd->next;
			if (2 <= numSuspects) {
				uint32 r = (uint32)HamsterNext(this->m_HamsterRandom);
				uint32 felonIndex = r % (uint32)this->m_FelonySuspectsMap.m_list.m_allocator.m_size - 1u;   // divu
				if (felonIndex != 0) {
					do {
						felonIndex--;
						felonIterator = felonIterator->next;
					} while (felonIndex != 0);
				}
			}
			ICharacter *felon = const_cast<ICharacter *>(((SuspectNode *)felonIterator)->value.first.m_pPointer);
			felonPosition = felon->GetPosition();               // vtable[3]
			felonHeadingUnitVector = felon->GetHeadingVector(); // vtable[6]
			felon->GetSpeed();                                  // vtable[7], result unused
		} else {
			IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
			if (player == nullptr) {
				return;
			}
			ICharacter *felon = static_cast<ICharacter *>(player->GetCharacter().m_pPointer);   // vtable[17]
			felonPosition = felon->GetPosition();
			felonHeadingUnitVector = felon->GetHeadingVector();
			felon->GetSpeed();
		}
		considerOnFoot = false;
		considerOutboundPingIn = true;
	}
	// Desired ping-in direction: from the spool centre to 100 m ahead of the felon (x/z of the MAv4s).
	const float *fp = AP_F4(felonPosition.m_Vector);
	const float *fh = AP_F4(felonHeadingUnitVector.m_Vector);
	struct AIVector2FloatClass desiredPingInDirection;
	desiredPingInDirection.m_s = (fp[0] - spoolCentrePosition.m_Vector.v[0]) + fh[0] * 100.0f;
	desiredPingInDirection.m_t = (fp[2] - spoolCentrePosition.m_Vector.v[1]) + fh[2] * 100.0f;
	{
		float thisLength = desiredPingInDirection.length();
		float s = 0.0f, t = 0.0f;
		if (!(thisLength == 0.0f)) {
			float reciprocal = 1.0f / thisLength;
			s = desiredPingInDirection.m_s * reciprocal;
			t = desiredPingInDirection.m_t * reciprocal;
		}
		desiredPingInDirection.m_s = s;
		desiredPingInDirection.m_t = t;
	}
	PingList &pingList = this->m_theFelonyPotentialPingPositionList;
	AIFelonySystemCopRadioSampleManagerClass &radio = this->m_CopRadioSampleManager;

	if (considerOnFoot) {
		// Road block on foot: a line of empty patrol cars across the road that points most at the felon.
		PingListClear(pingList);
		if (footDoughnutsBuilt == 0) {
			InitDoughnuts(footDoughnuts);
			footDoughnutsBuilt = 1;
		}
		struct MAv2 centre = spoolCentrePosition;
		uint32 numberOfDoughnutIntersections = AIPingAtlasRoadDoughnutIntersectHorizontalCircle(atlas, centre,
			patrol.m_rChasePopulationSpoolInRadiusSquared, patrol.m_rChasePopulationSpoolInRadiusReciprocal, footDoughnuts, 64);
		float greatestCosAngle = BITCAST(float, 0xc97423f0u);   // -999999
		uint32 intersectionWithGreatestCosAngle = 0;
		float headingToGreatest[2] = { 0.0f, 0.0f };
		bool roadIsClearWinner = false;
		for (uint32 k = numberOfDoughnutIntersections - 1; k != 0xffffffffu; k--) {
			const float *h = footDoughnuts[k].m_pingSpaceDirectionUnit.m_Vector.v;
			float h0 = h[0], h1 = h[1];
			float score0, score1;
			PingScores(h, predominantS, predominantT, minValueOfCosOfFrontRange, spoolCentreVelocity, spoolSpeedSquared,
				desiredPingInDirection, considerOutboundPingIn, score0, score1);
			float cosDesired = desiredPingInDirection.m_s * h0 + desiredPingInDirection.m_t * h1;
			if (greatestCosAngle < cosDesired) {
				if (greatestCosAngle / cosDesired < 0.5f) {
					roadIsClearWinner = true;
				}
				greatestCosAngle = cosDesired;
				intersectionWithGreatestCosAngle = k;
				headingToGreatest[0] = h0;
				headingToGreatest[1] = h1;
			} else if (0.5f < cosDesired / greatestCosAngle) {
				roadIsClearWinner = false;
			}
			PingListPushBack(pingList, k, score0, score1);
		}
		if (roadIsClearWinner) {
			struct AI__Road__Class *road = footDoughnuts[intersectionWithGreatestCosAngle].m_roadPtr;
			float parameterOnRoadToPingOnTo = footDoughnuts[intersectionWithGreatestCosAngle].m_parameter;
			struct MAv4 tangentMAv4 = road->tangentDirectionUnit(parameterOnRoadToPingOnTo);
			const float *tg = AP_F4(tangentMAv4.m_Vector);
			float tangent[3] = { tg[0], tg[1], tg[2] };   // AIRoadAICurveTangentDirectionUnit
			struct MAv4 roadMAv4 = road->position(parameterOnRoadToPingOnTo);
			const float *rp = AP_F4(roadMAv4.m_Vector);
			float positionOnRoad[3] = { rp[0], rp[1], rp[2] };
			float furthest[3] = { 0.0f, 0.0f, 0.0f };
			float second[3] = { 0.0f, 0.0f, 0.0f };
			float dFurthest = 0.0f, dSecond = 0.0f;
			uint8 numPavement = road->m_pavementLaneArraySize;
			for (uint8 i = 0; i < numPavement; i = (uint8)(i + 1)) {
				struct AI__Road__PavementLane__Class *lanes = road->pavementLaneArray();
				struct MAv4 p = lanes[i].position(parameterOnRoadToPingOnTo);
				ConsiderLanePosition(AP_F4(p.m_Vector), positionOnRoad, furthest, second, dFurthest, dSecond);
			}
			uint8 numParking = road->m_parkingLaneArraySize;
			for (uint8 i = 0; i < numParking; i = (uint8)(i + 1)) {
				struct AI__Road__ParkingLane__Class *lanes = road->parkingLaneArray();
				struct MAv4 p = lanes[i].position(parameterOnRoadToPingOnTo);
				ConsiderLanePosition(AP_F4(p.m_Vector), positionOnRoad, furthest, second, dFurthest, dSecond);
			}
			uint8 numAgainst = road->m_normalLaneArraySizeArray[1];
			if (numAgainst != 0) {
				struct AI__Road__NormalLane__Class *lanes = road->normalLaneArray((AIDirectionEnum)1);
				struct MAv4 p = lanes[numAgainst - 1].position(parameterOnRoadToPingOnTo);
				ConsiderLanePosition(AP_F4(p.m_Vector), positionOnRoad, furthest, second, dFurthest, dSecond);
			}
			uint8 numWith = road->m_normalLaneArraySizeArray[0];
			if (numWith != 0) {
				struct AI__Road__NormalLane__Class *lanes = road->normalLaneArray((AIDirectionEnum)0);
				struct MAv4 p = lanes[numWith - 1].position(parameterOnRoadToPingOnTo);
				ConsiderLanePosition(AP_F4(p.m_Vector), positionOnRoad, furthest, second, dFurthest, dSecond);
			}
			float span[3] = { furthest[0] - second[0], furthest[1] - second[1], furthest[2] - second[2] };   // vectorSpanningRoad
			uint32 numCarsRequired = (uint32)TruncToInt(floorf(sqrtf(span[0] * span[0] + span[1] * span[1] + span[2] * span[2]) * 0.25f));
			if (!((uint32)numAvailableRoadBlockChaseCars < numCarsRequired) &&
					BITCAST(float, 0x3dcccccdu) < parameterOnRoadToPingOnTo &&   // 0.1
					parameterOnRoadToPingOnTo < BITCAST(float, 0x3f666666u)) {  // 0.9
				float desiredFantasyChaseVehicleFacingDirection = maATan2(-tangent[2], tangent[0]);
				float characterPositionOffset;
				float desiredFantasyChaseCharacterFacingDirection;
				if (headingToGreatest[0] * tangent[0] + headingToGreatest[1] * tangent[2] < 0.0f) {
					desiredFantasyChaseCharacterFacingDirection = maATan2(tangent[0], tangent[2]);
					characterPositionOffset = -4.0f;
				} else {
					characterPositionOffset = 4.0f;
					desiredFantasyChaseCharacterFacingDirection = maATan2(-tangent[0], -tangent[2]);
				}
				float reciprocalTwiceNumCarsRequired = 1.0f / (UIntToFloat(numCarsRequired) + UIntToFloat(numCarsRequired));
				for (uint32 currentRoadBlockVehicleIndex = 0; currentRoadBlockVehicleIndex < numCarsRequired; ) {
					float twice = UIntToFloat(currentRoadBlockVehicleIndex) + UIntToFloat(currentRoadBlockVehicleIndex);
					float along = reciprocalTwiceNumCarsRequired * (twice + 1.0f);
					float lateral[3] = { span[0] * along, span[1] * along, span[2] * along };
					float positionToPingOnTo[3] = { second[0] + lateral[0], second[1] + lateral[1], second[2] + lateral[2] };
					float side = (currentRoadBlockVehicleIndex & 1) != 0 ? 1.5f : -1.5f;
					float lateralOffSet[3] = { tangent[0] * side, tangent[1] * side, tangent[2] * side };
					uint32 r = (uint32)HamsterNext(this->m_HamsterRandom);
					float heading = desiredFantasyChaseVehicleFacingDirection +
						(UIntToFloat(r) * BITCAST(float, 0x2f800000u) * BITCAST(float, 0x3e99999au) - BITCAST(float, 0x3e19999au));   // *0.3 - 0.15
					heading = WrapPi(heading);
					if (HamsterNext(this->m_HamsterRandom) < 0) {
						heading = heading + BITCAST(float, 0x40490fdbu);
					}
					heading = WrapPi(heading);
					currentRoadBlockVehicleIndex++;
					PHengine *physicsEnginePtr = ((Id3phys *)_7hamster_g_aSingletons[ESingletonType_d3phys])->GetPhysicsEngine();
					struct PHWorlCollisionResult physicsWorlCollisionResult[1] = {};
					struct MAv3 phv3PositionToPingOnTo;
					AP_SET4(phv3PositionToPingOnTo.m_Vector, positionToPingOnTo[0], positionToPingOnTo[1] + 0.5f, positionToPingOnTo[2], 0.0f);
					if (phCylinderCollisionWithWorld(physicsEnginePtr, &phv3PositionToPingOnTo, BITCAST(float, 0x3d4ccccdu), BITCAST(float, 0x4019999au),
							physicsWorlCollisionResult, eCheapCollision, ePHOTAll, nullptr, nullptr) != 0) {   // 0.05, 2.4
						continue;
					}
					struct MAv4 vehiclePosition;
					AP_SET4(vehiclePosition.m_Vector, positionToPingOnTo[0] + lateralOffSet[0], positionToPingOnTo[1] + lateralOffSet[1],
						positionToPingOnTo[2] + lateralOffSet[2], 1.0f);
					struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ pPatrolVehicle = patrol.CreateEmptyPatrolVehicle(vehiclePosition, heading, false, false);
					if (pPatrolVehicle.m_pPointer == nullptr) {
						continue;
					}
					struct MAv4 characterPosition;
					AP_SET4(characterPosition.m_Vector, positionToPingOnTo[0] + tangent[0] * characterPositionOffset,
						positionToPingOnTo[1] + tangent[1] * characterPositionOffset,
						positionToPingOnTo[2] + tangent[2] * characterPositionOffset, 1.0f);
					struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ pPatrolCharacter =
						patrol.CreatePatrolCharacterOnFoot(characterPosition, desiredFantasyChaseCharacterFacingDirection);
					if (pPatrolCharacter.m_pPointer == nullptr) {
						patrol.DeletePatrolVehicle(pPatrolVehicle);
					} else {
						pPatrolCharacter.m_pPointer->m_bStealthModeOn = true;
						AIFelonySystemChaseCarAllocationClass &alloc = this->m_theChaseCarAllocationClassArray[indexOfFelonWithTheGreatestNeed];
						alloc.m_ui8NumChaseCarsRequired = (uint8)(alloc.m_ui8NumChaseCarsRequired - 1);
					}
				}
				radio.m_CopRadioEventStatusClassArray[0x11].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
				return;
			}
		}
	}

	// Ping in a patrol unit at one of the doughnut intersections, picked at random weighted by score.
	bool pingInOnFoot = false;   // 0x210
	if (felonSlow && neediestFelon == suspectsEnd) {
		bool playerInVehicle = false;
		IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
		if (player != nullptr) {
			ICharacter *playerCharacter = static_cast<ICharacter *>(player->GetCharacter().m_pPointer);   // vtable[17]
			playerInVehicle = playerCharacter->GetVehicle().m_pPointer != nullptr;   // vtable[70]
		}
		if (!playerInVehicle) {
			pingInOnFoot = HamsterNext(this->m_HamsterRandom) < 0;
		}
	}
	if (numAvailableChaseCars == 0 || numAvailableRoadBlockChaseCars == 0) {
		if (!currentlyProcessingCops) {
			return;
		}
		if (felonSlow) {
			pingInOnFoot = true;
		}
	}
	float totalInboundScore = 0.0f;    // f25: sum of score [0]
	float totalOutboundScore = 0.0f;   // f24: sum of score [1]
	uint8 numScores = 0;
	PingListClear(pingList);
	if (carDoughnutsBuilt == 0) {
		InitDoughnuts(carDoughnuts);
		carDoughnutsBuilt = 1;
	}
	float pingInRadiusSquared, pingInRadiusReciprocal;
	if (pingInOnFoot) {
		pingInRadiusSquared = 3364.0f;
		pingInRadiusReciprocal = BITCAST(float, 0x3c8d3dcbu);   // 1/58
	} else {
		pingInRadiusReciprocal = patrol.m_rChasePopulationPingInRadiusReciprocal;
		pingInRadiusSquared = patrol.m_rChasePopulationPingInRadiusSquared;
	}
	{
		struct MAv2 centre = spoolCentrePosition;
		uint32 numberOfDoughnutIntersections = AIPingAtlasRoadDoughnutIntersectHorizontalCircle(atlas, centre,
			pingInRadiusSquared, pingInRadiusReciprocal, carDoughnuts, 64);
		for (uint32 k = numberOfDoughnutIntersections - 1; k != 0xffffffffu; k--) {
			if (!carDoughnuts[k].m_roadPtr->copPing() && !haveNeediestFelon) {
				continue;
			}
			float score0, score1;
			PingScores(carDoughnuts[k].m_pingSpaceDirectionUnit.m_Vector.v, predominantS, predominantT, minValueOfCosOfFrontRange,
				spoolCentreVelocity, spoolSpeedSquared, desiredPingInDirection, considerOutboundPingIn, score0, score1);
			if (!(score1 == 0.0f)) {
				numScores = (uint8)(numScores + 1);
			}
			if (!(score0 == 0.0f)) {
				numScores = (uint8)(numScores + 1);
			}
			totalInboundScore = totalInboundScore + score0;
			totalOutboundScore = totalOutboundScore + score1;
			PingListPushBack(pingList, k, score0, score1);
		}
	}
	uint8 count = numScores;
	if (!(count < 6)) {
		count = 5;
	}
	uint8 pingInAttemptCount = (uint8)(count - 1);
	if (pingInAttemptCount == 0xff) {
		return;
	}
	const bool haveNeediestNode = neediestFelon != suspectsEnd;
	AIFelonySystemChaseCarAllocationClass &neediestAlloc = this->m_theChaseCarAllocationClassArray[indexOfFelonWithTheGreatestNeed];
	struct FelonySystemChaseStatusClass &neediestStatus = ((SuspectNode *)neediestFelon)->value.second.m_ChaseStatusArray[type];
	struct fixed_list_node_pointers *pingEnd = &pingList.m_end;
	do {
		uint32 r = (uint32)HamsterNext(this->m_HamsterRandom);
		float scoreCutoff = UIntToFloat(r) * BITCAST(float, 0x2f800000u) * (totalInboundScore + totalOutboundScore);
		struct fixed_list_node_pointers *j = pingEnd->next;
		bool desiredPingInIsInbound = true;
		if (j != pingEnd) {
			scoreCutoff = scoreCutoff - ((PingNode *)j)->value.m_PatrolVehiclePingScoreArray[0];
			if (!(scoreCutoff < 0.0f)) {
				for (;;) {
					scoreCutoff = scoreCutoff - ((PingNode *)j)->value.m_PatrolVehiclePingScoreArray[1];
					if (scoreCutoff < 0.0f) {
						desiredPingInIsInbound = false;
						break;
					}
					j = j->next;
					if (j == pingEnd) {
						break;
					}
					scoreCutoff = scoreCutoff - ((PingNode *)j)->value.m_PatrolVehiclePingScoreArray[0];
					if (scoreCutoff < 0.0f) {
						desiredPingInIsInbound = true;
						break;
					}
				}
			}
		}
		// j == end: the PS2 reads the words after m_end (m_theChaseCarAllocationClassArray[0]) as the ping position.
		uint32 inRoadIntersectionIndex = j != pingEnd ? ((PingNode *)j)->value.m_RoadIntersectionIndex
			: (uint32)(uintptr_t)this->m_theChaseCarAllocationClassArray[0].m_piChaseTarget.m_pPointer;
		struct AIPingRoadDoughnutIntersectionClass &intersection = carDoughnuts[inRoadIntersectionIndex];
		float parameter = intersection.m_parameter;
		struct AI__Road__Class *road = intersection.m_roadPtr;
		struct MAv4 tangentMAv4 = road->tangentDirectionUnit(parameter);
		const float *tg = AP_F4(tangentMAv4.m_Vector);
		float tangentX = tg[0], tangentZ = tg[2];
		const float *h = carDoughnuts[inRoadIntersectionIndex].m_pingSpaceDirectionUnit.m_Vector.v;
		float cosHeading = h[0] * tangentX + h[1] * tangentZ;
		bool AIDirection = desiredPingInIsInbound ? (0.0f < cosHeading) : (cosHeading <= 0.0f);
		float mult = AIDirection ? -1.0f : 1.0f;
		float headingOfRoadAtPointToPingInTo = maATan2(mult * tangentX, mult * tangentZ);
		if (pingInOnFoot) {
			uint8 numPavement = road->m_pavementLaneArraySize;
			if (numPavement != 0) {
				uint32 lane = (uint32)HamsterNext(this->m_HamsterRandom) % (uint32)numPavement;   // divu
				struct AI__Road__PavementLane__Class *lanes = road->pavementLaneArray();
				struct MAv4 positionToPingOnTo = lanes[lane].position(parameter);
				float *pp = AP_F4(positionToPingOnTo.m_Vector);
				if (!road->matchesTerrain()) {
					struct PHLineCollisionParameters lineCollisionParameters = {};
					struct PHLineCollisionResult lineCollisionResult = {};
					lineCollisionParameters.exclude = nullptr;
					AP_SET4(lineCollisionParameters.point.m_Vector, pp[0], pp[1], pp[2], 0.0f);
					AP_F4(lineCollisionParameters.point.m_Vector)[1] = pp[1] + BITCAST(float, 0x3e99999au);   // + 0.3
					float *dir = AP_F4(lineCollisionParameters.direction.m_Vector);
					dir[0] = 0.0f; dir[1] = -1.0f; dir[2] = 0.0f;
					lineCollisionParameters.length = 50.0f;
					lineCollisionParameters.lineCheck = 0x20;
					// The result's first 16 bytes still hold the copy of the lane position the asm made there.
					memcpy(&lineCollisionResult, pp, 16);
					phLineCollision(g_physics_engine, &lineCollisionParameters, &lineCollisionResult, 1, 0.0f, nullptr, nullptr, 4);
					if (lineCollisionResult.result == 2) {
						pp[1] = AP_F4(lineCollisionParameters.point.m_Vector)[1] - lineCollisionResult.intercept;
					}
				}
				bool typesToConciderArray[4] = { true, true, true, false };   // 0x42c0e8
				struct MAv4 up;
				AP_SET4(up.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
				bool occupied = ((MovingObjectManagerClass *)_7hamster_g_aSingletons[ESingletonType_movingObjectManager])->locationOccupied(
					positionToPingOnTo, up, 0.0f, 0.5f, 1.0f, 0.5f, typesToConciderArray);
				if (!occupied) {
					struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ piNewPatrolCharacter = patrol.CreatePatrolCharacterOnFoot(positionToPingOnTo, 0.0f);
					if (piNewPatrolCharacter.m_pPointer == nullptr) {
						return;
					}
					CCharacter *character = piNewPatrolCharacter.m_pPointer->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
					if (haveNeediestNode) {
						_Q22AI3Cop_manager.characterRespondToFelonSuspect(*character, neediestStatus);
						EWeapons weapon = patrol.GetRandomChaseCarWeaponType();
						_Q22AI3Cop_manager.characterSetWeapon(*character, weapon);
						neediestAlloc.m_ui8NumChaseCarsRequired = (uint8)(neediestAlloc.m_ui8NumChaseCarsRequired - 1);
					} else {
						_Q22AI3Cop_manager.removeCharacter(*character);
						struct CAutoPtr_CCharacter_int_ pCCharacter = { character };
						((AIPedestrianManager *)_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager])->registerCharacter(pCCharacter);
					}
					patrol.m_i32TimeTillNextChaseCarPingIn = patrol.m_i32DesiredTimeBetweenChaseCarPingIn;
					return;
				}
			}
		} else if (road->m_normalLaneArraySizeArray[AIDirection ? 1 : 0] != 0) {
			struct AI__Road__NormalLane__Class *lanePtr = road->normalLaneArray((AIDirectionEnum)(AIDirection ? 1 : 0));
			struct MAv4 positionToPingOnTo = lanePtr->position(parameter);
			bool typesToConsiderArray[4] = { true, true, true, false };   // 0x42c0e8
			struct MAv4 up;
			AP_SET4(up.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
			bool occupied = ((MovingObjectManagerClass *)_7hamster_g_aSingletons[ESingletonType_movingObjectManager])->locationOccupied(
				positionToPingOnTo, up, 0.0f, 3.0f, 1.0f, 2.0f, typesToConsiderArray);
			if (!occupied) {
				struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ pPatrolVehicle = { nullptr };
				if (considerHelicopter) {
					pPatrolVehicle = patrol.CreatePatrolHelicopterUnit(positionToPingOnTo, headingOfRoadAtPointToPingInTo);
					if (pPatrolVehicle.m_pPointer != nullptr && currentlyProcessingCops) {
						radio.m_CopRadioEventStatusClassArray[0x10].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
					}
				}
				if (pPatrolVehicle.m_pPointer == nullptr) {
					if (considerSecondaryVehicle) {
						SpoolableResourceManager *resources = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
						ECCMEra era = ((CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager])->GetEra();
						SpooledEntryID id = (SpooledEntryID)(uint32)_32AIFelonySystemFelonyManagerClass_AIFelonySystemSecondaryVehicleTypeArray[era == ECCMEra_Now ? 1 : 0];
						if (resources->IsEntityLoaded(SpooledPackageType_Vehicles, id)) {
							pPatrolVehicle = patrol.CreatePatrolVehicleUnit(positionToPingOnTo, headingOfRoadAtPointToPingInTo, false, true);
							if (pPatrolVehicle.m_pPointer != nullptr && currentlyProcessingCops) {
								radio.m_CopRadioEventStatusClassArray[0xf].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
							}
						}
					}
					if (pPatrolVehicle.m_pPointer == nullptr) {
						pPatrolVehicle = patrol.CreatePatrolVehicleUnit(positionToPingOnTo, headingOfRoadAtPointToPingInTo, false, false);
						if (pPatrolVehicle.m_pPointer != nullptr && currentlyProcessingCops) {
							radio.m_CopRadioEventStatusClassArray[0xe].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
						}
					}
				}
				if (pPatrolVehicle.m_pPointer == nullptr) {
					return;
				}
				bool immediateChase = false;
				if (haveNeediestNode &&
						copCars->SetVehicleInPursuit(pPatrolVehicle.m_pPointer->m_piVehicleDriver.m_pPointer->m_theChasePurser,
							neediestStatus.m_theChaseTarget, (AIFelonySystemChaseCarTypeEnum)type).m_pPointer != nullptr) {   // vtable[25]
					neediestAlloc.m_ui8NumChaseCarsRequired = (uint8)(neediestAlloc.m_ui8NumChaseCarsRequired - 1);
					AIFelonySystemPatrolVehicleClass *pv = pPatrolVehicle.m_pPointer;
					if (pv->m_bIsStillCiv) {
						pv->m_bIsStillCiv = false;
						pPatrolVehicle.m_pPointer->m_piVehicleDriver.m_pPointer->m_bIsStillCiv = false;
						AIFelonySystemPatrolCharacterClass *passenger = pPatrolVehicle.m_pPointer->m_piVehiclePassenger.m_pPointer;
						if (passenger != nullptr) {
							passenger->m_bIsStillCiv = false;
						}
					}
					SirensOn(pPatrolVehicle.m_pPointer->m_piVehicle.m_pPointer, type);
					immediateChase = true;
				}
				if (!immediateChase) {
					static_cast<IVehicleInteractions *>(pPatrolVehicle.m_pPointer->m_piVehicle.m_pPointer)->SetPhysicsPriority((eVehiclePriority)eVehicleControlCivAICruising);
					static_cast<IVehicleInteractions *>(pPatrolVehicle.m_pPointer->m_piVehicle.m_pPointer)->SetRenderingPriority((eVehiclePriority)eVehicleControlCivAICruising);
					AIExtremityEnum exitExtremity = (AIExtremityEnum)(AIDirection ? 0 : 1);
					if (AIManagerAICivilianCarManagerAddVehicle(pPatrolVehicle.m_pPointer->m_piVehicle, *lanePtr, exitExtremity, 0x1e22b, true, false) == nullptr) {
						AIManagerDeleteLeastSignificantVehicle(false);
						if (AIManagerAICivilianCarManagerAddVehicle(pPatrolVehicle.m_pPointer->m_piVehicle, *lanePtr, exitExtremity, 0x1e22b, true, false) == nullptr) {
							patrol.CompleteDeletePatrolVehicle(pPatrolVehicle);
							return;
						}
					}
				}
				patrol.m_i32TimeTillNextChaseCarPingIn = patrol.m_i32DesiredTimeBetweenChaseCarPingIn;
				return;
			}
		}
		// This intersection failed: drop its score from the draw.
		if (desiredPingInIsInbound) {
			if (j != pingEnd) {
				float scoreValue = ((PingNode *)j)->value.m_PatrolVehiclePingScoreArray[0];
				((PingNode *)j)->value.m_PatrolVehiclePingScoreArray[0] = 0.0f;
				totalInboundScore = totalInboundScore - scoreValue;
			} else {   // PS2: m_end + 0xc = m_theChaseCarAllocationClassArray[0].m_rFelonyLevel
				float scoreValue = this->m_theChaseCarAllocationClassArray[0].m_rFelonyLevel;
				this->m_theChaseCarAllocationClassArray[0].m_rFelonyLevel = 0.0f;
				totalInboundScore = totalInboundScore - scoreValue;
			}
		} else {
			float scoreValue = ((PingNode *)j)->value.m_PatrolVehiclePingScoreArray[1];
			((PingNode *)j)->value.m_PatrolVehiclePingScoreArray[1] = 0.0f;
			totalOutboundScore = totalOutboundScore - scoreValue;
		}
		pingInAttemptCount = (uint8)(pingInAttemptCount - 1);
	} while (pingInAttemptCount != 0xff);
}

// 0x137d30 AIFelonySystemFelonyManagerClass::LogAnonymousFelony
void AIFelonySystemFelonyManagerClass::LogAnonymousFelony(MAv4ref inFelonyPosition, AIFelonySystemVehicleFelonyTypeEnum vehicleFelonyType, AIFelonySystemWeaponFelonyTypeEnum weaponFelonyType, AIFelonySystemInCarWeaponFelonyTypeEnum inCarWeaponFelonyType) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 inTimeOfLastEventOccurance;
	// int32 shortTime;
	// Hand-written from the asm (0x137d30). HamsterRandomClass::asInt32 of the patrol data is inlined.
	AnonymousFelonyStatusEnum status = this->m_theAnonymousFelonyEvent.m_eStatus;
	AIChaseTargetClass &target = this->m_theAnonymousFelonyEvent.m_AnonymousFelonyEventChaseTarget;
	target.m_vec4TargetPosition = inFelonyPosition;
	target.eTargetType = (TargetTypeEnum)2;
	target.m_piTargetCharacter.m_pPointer = nullptr;
	target.m_piTargetMovingObject.m_pPointer = nullptr;
	if ((uint32)((int)status - 2) >= 2u) {
		return;
	}
	AIFelonySystemCopRadioSampleManagerClass &radio = this->m_CopRadioSampleManager;
	if (vehicleFelonyType != E_FEL_VEHICLE_NONE) {
		radio.m_eLastVehicleFelonyType = vehicleFelonyType;
		radio.m_bFelonyIsAnonymous = true;
		radio.m_CopRadioEventStatusClassArray[7].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
	} else if (weaponFelonyType != E_FEL_WEAPON_NONE) {
		radio.m_eLastWeaponFelonyType = weaponFelonyType;
		radio.m_bFelonyIsAnonymous = true;
		radio.m_CopRadioEventStatusClassArray[8].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
	} else if (inCarWeaponFelonyType != E_FEL_INCAR_WEAPON_NONE) {
		radio.m_eLastInCarWeaponFelonyType = inCarWeaponFelonyType;
		radio.m_bFelonyIsAnonymous = true;
		radio.m_CopRadioEventStatusClassArray[9].m_ui32TimeOfLastEventOccurance = radio.m_ui32EventTimer;
	}
	AIFelonySystemPatrolDataClass &patrol = this->m_PatrolDataArray[0];
	if (patrol.m_PatrolCharacterList.m_allocator.m_size == 0) {
		HamsterRandomClass &rnd = patrol.m_HamsterRandom;
		int index = rnd.m_index != 0 ? rnd.m_index - 1 : 16;
		rnd.m_index = index;
		rnd.m_state[index] += rnd.m_state[(index + 5) % 17];
		int32 next = (int32)((uint32)rnd.m_state[rnd.m_index] % 360u + 360u);   // divu
		if (next < patrol.m_i32TimeTillNextChaseCarPingIn) {
			patrol.m_i32TimeTillNextChaseCarPingIn = next;
		}
	}
	this->m_theAnonymousFelonyEvent.m_eStatus = E_AFS_OPEN;
}

// 0x1385c8 AIFelonySystemFelonyManagerClass::Notify_StartedAttemptingToGetIn
void AIFelonySystemFelonyManagerClass::Notify_StartedAttemptingToGetIn(struct CAutoPtr_CCharacter_int_ unused0, EVehicleDoor unused1, EDetails eDetails) {
	// empty in original
}

// 0x1385d0 AIFelonySystemFelonyManagerClass::Notify_StartedGettingOut
void AIFelonySystemFelonyManagerClass::Notify_StartedGettingOut(struct CAutoPtr_CCharacter_int_ pCharacter, EVehicleDoor unused1, EDetails unused2) {
	// empty in original
}

// 0x1385d8 AIFelonySystemFelonyManagerClass::CreatePatrolCharacterOnFoot
void AIFelonySystemFelonyManagerClass::CreatePatrolCharacterOnFoot(struct MAv4 &inPosition, MAreal inHeading, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	auto *inPosition__p = &inPosition;
  ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + inPatrolCarType))->AIFelonySystemPatrolDataClass::CreatePatrolCharacterOnFoot(*(inPosition__p), inHeading);
  return;
}

// 0x138600 AIFelonySystemFelonyManagerClass::CreatePatrolVehicleUnit
void AIFelonySystemFelonyManagerClass::CreatePatrolVehicleUnit(struct MAv4 &inPosition, MAreal inHeading, bool inSnapToTerrain, bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	auto *inPosition__p = &inPosition;
  ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + inPatrolCarType))->AIFelonySystemPatrolDataClass::CreatePatrolVehicleUnit(*(inPosition__p), inHeading, inSnapToTerrain, inIsSecondaryVehicleType);
  return;
}

// 0x138628 AIFelonySystemFelonyManagerClass::CreatePatrolHelicopterUnit
void AIFelonySystemFelonyManagerClass::CreatePatrolHelicopterUnit(struct MAv4 &inPosition, MAreal inHeading, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	auto *inPosition__p = &inPosition;
  ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + inPatrolCarType))->AIFelonySystemPatrolDataClass::CreatePatrolHelicopterUnit(*(inPosition__p), inHeading);
  return;
}

// 0x138650 AIFelonySystemFelonyManagerClass::DeletePatrolCharacter
void AIFelonySystemFelonyManagerClass::DeletePatrolCharacter(struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ &inPatrolCharacterToBeDeleted, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	auto *inPatrolCharacterToBeDeleted__p = &inPatrolCharacterToBeDeleted;
  ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + inPatrolCarType))->AIFelonySystemPatrolDataClass::DeletePatrolCharacterOnFoot(*(inPatrolCharacterToBeDeleted__p));
  return;
}

// 0x138678 AIFelonySystemFelonyManagerClass::DeletePatrolVehicle
void AIFelonySystemFelonyManagerClass::DeletePatrolVehicle(struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ &inPatrolVehicleToBeDeleted, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	auto *inPatrolVehicleToBeDeleted__p = &inPatrolVehicleToBeDeleted;
  ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + inPatrolCarType))->AIFelonySystemPatrolDataClass::CompleteDeletePatrolVehicle(*(inPatrolVehicleToBeDeleted__p));
  return;
}

// 0x1386a0 AIFelonySystemFelonyManagerClass::DeleteAllChaseEntities
void AIFelonySystemFelonyManagerClass::DeleteAllChaseEntities(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
  AIFelonySystemPatrolDataClass *this_00;
  
  this_00 = this->m_PatrolDataArray + inPatrolCarType;
  this_00->DeleteAllPatrolVehicles();
  this_00->DeleteAllPatrolCharacters();
  this_00->DeleteAllPatrolHelicopters();
  return;
}

// 0x1386e8 AIFelonySystemFelonyManagerClass::GetNumChaseHelicopters
uint32 AIFelonySystemFelonyManagerClass::GetNumChaseHelicopters(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
  return this->m_PatrolDataArray[inPatrolCarType].m_ChaseHelicopterList.m_allocator.m_size;
}

// 0x138700 AIFelonySystemFelonyManagerClass::GetChaseHelicopter
struct CAutoPtr_AIHelicopterClass_int_ AIFelonySystemFelonyManagerClass::GetChaseHelicopter(uint32 inChaseHelicopterIndex, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
  CAutoPtr_AIHelicopterClass_int_ CVar1;
  
  CVar1 = ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + inPatrolCarType))->AIFelonySystemPatrolDataClass::GetChaseHelicopter(inChaseHelicopterIndex);
  return CAutoPtr_AIHelicopterClass_int_{(decltype(CAutoPtr_AIHelicopterClass_int_::m_pPointer))(CVar1.m_pPointer)};
}

// 0x138728 AIFelonySystemFelonyManagerClass::DeleteChaseHelicopter
bool AIFelonySystemFelonyManagerClass::DeleteChaseHelicopter(uint32 inChaseHelicopterIndex, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
  bool deleteChaseHelicopter;
  
  deleteChaseHelicopter = ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + inPatrolCarType))->DeleteChaseHelicopter(inChaseHelicopterIndex);
  return deleteChaseHelicopter;
}

// 0x138750 AIFelonySystemFelonyManagerClass::GetNumPatrolCharacters
uint32 AIFelonySystemFelonyManagerClass::GetNumPatrolCharacters(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
  return this->m_PatrolDataArray[inPatrolCarType].m_PatrolCharacterList.m_allocator.m_size;
}

// 0x138768 AIFelonySystemFelonyManagerClass::GetPatrolCharacter
struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ AIFelonySystemFelonyManagerClass::GetPatrolCharacter(uint32 index, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
  CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ CVar1;
  
  CVar1 = ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + inPatrolCarType))->AIFelonySystemPatrolDataClass::GetPatrolCharacter(index);
  return CAutoPtr_AIFelonySystemPatrolCharacterClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolCharacterClass_int_::m_pPointer))(CVar1.m_pPointer)};
}

// 0x138790 AIFelonySystemFelonyManagerClass::GetNumPatrolVehicles
uint32 AIFelonySystemFelonyManagerClass::GetNumPatrolVehicles(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
  return this->m_PatrolDataArray[inPatrolCarType].m_PatrolVehicleList.m_allocator.m_size;
}

// 0x1387a8 AIFelonySystemFelonyManagerClass::GetPatrolVehicle
struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ AIFelonySystemFelonyManagerClass::GetPatrolVehicle(uint32 index, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
  CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ CVar1;
  
  CVar1 = ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + inPatrolCarType))->AIFelonySystemPatrolDataClass::GetPatrolVehicle(index);
  return CAutoPtr_AIFelonySystemPatrolVehicleClass_int_{(decltype(CAutoPtr_AIFelonySystemPatrolVehicleClass_int_::m_pPointer))(CVar1.m_pPointer)};
}

// 0x1387d0 AIFelonySystemFelonyManagerClass::GetNumPatrolCharactersInVolume
uint32 AIFelonySystemFelonyManagerClass::GetNumPatrolCharactersInVolume(MAv4ref inPosition, MAreal inRadius, struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ *outPatrolCharacterList, uint8 patrolCharacterListSize, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
  uint32 numPatrolCharactersInVolume;
  
  numPatrolCharactersInVolume = ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + inPatrolCarType))->GetNumPatrolCharactersInVolume(inPosition, inRadius, outPatrolCharacterList, patrolCharacterListSize);
  return numPatrolCharactersInVolume;
}

// 0x138800 AIFelonySystemFelonyManagerClass::GetNumPatrolVehiclesInVolume
uint32 AIFelonySystemFelonyManagerClass::GetNumPatrolVehiclesInVolume(MAv4ref inPosition, MAreal inRadius, struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ *outPatrolVehicleList, uint8 patrolVehicleListSize, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
  uint32 numPatrolVehiclesInVolume;
  
  numPatrolVehiclesInVolume = ((AIFelonySystemPatrolDataClass *)(this->m_PatrolDataArray + inPatrolCarType))->GetNumPatrolVehiclesInVolume(inPosition, inRadius, outPatrolVehicleList, patrolVehicleListSize);
  return numPatrolVehiclesInVolume;
}

// 0x138830 AIFelonySystemFelonyManagerClass::AddPatrolCharactersToMinimap
void AIFelonySystemFelonyManagerClass::AddPatrolCharactersToMinimap() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 currentPatrolCarTypeAsInt;
  AIFelonySystemPatrolDataClass *this_00;
  int currentPatrolCarTypeAsInt;
  
  this_00 = this->m_PatrolDataArray;
  currentPatrolCarTypeAsInt = 1;
  do {
    currentPatrolCarTypeAsInt = currentPatrolCarTypeAsInt + -1;
    this_00->AddPatrolCharactersToMinimap();
    this_00 = this_00 + 1;
  } while (-1 < currentPatrolCarTypeAsInt);
  return;
}

// 0x138878 AIFelonySystemFelonyManagerClass::SetMissionHelicopterInUse
void AIFelonySystemFelonyManagerClass::SetMissionHelicopterInUse(bool inMissionHelicopterInUse) {
  if (inMissionHelicopterInUse) {
    this->m_iMissionHelicopterInUse = this->m_iMissionHelicopterInUse + 1;
    return;
  }
  this->m_iMissionHelicopterInUse = this->m_iMissionHelicopterInUse + -1;
  return;
}

// 0x138898 AIFelonySystemFelonyManagerClass::GetMissionHelicopterInUseCount
int AIFelonySystemFelonyManagerClass::GetMissionHelicopterInUseCount() {
  return this->m_iMissionHelicopterInUse;
}

// 0x1388a0 AIFelonySystemFelonyManagerClass::SetMissionHelicopterInUseCount
void AIFelonySystemFelonyManagerClass::SetMissionHelicopterInUseCount(int value) {
  this->m_iMissionHelicopterInUse = value;
  return;
}

