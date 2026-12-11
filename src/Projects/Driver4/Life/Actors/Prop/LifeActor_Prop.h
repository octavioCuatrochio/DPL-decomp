// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/Prop/LifeActor_Prop.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Prop/LifeActor_Prop.h
#include "dpl.h"

// 0x3a1f90 CLifeActor_Prop::CLifeActor_Prop
CLifeActor_Prop::CLifeActor_Prop() {
	m_propHandle.m_runtime_prop = nullptr;
	m_propHandle.m_issue_number = 0;
	m_animPropHandle.m_anim_prop = nullptr;
	m_animPropHandle.m_issue_number = 0;
}

// 0x3a1fd8 CLifeActor_Prop::GetUID
uint64 CLifeActor_Prop::GetUID() {
	return m_uid;
}

// 0x3a1fe0 CLifeActor_Prop::hamsterFactoryType
EFactoryType CLifeActor_Prop::hamsterFactoryType() {
	return EFactoryType_LifeActor_Prop;
}
