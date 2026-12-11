// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/AI/Vehicle/AIVehicle.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/AI/Vehicle/AIVehicle.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38e6f8 AIVehicleClass::AIVehicleClass
AIVehicleClass::AIVehicleClass(struct AIVehicleClass &_ctor_arg) : m_VirtualVehicle(_ctor_arg.m_VirtualVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ResidentAreaDependantInterface &_ctor_arg;
	// struct IInterface &_ctor_arg;
	// PS2: the two vtable stores (IPostCollisionCallBack, AIVehicleClass) have no PC equivalent
	(this->m_driver3VehicleAutoPtr).m_pPointer = (_ctor_arg.m_driver3VehicleAutoPtr).m_pPointer;
	this->m_responsibleForDriver3Vehicle = _ctor_arg.m_responsibleForDriver3Vehicle;
	this->m_tint = _ctor_arg.m_tint;
	this->m_hamsterRandom = _ctor_arg.m_hamsterRandom;
	this->m_bIsBorrowed = _ctor_arg.m_bIsBorrowed;
	this->m_bHasEverBeenBorrowed = _ctor_arg.m_bHasEverBeenBorrowed;
	this->m_postCollisionCallBacked = _ctor_arg.m_postCollisionCallBacked;
	this->m_maximumPostCollisionCallBackImpulseMagnitudeSquared = _ctor_arg.m_maximumPostCollisionCallBackImpulseMagnitudeSquared;
	this->m_ui8PostCollisionCountdown = _ctor_arg.m_ui8PostCollisionCountdown;
	this->m_driverIsDead = _ctor_arg.m_driverIsDead;
	(this->m_climbingCharacterAutoPtr).m_pPointer = (_ctor_arg.m_climbingCharacterAutoPtr).m_pPointer;
	this->m_weaponDischargedTowards = _ctor_arg.m_weaponDischargedTowards;
	this->m_failedHijack = _ctor_arg.m_failedHijack;
	this->m_awayFromJourney = _ctor_arg.m_awayFromJourney;
	this->m_rNumberOfStepsBetweenAICivilianCarStep = _ctor_arg.m_rNumberOfStepsBetweenAICivilianCarStep;
	this->m_rNumberOfStepsBetweenAICivilianCarStepReciprocal = _ctor_arg.m_rNumberOfStepsBetweenAICivilianCarStepReciprocal;
	this->m_bReactToChaseAIInFront = _ctor_arg.m_bReactToChaseAIInFront;
	this->m_bReactToChaseAIBehind = _ctor_arg.m_bReactToChaseAIBehind;
	this->m_rNearestLODSpikeDistanceSquared = _ctor_arg.m_rNearestLODSpikeDistanceSquared;
	(this->m_AIVehiclePostCollisionCallbackHandle).m_AIVehicleAutoPtr = (_ctor_arg.m_AIVehiclePostCollisionCallbackHandle).m_AIVehicleAutoPtr;
	(this->m_AIVehiclePostCollisionCallbackHandle).m_vehicleAutoPtr.m_pPointer = (_ctor_arg.m_AIVehiclePostCollisionCallbackHandle).m_vehicleAutoPtr.m_pPointer;
	(this->m_AIVehiclePostCollisionCallbackHandle).m_driver3VehiclePostCollisionCallbackHandlePtr = (_ctor_arg.m_AIVehiclePostCollisionCallbackHandle).m_driver3VehiclePostCollisionCallbackHandlePtr;
}

