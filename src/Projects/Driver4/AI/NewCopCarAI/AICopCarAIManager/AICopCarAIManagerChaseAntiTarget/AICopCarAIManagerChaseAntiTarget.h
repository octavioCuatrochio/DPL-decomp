// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/AI/NewCopCarAI/AICopCarAIManager/AICopCarAIManagerChaseAntiTarget/AICopCarAIManagerChaseAntiTarget.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/AI/NewCopCarAI/AICopCarAIManager/AICopCarAIManagerChaseAntiTarget/AICopCarAIManagerChaseAntiTarget.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x393480 AIChaseAntiTargetClass::GetAntiTargetPosition
struct MAv4 AIChaseAntiTargetClass::GetAntiTargetPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// 0 = character, 1 = moving object, 2 = fixed position (vtable[7] = GetPosition)
	if ((int)eAntiTargetType == 1) {
		return m_piAntiTargetMovingObject.m_pPointer->GetPosition();
	}
	if ((int)eAntiTargetType == 0) {
		return m_piAntiTargetCharacter.m_pPointer->GetPosition();
	}
	if ((int)eAntiTargetType == 2) {
		return m_vec4AntiTargetPosition;
	}
	MAv4 zero;
	AP_SET4(zero.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	return zero;
}

