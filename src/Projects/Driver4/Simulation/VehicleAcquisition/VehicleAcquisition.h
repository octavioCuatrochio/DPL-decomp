// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Simulation/VehicleAcquisition/VehicleAcquisition.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/VehicleAcquisition/VehicleAcquisition.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b6da8 VehicleAcquisitionClass::~VehicleAcquisitionClass
VehicleAcquisitionClass::~VehicleAcquisitionClass() {

  return;
}

// 0x3b6dd8 VehicleAcquisitionClass::acquirableVehicleManagerMaximumHeight
float VehicleAcquisitionClass::acquirableVehicleManagerMaximumHeight() {
  float fVar1;
  
  fVar1 = AcquirableVehicleManager__defaultMaximumHeight();
  return fVar1;
}

// 0x3b6e00 VehicleAcquisitionClass::acquirableVehicleManagerClosestVehicle
struct CAutoPtr_IVehicle_int_ VehicleAcquisitionClass::acquirableVehicleManagerClosestVehicle(struct CAutoPtr_const_ICharacter_int_ piCharacter, float maximumDistance, float maximumSpeed) {
  CAutoPtr_IVehicle_int_ CVar1;
  float maximumHeight;
  
  maximumHeight =
       (this)->acquirableVehicleManagerMaximumHeight();
  CVar1 = AcquirableVehicleManager__closestVehicle(*((AcquirableVehicleManagerInterface *)this), piCharacter, maximumDistance, maximumSpeed, maximumHeight);
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(CVar1.m_pPointer)};
}

