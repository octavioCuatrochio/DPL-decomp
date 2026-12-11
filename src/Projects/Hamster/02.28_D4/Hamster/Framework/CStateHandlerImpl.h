// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Framework/CStateHandlerImpl.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Framework/CStateHandlerImpl.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39c7f8 CStateHandlerImpl<CStateImpl<IStateHandler> >::AddState
struct IState *CStateHandlerImpl_CStateImpl_IStateHandler___::AddState(EStateType eState) {
  IState *addState;
  
  addState = ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->AddState(eState, (IStateHandler *)this);
  return addState;
}

// 0x39c818 CStateHandlerImpl<CStateImpl<IStateHandler> >::RemoveState
void CStateHandlerImpl_CStateImpl_IStateHandler___::RemoveState(EStateType eState) {
  ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->RemoveState(eState);
  return;
}

// 0x39c838 CStateHandlerImpl<CStateImpl<IStateHandler> >::SetNextState
void CStateHandlerImpl_CStateImpl_IStateHandler___::SetNextState(EStateType eState) {
  ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->SetNextState(eState);
  return;
}

// 0x39cc18 CStateHandlerImpl<CStateImpl<IStateHandler> >::Step
void CStateHandlerImpl_CStateImpl_IStateHandler___::Step() {
  ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->Step();
  return;
}

// 0x39cc38 CStateHandlerImpl<CStateImpl<IStateHandler> >::GetCurrentState
EStateType CStateHandlerImpl_CStateImpl_IStateHandler___::GetCurrentState() {
  EStateType currentState;
  
  currentState = ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->GetCurrentState();
  return currentState;
}

// 0x39cc58 CStateHandlerImpl<CStateImpl<IStateHandler> >::AdvanceToNextState
void CStateHandlerImpl_CStateImpl_IStateHandler___::AdvanceToNextState() {
  ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->AdvanceToNextState();
  return;
}

// 0x39cc78 CStateHandlerImpl<CStateImpl<IStateHandler> >::GoToPreviouslySetState
void CStateHandlerImpl_CStateImpl_IStateHandler___::GoToPreviouslySetState() {
  ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->GoToPreviouslySetState();
  return;
}

// 0x39cc98 CStateHandlerImpl<CStateImpl<IStateHandler> >::SetWrapState
void CStateHandlerImpl_CStateImpl_IStateHandler___::SetWrapState(EStateType eState) {
  ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->SetWrapState(eState);
  return;
}

// 0x3a90f0 CStateHandlerImpl<CStateImpl<IStateHandler> >::OnEnterState
void CStateHandlerImpl_CStateImpl_IStateHandler___::OnEnterState() {
  ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->OnEnterState();
  return;
}

// 0x3a9110 CStateHandlerImpl<CStateImpl<IStateHandler> >::OnLeaveState
void CStateHandlerImpl_CStateImpl_IStateHandler___::OnLeaveState() {
  ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->OnLeaveState();
  return;
}

// 0x3a9130 CStateHandlerImpl<CStateImpl<IStateHandler> >::CheckForStateChange
bool CStateHandlerImpl_CStateImpl_IStateHandler___::CheckForStateChange() {
  bool checkForStateChange;
  
  checkForStateChange = ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->CheckForStateChange();
  return checkForStateChange;
}

