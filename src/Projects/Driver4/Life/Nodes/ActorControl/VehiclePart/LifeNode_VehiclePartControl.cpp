// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/VehiclePart/LifeNode_VehiclePartControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/VehiclePart/LifeNode_VehiclePartControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c8740 CLifeNode_VehiclePartControl::OnInitialise
void CLifeNode_VehiclePartControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ actor;
	// int part;
	// struct ILifeActor *p;
  CAutoPtr_ILifeActor_int_ actor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  int part;
  
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Vehicle", actor);
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Part", part);
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Time", *(((float *)&this->m_time)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Start Angle", *(((float *)&this->m_startAngle)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"End Angle", *(((float *)&this->m_endAngle)));
  if (part == 3) {
    (*(uint32_t *)&this->m_part) = 5;
  }
  else if (part < 4) {
    (*(uint32_t *)&this->m_part) = 0;
  }
  else if (part == 4) {
    (*(uint32_t *)&this->m_part) = 0x36;
  }
  else {
    (*(uint32_t *)&this->m_part) = 0;
  }
  (*(ILifeActor **)&this->m_pVehicle.m_pPointer) = actor.m_pPointer;
  return;
}

// 0x1c8828 CLifeNode_VehiclePartControl::OnEnable
void CLifeNode_VehiclePartControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	// struct sPanelFlagInstruction_eMsgPanelNoLoose_ msg;
	// struct sPanelFlagInstruction_eMsgPanelNoDetach_ msg;
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  int iVar1;
  ILifeInstance_Vehicle *pIVar2;
  bool bVar4;
  CAutoPtr_IVehicle_int_ CVar5;
  sPanelFlagInstruction_eMsgPanelNoDetach_ msg;
  
  bVar4 = (this)->IsEnabled();
  if (bVar4) {
    return;
  }
  CVar5 = ((CLifeActor_Vehicle *)((this->m_pVehicle).m_pPointer))->CLifeActor_Vehicle::IVehiclePtr();
  if (CVar5.m_pPointer == (IVehicle *)0x0) {
    *enabled__p = false;
    goto LAB_001c897c;
  }
  msg.data.panelid = this->m_part;
  if (msg.data.panelid != PST_NONE) {
    iVar1 = this->m_activity;
    if (iVar1 == 2) {
      msg.msgid = eMsgPanelNoLoose;
      msg.data.onoff = false;
      ((CVar5.m_pPointer))->SendVehicleMessage(*((IVehicleMessage *)&msg));
      *enabled__p = false;
      goto LAB_001c897c;
    }
    if (iVar1 < 3) {
      if (iVar1 == 1) {
        pIVar2 = (((this->m_pVehicle).m_pPointer)->m_piVehicleInstance).m_pPointer;
        (pIVar2)->AnimateVehiclePart(msg.data.panelid, this->m_time, this->m_startAngle, this->m_endAngle);
        if (this->m_part == PST_BLDOOR) {
          pIVar2 = (((this->m_pVehicle).m_pPointer)->m_piVehicleInstance).m_pPointer;
          (pIVar2)->AnimateVehiclePart(PST_BRDOOR, this->m_time, this->m_startAngle, this->m_endAngle);
          *enabled__p = false;
        }
        else {
          *enabled__p = false;
        }
      }
      else {
        *enabled__p = false;
      }
      goto LAB_001c897c;
    }
    if (iVar1 != 3) {
      *enabled__p = false;
      goto LAB_001c897c;
    }
    msg.msgid = eMsgPanelNoDetach;
    msg.data.onoff = false;
    ((CVar5.m_pPointer))->SendVehicleMessage(*((IVehicleMessage *)&msg));
  }
  *enabled__p = false;
LAB_001c897c:
  *wireToFire__p = eWire_Success;
  return;
}

// 0x1c89d8 CLifeNode_VehiclePartControl::OnDisable
void CLifeNode_VehiclePartControl::OnDisable() {
  return;
}

// 0x1c89e0 CLifeNode_VehiclePartControl::OnUpdate
int CLifeNode_VehiclePartControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 1;
}

