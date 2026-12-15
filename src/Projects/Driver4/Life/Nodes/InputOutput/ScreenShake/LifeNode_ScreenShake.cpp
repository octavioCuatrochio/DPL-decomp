// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/ScreenShake/LifeNode_ScreenShake.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/ScreenShake/LifeNode_ScreenShake.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c1348 CLifeNode_ScreenShake::OnInitialise
void CLifeNode_ScreenShake::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
	// struct CAutoPtr_ILifeActor_int_ prop;
	// struct ILifeActor *p;
	CLifePropertyStream *stream = propertiesStream.m_pPointer;
	this->m_lifeActor_targetPropPtr.m_pPointer = nullptr;
	int flags = 0;
	stream->GetFlags((char *)"Flags", flags);
	CAutoPtr_ILifeActor_int_ prop = {};   // null: GetActor-style out-params leave it unwritten on a miss
	prop.m_pPointer = nullptr;
	bool bVar1 = stream->GetActor((char *)"Prop", prop);
	if (bVar1) {
		this->m_usingActor = true;
		this->m_lifeActor_targetPropPtr.m_pPointer = (ILifeActor_Prop *)prop.m_pPointer;
	}
	else {
		this->m_lifeActor_targetPropPtr.m_pPointer = nullptr;
		this->m_usingActor = false;
	}
	stream->GetScalar((char *)"Strength", this->m_strength);
	stream->GetScalar((char *)"Duration", this->m_duration);
}

// 0x1c1430 CLifeNode_ScreenShake::~CLifeNode_ScreenShake
CLifeNode_ScreenShake::~CLifeNode_ScreenShake() {

  this->OnDisable();

  return;
}

// 0x1c1478 CLifeNode_ScreenShake::OnEnable
void CLifeNode_ScreenShake::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 psoition;
  ILifeActor_Prop *pIVar1;
  GameCamera *pGVar3;
  MAv4 psoition;

  wireToFire = eWire_Success;
  pGVar3 = GameCamera::GetInstance();
  if (pGVar3 == nullptr) {
    enabled = false;
  }
  else if (this->m_usingActor == false) {
    pGVar3 = GameCamera::GetInstance();
    pGVar3->ExplosionNodeEffect((MAv4 *)0x0, this->m_strength, this->m_duration, true);
    enabled = false;
  }
  else {
    pIVar1 = (this->m_lifeActor_targetPropPtr).m_pPointer;
    psoition = pIVar1->GetPosition();
    pGVar3 = GameCamera::GetInstance();
    pGVar3->ExplosionNodeEffect(&psoition, this->m_strength, this->m_duration, true);
    enabled = false;
  }
}

// 0x1c1528 CLifeNode_ScreenShake::OnDisable
void CLifeNode_ScreenShake::OnDisable() {
  return;
}

// 0x1c1530 CLifeNode_ScreenShake::OnUpdate
int CLifeNode_ScreenShake::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 1;
}
