// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Interfaces/ITimeFrame.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Interfaces/ITimeFrame.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39cce0 ITimeFrame::~ITimeFrame
ITimeFrame::~ITimeFrame() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  void_ri__chain__unlink_ITimeFrame__ri__chain__impl__DefaultGroupId_(*((link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next));

  return;
}

// 0x39cd40 ITimeFrame::TimeUpdate
void ITimeFrame::TimeUpdate(struct difference unused0) {
  return;
}

