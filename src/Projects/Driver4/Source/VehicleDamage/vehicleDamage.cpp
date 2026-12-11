// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Source/VehicleDamage/vehicleDamage.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Source/VehicleDamage/vehicleDamage.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x28aae0 vehicleDamage::DamageVehicle
void vehicleDamage__DamageVehicle(struct CAutoPtr_IVehicle_int_ pVehicle, ePartSubType part, MAreal damageLevel) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 partIndex;
	// int32 dpid;
	// uint index;
	// struct CAutoPtr_const_IVehicleSpecification_int_ piSpec;
	// struct sPanelDamage damageMessage;
	// int32 idpid;
	// float fdamage1;
	// float fdamage2;
  CAutoPtr_const_IVehicleSpecification_int_ CVar1;
  int32 iVar2;
  sPanelDamage damageMessage;
  
  CVar1 = ((pVehicle.m_pPointer))->GetSpecification();
  iVar2 = ((CVehicleSpecification *)((CVehicleSpecification *)CVar1.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, part);
  CVar1 = ((pVehicle.m_pPointer))->GetSpecification();
  if (((CVar1.m_pPointer)->m_pNewParts[(CVar1.m_pPointer)->m_DamagePartLUT[iVar2]].m_PartFlags & 1) != 0) {
    damageMessage.data.state = eNormal;
    damageMessage.data.suppressfragmentcreation = false;
    damageMessage.msgid = eMsgPanelDamage;
    damageMessage.dpid = iVar2;
    damageMessage.data.damage[0] = damageLevel;
    damageMessage.data.damage[1] = damageLevel;
    ((pVehicle.m_pPointer))->SendVehicleMessage(*((IVehicleMessage *)&damageMessage));
  }
  return;
}

