// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/FelonySystem/AIFelonySystemFelonySuspect/AIFelonySystemFelonySuspect.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/FelonySystem/AIFelonySystemFelonySuspect/AIFelonySystemFelonySuspect.cpp
#include "dpl.h"

static const MAreal kNoPatrolEntityDistanceSquared = 999999.0f;  // 0x497423f0

// Inlined initialisation shared by both constructors.
static void InitSuspectChaseStatuses(AIFelonySystemFelonySuspectClass *self) {
	for (int i = 0; i < 2; i++) {
		FelonySystemChaseStatusClass &status = self->m_ChaseStatusArray[i];
		status.m_theChaseTarget.m_pPointer = (struct AIChaseTargetClass *)0;
		status.m_rCurrentVehiclesFelonyLevel = 0.0f;
		status.m_rVehicleFelonyLevel = 0.0f;
		status.m_rWeaponFelonyLevel = 0.0f;
		status.m_rSuspicionLevel = 0.0f;
		status.m_rNearestPatrolEntityDistanceSquared = kNoPatrolEntityDistanceSquared;
		status.m_ui16TimeAtLarge = 0;
		status.m_ui16MaximumSpeedForCompliance = 0xc80;
		status.m_ui16ChasersNotAwareTimer = 0;
		status.m_bIsPriorityCharacter = false;
		status.m_bIsBeingWatched = false;
		status.m_bIsBeingHeard = false;
		status.m_bIsBeingChased = false;
		status.m_bHasJustGainedFelony = false;
		status.m_bIsWanted = false;
		status.m_bRelevantFelonyLevelIsVehicles = false;
		status.m_bIsImmune = false;
	}
	for (int i = 0; i < 17; i++) {
		FelonySystemFelonyStatusClass &status = self->m_VehicleFelonyStatusArray[i];
		status.m_bFelonyFlag = false;
		status.m_bFelonyStatus = false;
		status.m_ui32FelonyStatusToggleTimer = 0;
		status.m_ui32FelonyStatusReOffendTimer = 0;
	}
	for (int i = 0; i < 18; i++) {
		FelonySystemFelonyStatusClass &status = self->m_WeaponFelonyStatusArray[i];
		status.m_bFelonyFlag = false;
		status.m_bFelonyStatus = false;
		status.m_ui32FelonyStatusToggleTimer = 0;
		status.m_ui32FelonyStatusReOffendTimer = 0;
	}
	for (int i = 0; i < 10; i++) {
		FelonySystemFelonyStatusClass &status = self->m_InCarWeaponFelonyStatusArray[i];
		status.m_bFelonyFlag = false;
		status.m_bFelonyStatus = false;
		status.m_ui32FelonyStatusToggleTimer = 0;
		status.m_ui32FelonyStatusReOffendTimer = 0;
	}
}

// 0x1388c8 AIFelonySystemFelonySuspectClass::AIFelonySystemFelonySuspectClass
AIFelonySystemFelonySuspectClass::AIFelonySystemFelonySuspectClass() {
	this->m_pCharacter.m_pPointer = (struct CCharacter *)0;
	InitSuspectChaseStatuses(this);
	this->m_eCurrentSpeedLimit = Fast;
	this->m_bIsOnFoot = false;
	this->m_bIsPullingSomeoneOutOfAVehicle = false;
	this->m_bIsOnRoad = false;
	this->m_bCurrentWrongWayFlag = false;
	this->m_ui16CollisionFelonyImmunityTimer = 0;
	// The PS2 code re-clears these fields a second time (same values).
	this->m_ChaseStatusArray[0].m_rWeaponFelonyLevel = 0.0f;
	this->m_ChaseStatusArray[0].m_rVehicleFelonyLevel = 0.0f;
	this->m_ChaseStatusArray[0].m_ui16TimeAtLarge = 0;
	this->m_ChaseStatusArray[0].m_bIsPriorityCharacter = false;
	this->m_ChaseStatusArray[1].m_rWeaponFelonyLevel = 0.0f;
	this->m_ChaseStatusArray[1].m_rVehicleFelonyLevel = 0.0f;
	this->m_ChaseStatusArray[1].m_ui16TimeAtLarge = 0;
	this->m_ChaseStatusArray[1].m_bIsPriorityCharacter = false;
}

// 0x138a00 AIFelonySystemFelonySuspectClass::AIFelonySystemFelonySuspectClass
AIFelonySystemFelonySuspectClass::AIFelonySystemFelonySuspectClass(struct CAutoPtr_const_CCharacter_int_ inCharacter, MAreal inCopFelonyLevel, MAreal inGoonFelonyLevel, uint16 inCopTimeAtLarge, uint16 inGoonTimeAtLarge, bool inIsPriorityCharacter, bool inIsOnFoot) {
	this->m_pCharacter.m_pPointer = inCharacter.m_pPointer;
	InitSuspectChaseStatuses(this);
	this->m_eCurrentSpeedLimit = Fast;
	this->m_bIsOnFoot = inIsOnFoot;
	this->m_ChaseStatusArray[0].m_ui16TimeAtLarge = inCopTimeAtLarge;
	this->m_ChaseStatusArray[1].m_ui16TimeAtLarge = inGoonTimeAtLarge;
	this->m_ChaseStatusArray[1].m_rVehicleFelonyLevel = inGoonFelonyLevel * 0.5f;
	this->m_ChaseStatusArray[0].m_rVehicleFelonyLevel = inCopFelonyLevel * 0.5f;
	this->m_ChaseStatusArray[1].m_bIsPriorityCharacter = inIsPriorityCharacter;
	this->m_ChaseStatusArray[1].m_bRelevantFelonyLevelIsVehicles = !inIsOnFoot;
	this->m_bIsPullingSomeoneOutOfAVehicle = false;
	this->m_bIsOnRoad = false;
	this->m_bCurrentWrongWayFlag = false;
	this->m_ui16CollisionFelonyImmunityTimer = 0;
	this->m_ChaseStatusArray[0].m_rWeaponFelonyLevel = inCopFelonyLevel * 0.5f;
	this->m_ChaseStatusArray[0].m_bIsPriorityCharacter = inIsPriorityCharacter;
	this->m_ChaseStatusArray[0].m_bRelevantFelonyLevelIsVehicles = !inIsOnFoot;
	this->m_ChaseStatusArray[1].m_rWeaponFelonyLevel = inGoonFelonyLevel * 0.5f;
}

// 0x138b60 AIFelonySystemFelonySuspectClass::~AIFelonySystemFelonySuspectClass
AIFelonySystemFelonySuspectClass::~AIFelonySystemFelonySuspectClass() {
	// empty in original: the PS2 code destroys the two m_ChaseStatusArray elements (their destructors
	// only release the chase-target auto pointer) and frees `this` when (__in_chrg & 1); the C++
	// compiler emits both for this destructor.
}
