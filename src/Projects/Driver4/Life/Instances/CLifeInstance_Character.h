// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Instances/CLifeInstance_Character.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Instances/CLifeInstance_Character.h
#include "dpl.h"

// 0x3a30e0 CLifeInstance_Character::GetCurrentChaseTarget
TTargetPointer CLifeInstance_Character::GetCurrentChaseTarget() {
	return m_pChaseTarget;
}

// 0x3a30e8 CLifeInstance_Character::SetCurrentChaseTarget
void CLifeInstance_Character::SetCurrentChaseTarget(TTargetPointer target) {
	m_pChaseTarget.m_pPointer = target.m_pPointer;
}

// 0x3a30f0 CLifeInstance_Character::GetPathParameter
TPathParameterPointer CLifeInstance_Character::GetPathParameter() {
	return m_piPathParameter;
}

// 0x3a30f8 CLifeInstance_Character::SetPathParameter
void CLifeInstance_Character::SetPathParameter(TPathParameterPointer pi) {
	m_piPathParameter.m_pPointer = pi.m_pPointer;
}

// 0x3a3100 CLifeInstance_Character::GetCurrentRecording
TRecordingPointer CLifeInstance_Character::GetCurrentRecording() {
	return m_pRecording;
}

// 0x3a3108 CLifeInstance_Character::SetCurrentRecording
void CLifeInstance_Character::SetCurrentRecording(TRecordingPointer pi) {
	m_pRecording.m_pPointer = pi.m_pPointer;
}

// 0x3a3110 CLifeInstance_Character::GetCharacter
struct CCharacter *CLifeInstance_Character::GetCharacter() {
	return m_piCharacter.m_pPointer;
}

// 0x3a3118 CLifeInstance_Character::GetCharacter
// same signature as 0x3a3110 (CLifeInstance_Character::GetCharacter): GCC emits several copies of ctors/dtors; port it once there.

// 0x3a3120 CLifeInstance_Character::SetOwnerLifeEventID
void CLifeInstance_Character::SetOwnerLifeEventID(int eID) {
	m_ownerLifeEventID = eID;
}

// 0x3a3128 CLifeInstance_Character::GetOwnerLifeEventID
int CLifeInstance_Character::GetOwnerLifeEventID() {
	return m_ownerLifeEventID;
}

// 0x3a3130 CLifeInstance_Character::Render
void CLifeInstance_Character::Render(struct CAutoPtr_IViewport_Draw_int_ unused0) {
	// empty in original
}

// 0x3a3138 CLifeInstance_Character::initialGameStepIndex
unsigned int CLifeInstance_Character::initialGameStepIndex() {
	return m_initialGameStepIndex;
}

// 0x3a3140 CLifeInstance_Character::initialPosition
struct MAv4 &CLifeInstance_Character::initialPosition() {
	return m_initialPosition;
}

// 0x3a3148 CLifeInstance_Character::positionChangePerGameStep
struct MAv4 &CLifeInstance_Character::positionChangePerGameStep() {
	return m_positionChangePerGameStep;
}

// 0x3a3150 CLifeInstance_Character::constrainPositionChange
bool CLifeInstance_Character::constrainPositionChange() {
	return m_constrainPositionChange;
}

// 0x3a3158 CLifeInstance_Character::initialHeading
float CLifeInstance_Character::initialHeading() {
	return m_initialHeading;
}

// 0x3a3160 CLifeInstance_Character::headingChangePerGameStep
float CLifeInstance_Character::headingChangePerGameStep() {
	return m_headingChangePerGameStep;
}

// 0x3a3168 CLifeInstance_Character::syncVehicleInfoPlayerActorPtr
struct CAutoPtr_CLifeActor_Character_int_ CLifeInstance_Character::syncVehicleInfoPlayerActorPtr() {
	struct CAutoPtr_CLifeActor_Character_int_ result;
	result.m_pPointer = m_syncVehicleInfoPlayerActorPtr.m_pPointer;
	return result;
}
