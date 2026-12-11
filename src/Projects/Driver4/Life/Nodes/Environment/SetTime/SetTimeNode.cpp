// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/SetTime/SetTimeNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/SetTime/SetTimeNode.cpp
#include "dpl.h"

// 0x1c9a78 Life::Node::Environment::SetTimeNode::Class::~Class
Life__Node__Environment__SetTimeNode__Class::~Life__Node__Environment__SetTimeNode__Class() {
	// empty in original: the compiler destroys m_wires (one WireCollection::~WireCollection call), then
	// calls BaseLifeNode::~BaseLifeNode and deletes `this` when (__in_chrg & 1).
}

// 0x1c9ac8 Life::Node::Environment::SetTimeNode::Class::OnInitialise
void Life__Node__Environment__SetTimeNode__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	if (lifePropertyStreamPtr.m_pPointer->GetWireCollection((char *)"pWireCollection", this->m_wires)) {
		if (!lifePropertyStreamPtr.m_pPointer->GetInteger((char *)"Hours", this->m_hours)) {
			this->m_hours = 0;
		}
		if (!lifePropertyStreamPtr.m_pPointer->GetInteger((char *)"Minutes", this->m_mins)) {
			this->m_mins = 0;
		}
	}
}

// 0x1c9b48 Life::Node::Environment::SetTimeNode::Class::OnEnable
void Life__Node__Environment__SetTimeNode__Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	wireToFire = eWire_Success;
	enabled = false;
	struct CLifeEnvironment *environment = (struct CLifeEnvironment *)_7hamster_g_aSingletons[0xaf];
	environment->SetLifeTime((float)this->m_hours * 3600.0f + (float)this->m_mins * 60.0f);
}

// 0x1c9ba0 Life::Node::Environment::SetTimeNode::Class::OnDisable
void Life__Node__Environment__SetTimeNode__Class::OnDisable() {
	this->IsEnabled();
}

// 0x1c9bc8 Life::Node::Environment::SetTimeNode::Class::OnUpdate
int Life__Node__Environment__SetTimeNode__Class::OnUpdate() {
	return 1;
}
