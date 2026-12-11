// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Ai/Dev/Ai/Move/AIMove.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Move/AIMove.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x312a40 AI::Move::position
struct MAv4 AI__Move__position(unsigned int gameStepIndex, unsigned int initialGameStepIndex, struct MAv4 &initialPosition, struct MAv4 &positionChangePerGameStep) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
	auto *initialPosition__p = &initialPosition;
	auto *positionChangePerGameStep__p = &positionChangePerGameStep;
  MAv4 MVar1;
  float dummy;
  
  dummy = (float)(int)(gameStepIndex - initialGameStepIndex);
  AP_F4(MVar1.m_Vector)[0] = AP_F4(initialPosition__p->m_Vector)[0] + AP_F4(positionChangePerGameStep__p->m_Vector)[0] * dummy;
  AP_F4(MVar1.m_Vector)[1] = AP_F4(initialPosition__p->m_Vector)[1] + AP_F4(positionChangePerGameStep__p->m_Vector)[1] * dummy;
  AP_F4(MVar1.m_Vector)[2] = AP_F4(initialPosition__p->m_Vector)[2] + AP_F4(positionChangePerGameStep__p->m_Vector)[2] * dummy;
  AP_F4(MVar1.m_Vector)[3] = AP_F4(initialPosition__p->m_Vector)[3] + AP_F4(positionChangePerGameStep__p->m_Vector)[3] * dummy;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x312a70 AI::Move::heading
float AI__Move__heading(unsigned int gameStepIndex, unsigned int initialGameStepIndex, float initialHeading, float headingChangePerGameStep) {
  return initialHeading +
         headingChangePerGameStep * (float)(int)(gameStepIndex - initialGameStepIndex);
}

