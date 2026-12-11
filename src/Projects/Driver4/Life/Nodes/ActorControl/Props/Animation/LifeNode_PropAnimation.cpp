// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/Props/Animation/LifeNode_PropAnimation.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/Props/Animation/LifeNode_PropAnimation.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c76c0 CLifeNode_PropAnimation::OnEnable
void CLifeNode_PropAnimation::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ILifeActor *p;
	if (this->IsEnabled()) {
		return;
	}
	if (this->m_pActor.m_pPointer->hamsterFactoryType() != EFactoryType_LifeActor_WorldProp) {
		if (this->m_pActor.m_pPointer->hamsterFactoryType() != EFactoryType_LifeActor_Prop) {
			return;
		}
	}
	ILifeActor_Prop *p = static_cast<ILifeActor_Prop *>(this->m_pActor.m_pPointer);
	if (this->m_activity == 1) {
		p->AnimateProp(this->m_speed, this->m_direction == 1);
	} else {
		p->StopAnimation();
		enabled = false;
		wireToFire = eWire_Success;
	}
}

// 0x1c77f8 CLifeNode_PropAnimation::OnInitialise
void CLifeNode_PropAnimation::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Actor", *(((CAutoPtr_ILifeActor_int_ *)&this->m_pActor)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Direction", *(((int *)&this->m_direction)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Speed", *(((float *)&this->m_speed)));
  return;
}

// 0x1c7878 CLifeNode_PropAnimation::OnDisable
void CLifeNode_PropAnimation::OnDisable() {
  return;
}

// 0x1c7880 CLifeNode_PropAnimation::OnUpdate
int CLifeNode_PropAnimation::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ILifeActor *p;
	CLifeActor_Prop *p = static_cast<CLifeActor_Prop *>(this->m_pActor.m_pPointer);
	if (!p->IsAnimating()) {
		enabled = false;
		wireToFire = eWire_Success;
	}
	return 0x78;
}

