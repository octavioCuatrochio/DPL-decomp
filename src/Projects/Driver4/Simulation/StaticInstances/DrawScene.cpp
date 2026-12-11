// STATUS: PARTIAL SetRoomToDraw 0x26d208 fails only for out-of-range room index (PS2 32-bit address wrap); ctor 0x26d170 1 trial differs in IFramework via SDrawHelper base ctor
// bucket: auto   PS2 file: Projects/Driver4/Simulation/StaticInstances/DrawScene.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/StaticInstances/DrawScene.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x26d040 static_inst::DrawScene::SetQuadTreeChildOrder
void static_inst__DrawScene::SetQuadTreeChildOrder() {
  unsigned int uVar1;
  unsigned int uVar2;
  float fVar3;
  float camera_forward_x;
  
  camera_forward_x = AP_F4((this->m_camera_forward).m_Vector)[0];
  if (camera_forward_x < 0.0f) {
    fVar3 = AP_F4((this->m_camera_forward).m_Vector)[2];
    if (0.0f <= fVar3) {
      this->m_child_order[0] = 1;
      if (fVar3 < -camera_forward_x) {
        this->m_child_order[2] = 0;
        this->m_child_order[1] = 3;
      }
      else {
        this->m_child_order[1] = 0;
        this->m_child_order[2] = 3;
      }
      this->m_child_order[3] = 2;
      return;
    }
    this->m_child_order[0] = 3;
    if (-fVar3 < -camera_forward_x) {
      uVar1 = 1;
      uVar2 = 2;
    }
    else {
      uVar1 = 2;
      uVar2 = 1;
    }
    this->m_child_order[1] = uVar1;
    this->m_child_order[2] = uVar2;
    this->m_child_order[3] = 0;
    return;
  }
  fVar3 = AP_F4((this->m_camera_forward).m_Vector)[2];
  if (0.0f <= fVar3) {
    this->m_child_order[0] = 0;
    if (fVar3 < camera_forward_x) {
      uVar1 = 2;
      uVar2 = 1;
    }
    else {
      uVar1 = 1;
      uVar2 = 2;
    }
    this->m_child_order[1] = uVar1;
    this->m_child_order[2] = uVar2;
    this->m_child_order[3] = 3;
    return;
  }
  this->m_child_order[0] = 2;
  if (-fVar3 < camera_forward_x) {
    this->m_child_order[1] = 0;
    this->m_child_order[2] = 3;
  }
  else {
    this->m_child_order[2] = 0;
    this->m_child_order[1] = 3;
  }
  this->m_child_order[3] = 1;
  return;
}

// 0x26d170 static_inst::DrawScene::DrawScene
static_inst__DrawScene::static_inst__DrawScene(MAm4ref camera_to_world, struct CAutoPtr_IViewport_Draw_int_ viewport)
	// the PS2 calls the SDrawHelper constructor on the base subobject first (the viewport pointer is passed as-is)
	: SDrawHelper(camera_to_world, CAutoPtr_IViewport_int_{viewport.m_pPointer}) {
	this->m_inst_batch.m_viewport.m_pPointer = viewport.m_pPointer;
	this->m_inst_batch.m_num_instances = 0;
	this->m_shadows_only = false;
	this->m_room_drawn_mask = 1;
	memset(this->m_room, 0, 0x140);
	this->m_draw_depth = 0;
}

// 0x26d1d0 static_inst::DrawScene::ClearInteriorData
void static_inst__DrawScene::ClearInteriorData() {
  memset(this->m_room,0xff,0x140);
  this->m_draw_depth = 0;
  return;
}

// PS2 cvt.w.s: float to int32, truncating toward zero; out of range (and NaN) clamps to INT32_MAX / INT32_MIN
static int32_t ps2_cvt_w_s(float f) {
	if (!(f < 2147483648.0f)) return 0x7fffffff;
	if (f < -2147483648.0f) return (int32_t)0x80000000u;
	return (int32_t)f;
}

// 0x26d208 static_inst::DrawScene::SetRoomToDraw
void static_inst__DrawScene::SetRoomToDraw(uint32_t room_index, float distance) {
	// locals in the PS2 build (incl. inlined callees):
	// int idistance;
  // PS2 asm: distance is converted with cvt.w.s (truncation, clamped to the int32 range); a negative value becomes 0;
  // the stored room value is the smaller of that and the old value (both masked to 31 bits), then the room bit is set
  int32_t idistance = ps2_cvt_w_s(distance);
  if (!(-1 < idistance)) {
    idistance = 0;
  }
  int32_t oldValue = (int32_t)(this->m_room[room_index] & 0x7fffffff);
  if (oldValue < idistance) {
    idistance = oldValue;
  }
  this->m_room[room_index] = (uint32_t)idistance & 0x7fffffff;
  this->m_room_drawn_mask = this->m_room_drawn_mask | (1u << (room_index & 0x1f));
}

