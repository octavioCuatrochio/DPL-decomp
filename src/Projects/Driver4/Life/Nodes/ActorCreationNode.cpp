// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorCreationNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorCreationNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a7d00 CActorCreationNode::OnInitialise
void CActorCreationNode::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ piStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	int nActivate = 0;
	int nFlags = 0;
	struct CAutoPtr_ILifeActor_int_ piActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
	piActor.m_pPointer = nullptr;
	this->m_eState = EState__222_10480__EState_Invalid;
	CLifePropertyStream *stream = piStream.m_pPointer;
	if (stream->GetWireCollection((char *)"pWireCollection", this->m_wires)) {
		if (stream->GetActor((char *)"Actor", piActor)) {
			this->m_piActor.m_pPointer = piActor.m_pPointer;
			if (!stream->GetEnum((char *)"Activity", nActivate)) {
				nActivate = 1;
			}
			if (!stream->GetFlags((char *)"Flags", nFlags)) {
				nFlags = 0;
			}
			EState__222_10480 state = EState_NotUsed;
			if ((nFlags & 2U) != 0) {
				state = EState_Reusable;
			}
			this->m_bActivate = (nActivate == 1);
			this->m_eState = state;
		}
	}
}

// 0x1a7dd0 CActorCreationNode::OnEnable
void CActorCreationNode::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	if (this->m_eState != EState__222_10480__EState_Invalid && !this->IsEnabled()) {
		ILifeActor *actor = this->m_piActor.m_pPointer;
		if (this->m_bActivate == false) {
			actor->Delete();
			if (this->m_eState == EState_NotUsed) {
				this->m_eState = EState_Used;
			}
			enabled = false;
			wireToFire = eWire_Success;
		} else if (actor->Create()) {
			enabled = false;
			wireToFire = eWire_Success;
			if (this->m_eState == EState_NotUsed) {
				this->m_eState = EState_Used;
			}
		}
	}
}

// 0x1a7ea8 CActorCreationNode::OnDisable
void CActorCreationNode::OnDisable() {
  return;
}

// 0x1a7eb0 CActorCreationNode::OnUpdate
int CActorCreationNode::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	if (this->m_eState != EState__222_10480__EState_Invalid && this->m_eState != EState_Used && this->m_bActivate != false
	    && this->m_piActor.m_pPointer->Create()) {
		if (this->m_eState == EState_NotUsed) {
			this->m_eState = EState_Used;
		}
		enabled = false;
		wireToFire = eWire_Success;
	}
	return 1;
}

// 0x3a4cd0 CActorCreationNode::~CActorCreationNode
CActorCreationNode::~CActorCreationNode() {


  return;
}

