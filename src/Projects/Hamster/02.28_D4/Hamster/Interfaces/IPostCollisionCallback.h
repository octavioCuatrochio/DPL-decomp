// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Interfaces/IPostCollisionCallback.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Interfaces/IPostCollisionCallback.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b98a0 IPostCollisionCallbackHandle::postCollisionCallbackHandleVehicleCallbackHandlePtr
struct sVehicleCallbackHandle *IPostCollisionCallbackHandle::postCollisionCallbackHandleVehicleCallbackHandlePtr() {
  return nullptr;
}

// 0x3b98a8 IPostCollisionCallbackHandle::postCollisionCallbackHandleVehicleAutoPtr
struct CAutoPtr_IVehicle_int_ IPostCollisionCallbackHandle::postCollisionCallbackHandleVehicleAutoPtr() {
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((IVehicle *)0x0)};
}

