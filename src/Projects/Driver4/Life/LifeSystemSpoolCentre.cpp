// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/LifeSystemSpoolCentre.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeSystemSpoolCentre.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x18d558 CLifeSystemSpoolCentre::~CLifeSystemSpoolCentre
CLifeSystemSpoolCentre::~CLifeSystemSpoolCentre() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SpoolCentre *piObject;
  void_hamster__SHamsterDelete aSStack_30 [16];
  
  ((SpoolCentre *)(this->m_pSpoolCentre))->Release();
  aSStack_30[0] = void_hamster__SHamsterDelete();
  (aSStack_30)->operator()(this->m_pSpoolCentre);
  return;
}

// 0x18d5b0 CLifeSystemSpoolCentre::Initialise
struct CLifeSystemSpoolCentre *CLifeSystemSpoolCentre::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  SpoolCentre *pSVar1;
  
  pSVar1 = (SpoolCentre *)(hamster__CreateObject(ESingletonType_SpoolCentre));
  hamster__GetFactoryName(ESingletonType_SpoolCentre);
  this->m_pSpoolCentre = pSVar1;
  return this;
}

// 0x18d5f8 CLifeSystemSpoolCentre::SetInitialSpoolCentre
void CLifeSystemSpoolCentre::SetInitialSpoolCentre(MAv4ref pos) {
	// PS2 asm: MAv2 {pos.x, pos.z} passed to SpoolCentre::Initialise(0.0f, 1e20f, 63.0f, true)
	MAv2 result;
	result.m_Vector.v[0] = AP_F4(pos.m_Vector)[0];
	result.m_Vector.v[1] = AP_F4(pos.m_Vector)[2];
	this->m_pSpoolCentre->Initialise(result, 0.0f, 1e20f, 63.0f, true);
}

// 0x18d668 CLifeSystemSpoolCentre::SetPlayerSpoolCentre
void CLifeSystemSpoolCentre::SetPlayerSpoolCentre(struct IGetPosition *piGetPosition) {
	// PS2 asm: null -> m_pCentre = null; else MAv2 {x, z} of piGetPosition->GetPosition() -> SetSpoolCentre, m_pCentre = piGetPosition
	if (piGetPosition == nullptr) {
		this->m_pCentre = nullptr;
	} else {
		MAv4 pos = piGetPosition->GetPosition();
		MAv2 result;
		result.m_Vector.v[0] = AP_F4(pos.m_Vector)[0];
		result.m_Vector.v[1] = AP_F4(pos.m_Vector)[2];
		this->m_pSpoolCentre->SetSpoolCentre(result);
		this->m_pCentre = piGetPosition;
	}
}

// 0x18d6f8 CLifeSystemSpoolCentre::Step
void CLifeSystemSpoolCentre::Step() {
	// PS2 asm: if m_pCentre, SetSpoolCentre of {GetPosition().x, GetPosition().z}
	if (this->m_pCentre != nullptr) {
		MAv4 pos = this->m_pCentre->GetPosition();
		MAv2 result;
		result.m_Vector.v[0] = AP_F4(pos.m_Vector)[0];
		result.m_Vector.v[1] = AP_F4(pos.m_Vector)[2];
		this->m_pSpoolCentre->SetSpoolCentre(result);
	}
}

// 0x18d778 CLifeSystemSpoolCentre::SetSpoolCentre
void CLifeSystemSpoolCentre::SetSpoolCentre(float x, float z) {
	MAv2 result;
	result.m_Vector.v[0] = x;
	result.m_Vector.v[1] = z;
	this->m_pSpoolCentre->SetSpoolCentre(result);
}

