// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/IVehicleInternal.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/IVehicleInternal.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3cc448 sVehicleCallbackHandle::~sVehicleCallbackHandle
sVehicleCallbackHandle::~sVehicleCallbackHandle() {

  return;
}

// 0x3cc478 sVehicleCallbackHandle::HandleObject
struct CAutoPtr_IPostCollisionCallBack_int_ sVehicleCallbackHandle::HandleObject() {
  return CAutoPtr_IPostCollisionCallBack_int_{(decltype(CAutoPtr_IPostCollisionCallBack_int_::m_pPointer))((this->piVehicle).m_pPointer)};
}

// 0x3cc480 sVehicleCallbackHandle::postCollisionCallbackHandleVehicleCallbackHandlePtr
struct sVehicleCallbackHandle *sVehicleCallbackHandle::postCollisionCallbackHandleVehicleCallbackHandlePtr() {
  return this;
}

// 0x3cc488 sVehicleCallbackHandle::postCollisionCallbackHandleVehicleAutoPtr
struct CAutoPtr_IVehicle_int_ sVehicleCallbackHandle::postCollisionCallbackHandleVehicleAutoPtr() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IPostCollisionCallBack *p;
	// struct IVehicle *result;
  IPostCollisionCallBack *p;
  IVehicle *pIVar2;
  
  p = (this->piVehicle).m_pPointer;
  // PS2: p - 0xc bytes = the IPostCollisionCallBack sub-object of IVehicle -> IVehicle (null stays null)
  pIVar2 = (p == nullptr) ? nullptr : static_cast<IVehicle *>(p);
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(pIVar2)};
}

