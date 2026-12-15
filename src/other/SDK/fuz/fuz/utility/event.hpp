// STATUS: PORTED untested: 0x39d208(PS2 crashed every trial: chains through random pmf) 0x3b2a30(same) 0x3bcb78(same) 0x3bcbc8(same) | asm-reviewed line by line 2026-12-12
// bucket: auto   PS2 file: other/SDK/fuz/fuz/utility/event.hpp
// Bodies: python3 -I tools/agent.py body other/SDK/fuz/fuz/utility/event.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// PS2 pointer-to-member call of the next list node: this = node + pmf.__delta, function = pmf.__pfn.
template <class Node, class Event>
static inline void fuz_chain_call(Node *next, Event &ev) {
	void (*fn)(void *, Event &) = (void (*)(void *, Event &))next->pmf.__pfn_or_delta2.__pfn;
	fn((char *)next + next->pmf.__delta, ev);
}

// 0x39cc00 fuz_detail::event::list_entry<SReleaseStateEvent>::fuz_event_receiver_call
void fuz_detail__event__list_entry_SReleaseStateEvent_::fuz_event_receiver_call(struct SReleaseStateEvent &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x39d208 fuz::event_receiver<CState_Release, SReleaseStateEvent>::fuz_event_receiver_call
void fuz__event_receiver_CState_Release__SReleaseStateEvent_::fuz_event_receiver_call(struct SReleaseStateEvent &r) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SReleaseStateEvent &ev;
	static_cast<CState_Release *>(this)->m_nextState = r.m_state;
	fuz_chain_call(this->m_fuz_event_list_entry.next, r);
}

// 0x39d3a0 void fuz_detail::event::register_receiver<SReleaseStateEvent>
void void_fuz_detail__event__register_receiver_SReleaseStateEvent_(struct fuz_detail__event__list_entry_SReleaseStateEvent_ &node) {
	node.next = &_Q310fuz_detail5eventt10list_entry1Z18SReleaseStateEvent_end;
	node.prev = _Q310fuz_detail5eventt10list_entry1Z18SReleaseStateEvent_end.prev;
	_Q310fuz_detail5eventt10list_entry1Z18SReleaseStateEvent_end.prev->next = &node;
	_Q310fuz_detail5eventt10list_entry1Z18SReleaseStateEvent_end.prev = &node;
}

// 0x39d3c8 void fuz_detail::event::unregister_receiver<SReleaseStateEvent>
void void_fuz_detail__event__unregister_receiver_SReleaseStateEvent_(struct fuz_detail__event__list_entry_SReleaseStateEvent_ &node) {
  node.prev->next = node.next;
  node.next->prev = node.prev;
  return;
}

