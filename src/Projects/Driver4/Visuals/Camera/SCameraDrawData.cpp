// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Visuals/Camera/SCameraDrawData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/SCameraDrawData.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a3c40 SCameraDrawData::SCameraDrawData
SCameraDrawData::SCameraDrawData(EPlayer unused0) {
  this->fov = 1.308f;
  this->speed_multiplier = 1.0f;
  this->blur = 0.0f;
  (this->fixed_lod).ptr = nullptr;
  (this->fixed_lod).hint = ELodHint_Whatever;
  this->blend_from_lod = this->fixed_lod;
  this->blend_to_lod = this->blend_from_lod;
  AP_SET4((this->matrix).m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->matrix).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->matrix).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->matrix).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
}

