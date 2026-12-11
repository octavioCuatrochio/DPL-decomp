// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarAIManager/AICopCarAIManagerChaseTarget/AICopCarAIManagerChaseTarget.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarAIManager/AICopCarAIManagerChaseTarget/AICopCarAIManagerChaseTarget.cpp
#include "dpl.h"
#include <string.h>

// Default vector the PS2 code returns for an unknown target type: lanes (0, 0, 0, 1.0f).
static MAv4 chase_default_vector() {
	MAv4 v;
	float lanes[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	memcpy((void *)&v.m_Vector, lanes, 16);
	return v;
}

// 0x11f7d0 AIChaseTargetClass::GetTargetHeadingVector
struct MAv4 AIChaseTargetClass::GetTargetHeadingVector() {
	// asm: type 1 -> IMovingObject::GetHeadingVector; type 0 -> CCharacter::GetHeadingVector; else (0,0,0,1)
	int type = (int)this->eTargetType;
	if (type == 1) {
		return this->m_piTargetMovingObject.m_pPointer->GetHeadingVector();
	}
	if (type == 0) {
		return this->m_piTargetCharacter.m_pPointer->GetHeadingVector();
	}
	return chase_default_vector();
}

// 0x11f848 AIChaseTargetClass::GetTargetSpeed
MAreal AIChaseTargetClass::GetTargetSpeed() {
	int type = (int)this->eTargetType;
	if (type == 1) {
		return this->m_piTargetMovingObject.m_pPointer->GetSpeed();
	}
	if (type == 0) {
		CCharacter *pCharacter = this->m_piTargetCharacter.m_pPointer;
		IMovingObject *movingObject = pCharacter->GetMovingObject().m_pPointer;
		return movingObject->GetSpeed();
	}
	return 0.0f;
}

// 0x11f8d8 AIChaseTargetClass::GetTargetVelocity
struct MAv4 AIChaseTargetClass::GetTargetVelocity() {
	int type = (int)this->eTargetType;
	if (type == 1) {
		return this->m_piTargetMovingObject.m_pPointer->GetVelocity();
	}
	if (type == 0) {
		CCharacter *pCharacter = this->m_piTargetCharacter.m_pPointer;
		IMovingObject *movingObject = pCharacter->GetMovingObject().m_pPointer;
		return movingObject->GetVelocity();
	}
	return chase_default_vector();
}

// 0x11f980 AIChaseTargetClass::GetTargetPosition
struct MAv4 AIChaseTargetClass::GetTargetPosition() {
	// asm: type 1 -> IMovingObject::GetPosition; type 0 -> CCharacter::GetPosition (vtable slot 0x18);
	// type 2 -> the stored m_vec4TargetPosition; else (0,0,0,1)
	int type = (int)this->eTargetType;
	if (type == 1) {
		return this->m_piTargetMovingObject.m_pPointer->GetPosition();
	}
	if (type == 0) {
		return this->m_piTargetCharacter.m_pPointer->GetPosition();
	}
	if (type == 2) {
		return this->m_vec4TargetPosition;
	}
	return chase_default_vector();
}

// 0x11fb40 AIChaseTargetClass::GetTargetMovingObject
struct CAutoPtr_const_IMovingObject_int_ AIChaseTargetClass::GetTargetMovingObject() {
	// asm: type 1 -> m_piTargetMovingObject; type 0 -> CCharacter::GetMovingObject(); else null
	int type = (int)this->eTargetType;
	if (type == 1) {
		return this->m_piTargetMovingObject;
	}
	if (type == 0) {
		return this->m_piTargetCharacter.m_pPointer->GetMovingObject();
	}
	CAutoPtr_const_IMovingObject_int_ none;
	none.m_pPointer = (IMovingObject *)0x0;
	return none;
}

// 0x11fb98 AIChaseTargetClass::GetTargetHeading
MAreal AIChaseTargetClass::GetTargetHeading() {
	// asm: type 1 -> IMovingObject::GetHeading; type 0 -> CCharacter::GetHeading; else 4.0f
	int type = (int)this->eTargetType;
	if (type == 1) {
		return this->m_piTargetMovingObject.m_pPointer->GetHeading();
	}
	if (type == 0) {
		return this->m_piTargetCharacter.m_pPointer->GetHeading();
	}
	return 4.0f;
}
