// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/AI/NewCopCarAI/AICopCarAIManager/AICopCarAIManagerChasePursuer/AICopCarAIManagerChasePursuer.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/AI/NewCopCarAI/AICopCarAIManager/AICopCarAIManagerChasePursuer/AICopCarAIManagerChasePursuer.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <math.h>

// 0x38e8b0 AIChasePursuerClass::GetPursuerPosition
struct MAv4 AIChasePursuerClass::GetPursuerPosition() {
	// ePursuerType: 0 character (its vehicle if it has one), 1 virtual vehicle, 2 helicopter
	if ((int)ePursuerType == 1) {
		return m_piPursuerVirtualVehicle.m_pPointer->GetPosition();
	}
	if ((int)ePursuerType == 0) {
		CCharacter *character = m_piPursuerCharacter.m_pPointer;
		if (character->GetVehicle().m_pPointer != nullptr) {
			return character->GetVehicle().m_pPointer->GetPosition();
		}
		return character->GetPosition();
	}
	if ((int)ePursuerType == 2) {
		return m_piPursuerHelicopter.m_pPointer->m_v4DesiredPosition;
	}
	MAv4 zero;
	AP_SET4(zero.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	return zero;
}

// 0x38e9a0 AIChasePursuerClass::GetPursuerVelocity
struct MAv4 AIChasePursuerClass::GetPursuerVelocity() {
	// ePursuerType: 0 character (its vehicle if it has one), 1 virtual vehicle, 2 helicopter
	if ((int)ePursuerType == 1) {
		return m_piPursuerVirtualVehicle.m_pPointer->GetVelocity();
	}
	if ((int)ePursuerType == 0) {
		CCharacter *character = m_piPursuerCharacter.m_pPointer;
		if (character->GetVehicle().m_pPointer != nullptr) {
			return character->GetVehicle().m_pPointer->GetVelocity();
		}
		return character->GetVelocity();
	}
	if ((int)ePursuerType == 2) {
		return m_piPursuerHelicopter.m_pPointer->m_v4DesiredVelocity;
	}
	MAv4 zero;
	AP_SET4(zero.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	return zero;
}

// 0x38f418 AIChasePursuerClass::GetPursuerHeading
MAreal AIChasePursuerClass::GetPursuerHeading() {
	// ePursuerType: 0 character (its vehicle if it has one), 1 virtual vehicle, 2 helicopter
	if ((int)ePursuerType == 1) {
		return m_piPursuerVirtualVehicle.m_pPointer->GetHeading();
	}
	if ((int)ePursuerType == 0) {
		CCharacter *character = m_piPursuerCharacter.m_pPointer;
		if (character->GetVehicle().m_pPointer != nullptr) {
			return character->GetVehicle().m_pPointer->GetHeading();
		}
		return character->GetHeading();
	}
	if ((int)ePursuerType == 2) {
		return m_piPursuerHelicopter.m_pPointer->m_rDesiredHeading;
	}
	return 0.0f;
}

// 0x38f4f0 AIChasePursuerClass::GetPursuerHeadingVector
struct MAv4 AIChasePursuerClass::GetPursuerHeadingVector() {
	// ePursuerType: 0 character (its vehicle if it has one), 1 virtual vehicle, 2 helicopter
	if ((int)ePursuerType == 1) {
		return m_piPursuerVirtualVehicle.m_pPointer->GetHeadingVector();
	}
	if ((int)ePursuerType == 0) {
		CCharacter *character = m_piPursuerCharacter.m_pPointer;
		if (character->GetVehicle().m_pPointer != nullptr) {
			return character->GetVehicle().m_pPointer->GetHeadingVector();
		}
		return character->GetHeadingVector();
	}
	if ((int)ePursuerType == 2) {
		return m_piPursuerHelicopter.m_pPointer->GetHeadingVector();
	}
	MAv4 zero;
	AP_SET4(zero.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	return zero;
}

// 0x38f5d8 AIChasePursuerClass::GetPursuerSpeed
MAreal AIChasePursuerClass::GetPursuerSpeed() {
	// ePursuerType: 0 character (its vehicle if it has one), 1 virtual vehicle, 2 helicopter
	if ((int)ePursuerType == 1) {
		return m_piPursuerVirtualVehicle.m_pPointer->GetSpeed();
	}
	if ((int)ePursuerType == 0) {
		CCharacter *character = m_piPursuerCharacter.m_pPointer;
		if (character->GetVehicle().m_pPointer != nullptr) {
			return character->GetVehicle().m_pPointer->GetSpeed();
		}
		return character->GetSpeed();
	}
	if ((int)ePursuerType == 2) {
		const MAv4 &v = m_piPursuerHelicopter.m_pPointer->m_v4DesiredVelocity;
		float x = AP_F4(v.m_Vector)[0], y = AP_F4(v.m_Vector)[1], z = AP_F4(v.m_Vector)[2], w = AP_F4(v.m_Vector)[3];
		return sqrtf(x * x + y * y + z * z + w * w);
	}
	return 0.0f;
}

