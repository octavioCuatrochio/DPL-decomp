// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Framework/CStateImpl.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Framework/CStateImpl.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39cc08 CStateImpl<IStateHandler>::GetParentStateHandler
struct IStateHandler *CStateImpl_IStateHandler_::GetParentStateHandler() {
  return (this->m_piParentStateHandler).m_pPointer;
}

// 0x39cc10 CStateImpl<IStateHandler>::SetParentStateHandler
void CStateImpl_IStateHandler_::SetParentStateHandler(struct CAutoPtr_IStateHandler_int_ piParentStateHandler) {
  (this->m_piParentStateHandler).m_pPointer = piParentStateHandler.m_pPointer;
  return;
}

// 0x39cdb0 CStateImpl<IState>::GetParentStateHandler
struct IStateHandler *CStateImpl_IState_::GetParentStateHandler() {
  return (this->m_piParentStateHandler).m_pPointer;
}

// 0x39cf00 CStateImpl<IState>::SetParentStateHandler
void CStateImpl_IState_::SetParentStateHandler(struct CAutoPtr_IStateHandler_int_ piParentStateHandler) {
  (this->m_piParentStateHandler).m_pPointer = piParentStateHandler.m_pPointer;
  return;
}

// 0x39cf08 CStateImpl<IState>::CheckForStateChange
bool CStateImpl_IState_::CheckForStateChange() {
  return false;
}

// 0x39d238 CStateImpl<IRelease>::GetParentStateHandler
struct IStateHandler *CStateImpl_IRelease_::GetParentStateHandler() {
  return (this->m_piParentStateHandler).m_pPointer;
}

// 0x39d240 CStateImpl<IRelease>::SetParentStateHandler
void CStateImpl_IRelease_::SetParentStateHandler(struct CAutoPtr_IStateHandler_int_ piParentStateHandler) {
  (this->m_piParentStateHandler).m_pPointer = piParentStateHandler.m_pPointer;
  return;
}

// 0x39d248 CStateImpl<IRelease>::OnLeaveState
void CStateImpl_IRelease_::OnLeaveState() {
  return;
}

// 0x39d250 CStateImpl<IRelease>::CheckForStateChange
bool CStateImpl_IRelease_::CheckForStateChange() {
  return false;
}

// 0x39d2c8 CStateImpl<IRelease>::~CStateImpl
CStateImpl_IRelease_::~CStateImpl_IRelease_() {

  return;
}

// 0x39d3e8 CStateImpl<IRelease>::Step
void CStateImpl_IRelease_::Step() {
  return;
}

// 0x39d3f0 CStateImpl<IRelease>::OnEnterState
void CStateImpl_IRelease_::OnEnterState() {
  return;
}

// 0x39d868 CStateImpl<ITeleport>::GetParentStateHandler
struct IStateHandler *CStateImpl_ITeleport_::GetParentStateHandler() {
  return (this->m_piParentStateHandler).m_pPointer;
}

// 0x39d870 CStateImpl<ITeleport>::SetParentStateHandler
void CStateImpl_ITeleport_::SetParentStateHandler(struct CAutoPtr_IStateHandler_int_ piParentStateHandler) {
  (this->m_piParentStateHandler).m_pPointer = piParentStateHandler.m_pPointer;
  return;
}

// 0x39d878 CStateImpl<ITeleport>::CheckForStateChange
bool CStateImpl_ITeleport_::CheckForStateChange() {
  return false;
}

// 0x3a9540 CStateImpl<IState>::OnEnterState
void CStateImpl_IState_::OnEnterState() {
  return;
}

// 0x3a9548 CStateImpl<IState>::OnLeaveState
void CStateImpl_IState_::OnLeaveState() {
  return;
}

// 0x3a97a0 CStateImpl<IState>::Step
void CStateImpl_IState_::Step() {
  return;
}

// 0x3aa8c0 CStateImpl<IMovieState>::GetParentStateHandler
struct IStateHandler *CStateImpl_IMovieState_::GetParentStateHandler() {
  return (this->m_piParentStateHandler).m_pPointer;
}

// 0x3aa950 CStateImpl<IMovieState>::SetParentStateHandler
void CStateImpl_IMovieState_::SetParentStateHandler(struct CAutoPtr_IStateHandler_int_ piParentStateHandler) {
  (this->m_piParentStateHandler).m_pPointer = piParentStateHandler.m_pPointer;
  return;
}

// 0x3aa958 CStateImpl<IMovieState>::CheckForStateChange
bool CStateImpl_IMovieState_::CheckForStateChange() {
  return false;
}

