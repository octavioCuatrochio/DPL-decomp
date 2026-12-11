// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Framework/CStateHandlerImpl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Framework/CStateHandlerImpl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2bbf08 CStateHandlerImpl_detail::impl::SetNextState
void CStateHandlerImpl_detail__impl::SetNextState(EStateType eState) {
	// locals in the PS2 build (incl. inlined callees):
	// EStateType &__val;
	// ESingletonType &__val;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__ESingletonType_12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// ESingletonType &__y;
  fixed_list_node_pointers *pfVar1;
  fixed_list_iterator_fuz__fixed_node_allocator_hamster__ESingletonType_12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___
  __first;
  
                    /* end of inlined section */
                    /* inlined from Z:/SDK/fuz/fuz/container/fixed_list.hpp */
                    /* inlined from
                       Z:/SDK/PS2/PS2DK/3.02f/usr/local/sce/ee/gcc/include/g++-2/stl_algo.h */
  for (pfVar1 = (this->m_contStates).m_end.next; (pfVar1 != &(this->m_contStates).m_end && (pfVar1[1].prev != (fixed_list_node_pointers *)eState)); pfVar1 = pfVar1->next) {
  }
                    /* end of inlined section */
  (this->m_iNextState).debug.ptr = pfVar1;
  return;
}

// 0x2bbf60 CStateHandlerImpl_detail::impl::SetWrapState
void CStateHandlerImpl_detail__impl::SetWrapState(EStateType eState) {
	// locals in the PS2 build (incl. inlined callees):
	// EStateType &__val;
	// ESingletonType &__val;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__ESingletonType_12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// ESingletonType &__y;
  fixed_list_node_pointers *pfVar1;
  fixed_list_iterator_fuz__fixed_node_allocator_hamster__ESingletonType_12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___
  __first;
  
                    /* inlined from Z:/SDK/fuz/fuz/container/fixed_list.hpp */
                    /* inlined from
                       Z:/SDK/PS2/PS2DK/3.02f/usr/local/sce/ee/gcc/include/g++-2/stl_algo.h */
  for (pfVar1 = (this->m_contStates).m_end.next; (pfVar1 != &(this->m_contStates).m_end && (pfVar1[1].prev != (fixed_list_node_pointers *)eState)); pfVar1 = pfVar1->next) {
  }
                    /* end of inlined section */
  (this->m_iWrapState).debug.ptr = pfVar1;
  return;
}

// 0x2bbfb8 CStateHandlerImpl_detail::impl::AddState
struct IState *CStateHandlerImpl_detail__impl::AddState(EStateType eState, struct IStateHandler *piParent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IState *piResult;
	// ESingletonType eSingletonType;
	// creator_function_return_type p;
	// struct IStateHandler *pToCopy;
	// struct IStateHandler *from;
	// struct IStateHandler *p;
	// struct fixed_node_hamster__ESingletonType_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__ESingletonType_fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  IState *piResult;
  
  piResult = (IState *)(hamster__CreateObject(eState));
  _7hamster_g_aSingletons[eState] = piResult;
  (piResult)->SetParentStateHandler(CAutoPtr_IStateHandler_int_{(decltype(CAutoPtr_IStateHandler_int_::m_pPointer))(piParent)});
  pfVar1 = (this->m_contStates).m_allocator.m_next_free;
  if ((this->m_contStates).m_allocator.m_num_freed == 0) {
    pfVar1[1].prev = (fixed_list_node_pointers *)eState;
    (this->m_contStates).m_allocator.m_next_free = (fixed_list_node_pointers *)&pfVar1[1].next;
  }
  else {
    pfVar2 = ((this->m_contStates).m_allocator.m_next_free)->prev;
    pfVar1[1].prev = (fixed_list_node_pointers *)eState;
    (this->m_contStates).m_allocator.m_next_free = pfVar2;
    (this->m_contStates).m_allocator.m_num_freed = (this->m_contStates).m_allocator.m_num_freed - 1;
  }
  pfVar2 = (this->m_contStates).m_end.prev;
  (this->m_contStates).m_allocator.m_size = (this->m_contStates).m_allocator.m_size + 1;
  pfVar1->prev = pfVar2;
  pfVar1->next = &(this->m_contStates).m_end;
  ((this->m_contStates).m_end.prev)->next = pfVar1;
  (this->m_contStates).m_end.prev = pfVar1;
  if ((this->m_contStates).m_allocator.m_size == 1) {
    pfVar1 = (this->m_contStates).m_end.next;
    (this->m_iPreviousState).debug.ptr = pfVar1;
    (this->m_iNextState).debug.ptr = pfVar1;
  }
  return piResult;
}

