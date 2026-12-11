// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Tutorial/LifeNode_TutorialMessage.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Tutorial/LifeNode_TutorialMessage.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a66b0 CLifeNode_TutorialMessage::CLifeNode_TutorialMessage
CLifeNode_TutorialMessage::CLifeNode_TutorialMessage() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;

  this->m_next = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;
  this->m_prev = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;

  (this->m_fontSpecs).fontType = 0;
  (this->m_fontSpecs).textType = 0;
  (this->m_fontSpecs).x = 0.0f;
  (this->m_fontSpecs).y = 0.0f;
  (this->m_fontSpecs).spacing = 0.0f;
  (this->m_fontSpecs).justify = EJustify_Left;
  (this->m_fontSpecs).flags = 0;
  (this->m_fontSpecs).w = -1.0f;
  (this->m_fontSpecs).yScale = 1.0f;
  (this->m_fontSpecs).xScale = 1.0f;
  AP_SET4((this->m_fontSpecs).colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
}

