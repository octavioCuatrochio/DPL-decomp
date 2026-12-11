// STATUS: PORTED note: OnEnable/OnUpdate crash natively on 1 trial each: virtual call through a mocked QueryInterface result with a garbage vtable; matches asm
// bucket: manual   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Prop/LifeNode_PropWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Prop/LifeNode_PropWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c3248 CLifeNode_PropWatch::CheckStatus
bool CLifeNode_PropWatch::CheckStatus() {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
	// struct ILifeActor *p;
	// asm: the virtual slots it calls (8-byte entries at 0x60/0x64 and 0x68/0x6c = vtable[12] and vtable[13]
	// of the Prop actor family) are IsSmashed() and IsDestroyed(). The object is always a prop actor.
	// condition 1: !IsSmashed() && !IsDestroyed(); 2: IsSmashed(); 3: IsDestroyed(); otherwise false.
	int condition = this->m_condition;
	ILifeActor_Prop *pProp = (ILifeActor_Prop *)this->m_pPropActor.m_pPointer;
	if (condition == 2) {
		return pProp->IsSmashed();
	}
	if (condition < 3) {
		if (condition != 1) {
			return false;
		}
		if (pProp->IsSmashed()) {
			return false;
		}
		return !pProp->IsDestroyed();
	}
	if (condition != 3) {
		return false;
	}
	return pProp->IsDestroyed();
}

// 0x1c3360 CLifeNode_PropWatch::OnInitialise
void CLifeNode_PropWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
	CLifePropertyStream *stream = propertiesStream.m_pPointer;
	this->m_pPropActor.m_pPointer = nullptr;
	int flags = 0;
	stream->GetActor((char *)"Prop", this->m_pPropActor);
	stream->GetEnum((char *)"Condition", this->m_condition);
	stream->GetFlags((char *)"Flags", flags);
	this->m_bIIS = ((flags >> 2) & 1) != 0;
	this->m_bSingleShot = (flags & 1) != 0;
	this->m_bIIF = ((flags >> 3) & 1) != 0;
}

// 0x1c33f8 CLifeNode_PropWatch::OnEnable
void CLifeNode_PropWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
	// bool on;
	bool checkStatus = this->CheckStatus();
	(this->m_stateChanger).m_state = checkStatus;
	(this->m_stateChanger).m_bInitialised = true;
	if (checkStatus) {
		if (this->m_bIIS) {
			wireToFire = eWire_Success;
			if (this->m_bSingleShot) {
				enabled = false;
			}
		}
	}
	else if (this->m_bIIF) {
		enabled = false;
		wireToFire = eWire_Fail;
		if (this->m_bSingleShot) {
			enabled = false;
		}
	}
}

// 0x1c3490 CLifeNode_PropWatch::OnDisable
void CLifeNode_PropWatch::OnDisable() {
	return;
}

// 0x1c3498 CLifeNode_PropWatch::OnUpdate
int CLifeNode_PropWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	bool checkStatus = this->CheckStatus();
	bool bOld = (this->m_stateChanger).m_state;
	(this->m_stateChanger).m_state = checkStatus;
	if (checkStatus != bOld) {
		if (checkStatus) {
			wireToFire = eWire_Success;
		}
		else {
			wireToFire = eWire_Fail;
		}
		if (this->m_bSingleShot) {
			enabled = false;
		}
	}
	return 0x78;
}
