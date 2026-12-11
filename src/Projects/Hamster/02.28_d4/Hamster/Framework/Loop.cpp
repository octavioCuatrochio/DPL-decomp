// STATUS: PORTED untested: 0x2bcd08(PS2 crashed every trial, reviewed twice against asm)
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Framework/Loop.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Framework/Loop.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2bcd08 CLoop::DoLoopIteration
void CLoop::DoLoopIteration(struct difference diff) {
	// locals in the PS2 build (incl. inlined callees):
	// struct link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *elem;
	// struct iterator_ITimeFrame_ri__chain__impl__DefaultGroupId_ frame;
	link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *head = &this->m_timeframes;
	bool empty = false;
	if (this->m_timeframes.m_next == head) {
		empty = this->m_timeframes.m_prev == head;
	}
	if (empty) {
		return;
	}
	iterator_ITimeFrame_ri__chain__impl__DefaultGroupId_ it;
	it.m_elem = this->m_timeframes.m_next;
	int32 remaining = diff.difference_;
	while (true) {
		iterator_ITimeFrame_ri__chain__impl__DefaultGroupId_ last;
		last.m_elem = head;
		FStepOccursBefore comp;
		it = min_element_ri__chain__impl__iterator_ITimeFrame__ri__chain__impl__DefaultGroupId___FStepOccursBefore_(it, last, comp);
		ITimeFrame *frame = nullptr;
		if (it.m_elem != nullptr) {
			frame = static_cast<ITimeFrame *>(it.m_elem);
		}
		bool doStep = false;
		if (frame->m_step_remain.difference_ <= remaining) {
			doStep = true;
			if (frame->m_paused) {
				doStep = false;
			}
		}
		int32 step = doStep ? frame->m_step_remain.difference_ : remaining;
		link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *cur = this->m_timeframes.m_next;
		while (cur != head) {
			ITimeFrame *tf = nullptr;
			if (cur != nullptr) {
				tf = static_cast<ITimeFrame *>(cur);
			}
			if (tf->m_paused == false) {
				tf->m_step_remain.difference_ = tf->m_step_remain.difference_ - step;
				difference d;
				d.difference_ = step;
				tf->TimeUpdate(d);
			}
			cur = cur->m_next;
		}
		if (!doStep) {
			break;
		}
		remaining = remaining - step;
		frame->m_step_remain.difference_ = frame->m_step_time.difference_;
		frame->Step();
		it.m_elem = this->m_timeframes.m_next;
	}
}

// 0x2bd6f8 CLoop::AddTimeFrame
void CLoop::AddTimeFrame(struct ITimeFrame *piTimeFrame, float fHertz) {
  int iVar1;
  
                    /* end of inlined section */
  piTimeFrame->m_paused = false;
  // PS2: cvt.w.s (truncate); the PS2 FPU clamps out-of-range and NaN to 0x7fffffff / 0x80000000
  float fStep = (1.0f / fHertz) * 2.94912e+08f;
  if (!(fStep < 2147483648.0f)) {
    iVar1 = 0x7fffffff;
  } else if (fStep <= -2147483648.0f) {
    iVar1 = (int)0x80000000u;
  } else {
    iVar1 = (int)fStep;
  }
  (piTimeFrame->m_step_time).difference_ = iVar1;
  (piTimeFrame->m_step_remain).difference_ = iVar1;
  void_ri__chain__insert_ITimeFrame__ri__chain__impl__DefaultGroupId_(*((link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)this), *((link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&piTimeFrame->m_next));
  return;
}

// 0x2bd750 CLoop::RemoveTimeFrame
void CLoop::RemoveTimeFrame(struct ITimeFrame *piTimeFrame) {
  void_ri__chain__unlink_ITimeFrame__ri__chain__impl__DefaultGroupId_(*((link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&piTimeFrame->m_next));
  return;
}

