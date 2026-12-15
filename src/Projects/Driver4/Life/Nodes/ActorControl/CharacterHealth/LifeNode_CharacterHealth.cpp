// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/CharacterHealth/LifeNode_CharacterHealth.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/CharacterHealth/LifeNode_CharacterHealth.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c7040 CLifeNode_CharacterHealth::SetHealth
void CLifeNode_CharacterHealth::SetHealth() {
	CLifeActor_Character *actor = this->m_pActor.m_pPointer;
	if (actor != nullptr) {
		ILifeInstance_Character *instance = actor->m_piCharacterInstance.m_pPointer;
		if (instance != nullptr) {
			switch (this->m_activity) {
			case 1:
				instance->setHealth(actor->health() + this->m_value);
				break;
			case 2:
				instance->setHealth(actor->health() - this->m_value);
				break;
			case 3:
				instance->setHealth(this->m_value);
				break;
			case 4:
				instance->SetArmour(this->m_value);
				break;
			default:
				break;
			}
		}
	}
}

// 0x1c7290 CLifeNode_CharacterHealth::OnInitialise
void CLifeNode_CharacterHealth::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ pActor;
	// struct ILifeActor *p;
  CAutoPtr_ILifeActor_int_ pActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  
  this->m_pActor.m_pPointer = 0;
  pActor.m_pPointer = nullptr;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Character", pActor);
  this->m_pActor.m_pPointer = static_cast<CLifeActor_Character *>(pActor.m_pPointer);
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Value", *(((float *)&this->m_value)));
  return;
}

// 0x1c7308 CLifeNode_CharacterHealth::OnEnable
void CLifeNode_CharacterHealth::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  this->SetHealth();
  enabled = false;
  wireToFire = eWire_Success;
  return;
}

// 0x1c7340 CLifeNode_CharacterHealth::OnDisable
void CLifeNode_CharacterHealth::OnDisable() {
  return;
}

// 0x1c7348 CLifeNode_CharacterHealth::OnUpdate
int CLifeNode_CharacterHealth::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 1;
}

