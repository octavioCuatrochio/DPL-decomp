// STATUS: PARTIAL Test 0x1a8038: 39/40 trials match; 1 trial (trial 0 of --func run) port crash 11 where PS2 returns normally, suspected wild interface pointer in the random input (tester gap, not confirmed). Other 5 functions PASS (OnEnable only 11 non-skipped trials)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/AreaWatchNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/AreaWatchNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a7f68 CAreaWatchNode::OnUpdate
int CAreaWatchNode::OnUpdate() {
  bool bVar1;
  EState__224_10766 EVar2;
  WireCollection *this_00;
  
  if (this->m_eState != EState__224_10766__EState_Invalid) {
    if (this->m_nSleep == 0) {
      if ((this->m_eState != EState_Inactive) && (bVar1 = this->Test(), bVar1 == (this->m_eState == EState_WaitingToEnter))) {
        this_00 = &this->m_wires;
        if (bVar1) {
          this_00->NotifySuccess();
          this_00->NodeSpecificEnable();
          EVar2 = EState_WaitingToLeave;
        }
        else {
          this_00->NotifyFailure();
          this_00->NodeSpecificDisable();
          EVar2 = EState_WaitingToEnter;
        }
        this->m_eState = EVar2;
        if (this->m_bSingleShot != false) {
          (this)->Disable();
        }
      }
    }
    else {
      this->m_nSleep = this->m_nSleep + -1;
    }
  }
  return 1;
}

// 0x1a8038 CAreaWatchNode::Test
bool CAreaWatchNode::Test() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IGetPosition__int_ piGetPosition;
	// struct MAv4 pos;
	// float dist;
	// struct QueryGameInterface_IGetPosition_ *result;
	// PS2 asm order: zone QueryInterface(12), actor QueryInterface(5), actor GetPosition(), zone GetDistanceFrom(pos).
	// The actor's IQueryActorInterface result is the subobject of QueryGameInterface<IGetPosition> (asm: result - 4).
	IQueryActorInterface *pZone = this->m_piZone.m_pPointer->QueryInterface(EActorInterface_Zone).m_pPointer;
	IQueryActorInterface *pActor = this->m_piActor.m_pPointer->QueryInterface(EActorInterface_GetPosition).m_pPointer;
	QueryGameInterface_IGetPosition_ *pGetPos = (pActor == nullptr) ? nullptr : static_cast<QueryGameInterface_IGetPosition_ *>(pActor);
	MAv4 pos = pGetPos->GetPosition();
	float fDist = static_cast<IZone *>(pZone)->GetDistanceFrom(pos);
	bool bResult = true;
	if (fDist <= 0.0f) {
		this->m_nSleep = 0;
	}
	else {
		// PS2 FPU: cvt.w.s truncates toward zero; capped at 0x78
		this->m_nSleep = (int)fDist;
		if (0x78 < (int)fDist) {
			this->m_nSleep = 0x78;
		}
		bResult = false;
	}
	return bResult;
}

// 0x1a8160 CAreaWatchNode::OnInitialise
void CAreaWatchNode::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ piStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
  int iVar1;
  
  this->m_bSingleShot = false;
  this->m_bInitFail = false;
  this->m_eState = (EState__224_10766)(EState__224_10766__EState_Invalid);
  this->m_bInitSuccess = true;
  ((CLifePropertyStream *)(piStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wires);
  ((CLifePropertyStream *)(piStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Volume", this->m_piZone);
  ((CLifePropertyStream *)(piStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Actor", this->m_piActor);
  ((CLifePropertyStream *)(piStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", this->m_nFlags);
  iVar1 = this->m_nFlags;
  this->m_eState = EState_Inactive;
  this->m_bInitSuccess = (bool)((byte)(iVar1 >> 2) & 1);
  this->m_bInitFail = (bool)((byte)(iVar1 >> 3) & 1);
  this->m_bSingleShot = (bool)((byte)iVar1 & 1);
  return;
}

// 0x1a8220 CAreaWatchNode::OnEnable
void CAreaWatchNode::OnEnable() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bInside;
  bool bInside;
  EState__224_10766 EVar2;
  
  if (this->m_eState != EState__224_10766__EState_Invalid) {
    bInside = this->Test();
    EVar2 = EState_WaitingToEnter;
    if (bInside) {
      EVar2 = EState_WaitingToLeave;
    }
    this->m_eState = EVar2;
    if (bInside) {
      if (this->m_bInitSuccess != false) {
        ((WireCollection *)(&this->m_wires))->NotifySuccess();
        ((WireCollection *)(&this->m_wires))->NodeSpecificEnable();
      }
    }
    else if (this->m_bInitFail != false) {
      ((WireCollection *)(&this->m_wires))->NotifyFailure();
      ((WireCollection *)(&this->m_wires))->NodeSpecificDisable();
    }
  }
  return;
}

// 0x1a82b0 CAreaWatchNode::OnDisable
void CAreaWatchNode::OnDisable() {
  if (this->m_eState != EState__224_10766__EState_Invalid) {
    this->m_eState = EState_Inactive;
  }
  return;
}

// 0x3a4d60 CAreaWatchNode::~CAreaWatchNode
CAreaWatchNode::~CAreaWatchNode() {


  return;
}