// 0x2bc0b8 CStateHandlerImpl_detail::impl::RemoveState
void CStateHandlerImpl_detail__impl::RemoveState(EStateType eState) {
	// locals in the PS2 build (incl. inlined callees):
	// EStateType &__val;
	// ESingletonType &__val;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__ESingletonType_12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// ESingletonType &__y;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *prev2;
  fixed_list_node_pointers *next2;
  size_t sVar4;
  fixed_list_iterator_fuz__fixed_node_allocator_hamster__ESingletonType_12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___
  __first;
  
                    /* inlined from Z:/SDK/fuz/fuz/container/fixed_list.hpp */
                    /* inlined from
                       Z:/SDK/PS2/PS2DK/3.02f/usr/local/sce/ee/gcc/include/g++-2/stl_algo.h */
  for (pfVar1 = (this->m_contStates).m_end.next; (pfVar1 != &(this->m_contStates).m_end && (pfVar1[1].prev != (fixed_list_node_pointers *)eState)); pfVar1 = pfVar1->next) {
  }
  prev2 = pfVar1->prev;
  next2 = pfVar1->next;
  prev2->next = next2;
  next2->prev = prev2;
  pfVar1->prev = (this->m_contStates).m_allocator.m_next_free;
  (this->m_contStates).m_allocator.m_next_free = pfVar1;
  sVar4 = (this->m_contStates).m_allocator.m_size;
                    /* end of inlined section */
  (this->m_contStates).m_allocator.m_num_freed = (this->m_contStates).m_allocator.m_num_freed + 1;
  (this->m_contStates).m_allocator.m_size = sVar4 - 1;
  void_hamster__DeleteSingletonObjectVar_IState_(eState);
  return;
}

// 0x2bd4a8 CStateHandlerImpl_detail::impl::GetCurrentState
EStateType CStateHandlerImpl_detail__impl::GetCurrentState() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *ptrs;
                    /* end of inlined section */
  return ((this->m_iCurrentState).debug.data)->value;
}

// 0x2bd4b8 CStateHandlerImpl_detail::impl::AdvanceToNextState
void CStateHandlerImpl_detail__impl::AdvanceToNextState() {
  fixed_list_node_pointers *pfVar1;
  
  pfVar1 = ((this->m_iNextState).debug.ptr)->next;
  (this->m_iNextState).debug.ptr = pfVar1;
  if (pfVar1 == &(this->m_contStates).m_end) {
    (this->m_iNextState).debug.ptr = (this->m_iWrapState).debug.ptr;
  }
  return;
}

// 0x2bd4e0 CStateHandlerImpl_detail::impl::GoToPreviouslySetState
void CStateHandlerImpl_detail__impl::GoToPreviouslySetState() {
  (this->m_iNextState).debug.ptr = (this->m_iPreviousState).debug.ptr;
  return;
}

// 0x2bd4f0 CStateHandlerImpl_detail::impl::OnEnterState
void CStateHandlerImpl_detail__impl::OnEnterState() {
  this->SetCurrentState();
  return;
}

// 0x2bd510 CStateHandlerImpl_detail::impl::OnLeaveState
void CStateHandlerImpl_detail__impl::OnLeaveState() {
  IState *pIVar1;
  
  pIVar1 = (this->m_piCurrentState).m_pPointer;
  (pIVar1)->OnLeaveState();
  (this->m_piCurrentState).m_pPointer = nullptr;
  return;
}

// 0x2bd550 CStateHandlerImpl_detail::impl::CheckForStateChange
bool CStateHandlerImpl_detail__impl::CheckForStateChange() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bStateChange;
  IState *pIVar1;
  bool bStateChange;
  
  bStateChange = (this->m_iNextState).debug.ptr != (this->m_iCurrentState).debug.ptr;
  pIVar1 = (this->m_piCurrentState).m_pPointer;
  if (bStateChange) {
    (pIVar1)->OnLeaveState();
    (this->m_iPreviousState).debug.ptr = (this->m_iCurrentState).debug.ptr;
    this->SetCurrentState();
  }
  else {
    bStateChange = (pIVar1)->CheckForStateChange();
  }
  return bStateChange;
}

// 0x2bd5d8 CStateHandlerImpl_detail::impl::Step
void CStateHandlerImpl_detail__impl::Step() {
  IState *pIVar1;
  
  pIVar1 = (this->m_piCurrentState).m_pPointer;
  (pIVar1)->Step();
  return;
}

// 0x2bd608 CStateHandlerImpl_detail::impl::SetCurrentState
void CStateHandlerImpl_detail__impl::SetCurrentState() {
	// locals in the PS2 build (incl. inlined callees):
	// ESingletonType eSingletonType;
	// creator_function_return_type &r;
  fixed_node_hamster__ESingletonType_fuz__fixed_list_node_pointers_ *pfVar1;
  IState *pIVar2;
  
  pfVar1 = (this->m_iNextState).debug.data;
  (this->m_iCurrentState).debug.data = pfVar1;
  pIVar2 = (IState *)(_7hamster_g_aSingletons[pfVar1->value]);
  (this->m_piCurrentState).m_pPointer = pIVar2;
  (pIVar2)->OnEnterState();
  return;
}

