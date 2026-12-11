// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Shared-All/Source/CrossPlatform/SceneData/SInstanceData.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-All/Source/CrossPlatform/SceneData/SInstanceData.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a2250 static_inst::Instance::GetRotationOnlyTransform
struct MAm4 static_inst__Instance::GetRotationOnlyTransform() {
	// locals in the PS2 build (incl. inlined callees):
	// float cos_a;
	// float sin_a;
	// struct MAv4 position;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal col0_0;
	// MAreal col0_2;
	// MAreal col2_2;
	// struct MAm4 result;
	// MAreal z;
	// MAreal x;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  uint position_z;
  uint position_x;
  uint32_t position_y;
  float fVar4;
  float fVar5;
  
  fVar4 = (float)(int)((this->m_orientation >> 0x10) - 0x7fff) * 3.051851e-05f;
  fVar5 = (float)(int)((this->m_orientation & 0xffff) - 0x7fff) * 3.051851e-05f;
  if (0.99999f < fVar4) {
    fVar4 = 1.0f;
    fVar5 = 0.0f;
  }
  position_z = this->m_position_z;
  position_x = this->m_position_x;
  position_y = this->m_position_y;
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], -fVar5, 0.0f, fVar4, 0.0f);
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], fVar4, 0.0f, fVar5, 0.0f);
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] =
       (float)(int)((position_x & 0xfffff) - 0x5a000) * 0.015625f;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = (float)(int)((ushort)position_y - 0x3200) * 0.0078125f;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] =
       (float)(int)((position_z & 0xfffff) - 0x5a000) * 0.015625f;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = 1.0f;
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  return __ret;
}

