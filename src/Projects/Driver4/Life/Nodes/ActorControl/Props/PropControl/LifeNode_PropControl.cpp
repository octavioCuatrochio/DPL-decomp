// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/Props/PropControl/LifeNode_PropControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/Props/PropControl/LifeNode_PropControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x1c73b0 CLifeNode_PropControl::OnInitialise
void CLifeNode_PropControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// PS2: impact force and impact direction are cleared first, then the properties are read in order
	this->m_impactForce = 0.0f;
	AP_SET4(this->m_impactDirection.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Prop", this->m_pPropActor);
	((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", this->m_activity);
	((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetVector4((char *)"Impact Direction Vector", this->m_impactDirection);
	((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Impact Force", this->m_impactForce);
}

// 0x1c7458 CLifeNode_PropControl::OnEnable
void CLifeNode_PropControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// PS2: if the node is not enabled, scale the impact direction by the force (VU0 multiply), store it,
	// and smash the prop actor with it
	if (!this->IsEnabled()) {
		enabled = false;
		wireToFire = eWire_Success;
		float impactForce = this->m_impactForce;
		MAv4 impactDirection;
		float *src = AP_F4(this->m_impactDirection.m_Vector);
		float *dst = AP_F4(impactDirection.m_Vector);
		for (int lane = 0; lane < 4; lane++) {
			dst[lane] = vu0_mul(src[lane], impactForce);
		}
		AP_SET4(this->m_impactDirection.m_Vector, dst[0], dst[1], dst[2], dst[3]);
		((CLifeActor_WorldProp *)(this->m_pPropActor.m_pPointer))->SmashProp(impactDirection, impactForce);
	}
}

// 0x1c74d8 CLifeNode_PropControl::OnDisable
void CLifeNode_PropControl::OnDisable() {
  return;
}

// 0x1c74e0 CLifeNode_PropControl::OnUpdate
int CLifeNode_PropControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

