// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/InputWatch/LifeNode_InputWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/InputWatch/LifeNode_InputWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1bc1c0 CLifeNode_InputWatch::OnInitialise
void CLifeNode_InputWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	int flags = 0;
	EInputAction action;
	CLifePropertyStream *stream = (CLifePropertyStream *)propertiesStream.m_pPointer;
	stream->GetEnum((char *)"Input", this->m_button);
	stream->GetEnum((char *)"Input Type", this->m_inputType);
	stream->GetFlags((char *)"Flags", flags);
	this->m_bIncludeInitialSuccess = (bool)((flags >> 2) & 1);
	this->m_bSingleShot = (bool)(flags & 1);
	this->m_bIncludeInitialFailure = (bool)((flags >> 3) & 1);
	action = (EInputAction)0x22;
	if (this->m_button == 2) {
		action = (EInputAction)0x49;
	} else if (this->m_button == 3) {
		action = (EInputAction)0x4e;
	}
	this->m_actionInput.input_ = ((IInputManager_detail *)_7hamster_g_aSingletons[0x74])->get_input(action);
	this->m_actionInput.was_pressed_ = false;
}

// 0x1bc2c0 CLifeNode_InputWatch::StatusCheck
bool CLifeNode_InputWatch::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
  int inputType;
  bool bVar2;
  bool bVar3;
  
  inputType = this->m_inputType;
  if (inputType == 2) {
    bVar2 = ((Input_impl *)((this->m_actionInput).input_.m_pPointer))->IsPressed();
    bVar2 = !bVar2;
  }
  else if (inputType < 3) {
    bVar2 = false;
    if (inputType == 1) {
      bVar2 = ((Input_impl *)((this->m_actionInput).input_.m_pPointer))->IsPressed();
    }
  }
  else {
    bVar2 = false;
    if ((inputType == 3) && (bVar3 = ((Input_impl *)((this->m_actionInput).input_.m_pPointer))->IsPressed(), !bVar3)) {
      bVar2 = (this->m_actionInput).was_pressed_ != false;
    }
  }
  bVar3 = ((Input_impl *)((this->m_actionInput).input_.m_pPointer))->IsPressed();
  (this->m_actionInput).was_pressed_ = bVar3;
  return bVar2;
}

// 0x1bc3b8 CLifeNode_InputWatch::OnEnable
void CLifeNode_InputWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
	// bool on;
  bool bIncludeInitialSuccess;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  bIncludeInitialSuccess = this->m_bIncludeInitialSuccess;
  (this->m_stateChangeHelper).m_state = statusCheck;
  (this->m_stateChangeHelper).m_bInitialised = true;
  if (bIncludeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_bIncludeInitialFailure;
      goto LAB_001bc410;
    }
    wireToFire = eWire_Success;
    enabled = (bool)(this->m_bSingleShot ^ 1);
  }
  cVar2 = this->m_bIncludeInitialFailure;
LAB_001bc410:
  if ((cVar2 != '\0') && (!statusCheck)) {
    wireToFire = eWire_Fail;
    enabled = (bool)(this->m_bSingleShot ^ 1);
  }
  return;
}

// 0x1bc450 CLifeNode_InputWatch::OnDisable
void CLifeNode_InputWatch::OnDisable() {
  return;
}

// 0x1bc458 CLifeNode_InputWatch::OnUpdate
int CLifeNode_InputWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  bool bVar1;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  bVar1 = (this->m_stateChangeHelper).m_state;
  (this->m_stateChangeHelper).m_state = statusCheck;
  if (statusCheck != bVar1) {
    if (statusCheck) {
      wireToFire = eWire_Success;
    }
    else {
      wireToFire = eWire_Fail;
    }
    enabled = (bool)(this->m_bSingleShot ^ 1);
  }
  return 1;
}

