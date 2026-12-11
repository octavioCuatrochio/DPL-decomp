// STATUS: PORTED untested: 0x3b65c0(PS2 hangs/crashes on random inputs; reviewed vs asm twice) 0x3b6698(PS2 null-deref on all trials; trivial, reviewed)
// bucket: auto   PS2 file: Projects/Driver4/Simulation/Vehicle/CPlayerVehicleBehaviour.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Vehicle/CPlayerVehicleBehaviour.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b6548 CPlayerVehicleBehaviour::~CPlayerVehicleBehaviour
CPlayerVehicleBehaviour::~CPlayerVehicleBehaviour() {
	void_hamster__SHamsterDelete d0;
	d0(m_piBehaviour.m_pPointer);
	void_hamster__SHamsterDelete d1;
	d1(m_piInputMap.m_pPointer);
	// deleting-destructor flag handled by C++ delete
}

// 0x3b65c0 CPlayerVehicleBehaviour::Initialise
void CPlayerVehicleBehaviour::Initialise(CVehicleManipulator piVehicle, struct CAutoPtr_const_CCharacter_int_ characterPtr, GAMEPAD_ID ePadIndex) {
	CVehicleSpecification *piSpecification = piVehicle.m_pPointer->GetSpecification().m_pPointer;
	IRegisterInputMap *inputMap = static_cast<IRegisterInputMap *>(m_piInputMap.m_pPointer);
	inputMap->Initialise(ePadIndex, piSpecification->GetDefaultInputMapType());
	EFactoryType vbt = piSpecification->GetVehicleBehaviourType();
	IVehicleBehaviour_InputMap *behaviour = (IVehicleBehaviour_InputMap *)hamster__CreateObject(vbt);
	hamster__GetFactoryName(vbt);
	m_piBehaviour.m_pPointer = behaviour;
	behaviour->Initialise(piVehicle, CAutoPtr_const_IInputMap_int_{m_piInputMap.m_pPointer});
}

// 0x3b6698 CPlayerVehicleBehaviour::Step
void CPlayerVehicleBehaviour::Step() {
  IInputMap *pIVar1;
  IVehicleBehaviour_InputMap *pIVar3;
  
  pIVar1 = (this->m_piInputMap).m_pPointer;
  (pIVar1)->Step();
  pIVar3 = (this->m_piBehaviour).m_pPointer;
  (pIVar3)->Step();
  return;
}