// 0x39f438 fuz_detail::event::list_entry<LifePlayerCreationEvent>::fuz_event_receiver_call
void fuz_detail__event__list_entry_LifePlayerCreationEvent_::fuz_event_receiver_call(struct LifePlayerCreationEvent &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3a7d40 fuz_detail::event::list_entry<LitterDensityEvent>::fuz_event_receiver_call
void fuz_detail__event__list_entry_LitterDensityEvent_::fuz_event_receiver_call(struct LitterDensityEvent &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3acf58 fuz_detail::event::list_entry<SPlayListEvent>::fuz_event_receiver_call
void fuz_detail__event__list_entry_SPlayListEvent_::fuz_event_receiver_call(struct SPlayListEvent &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3b2a30 fuz::event_receiver<CAmbientSoundManager, SPlayListEvent>::fuz_event_receiver_call
void fuz__event_receiver_CAmbientSoundManager__SPlayListEvent_::fuz_event_receiver_call(struct SPlayListEvent &r) {
	static_cast<CAmbientSoundManager *>(this)->event(r);
	fuz_chain_call(this->m_fuz_event_list_entry.next, r);
}

// 0x3b2a78 void fuz_detail::event::register_receiver<SPlayListEvent>
void void_fuz_detail__event__register_receiver_SPlayListEvent_(struct fuz_detail__event__list_entry_SPlayListEvent_ &node) {
	node.next = &_Q310fuz_detail5eventt10list_entry1Z14SPlayListEvent_end;
	node.prev = _Q310fuz_detail5eventt10list_entry1Z14SPlayListEvent_end.prev;
	_Q310fuz_detail5eventt10list_entry1Z14SPlayListEvent_end.prev->next = &node;
	_Q310fuz_detail5eventt10list_entry1Z14SPlayListEvent_end.prev = &node;
}

// 0x3b2ac8 void fuz_detail::event::unregister_receiver<SPlayListEvent>
void void_fuz_detail__event__unregister_receiver_SPlayListEvent_(struct fuz_detail__event__list_entry_SPlayListEvent_ &node) {
  node.prev->next = node.next;
  node.next->prev = node.prev;
  return;
}

// 0x3bcb78 fuz::event_receiver<LitterManager, LitterDensityEvent>::fuz_event_receiver_call
void fuz__event_receiver_LitterManager__LitterDensityEvent_::fuz_event_receiver_call(struct LitterDensityEvent &r) {
	static_cast<LitterManager *>(this)->event(r);
	fuz_chain_call(this->m_fuz_event_list_entry.next, r);
}

// 0x3bcbc8 fuz::event_receiver<LitterManager, LifePlayerCreationEvent>::fuz_event_receiver_call
void fuz__event_receiver_LitterManager__LifePlayerCreationEvent_::fuz_event_receiver_call(struct LifePlayerCreationEvent &r) {
	static_cast<LitterManager *>(this)->event(r);
	fuz_chain_call(this->m_fuz_event_list_entry.next, r);
}

// 0x3bcc18 void fuz_detail::event::register_receiver<LitterDensityEvent>
void void_fuz_detail__event__register_receiver_LitterDensityEvent_(struct fuz_detail__event__list_entry_LitterDensityEvent_ &node) {
	node.next = &_Q310fuz_detail5eventt10list_entry1Z18LitterDensityEvent_end;
	node.prev = _Q310fuz_detail5eventt10list_entry1Z18LitterDensityEvent_end.prev;
	_Q310fuz_detail5eventt10list_entry1Z18LitterDensityEvent_end.prev->next = &node;
	_Q310fuz_detail5eventt10list_entry1Z18LitterDensityEvent_end.prev = &node;
}

// 0x3bcc40 void fuz_detail::event::unregister_receiver<LitterDensityEvent>
void void_fuz_detail__event__unregister_receiver_LitterDensityEvent_(struct fuz_detail__event__list_entry_LitterDensityEvent_ &node) {
  node.prev->next = node.next;
  node.next->prev = node.prev;
  return;
}

// 0x3bcc60 void fuz_detail::event::register_receiver<LifePlayerCreationEvent>
void void_fuz_detail__event__register_receiver_LifePlayerCreationEvent_(struct fuz_detail__event__list_entry_LifePlayerCreationEvent_ &node) {
	node.next = &_Q310fuz_detail5eventt10list_entry1Z23LifePlayerCreationEvent_end;
	node.prev = _Q310fuz_detail5eventt10list_entry1Z23LifePlayerCreationEvent_end.prev;
	_Q310fuz_detail5eventt10list_entry1Z23LifePlayerCreationEvent_end.prev->next = &node;
	_Q310fuz_detail5eventt10list_entry1Z23LifePlayerCreationEvent_end.prev = &node;
}

// 0x3bcc88 void fuz_detail::event::unregister_receiver<LifePlayerCreationEvent>
void void_fuz_detail__event__unregister_receiver_LifePlayerCreationEvent_(struct fuz_detail__event__list_entry_LifePlayerCreationEvent_ &node) {
  node.prev->next = node.next;
  node.next->prev = node.prev;
  return;
}

