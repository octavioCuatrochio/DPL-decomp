// STATUS: PORTED untested: 0x2cbe08(PS2 crashes on every input: virtual Initialise on the CreateObject result; reviewed against asm)
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CTankBehaviour_InputMap.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CTankBehaviour_InputMap.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2cb500 CTankBehaviour_InputMap::Step
void CTankBehaviour_InputMap::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct STankManipulationPacket pkt;
  IVehicleBehaviour_InputMap *pIVar1;
  IInputMap *pIVar3;
  IVehicle *pIVar5;
  bool bVar7;
  STankManipulationPacket pkt;
  
                    /* end of inlined section */
  pIVar1 = (this->m_piBase).m_pPointer;
  (pIVar1)->Step();
  pkt.rotateturret = 0.0f;
  pkt.liftgun = 0.0f;
  pkt.fire = false;
  pIVar3 = (this->m_piInputMap).m_pPointer;
  pkt.rotateturret =
       (pIVar3)->GetValue(EInputAction_Vehicle_Tank_RotateTurret);
  pIVar3 = (this->m_piInputMap).m_pPointer;
  pkt.liftgun = (pIVar3)->GetValue(EInputAction_Vehicle_Tank_LiftGun);
  if ((*(char *)&((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->m_current.sController.bInvertY) == '\0') {
    pIVar3 = (this->m_piInputMap).m_pPointer;
  }
  else {
    pkt.liftgun = -pkt.liftgun;
    pIVar3 = (this->m_piInputMap).m_pPointer;
  }
  bVar7 = (pIVar3)->IsPressed(EInputAction_Vehicle_Tank_Fire);
  if (bVar7) {
    pkt.fire = this->m_fire == false;
  }
  else {
    pkt.fire = false;
  }
  pIVar3 = (this->m_piInputMap).m_pPointer;
  bVar7 = (pIVar3)->IsPressed(EInputAction_Vehicle_Tank_Fire);
  this->m_fire = bVar7;
  pIVar5 = (this->m_piVehicle).m_pPointer;
  (pIVar5)->SendTankManipulationPacket(pkt);
  return;
}

// 0x2cbd98 CTankBehaviour_InputMap::~CTankBehaviour_InputMap
CTankBehaviour_InputMap::~CTankBehaviour_InputMap() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
  IVehicleBehaviour_InputMap *pPointer;
  void_hamster__SHamsterDelete d;

  pPointer = (this->m_piBase).m_pPointer;
  if (pPointer != nullptr) {
    d = void_hamster__SHamsterDelete();
    (&d)->operator()(pPointer);
    (this->m_piBase).m_pPointer = nullptr;
  }

  return;
}

// 0x2cbe08 CTankBehaviour_InputMap::Initialise
void CTankBehaviour_InputMap::Initialise(CVehicleManipulator piVehicle, struct CAutoPtr_const_IInputMap_int_ piInputMap) {
	// PS2: keep the vehicle, create the base behaviour (factory object), initialise it with the same
	// vehicle and input map (virtual), then keep the input map and clear m_fire
	this->m_piVehicle.m_pPointer = piVehicle.m_pPointer;
	IVehicleBehaviour_InputMap *pIVar1 = (IVehicleBehaviour_InputMap *)hamster__CreateObject(EFactoryType_VehicleBehaviour_InputMap);
	hamster__GetFactoryName(EFactoryType_VehicleBehaviour_InputMap);
	this->m_piBase.m_pPointer = pIVar1;
	pIVar1->Initialise(piVehicle, piInputMap);
	this->m_piInputMap.m_pPointer = piInputMap.m_pPointer;
	this->m_fire = false;
}

