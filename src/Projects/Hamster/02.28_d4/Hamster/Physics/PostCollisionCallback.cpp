// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Hamster/02.28_d4/Hamster/Physics/PostCollisionCallback.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Physics/PostCollisionCallback.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c21e0 PostCollisionCallbackHandler
void PostCollisionCallbackHandler(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, PHv3 *impulse) {
	// locals in the PS2 build (incl. inlined callees):
	// PHint ud1;
	// PHint ud2;
	// struct PHcollisionFrameObject temp;
  if (object != nullptr) {
    IPostCollisionCallbackHandle *handle = (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData(object);
    if (handle != nullptr) {
      handle->HandleObject().m_pPointer->PostCollisionCallBack(object, collidedObject, collisionFrameInfo, impulse);
    }
  }
  if (collidedObject != nullptr) {
    IPostCollisionCallbackHandle *handle = (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData(collidedObject);
    if (handle != nullptr) {
      // the callback sees the frame with its two objects swapped; swapped back afterwards
      PHcollisionFrameObject swapTemp;
      swapTemp = collisionFrameInfo->object[0];
      collisionFrameInfo->object[0] = collisionFrameInfo->object[1];
      collisionFrameInfo->object[1] = swapTemp;
      handle->HandleObject().m_pPointer->PostCollisionCallBack(collidedObject, object, collisionFrameInfo, impulse);
      swapTemp = collisionFrameInfo->object[0];
      collisionFrameInfo->object[0] = collisionFrameInfo->object[1];
      collisionFrameInfo->object[1] = swapTemp;
    }
  }
}

